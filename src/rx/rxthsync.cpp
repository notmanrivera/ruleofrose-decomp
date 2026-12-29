#include "include_asm.h"
#include "sdk/libdma.h"
#include "sdk/libgraph.h"
#include "sdk/stdio.h"
#include "rx/rxth.h"

int D_002DC274 = 4;                 // the hsync interval
int D_002DC278 = 0;                 // three thread priorities, in rising order
int D_002DC27C = 2;
int D_002DC280 = 4;

int func_0024AFE8(void)
{
    return D_002DC274;
}

void func_0024AFF8(int theInterval)
{
    if (theInterval < 4) {
        theInterval = 4;
    }
    if (theInterval > 256) {
        theInterval = 256;
    }
    RX_THREAD_PRINT("rxThread: HSync Interval:%d\n", theInterval);
    D_002DC274 = theInterval;
}

void func_0024B048(int thePrio0, int thePrio1, int thePrio2)
{
    if (thePrio0 >= thePrio1) {
        thePrio1 = thePrio0 + 1;
    }
    if (thePrio1 >= thePrio2) {
        thePrio2 = thePrio1 + 1;
    }
    D_002DC278 = thePrio0;
    D_002DC27C = thePrio1;
    D_002DC280 = thePrio2;
    RX_THREAD_PRINT("rxThread: PrioIndex %d %d %d\n", thePrio0, thePrio1, thePrio2);
}

void rxSysThInit(void)
{
    rxThSysInit();
}

void rxSysThTerm(void)
{
    rxThSysTerm();
}

int rxThDrawSyncFunc(RXThWakeupArgs *theArgs)
{
    return sceGsSyncPath(1, 0) == 0;
}

int rxThDrawSync(int theMode)
{
    if (theMode != 0) {
        return sceGsSyncPath(theMode, 0);
    }
    rxThSetWakeupFunc(rxThDrawSyncFunc, 0, 0, 0);
    rxThSleep();
    return 0;
}

int rxThDmaSyncFunc(RXThWakeupArgs *theArgs)
{
    return sceDmaSync(sceDmaGetChan(theArgs->m_arg[0]), 1, 0) == 0;
}

int rxThDmaSync(int theChannel, int theMode)
{
    if (theMode != 0) {
        return sceDmaSync(sceDmaGetChan(theChannel), theMode, 0);
    }
    rxThSetWakeupFunc(rxThDmaSyncFunc, theChannel, 0, 0);
    rxThSleep();
    return 0;
}
