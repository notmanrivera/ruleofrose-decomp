#include "cdvdlocal.h"

int sceCdStatus(void) {
    int result;

    if (_sceCd_scmd_prechk(2) == 0) {
        return -1;
    }
    if (sceSifCallRpc(&g_cdScmdClient, 0xC, 0, 0, 0, g_cdScmdResult, 4, 0, 0) < 0) {
        SignalSema(g_cdScmdSema);
        return -1;
    }
    result = *UNCACHED(int, g_cdScmdResult);
    SignalSema(g_cdScmdSema);
    if (g_cdDebug > 1) {
        scePrintf("status called\n");
    }
    return result;
}
