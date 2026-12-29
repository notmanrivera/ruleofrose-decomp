// The RX library's threads (rxthsys.c, rxthsync.c). Function and type names
// are the original ones (notes/RX.md) unless noted; prototypes are ours, from
// the code.
#ifndef RX_RXTH_H
#define RX_RXTH_H

#include "sdk/libdma.h"

// The library was compiled with a scePrintf that returns nothing (func_0024AFF8
// allocates its registers so); the game's own code returns its result.
#define RX_THREAD_PRINT ((void (*)(const char *, ...))scePrintf)

#ifdef __cplusplus
extern "C" {
#endif

// The arguments that rxThSetWakeupFunc keeps for a RXThWakeupFunc.
typedef struct RXThWakeupArgs {
    int m_arg[3];
} RXThWakeupArgs;

typedef int (*RXThWakeupFunc)(RXThWakeupArgs *theArgs);  // 1: wake up
typedef void (*RXThBgFunc)(int *theArgs);
typedef void (*RXThChangeFunc)(int theThread);

// enum RX_THREAD_INDEX
enum { RX_THREAD_MAIN = 0, RX_THREAD_BG = 1, RX_THREAD_MAX = 2 };

void rxThSysInit(void);
void rxThSysTerm(void);
int rxThCreateThread(void (*theProc)(void), void *theStack, int theStackSize, int theInterval,
                     void *theParam);   // its index, -1: none is free
void rxThDeleteThread(int theThread);
int rxThGetThreadCount(void);
void rxThSetEnable(int theThread, int theEnable);
int rxThGetEnable(int theThread);
void rxThSetInterval(int theThread, int theInterval);
int rxThGetInterval(int theThread);
int rxThGetCurrentIndex(void);
void *rxThGetParam(int theThread);
void rxThSetParam(int theThread, void *theParam);
void rxThAddCallback(RXThChangeFunc theFunc);
void rxThRemoveCallback(RXThChangeFunc theFunc);
int rxThGetGlobalIndex(void);
int func_00249DE0(void);                  // how many are waiting
int rxThAddBgFunc(RXThBgFunc theFunc, int theArg0, int theArg1, int theArg2);  // 0: the queue is full
int func_00249D48(void);            // 1: mainSema is free
int func_0024A470(void);            // 1: bgLockSema is free
void func_0024A8C8(void);            // lets the other threads run: signals mainSema
void func_0024A958(void);            // and takes it back
void rxThSleep(void);
void rxThInit(void);
void rxThTerm(void);
int rxThVSyncFunc(RXThWakeupArgs *theArgs);
void rxThVSync(int theMode);
void rxThSetWakeupFunc(RXThWakeupFunc theFunc, int theArg0, int theArg1, int theArg2);

// rxthsync.c
extern int D_002DC274;              // the hsync interval
extern int D_002DC278;              // three thread priorities, in rising order
extern int D_002DC27C;
extern int D_002DC280;

int func_0024AFE8(void);            // the hsync interval
void func_0024AFF8(int theInterval);  // sets it, 4 to 256
void func_0024B048(int thePrio0, int thePrio1, int thePrio2);  // in rising order
void rxSysThInit(void);
void rxSysThTerm(void);
int rxThDrawSyncFunc(RXThWakeupArgs *theArgs);
int rxThDrawSync(int theMode);
int rxThDmaSyncFunc(RXThWakeupArgs *theArgs);
int rxThDmaSync(int theChannel, int theMode);

#ifdef __cplusplus
}
#endif

#endif
