#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include "rx/rxgs.h"
#include "rx/rxth.h"

// C .data/.bss: all of them are here; the functions in asm (COP0) use them by name

#define THREAD_MAX 8
#define CALLBACK_MAX 8
#define BG_FUNC_MAX 32

typedef struct Thread {
    short m_id;                     // +0x00: -1: free
    short m_enable;                 // +0x02
    int m_count;                    // +0x04: hsync intervals since it last ran
    int m_interval;                 // +0x08
    void *m_param;                  // +0x0C
} Thread;

typedef struct ThBgFunc {           // what the thread RX_THREAD_BG has to call
    RXThBgFunc m_func;              // +0x00
    int m_arg[3];                   // +0x04
} ThBgFunc;

extern char D_0030FFF0;             // _gp

static int gThInitCount = 0;        // how many users
static int gThMainPriority = 0;
static volatile int gThBgHead = 0;           // gThBgFuncs: the next to write
static volatile int gThBgTail = 0;           // and to call
static RXThWakeupFunc gThWakeupFunc = 0;

static int gThMainSema;
static int gThLockSema;
static int gThBgLockSema;
static int gThMainThread;
static int gThBgThread;
static int gThDummyThread;
static int gThAlarm;                // MainSyncHCallback's; -1: none
static int gThVCount;
static int gThGlobalIndex;          // which RX_THREAD_* runs
static int gThThreadCount;
static int gThUnk68;                // only rxThSysInit writes it
static Thread gThThreads[THREAD_MAX];
static ThBgFunc gThBgFuncs[BG_FUNC_MAX];
static RXThWakeupArgs gThWakeupArgs;
static RXThChangeFunc gThCallbacks[CALLBACK_MAX];
static unsigned char gThBgStack[0x10000] __attribute__((aligned(64)));
static unsigned char gThDummyStack[0x400] __attribute__((aligned(64)));

void rxThBgMain(void);
void rxThDummyMain(void);
int rxThVSyncFunc(RXThWakeupArgs *theArgs);

// rpcclient.c's and rxsys.c's CreateSemaDirect
static int func_00249B88(int theMax, int theInit)
{
    struct SemaParam sema;

    sema.maxCount = theMax;
    sema.initCount = theInit;
    return CreateSema(&sema);
}

static int CreateThreadDirect(void (*theProc)(void), void *theStack, int theStackSize, int thePriority)
{
    struct ThreadParam param;
    int thread;

    param.entry = theProc;
    param.stack = theStack;
    param.stackSize = theStackSize;
    param.initPriority = thePriority;
    param.gpReg = &D_0030FFF0;
    thread = CreateThread(&param);
    StartThread(thread, 0);
    return thread;
}

static void DeleteThreadDirect(int theThread)
{
    TerminateThread(theThread);
    DeleteThread(theThread);
}

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", rxThBgMain);

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", rxThDummyMain);

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", func_00249D48);

int func_00249DE0(void)
{
    return (gThBgHead - gThBgTail) & (BG_FUNC_MAX - 1);
}

int rxThAddBgFunc(RXThBgFunc theFunc, int theArg0, int theArg1, int theArg2)
{
    ThBgFunc *func;
    int head;

    if (func_00249DE0() == BG_FUNC_MAX - 1) {
        return 0;
    }
    head = gThBgHead;
    func = &gThBgFuncs[head];
    func->m_func = theFunc;
    func->m_arg[0] = theArg0;
    func->m_arg[1] = theArg1;
    func->m_arg[2] = theArg2;
    gThBgHead = (head + 1) & (BG_FUNC_MAX - 1);
    return 1;
}

void rxThSysInit(void)
{
    struct ThreadParam param;
    int i;

    if (++gThInitCount == 1) {
        rxGsVSyncInit();
        gThGlobalIndex = RX_THREAD_MAIN;
        for (i = 0; i < THREAD_MAX; i++) {
            gThThreads[i].m_id = -1;
        }
        for (i = 0; i < CALLBACK_MAX; i++) {
            gThCallbacks[i] = 0;
        }
        gThThreadCount = 0;
        gThUnk68 = 0;
        gThMainThread = GetThreadId();
        ReferThreadStatus(gThMainThread, &param);
        gThMainPriority = param.currentPriority;
        gThMainSema = func_00249B88(1, 0);
        gThLockSema = func_00249B88(0x10000, 0);
        gThBgLockSema = func_00249B88(0x10000, 0);
        gThBgHead = 0;
        gThBgTail = 0;
        gThDummyThread = CreateThreadDirect(rxThDummyMain, gThDummyStack, sizeof(gThDummyStack),
                                            gThMainPriority + D_002DC280);
        gThBgThread = CreateThreadDirect(rxThBgMain, gThBgStack, sizeof(gThBgStack), gThMainPriority + D_002DC27C);
        SuspendThread(gThBgThread);
        gThWakeupFunc = 0;
        gThAlarm = -1;
    }
}

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", rxThSysTerm);

static void ExecCallback(int theThread)
{
    int i;

    for (i = 0; i < CALLBACK_MAX; i++) {
        if (gThCallbacks[i] != 0) {
            gThCallbacks[i](theThread);
        }
    }
}

// Always -1: the original forgets to return the index
static int SearchCallback(RXThChangeFunc theFunc)
{
    int i;

    for (i = 0; i < CALLBACK_MAX; i++) {
        if (gThCallbacks[i] == theFunc) {
            return -1;
        }
    }
    return -1;
}

INCLUDE_RODATA("asm/nonmatchings/rx/rxthsys", D_00304FC8);

void rxThAddCallback(RXThChangeFunc theFunc)
{
    int i;

    if (SearchCallback(theFunc) >= 0) {
        return;
    }
    for (i = 0; i < CALLBACK_MAX; i++) {
        if (gThCallbacks[i] == 0) {
            gThCallbacks[i] = theFunc;
            return;
        }
    }
    RX_THREAD_PRINT("rxthread: rxThAddCallback failed! (%08X) \n", theFunc);
}

void rxThRemoveCallback(RXThChangeFunc theFunc)
{
    int i = SearchCallback(theFunc);

    if (i >= 0) {
        gThCallbacks[i] = 0;
    }
}

int rxThGetGlobalIndex(void)
{
    return gThGlobalIndex;
}

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", func_0024A320);

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", func_0024A3C8);

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", func_0024A470);

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", rxThSleep);

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", MainSyncHCallback);

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", func_0024A8C8);

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", func_0024A958);

int rxThGetCurrentIndex(void)
{
    int thread = GetThreadId();
    int i;

    for (i = 0; i < THREAD_MAX; i++) {
        if (gThThreads[i].m_id == thread) {
            return i;
        }
    }
    return -1;
}

// NON_MATCHING: 1/53 differ: the second test is bltz in the game, bltzl in ours.
#ifdef NON_MATCHING
void rxThDeleteThread(int theThread)
{
    Thread *thread;
    int id;

    if (theThread >= 0) {
        thread = &gThThreads[theThread];
        if (thread->m_id >= 0) {
            func_0024A8C8();
            id = thread->m_id;
            thread->m_id = -1;
            gThThreadCount--;
            if (id == GetThreadId()) {
                ChangeThreadPriority(gThMainThread, gThMainPriority + D_002DC278);
                func_0024A958();
                ExitDeleteThread();
            } else {
                DeleteThreadDirect(id);
            }
            func_0024A958();
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", rxThDeleteThread);
#endif

int rxThGetThreadCount(void)
{
    return gThThreadCount;
}

void rxThSetInterval(int theThread, int theInterval)
{
    if (theThread >= 0) {
        gThThreads[theThread].m_interval = theInterval;
    }
}

int rxThGetInterval(int theThread)
{
    int result = 0;

    if (theThread >= 0) {
        result = gThThreads[theThread].m_interval;
    }
    return result;
}

void *rxThGetParam(int theThread)
{
    void *result = 0;

    if (theThread >= 0) {
        result = gThThreads[theThread].m_param;
    }
    return result;
}

void rxThSetParam(int theThread, void *theParam)
{
    if (theThread >= 0) {
        gThThreads[theThread].m_param = theParam;
    }
}

int rxThGetEnable(int theThread)
{
    int result = 0;

    if (theThread >= 0) {
        result = gThThreads[theThread].m_enable;
    }
    return result;
}

void rxThSetEnable(int theThread, int theEnable)
{
    if (theThread >= 0) {
        gThThreads[theThread].m_enable = theEnable;
    }
}

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", rxThCreateThread);

INCLUDE_ASM("asm/nonmatchings/rx/rxthsys", rxThSetWakeupFunc);

void rxThInit(void) {
}

void rxThTerm(void) {
}

int rxThVSyncFunc(RXThWakeupArgs *theArgs)
{
    return theArgs->m_arg[0] != rxGsVSync(-1);
}

void rxThVSync(int theMode)
{
    if (theMode == 0) {
        rxThSetWakeupFunc(rxThVSyncFunc, rxGsVSync(-1), 0, 0);
        rxThSleep();
    }
    rxGsVSync(1);
}
