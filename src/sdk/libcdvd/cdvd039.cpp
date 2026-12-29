#include "cdvdlocal.h"

int sceCdReadClock(sceCdCLOCK *clock) {
    int result;

    if (_sceCd_scmd_prechk(0xF) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&g_cdScmdClient, 1, 0, 0, 0, g_cdScmdResult, 0x10, 0, 0) < 0) {
        SignalSema(g_cdScmdSema);
        return 0;
    }
    *clock = *UNCACHED(sceCdCLOCK, &g_cdScmdResult[1]);
    result = *UNCACHED(int, g_cdScmdResult);
    SignalSema(g_cdScmdSema);
    return result;
}
