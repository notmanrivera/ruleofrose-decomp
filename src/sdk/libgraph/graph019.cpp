#include "sdk/libgraph.h"
#include "sdk/eekernel.h"

int (*sceGsSyncVCallback(int (*func)(int)))(int) {
    sceGsGParam *param = sceGsGetGParam();
    int (*old)(int) = param->m_callback;

    if (func == 0) {
        DisableIntc(INTC_VBLANK_S);
        RemoveIntcHandler(INTC_VBLANK_S, param->m_handler);
        param->m_handler = 0;
        param->m_callback = 0;
    } else {
        if (old) {
            DisableIntc(INTC_VBLANK_S);
            RemoveIntcHandler(INTC_VBLANK_S, param->m_handler);
        }
        param->m_callback = func;
        param->m_handler = AddIntcHandler(INTC_VBLANK_S, func, -1);
        EnableIntc(INTC_VBLANK_S);
    }
    return old;
}
