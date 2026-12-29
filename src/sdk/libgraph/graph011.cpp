#include "sdk/libgraph.h"
#include "sdk/eeregs.h"

// Waits for the vertical blank; an interlaced picture's field, or 1.
int sceGsSyncV(int mode) {
    sceGsGParam *param = sceGsGetGParam();
    int field;

    if (param->m_callback == 0) {
        VSync();
        if (param->m_interlace == 1) {
            return (*GS_CSR_REG >> 13) & 1;
        }
    } else {
        long64 csr = (VSync2() >> 13) & 1;

        if (param->m_interlace == 1) {
            return csr;
        }
    }
    return 1;
}
