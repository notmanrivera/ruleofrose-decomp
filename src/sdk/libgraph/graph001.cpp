#include "sdk/libgraph.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"

char g_graphVersion[16] = "PsIIlibgraph3000";
static sceGsGParam g_gsParam = {1, 2, 1, 3, 0, 0};

void sceGsResetGraph(short mode, short inter, short omode, short ffmode) {
    sceGsGParam *param;

    switch (mode) {
    case 0:
        param = sceGsGetGParam();
        *GS_CSR_REG = 0x200;
        param->m_interlace = inter;
        param->m_outMode = omode;
        param->m_version = (*GS_CSR_REG >> 16) & 0xFF;
        GsPutIMR(0xFF00);
        param->m_ffMode = ffmode != 0;
        if (param->m_callback) {
            DisableIntc(INTC_VBLANK_S);
            RemoveIntcHandler(INTC_VBLANK_S, param->m_handler);
            param->m_callback = 0;
            param->m_handler = 0;
        }
        SetGsCrt(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    case 1:
        *GS_CSR_REG = 0x100;
        break;
    case 5:
        param = sceGsGetGParam();
        param->m_version = (*GS_CSR_REG >> 16) & 0xFF;
        param->m_interlace = inter;
        param->m_outMode = omode;
        param->m_ffMode = ffmode != 0;
        SetGsCrt(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    }
}

sceGsGParam *sceGsGetGParam(void) {
    return &g_gsParam;
}
