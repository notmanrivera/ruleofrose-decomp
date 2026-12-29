#include "cdvdlocal.h"

int sceCdTrayReq(int request, unsigned int *traycount) {
    int *args = g_cdScmdArgs;
    int result;

    if (_sceCd_scmd_prechk(0x1A) == 0) {
        return -1;
    }
    args[0] = request;
    sceSifWriteBackDCache(args, 4);
    if (sceSifCallRpc(&g_cdScmdClient, 5, 0, args, 4, g_cdScmdResult, 8, 0, 0) < 0) {
        SignalSema(g_cdScmdSema);
        return -1;
    }
    if (traycount) {
        *traycount = *UNCACHED(int, &g_cdScmdResult[1]);
    }
    result = *UNCACHED(int, g_cdScmdResult);
    SignalSema(g_cdScmdSema);
    return result;
}
