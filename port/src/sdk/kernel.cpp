// EE kernel calls the game's C code makes (include/sdk/eekernel.h and local
// declarations). Milestone 1 runs the game on one host thread, so the
// semaphores only count and interrupts do not exist.
#include "../host/runtime.h"
#include "../host/stub_runtime.h"

#include <string.h>

using namespace ror;

struct SemaParam {
    int currentCount, maxCount, initCount, numWaitThreads;
    unsigned int attr, option;
};

namespace {
struct Sema {
    bool used;
    int count, max;
};
Sema g_semas[256];
}

extern "C" {

int CreateSema(SemaParam *p)
{
    ROR_SDK("kernel");
    for (int i = 1; i < 256; i++) {
        if (!g_semas[i].used) {
            g_semas[i] = {true, p ? p->initCount : 0, p ? p->maxCount : 1};
            return i;
        }
    }
    return -1;
}

int DeleteSema(int id)
{
    ROR_SDK("kernel");
    if (id <= 0 || id >= 256 || !g_semas[id].used)
        return -1;
    g_semas[id].used = false;
    return id;
}

int iSignalSema(int id)
{
    ROR_SDK("kernel");
    if (id <= 0 || id >= 256 || !g_semas[id].used)
        return -1;
    if (g_semas[id].count < g_semas[id].max)
        g_semas[id].count++;
    return id;
}

int SignalSema(int id)
{
    ROR_SDK("kernel");
    return iSignalSema(id);
}

// One thread: only the vsync handler can signal a semaphore somebody waits
// for, so waiting is letting vsyncs pass. After two seconds without a signal
// the wait is logged and returns, so the run goes on and the log shows it.
int WaitSema(int id)
{
    ROR_SDK("kernel");
    if (id <= 0 || id >= 256 || !g_semas[id].used)
        return -1;
    for (int n = 0; g_semas[id].count == 0 && n < 120; n++)
        vsync("WaitSema");
    if (g_semas[id].count > 0) {
        g_semas[id].count--;
    } else {
        static int warned;
        if (warned++ < 8)
            log("WaitSema(%d): nothing signalled it in 120 vsyncs", id);
    }
    return id;
}

int PollSema(int id)
{
    ROR_SDK("kernel");
    if (id <= 0 || id >= 256 || !g_semas[id].used || g_semas[id].count == 0)
        return -1;
    g_semas[id].count--;
    return id;
}

// Writing back the data cache: nothing to do on a PC.
void FlushCache(int)
{
    ROR_SDK("kernel");
}

int DIntr()
{
    ROR_SDK("kernel");
    return 1;
}

int EIntr()
{
    ROR_SDK("kernel");
    return 1;
}

void *SetDebugHandler(int, void *)
{
    ROR_SDK("kernel");
    return 0;
}

// Runs another executable from the disc: the end of this run.
int LoadExecPS2(const char *path, int, char **)
{
    ROR_SDK("kernel");
    log("LoadExecPS2(%s)", path ? path : "(null)");
    finish(EXIT_GAME_RETURNED, "LoadExecPS2");
}

// func_0025D770 is ChangeThreadPriority and func_0025D7D0 GetThreadId
// (the syscall wrappers' order in the SDK; see config/symbol_addrs_manual.txt).
// main() gets its thread id and raises its priority.
int func_0025D7D0()
{
    ROR_SDK("kernel");
    return 1;
}

int func_0025D770(int, int)
{
    ROR_SDK("kernel");
    return 0;
}

}  // extern "C"
