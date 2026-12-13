// libgraph: the GS setup and the vsync. The GS packets the game builds are
// dropped (no rendering in milestone 1); sceGsSyncV is a frame boundary.
#include "../host/runtime.h"
#include "../host/stub_runtime.h"

#include <string.h>

using namespace ror;

extern "C" {

void sceGsResetGraph(short, short, short, short)
{
    ROR_SDK("libgraph");
}

void sceGsResetPath(void)
{
    ROR_SDK("libgraph");
}

void sceGsSetDefDBuff(void *dp, short, short, short, short, short, short)
{
    ROR_SDK("libgraph");
    (void)dp;  // the game's sceGsDBuff stays as the caller left it
}

int sceGsSwapDBuff(void *, int id)
{
    ROR_SDK("libgraph");
    return id ^ 1;
}

int sceGsSyncPath(int, unsigned short)
{
    ROR_SDK("libgraph");
    return 0;
}

static int (*g_vsync_callback)(int);

int sceGsSyncVCallback(int (*func)(int))
{
    ROR_SDK("libgraph");
    int (*old)(int) = g_vsync_callback;
    g_vsync_callback = func;
    // Old handler as the PS2 returns it: a host pointer, or 0.
    return (int)(uintptr_t)old;
}

// Waits for the next vsync; returns the field (0 even, 1 odd).
int sceGsSyncV(int)
{
    ROR_SDK("libgraph");
    video_frame("sceGsSyncV");
    if (g_vsync_callback && (uintptr_t)g_vsync_callback >= GUEST_END)
        g_vsync_callback(0);
    return (int)(g_vsyncs & 1);
}

int sceGsSetDefStoreImage(void *, short, short, short, short, short, short, short)
{
    ROR_SDK("libgraph");
    return 0;
}

int sceGsExecStoreImage(void *, void *)
{
    ROR_SDK("libgraph");
    return 0;
}

int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short)
{
    ROR_SDK("libgraph");
    return 0;
}

int sceGsExecLoadImage(void *, void *)
{
    ROR_SDK("libgraph");
    return 0;
}

int sceGsPutDrawEnv(void *)
{
    ROR_SDK("libgraph");
    return 0;
}

int sceGsSetHalfOffset(void *, short, short, short)
{
    ROR_SDK("libgraph");
    return 0;
}

}  // extern "C"
