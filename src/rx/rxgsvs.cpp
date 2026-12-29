#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "rx/rxgs.h"

// C .data/.bss: all of them are here; the function in asm, an interrupt handler, uses them by name.

static int gpuIntcHandle = -1;
static int gpuOddEven = 0;          // the field on screen; 1 without interlace
static int gIsInit = 0;             // how many users
static volatile unsigned int gpuVCount = 0;

static unsigned int gpuVCountLast;  // gpuVCount at the last GpuUpdateHCount
static int gpuHCount;

int SyncVCallback(int theCause);

// NON_MATCHING: the bytes are the same, but ExitHandler() is inline assembly (CLAUDE.md).
#ifdef NON_MATCHING
int SyncVCallback(int theCause)
{
    gpuVCount++;
    gpuOddEven = sceGsGetGParam()->m_interlace == 1 ? (*GS_CSR >> 13) & 1 : 1;
    ExitHandler();
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/rx/rxgsvs", SyncVCallback);
#endif

void rxGsVSyncInit(void)
{
    if (++gIsInit == 1) {
        gpuVCount = 0;
        gpuVCountLast = 0;
        gpuHCount = 0;
        gpuIntcHandle = AddIntcHandler(INTC_VBLANK_S, SyncVCallback, -1);
        EnableIntc(INTC_VBLANK_S);
        *T0_MODE = 0x8B;
        *T0_COUNT = 0;
    }
}

void rxGsVSyncTerm(void)
{
    if (gIsInit > 0) {
        if (--gIsInit == 0) {
            DisableIntc(INTC_VBLANK_S);
            RemoveIntcHandler(INTC_VBLANK_S, gpuIntcHandle);
            gpuIntcHandle = -1;
        }
    }
}

// The hsyncs since the last call.
int GpuUpdateHCount(void)
{
    int count;

    gpuVCountLast = gpuVCount;
    count = *T0_COUNT + gpuHCount;
    *T0_COUNT = 0;
    gpuHCount = 0;
    return count;
}

int GpuGsSyncV(void)
{
    unsigned int count = gpuVCount;

    if (count == 0) {
        return VSync();
    }
    while (count == gpuVCount) {
    }
}

int rxGsGetOddEven(void)
{
    return gpuOddEven;
}

// theMode 0: the next vsync; 1: no wait; n: n vsyncs since the last call; below
// 0: the count of vsyncs. All but the last return GpuUpdateHCount's.
int rxGsVSync(int theMode)
{
    if (theMode == 0) {
        GpuGsSyncV();
        return GpuUpdateHCount();
    }
    if (theMode == 1) {
        return GpuUpdateHCount();
    }
    if (theMode > 0) {
        theMode += gpuVCountLast;
        while (gpuVCount < theMode) {
        }
        return GpuUpdateHCount();
    }
    return gpuVCount;
}
