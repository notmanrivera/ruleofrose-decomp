#include "cdvdlocal.h"

CdReadArgsBuffer g_cdReadArgs __attribute__((aligned(64))) = {{0}};
CdReadEnds g_cdReadEnds __attribute__((aligned(64))) = {0};
int g_cdReadPosition[4] __attribute__((aligned(64))) = {0};
sceSifClientData g_cdNcmdClient = {{0}};

int sceCdRead(unsigned int lsn, unsigned int sectors, void *buffer, sceCdRMode *mode) {
    CdReadArgs *args = &g_cdReadArgs.m_args;
    int size;

    if (!(g_cdReadFlags & 1) && sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(4) == 0) {
        return 0;
    }
    args->m_lsn = lsn;
    args->m_sectors = sectors;
    args->m_buffer = buffer;
    args->m_mode.trycount = mode->trycount;
    args->m_mode.spindlctrl = mode->spindlctrl;
    args->m_mode.datapattern = mode->datapattern;
    args->m_ends = &g_cdReadEnds;
    args->m_position = g_cdReadPosition;
    switch (mode->datapattern) {
    case 0:
        size = sectors * 2048;
        break;
    case 1:
        size = sectors * 2328;
        break;
    case 2:
        size = sectors * 2340;
        break;
    default:
        size = sectors * 2048;
        break;
    }
    g_cdReadPosition[0] = 0;
    if (!(g_cdReadFlags & 2)) {
        sceSifWriteBackDCache(buffer, size);
    }
    sceSifWriteBackDCache(&g_cdReadEnds, 0x90);
    sceSifWriteBackDCache(args, 0x18);
    sceSifWriteBackDCache(g_cdReadPosition, 4);
    if (g_cdDebug > 0) {
        scePrintf("call cdread cmd\n");
    }
    g_cdCallbackCode = 1;
    g_cdCallbackBusy = 1;
    if (sceSifCallRpc(&g_cdNcmdClient, 1, SIF_RPCM_NOWAIT, args, 0x18, 0, 0, _sceCd_cd_read_intr, &g_cdReadEnds) < 0) {
        g_cdCallbackCode = 0;
        g_cdCallbackBusy = 0;
        SignalSema(g_cdNcmdSema);
        return 0;
    }
    if (g_cdDebug > 0) {
        scePrintf("cdread end\n");
    }
    return 1;
}
