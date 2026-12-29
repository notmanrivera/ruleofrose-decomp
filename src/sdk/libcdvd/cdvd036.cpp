#include "cdvdlocal.h"

int g_cdScmdResult[0x110] __attribute__((aligned(64))) = {0};
int g_cdScmdArgs[0x110] __attribute__((aligned(64))) = {0};
int g_cdReadyResult[0x40] __attribute__((aligned(64))) = {0};
sceSifClientData g_cdScmdClient __attribute__((aligned(64))) = {{0}};
int g_cdMmodeCommand = 0x22;
int g_cdMmodeSendSize = 4;
int g_cdMmodeReceiveSize = 4;

int sceCdMmode(int media) {
    int *args = g_cdScmdArgs;
    int result;

    if (_sceCd_scmd_prechk(0x22) == 0) {
        return 0;
    }
    args[0] = media;
    sceSifWriteBackDCache(args, 4);
    if (sceSifCallRpc(&g_cdScmdClient, g_cdMmodeCommand, 0, args, g_cdMmodeSendSize, g_cdScmdResult,
                      g_cdMmodeReceiveSize, 0, 0) < 0) {
        SignalSema(g_cdScmdSema);
        return 0;
    }
    result = *UNCACHED(int, g_cdScmdResult);
    SignalSema(g_cdScmdSema);
    return result;
}

int sceCdChgSys(int media) {
    scePrintf("sceCdChgSys: Illegal_function_call\n");
    return 2;
}
