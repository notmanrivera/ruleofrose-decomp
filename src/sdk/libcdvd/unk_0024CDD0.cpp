#include "cdvdlocal.h"

int _sceCdSetTimeout(int which, int time) {
    int *args = g_cdScmdArgs;
    int result;

    if (_sceCd_scmd_prechk(0x25) == 0) {
        return 0;
    }
    args[0] = which;
    args[1] = time;
    sceSifWriteBackDCache(args, 8);
    if (sceSifCallRpc(&g_cdScmdClient, 0x25, 0, args, 8, g_cdScmdResult, 4, 0, 0) < 0) {
        SignalSema(g_cdScmdSema);
        return 0;
    }
    result = *UNCACHED(int, g_cdScmdResult);
    SignalSema(g_cdScmdSema);
    return result;
}

int sceCdReadDvdDualInfo(int *on_dual, unsigned int *layer1_start) {
    int result;

    if (_sceCd_scmd_prechk(0x27) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&g_cdScmdClient, 0x27, 0, 0, 0, g_cdScmdResult, 0xC, 0, 0) < 0) {
        SignalSema(g_cdScmdSema);
        return 0;
    }
    *on_dual = *UNCACHED(int, &g_cdScmdResult[1]);
    *layer1_start = *UNCACHED(int, &g_cdScmdResult[2]);
    result = *UNCACHED(int, g_cdScmdResult);
    SignalSema(g_cdScmdSema);
    return result;
}
