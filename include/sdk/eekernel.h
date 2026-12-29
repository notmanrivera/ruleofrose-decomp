// Sony EE kernel (SDK 3.0), reconstructed: only what the game's code uses.
// The syscall wrappers are named in config/symbol_addrs_manual.txt from
// their syscall numbers.
#ifndef SDK_EEKERNEL_H
#define SDK_EEKERNEL_H

#include "target.h"

struct SemaParam {
    int currentCount;               // +0x00
    int maxCount;                   // +0x04
    int initCount;                  // +0x08
    int numWaitThreads;             // +0x0C
    unsigned int attr;              // +0x10
    unsigned int option;            // +0x14
};

struct ThreadParam {
    int status;                     // +0x00
    void (*entry)(void);            // +0x04
    void *stack;                    // +0x08
    int stackSize;                  // +0x0C
    void *gpReg;                    // +0x10
    int initPriority;               // +0x14
    int currentPriority;            // +0x18
    unsigned int attr;              // +0x1C
    unsigned int option;            // +0x20
    int waitType;                   // +0x24
    int waitId;                     // +0x28
    int wakeupCount;                // +0x2C
};

// The EE timer 0 counter (T0_COUNT).
#define T0_COUNT ((volatile unsigned int *)EE_REGISTER(0x10000000))

#define T0_MODE ((volatile unsigned int *)EE_REGISTER(0x10000010))

#define INTC_VBLANK_S 2

// Ends an interrupt handler (the SDK's macro). The PC port calls handlers
// as plain functions, so there it does nothing. Accepted inline asm (owner's
// decision, 2026-12-28; CLAUDE.md), under this name and from this header only:
// tools/inline_asm_check.py.
#ifdef TARGET_PS2
#define ExitHandler() __asm__ volatile("sync.l; ei")
#else
#define ExitHandler() ((void)0)
#endif

#ifdef __cplusplus
extern "C" {
#endif

int CreateThread(struct ThreadParam *thread);
int StartThread(int thread_id, void *arg);
int TerminateThread(int thread_id);
int DeleteThread(int thread_id);
void ExitDeleteThread(void);
int SuspendThread(int thread_id);
int ReferThreadStatus(int thread_id, struct ThreadParam *thread);
int ChangeThreadPriority(int thread_id, int priority);
int CreateSema(struct SemaParam *sema);
int DeleteSema(int sema_id);
int iSignalSema(int sema_id);
int WaitSema(int sema_id);
int PollSema(int sema_id);
void FlushCache(int operation);
int SignalSema(int sema_id);
int GetThreadId(void);
int AddIntcHandler(int cause, int (*handler)(int), int next);
int RemoveIntcHandler(int cause, int handler_id);
int EnableIntc(int cause);
void *SetDebugHandler(int cause, void *handler);
int GetMemorySize(void);
int func_0025E300(int cause);         // a system call (func_0025D690), then sync
int DisableIntc(int cause);
void _exit(int status);
int LoadExecPS2(const char *filename, int num_args, char **args);

#ifdef __cplusplus
}
#endif

#endif
