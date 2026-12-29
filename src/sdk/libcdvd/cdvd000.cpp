#include "include_asm.h"
#include "cdvdlocal.h"
#include "sdk/string.h"

// C .data/.bss: all of it is explained; only five functions are still asm.

typedef struct {
    unsigned char m_file[0x24];     // +0x000: sceCdlFILE: the answer
    char m_name[0x100];             // +0x024
    void *m_self;                   // +0x124
    int m_layer;                    // +0x128
} CdSearchPacket;                   // 0x12C

char g_cdVersion[16] __attribute__((aligned(16))) = "PsIIlibcdvd 3000";

int g_cdDebug = 0;
int g_cdCallbackThread = 0;
int g_cdLastScmd = 0;
int g_cdLastNcmd = 0;
volatile int g_cdCallbackSema = -1;
volatile int g_cdInitBusy = 0;
volatile int g_cdNcmdSema = -1;
volatile int g_cdScmdSema = -1;
volatile int g_cdReadySema = -1;
volatile int g_cdCallbackBusy = 0;
volatile int g_cdReadFlags = 0;
int g_cdNcmdBound = -1;
int g_cdReadyOld = 1;
int g_cdInited = 0;
int g_cdPowerOffSet = -1;
int g_cdSearchBound = -1;
int g_cdReadyBound = -1;
int g_cdScmdBound = -1;
int g_cdInitBound = -1;
int g_cdInitCount = 0;
volatile int g_cdCallbackCode = 0;
volatile int g_cdCallbackLast = 0;
int g_cdNcmdResult[0x20] __attribute__((aligned(64))) = {0};

static void (*s_callback)(int);
static void *volatile s_callbackGp;
static void (*s_powerOff)(void *);
static void *volatile s_powerOffGp;
static void *volatile s_powerOffArg;
static volatile int s_callbackExit;
static struct ThreadParam s_callbackParam;
static CdSearchPacket s_searchPacket __attribute__((aligned(64)));
static int s_searchResult[0x10] __attribute__((aligned(64)));
static sceSifClientData s_searchClient;
static sceSifClientData s_initClient;
static sceSifClientData s_readyClient;
static int s_initMode __attribute__((aligned(64)));
static int s_readyMode __attribute__((aligned(16)));

// The global pointer: a callback runs with its owner's.
register void *g_gp PS2_REG("$28");

void _sceCd_cbLoop(void);
void _sceCd_Poff_Intr(void *packet, void *data);
static int PowerOffCB(void);

void (*sceCdCallback(void (*callback)(int)))(int) {
    void (*old)(int);
    int on;

    if (sceCdSync(1)) {
        return 0;
    }
    on = DIntr();
    old = s_callback;
    s_callback = callback;
    s_callbackGp = g_gp;
    if (on) {
        EIntr();
    }
    return old;
}

void _sceCd_cd_callback(int *code) {
    g_cdCallbackCode = *code;
    g_cdCallbackLast = g_cdCallbackCode;
    if (g_cdCallbackCode == 0xB) {
        g_cdCallbackCode = 0;
        g_cdCallbackBusy = 0;
        return;
    }
    iSignalSema(g_cdNcmdSema);
    if (g_cdCallbackThread && s_callback) {
        iSignalSema(g_cdCallbackSema);
    } else {
        g_cdCallbackBusy = 0;
    }
    g_cdCallbackCode = 0;
}

// NON_MATCHING: the original reads $gp with an inline `move`, which the compiler keeps out of a delay slot (a nop more).
#ifdef NON_MATCHING
void _sceCd_cbLoop(void) {
    while (1) {
        WaitSema(g_cdCallbackSema);
        if (g_cdCallbackCode == -1) {
            g_cdCallbackBusy = 0;
            g_cdCallbackCode = 0;
            g_cdCallbackThread = 0;
            s_callbackExit = 0;
            ExitDeleteThread();
        }
        if (g_cdDebug > 0) {
            scePrintf("sceCdCbfunc= %d sceCdCbfunc_num= %d\n", s_callback, g_cdCallbackLast);
        }
        if (s_callback && g_cdCallbackLast) {
            void *gp = g_gp;

            g_gp = s_callbackGp;
            s_callback(g_cdCallbackLast);
            g_gp = gp;
        }
        g_cdCallbackBusy = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libcdvd/cdvd000", _sceCd_cbLoop);
#endif

int sceCdInitEeCB(int priority, void *stack, int stack_size) {
    struct ThreadParam *param;
    int first = 1;

    if (g_cdCallbackThread == 0) {
        param = &s_callbackParam;
        param->stackSize = stack_size;
        param->gpReg = 0;
        param->entry = _sceCd_cbLoop;
        param->stack = stack;
        param->initPriority = priority;
        param->option = (unsigned int)"SceCdCallbackThread";
        g_cdCallbackThread = CreateThread(param);
        StartThread(g_cdCallbackThread, 0);
    } else {
        ChangeThreadPriority(g_cdCallbackThread, priority);
        first = 0;
    }
    return first;
}

// The end of a read (interrupt handler of the RPC): the ends of the buffer
// that are not whole cache lines come apart, and are copied here.
void _sceCd_cd_read_intr(void *data) {
    CdReadEnds *ends = UNCACHED(CdReadEnds, data);
    unsigned char *to;
    unsigned char *uncached;
    int i;

    if (ends->m_headSize > 0) {
        uncached = UNCACHED(unsigned char, ends->m_head);
        to = ends->m_head;
        for (i = 0; i < ends->m_headSize; i++) {
            to[i] = uncached[i] = ends->m_headData[i];
        }
    }
    if (ends->m_tailSize > 0) {
        uncached = UNCACHED(unsigned char, ends->m_tail);
        to = ends->m_tail;
        for (i = 0; i < ends->m_tailSize; i++) {
            to[i] = uncached[i] = ends->m_tailData[i];
        }
    }
    _sceCd_cd_callback((int *)&g_cdCallbackCode);
}

void cmd_sem_init(void) {
    struct SemaParam param;

    if (g_cdNcmdSema != -1 && g_cdScmdSema != -1 && g_cdReadySema != -1) {
        return;
    }
    param.initCount = 1;
    param.maxCount = 1;
    param.option = (unsigned int)"SceCdNcmdSema";
    g_cdNcmdSema = CreateSema(&param);
    param.option = (unsigned int)"SceCdScmdSema";
    g_cdScmdSema = CreateSema(&param);
    param.option = (unsigned int)"SceCdRcmdSema";
    g_cdReadySema = CreateSema(&param);
    param.initCount = 0;
    param.option = (unsigned int)"SceCdCallbackSema";
    g_cdCallbackSema = CreateSema(&param);
    g_cdCallbackBusy = 0;
}

void cdvd_exit(void) {
    int on;

    if (g_cdCallbackThread) {
        g_cdCallbackCode = -1;
        SignalSema(g_cdCallbackSema);
    }
    DeleteSema(g_cdNcmdSema);
    DeleteSema(g_cdScmdSema);
    DeleteSema(g_cdReadySema);
    DeleteSema(g_cdCallbackSema);
    on = DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    if (on) {
        EIntr();
    }
}

static int PowerOffCB(void);

// NON_MATCHING: registers only: which of $s0/$s1 and $v1/$a0/$a1 (11 words).
#ifdef NON_MATCHING
void (*sceCdPOffCallback(void (*callback)(void *), void *arg))(void *) {
    void (*old)(void *);
    int on;

    if (g_cdPowerOffSet < 0) {
        PowerOffCB();
    }
    on = DIntr();
    old = s_powerOff;
    s_powerOffArg = arg;
    s_powerOff = callback;
    s_powerOffGp = g_gp;
    if (on) {
        EIntr();
    }
    return old;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libcdvd/cdvd000", sceCdPOffCallback);
#endif

// NON_MATCHING: the original reads $gp with an inline `move`: two instructions swapped.
#ifdef NON_MATCHING
void _sceCd_Poff_Intr(void *packet, void *data) {
    if (s_powerOff && !g_cdInitBusy) {
        void *gp = g_gp;

        g_gp = s_powerOffGp;
        s_powerOff(s_powerOffArg);
        g_gp = gp;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libcdvd/cdvd000", _sceCd_Poff_Intr);
#endif

static int PowerOffCB(void) {
    int on;

    g_cdInitBusy = 1;
    on = DIntr();
    sceSifAddCmdHandler(0x80000012, _sceCd_Poff_Intr, 0);
    if (on) {
        EIntr();
    }
    g_cdInitBusy = 0;
    g_cdPowerOffSet = 1;
    return 1;
}

// Until the IOP's server answers.
#define BIND(client, bound, number, message) \
    while (1) { \
        if (sceSifBindRpc(client, number, 0) < 0) { \
            if (g_cdDebug > 0) { \
                scePrintf(message); \
            } \
            BIND_DELAY(n) \
            continue; \
        } \
        if ((client)->serve) { \
            bound = 0; \
            break; \
        } \
        BIND_DELAY(n) \
    }

// NON_MATCHING: registers only: g_cdDebug read again in $v0, not $v1 (4 words).
#ifdef NON_MATCHING
int sceCdLayerSearchFile(sceCdlFILE *file, const char *name, int layer) {
    int result;
    int i;
    int n;

    cmd_sem_init();
    if (g_cdNcmdSema != PollSema(g_cdNcmdSema)) {
        return 0;
    }
    g_cdLastNcmd = 1;
    if (sceCdSync(1)) {
        SignalSema(g_cdNcmdSema);
        return 0;
    }
    sceSifInitRpc(0);
    if (g_cdSearchBound < 0) {
        BIND(&s_searchClient, g_cdSearchBound, 0x80000597, "Libcdvd bind err CdSearchFile\n")
    }
    for (i = 0; i < 0x100; i++) {
        s_searchPacket.m_name[i] = name[i];
        if (s_searchPacket.m_name[i] == 0) {
            break;
        }
    }
    if (i == 0x100) {
        s_searchPacket.m_name[0xFF] = 0;
    }
    if (g_cdDebug > 0) {
        scePrintf("ee call cmd search %s\n", s_searchPacket.m_name);
    }
    s_searchPacket.m_layer = layer;
    s_searchPacket.m_self = &s_searchPacket;
    sceSifWriteBackDCache(&s_searchPacket, 0x12C);
    if (sceSifCallRpc(&s_searchClient, 0, 0, &s_searchPacket, 0x12C, s_searchResult, 4, 0, 0) < 0) {
        SignalSema(g_cdNcmdSema);
        return 0;
    }
    memcpy(file, UNCACHED(void, &s_searchPacket), sizeof(sceCdlFILE));
    if (g_cdDebug > 0) {
        scePrintf("search name %s\n", file->name);
    }
    if (g_cdDebug > 0) {
        scePrintf("search size %d\n", file->size);
    }
    if (g_cdDebug > 0) {
        scePrintf("search loc lbn %d\n", file->lsn);
    }
    result = *UNCACHED(int, s_searchResult);
    SignalSema(g_cdNcmdSema);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libcdvd/cdvd000", sceCdLayerSearchFile);
#endif

int sceCdSearchFile(sceCdlFILE *file, const char *name) {
    return sceCdLayerSearchFile(file, name, 0);
}

int _sceCd_ncmd_prechk(int command) {
    int n;

    cmd_sem_init();
    if (g_cdNcmdSema != PollSema(g_cdNcmdSema)) {
        if (g_cdDebug > 0) {
            scePrintf("Ncmd fail sema cur_cmd:%d keep_cmd:%d\n", command, g_cdLastNcmd);
        }
        return 0;
    }
    g_cdLastNcmd = command;
    if (sceCdSync(1)) {
        SignalSema(g_cdNcmdSema);
        return 0;
    }
    sceSifInitRpc(0);
    if (g_cdNcmdBound < 0) {
        BIND(&g_cdNcmdClient, g_cdNcmdBound, 0x80000595, "Libcdvd bind err N CMD\n")
    }
    return 1;
}

int sceCdNcmdDiskReady(void) {
    int result;

    if (_sceCd_ncmd_prechk(2) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&g_cdNcmdClient, 0xE, 0, 0, 0, g_cdNcmdResult, 4, 0, 0) < 0) {
        SignalSema(g_cdNcmdSema);
        return 0;
    }
    result = *UNCACHED(int, g_cdNcmdResult);
    SignalSema(g_cdNcmdSema);
    return result;
}

int sceCdSync(int mode) {
    if (mode == 0) {
        if (g_cdDebug > 0) {
            scePrintf("N cmd wait\n");
        }
        while (g_cdCallbackBusy || sceSifCheckStatRpc(&g_cdNcmdClient)) {
            DelayThread(4000);
        }
        return 0;
    }
    if (g_cdCallbackBusy || sceSifCheckStatRpc(&g_cdNcmdClient)) {
        return 1;
    }
    return 0;
}

int sceCdSyncS(int mode) {
    if (mode == 0) {
        if (g_cdDebug > 0) {
            scePrintf("S cmd wait\n");
        }
        while (sceSifCheckStatRpc(&g_cdScmdClient)) {
            DelayThread(4000);
        }
        return 0;
    }
    return sceSifCheckStatRpc(&g_cdScmdClient);
}

int _sceCd_scmd_prechk(int command) {
    int n;

    cmd_sem_init();
    if (g_cdScmdSema != PollSema(g_cdScmdSema)) {
        if (g_cdDebug > 0) {
            scePrintf("Scmd fail sema cur_cmd:%d keep_cmd:%d\n", command, g_cdLastScmd);
        }
        return 0;
    }
    g_cdLastScmd = command;
    if (sceCdSyncS(1)) {
        SignalSema(g_cdScmdSema);
        return 0;
    }
    sceSifInitRpc(0);
    if (g_cdScmdBound < 0) {
        BIND(&g_cdScmdClient, g_cdScmdBound, 0x80000593, "Libcdvd bind err S cmd\n")
    }
    return 1;
}

// Hands a private thing of the library to Sony's other libraries.
int _sceCdSC(int which, int *out) {
    *out = which == 0x8001   ? g_cdNcmdSema
           : which == 0x8003 ? (int)g_cdNcmdResult
           : which == 0x8002 ? (int)&g_cdReadArgs
           : which == 0x8004 ? (int)&g_cdNcmdClient
           : which == 0x8011 ? g_cdScmdSema
           : which == 0x8013 ? (int)g_cdScmdResult
           : which == 0x8012 ? (int)g_cdScmdArgs
           : which == 0x8014 ? (int)&g_cdScmdClient
                             : 0;
    return 1;
}

// NON_MATCHING: registers only: $t0 and $t1 swapped (4 words).
#ifdef NON_MATCHING
int sceCdInit(int init_mode) {
    int result;
    int romMajor, driverMajor, type;
    int failed;
    int *answer;
    int n;

    if (sceCdSyncS(1)) {
        return 0;
    }
    sceSifInitRpc(0);
    g_cdInitBusy = 1;
    g_cdPowerOffSet = -1;
    g_cdSearchBound = -1;
    g_cdNcmdBound = -1;
    g_cdScmdBound = -1;
    g_cdReadyBound = -1;
    g_cdReadFlags = 0;
    g_cdInitCount++;
    g_cdInitBound = -1;
    while (1) {
        failed = sceSifBindRpc(&s_initClient, 0x80000592, 0);
        if (failed < 0) {
            if (g_cdDebug > 0) {
                scePrintf("Libcdvd bind err %d CD_Init %d\n", failed, g_cdInitCount);
            }
            BIND_DELAY(n)
            continue;
        }
        if (s_initClient.serve) {
            s_initMode = init_mode;
            g_cdInitBound = 0;
            sceSifWriteBackDCache(&s_initMode, 4);
            answer = g_cdScmdResult;
            if (sceSifCallRpc(&s_initClient, 0, 0, &s_initMode, 4, answer, 0x10, 0, 0) < 0) {
                g_cdInitBusy = 0;
                return 0;
            }
            break;
        }
        BIND_DELAY(n)
    }
    romMajor = *UNCACHED(int, &answer[1]);
    driverMajor = *UNCACHED(int, &answer[2]);
    type = *UNCACHED(int, &answer[3]);
    result = 1;
    if (type == 0xFF) {
    } else if (type == 0xFE) {
        g_cdDebug = 1;
    } else if (romMajor / 256 < 2 || driverMajor / 256 < 2) {
        result = 2;
    }
    g_cdInitBusy = 0;
    switch (init_mode) {
    case 5:
        if (g_cdDebug > 0) {
            scePrintf("Libcdvd Exit\n");
        }
        cdvd_exit();
        g_cdNcmdSema = -1;
        g_cdScmdSema = -1;
        g_cdCallbackSema = -1;
        g_cdInited = 0;
        break;
    case 0:
    case 1:
    default:
        cmd_sem_init();
        PowerOffCB();
        g_cdInited = 1;
        break;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libcdvd/cdvd000", sceCdInit);
#endif

int sceCdDiskReady_old(int mode) {
    int result;
    int on;
    int n;

    if (g_cdDebug > 0) {
        scePrintf("OLD DiskReady Call\n");
    }
    on = DIntr();
    g_cdReadyOld = 1;
    if (on) {
        EIntr();
    }
    cmd_sem_init();
    if (g_cdScmdSema != PollSema(g_cdScmdSema)) {
        return 6;
    }
    if (sceCdSyncS(1)) {
        SignalSema(g_cdScmdSema);
        return mode != 8 ? 6 : -1;
    }
    sceSifInitRpc(0);
    if (g_cdReadyBound < 0) {
        BIND(&s_readyClient, g_cdReadyBound, 0x8000059A, "Libcdvd bind err CdDiskReady\n")
    }
    s_readyMode = mode;
    sceSifWriteBackDCache(&s_readyMode, 4);
    if (sceSifCallRpc(&s_readyClient, 0, 0, &s_readyMode, 4, g_cdScmdResult, 4, 0, 0) < 0) {
        SignalSema(g_cdScmdSema);
        return mode != 8 ? 6 : -1;
    }
    if (g_cdDebug > 0) {
        scePrintf("DiskReady ended\n");
    }
    result = *UNCACHED(int, g_cdScmdResult);
    SignalSema(g_cdScmdSema);
    return result;
}

int sceCdDiskReady(int mode) {
    int result;
    int tries;
    int n;
    int on;

    if (g_cdDebug > 0) {
        scePrintf("NEW DiskReady Call\n");
    }
    cmd_sem_init();
    if (g_cdReadySema != PollSema(g_cdReadySema)) {
        return mode != 8 ? 6 : -1;
    }
    sceSifInitRpc(0);
    tries = 0;
    if (g_cdReadyBound < 0) {
        while (1) {
            if (sceSifBindRpc(&s_readyClient, 0x8000059C, 0) < 0) {
                if (g_cdDebug > 0) {
                    scePrintf("Libcdvd bind err CdDiskReady\n");
                }
                BIND_DELAY(n)
                continue;
            }
            if (s_readyClient.serve) {
                g_cdReadyBound = 0;
                break;
            }
            if (tries > 16) {
                SignalSema(g_cdReadySema);
                return sceCdDiskReady_old(mode);
            }
            BIND_DELAY(n)
            tries++;
        }
    }
    on = DIntr();
    g_cdReadyOld = 0;
    if (on) {
        EIntr();
    }
    s_readyMode = mode;
    sceSifWriteBackDCache(&s_readyMode, 4);
    if (sceSifCallRpc(&s_readyClient, 0, 0, &s_readyMode, 4, g_cdReadyResult, 4, 0, 0) < 0) {
        SignalSema(g_cdReadySema);
        return mode != 8 ? 6 : -1;
    }
    if (g_cdDebug > 0) {
        scePrintf("DiskReady ended\n");
    }
    result = *UNCACHED(int, g_cdReadyResult);
    SignalSema(g_cdReadySema);
    return result;
}
