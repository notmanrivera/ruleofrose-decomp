#include "include_asm.h"
#include "sdk/libgraph.h"
#include "sdk/sifdev.h"
#include "sdk/stdio.h"
#include "sdk/stdlib.h"

void _GetGsDxDyOffset(int mode, int *dx, int *dy, int *dw, int *dh);

// 1: the console's ROM is newer than 2001-06-08.
static int checkModelVersion(void) {
    char version[0x100];
    unsigned int i;
    int fd = sceOpen("rom0:ROMVER", SCE_RDONLY);

    if (fd < 0) {
        return -1;
    }
    for (i = 0; i < 0x100; i++) {
        sceRead(fd, &version[i], 1);
        if (version[i] == 0) {
            break;
        }
    }
    sceClose(fd);
    return atoi(&version[i - 9]) > 20010608;
}

INCLUDE_ASM("asm/nonmatchings/sdk/libgraph/graph003", _GetGsDxDyOffset);

// NON_MATCHING: 26/221 differ (exact size 0x374): interlace==0 puts lw offsetX/Y before addiu h-1.
#ifdef NON_MATCHING
// The display area, in the video clock's units: the picture is stretched to
// 2560 of them. x0, y0: the mode's top left corner.
#define SET_DISPLAY(x0, y0, lines) \
    { \
        int magh = (w + 0x9FF) / w; \
        long x = offsetX + x0; \
        *(u_long64 *)&disp->display = \
            ((u_long64)(magh - 1) << 23) | ((u_long64)(lines) << 44) | \
            ((dx * magh + x) & 0xFFF) | \
            ((u_long64)((dy + offsetY + y0) & 0xFFF) << 12) | ((u_long64)(magh * w - 1) << 32); \
    }

void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy) {
    int offsetX, offsetY, offsetW, offsetH;
    sceGsGParam *param = sceGsGetGParam();

    if (param->m_outMode != 2 && param->m_outMode != 3 && checkModelVersion()) {
        _GetGsDxDyOffset(param->m_outMode, &offsetX, &offsetY, &offsetW, &offsetH);
    } else {
        offsetX = offsetY = offsetW = offsetH = 0;
    }
    *(u_long64 *)&disp->pmode = 0x66;
    if (param->m_interlace) {
        if (param->m_ffMode) {
            *(u_long64 *)&disp->smode2 = 3;
        } else {
            *(u_long64 *)&disp->smode2 = 1;
        }
    } else {
        *(u_long64 *)&disp->smode2 = 2;
    }
    *(u_long64 *)&disp->dispfb = ((u_long64)(psm & 0xF) << 15) | ((u_long64)(((w + 0x3F) >> 6) & 0x3F) << 9);
    if (param->m_outMode == 2) {
        if (param->m_interlace == 1) {
            SET_DISPLAY(0x27CL, 0x32, param->m_ffMode ? h * 2 - 1 : h - 1)
        } else {
            SET_DISPLAY(0x27CL, 0x19, h - 1)
        }
    } else if (param->m_outMode == 3) {
        if (param->m_interlace == 1) {
            SET_DISPLAY(0x290L, 0x48, param->m_ffMode ? h * 2 - 1 : h - 1)
        } else {
            SET_DISPLAY(0x290L, 0x24, h - 1)
        }
    } else if (param->m_outMode == 0x50) {
        long x = dx * 2 + 0xE8L;

        *(u_long64 *)&disp->display = (1L << 23) | ((u_long64)(h - 1) << 44) |
                                      (((720 - w) / 2 * 2 + (long)offsetX + x) & 0xFFF) |
                                      ((u_long64)((dy + offsetY + 0x23) & 0xFFF) << 12) |
                                      ((u_long64)(w * 2 - 1) << 32);
    } else {
        scePrintf("sceGsDefDispEnv:Not support displaymode for 0x%x!!\n", param->m_outMode);
    }
    *(u_long64 *)&disp->bgcolor = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libgraph/graph003", sceGsSetDefDispEnv);
#endif
