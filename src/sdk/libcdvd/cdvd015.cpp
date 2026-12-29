#include "cdvdlocal.h"

int sceCdGetError(void) {
    int result;

    if (_sceCd_scmd_prechk(3) == 0) {
        return -1;
    }
    if (sceSifCallRpc(&g_cdScmdClient, 4, 0, 0, 0, g_cdScmdResult, 4, 0, 0) < 0) {
        SignalSema(g_cdScmdSema);
        return -1;
    }
    result = *UNCACHED(int, g_cdScmdResult);
    SignalSema(g_cdScmdSema);
    return result;
}
