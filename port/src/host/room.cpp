// The memory a program has to ask for by itself on a PS Vita: the C library's heap
// and each thread's stack. On a PC the system gives what is needed. Here is also how
// much of each is used, so that the sizes come from what the game does
// (notes/VITA.md, section 1): with --folder, stacks are painted when a thread
// starts and looked at from time to time.
#include "runtime.h"

#include <stdlib.h>

#include <algorithm>
#include <mutex>
#include <thread>

#ifdef __vita__
#include <malloc.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>

// The names are vitasdk's: the system's loader, newlib and pthread look for them.
extern "C" {
// Of the main thread, which runs the game: 4 KB if nobody says.
extern const unsigned int sceUserMainThreadStackSize = 1 << 20;
// Of every std::thread: 4 KB too.
unsigned int _pthread_stack_default_user = 256 << 10;
// Taken whole at the start.
unsigned int _newlib_heap_size_user = 128 << 20;
}
#elif defined(__linux__)
#include <malloc.h>
#include <pthread.h>
#endif

namespace ror {

namespace {

struct Stack {
    const char *name;
    const uint32_t *low, *high;     // painted from `low`; the thread started at `high`
};
// Used before the constructors without a priority have run (main.cpp's early
// one); a PS Vita's std::mutex is not ready until its own has.
std::mutex g_stacks_lock __attribute__((init_priority(101)));
std::vector<Stack> g_stacks __attribute__((init_priority(101)));
const uint32_t kPaint = 0x5AFE5AFE;
size_t g_heap_most;

// The running thread's stack; false: not known.
bool own_stack(uint32_t *&low, uint32_t *&high)
{
#ifdef __vita__
    SceKernelThreadInfo info = {};
    info.size = sizeof info;
    if (sceKernelGetThreadInfo(sceKernelGetThreadId(), &info) < 0 || !info.stack || info.stackSize <= 0)
        return false;
    low = (uint32_t *)info.stack;
    high = low + info.stackSize / 4;
    return true;
#elif defined(__linux__)
    pthread_attr_t a;
    void *at;
    size_t size;
    if (pthread_getattr_np(pthread_self(), &a))
        return false;
    const bool known = !pthread_attr_getstack(&a, &at, &size);
    pthread_attr_destroy(&a);
    low = (uint32_t *)at;
    high = low + size / 4;
    return known;
#else
    (void)low, (void)high;
    return false;
#endif
}

// In use, and taken from the system.
void heap_now(size_t &used, size_t &taken)
{
#ifdef __vita__
    const struct mallinfo m = mallinfo();
#elif defined(__GLIBC__)
    const struct mallinfo2 m = mallinfo2();
#endif
#if defined(__vita__) || defined(__GLIBC__)
    used = (size_t)m.uordblks + (size_t)m.hblkhd;
    taken = (size_t)m.arena + (size_t)m.hblkhd;
#else
    used = taken = 0;
#endif
}

}  // namespace

// The running thread's stack, from here down; at most 1 MB, for the PC's are of 8.
__attribute__((noinline)) void room_thread(const char *name, void *base, size_t size)
{
    if (!g_opt.folder)
        return;
    uint32_t *low = (uint32_t *)base, *high = low + size / 4, *const here = (uint32_t *)__builtin_frame_address(0) - 256;
    if ((!base && !own_stack(low, high)) || here < low || here >= high)
        return;
    low = std::max(low, high - (1 << 20) / 4);
    for (volatile uint32_t *p = low; p < here; p++)
        *p = kPaint;
    std::lock_guard<std::mutex> hold(g_stacks_lock);
    g_stacks.push_back({name, low, high});
}

void room_look()
{
    size_t used, taken;
    heap_now(used, taken);
    g_heap_most = std::max(g_heap_most, taken);
}

void room_report()
{
    if (!g_opt.folder)
        return;
    room_look();
    std::string all;
    {
        std::lock_guard<std::mutex> hold(g_stacks_lock);
        for (const Stack &s : g_stacks) {
            const uint32_t *p = s.low;
            while (p < s.high && *p == kPaint)
                p++;
            all += (all.empty() ? "" : ", ") + std::string(s.name) + " " + std::to_string((s.high - p + 255) / 256) + " of "
                + std::to_string((s.high - s.low) / 256);
        }
    }
    size_t used, taken;
    heap_now(used, taken);
    log("room: heap %.1f MB in use, at most %.1f taken; stacks in KB: %s", (double)used / 1048576, (double)g_heap_most / 1048576, all.c_str());
#ifdef __vita__
    SceKernelFreeMemorySizeInfo left = {};
    left.size = sizeof left;
    if (sceKernelGetFreeMemorySize(&left) >= 0)
        log("room: the system has %.1f MB left for programs and %.1f for pictures", left.size_user / 1048576.0, left.size_cdram / 1048576.0);
#endif
}

// How many threads draw the software GS's pixels. A PC keeps two of its processors
// for the game and for VIF1. A PS Vita has three for a program, and its C library
// does not tell how many; the others mostly wait while these draw.
int drawing_threads()
{
    if (g_opt.draw_threads > 0)
        return g_opt.draw_threads;
#ifdef __vita__
    return 3;
#else
    return std::min(8, std::max(1, (int)std::thread::hardware_concurrency() - 2));
#endif
}

}  // namespace ror
