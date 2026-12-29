#include "sdk/libgraph.h"
#include "sdk/eeregs.h"

void sceGsPutDispEnv(sceGsDispEnv *disp) {
    sceGsGParam *param = sceGsGetGParam();

    if (param->m_version == 1) {
        *GS_PMODE_REG = *(u_long64 *)&disp->pmode;
        *GS_DISPFB1 = *(u_long64 *)&disp->dispfb;
        *GS_DISPLAY1 = *(u_long64 *)&disp->display;
        *GS_EXTDATA = *(u_long64 *)&disp->bgcolor;
    } else {
        *GS_PMODE_REG = *(u_long64 *)&disp->pmode;
        *GS_SMODE2 = *(u_long64 *)&disp->smode2;
        *GS_DISPFB2 = *(u_long64 *)&disp->dispfb;
        *GS_DISPLAY2 = *(u_long64 *)&disp->display;
        *GS_BGCOLOR = *(u_long64 *)&disp->bgcolor;
    }
}
