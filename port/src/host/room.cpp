// The memory a program has to ask for by itself on a PS Vita: the C library's heap
// and each thread's stack. On a PC the system gives what is needed. Here is also how
// much of each is used, so that the sizes come from what the game does
// (notes/VITA.md, section 1): with --folder, stacks are painted when a thread
// starts and looked at from time to time.
#include "runtime.h"

#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <mutex>
#include <thread>

#ifdef __vita__
#include <errno.h>
#include <malloc.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <reent.h>

// The names are vitasdk's: the system's loader, newlib and pthread look for them.
extern "C" {
// Of the main thread, which runs the game: 4 KB if nobody says.
extern const unsigned int sceUserMainThreadStackSize = 1 << 20;
// Of every std::thread: 4 KB too.
unsigned int _pthread_stack_default_user = 256 << 10;
// Taken whole at the start.
unsigned int _newlib_heap_size_user = 128 << 20;
}

// ---- the C library's malloc() on a PS Vita, with the large blocks apart
//
// The jobs of the drawing threads and the pictures take and give back blocks of a hundred KB to some MB in every vsync, and
// of another size each time. In newlib's heap they left holes; a small thing that stays, put into one of them, makes it too
// small for the next block, which goes to the end. With 6 MB in use the heap had grown to all of its 128 in minutes, in a
// thousand free pieces, and there was no room for one block more (std::bad_alloc). So what is large comes from the system,
// each block by itself: whole pages, which leave no holes that count. The system takes long to give one, and clears it; so
// they are of a few sizes only, and some that were given back are kept for the next who asks.
//
// newlib's malloc() and free() are an object of their own that only calls _malloc_r and _free_r: these here take its place
// for all of the program, the C++ library's `new` as well.
namespace {
struct Blocks {
    enum { MOST = 192, KEEP = 24 };                     // so many at once; so many kept
    enum : size_t { LARGE = 64 << 10, KEEP_BYTES = 16 << 20 };
    struct Block { uint8_t *at; size_t size; SceUID id; uint32_t given_back; bool used; };
    Block block[MOST];                                  // the first `count`, in no order
    uint32_t count, time;
    size_t bytes, used, most;                           // all of them, those in use, and the most that all ever were
    uint32_t taken;                                     // how often from the system
    size_t refused;                                     // what nobody had
    bool ready;
    SceKernelLwMutexWork lock;

    // A quarter of a power of two: at most a fifth is for nothing.
    static size_t whole(size_t n)
    {
        size_t step = LARGE / 4;
        while (n > 8 * step)
            step *= 2;
        return (n + step - 1) & ~(step - 1);
    }
    void drop(uint32_t k)
    {
        sceKernelFreeMemBlock(block[k].id);
        bytes -= block[k].size;
        block[k] = block[--count];
    }
    // The one that lay there the longest; all: every one.
    bool drop_kept(bool all, size_t room)
    {
        for (;;) {
            uint32_t kept = 0, oldest = MOST;
            for (uint32_t k = 0; k < count; k++)
                if (!block[k].used) {
                    kept++;
                    if (oldest == MOST || (int32_t)(block[k].given_back - block[oldest].given_back) < 0)
                        oldest = k;
                }
            if (!kept || (!all && kept <= KEEP && bytes - used <= room))
                return kept == 0;
            drop(oldest);
        }
    }
    void *take(size_t n)
    {
        const size_t size = whole(n);
        uint32_t best = MOST;
        for (uint32_t k = 0; k < count; k++)
            if (!block[k].used && block[k].size >= size && block[k].size <= size + size / 2 && (best == MOST || block[k].size < block[best].size))
                best = k;
        if (best == MOST) {
            if (count == MOST && (drop_kept(true, 0), count == MOST))
                return nullptr;
            SceUID id = sceKernelAllocMemBlock("ror", SCE_KERNEL_MEMBLOCK_TYPE_USER_RW, size, nullptr);
            if (id < 0) {                               // what is kept may be what it lacks
                drop_kept(true, 0);
                id = sceKernelAllocMemBlock("ror", SCE_KERNEL_MEMBLOCK_TYPE_USER_RW, size, nullptr);
            }
            void *at;
            if (id < 0)
                return nullptr;
            if (sceKernelGetMemBlockBase(id, &at) < 0) {
                sceKernelFreeMemBlock(id);
                return nullptr;
            }
            taken++;
            best = count++;
            block[best] = Block{(uint8_t *)at, size, id, 0, false};
            bytes += size;
            most = std::max(most, bytes);
        }
        block[best].used = true;
        used += block[best].size;
        return block[best].at;
    }
    Block *find(const void *at)
    {
        if ((uintptr_t)at & 4095)                       // theirs are whole pages
            return nullptr;
        for (uint32_t k = 0; k < count; k++)
            if (block[k].at == at && block[k].used)
                return &block[k];
        return nullptr;
    }
    void give(Block *b)
    {
        b->used = false;
        b->given_back = time++;
        used -= b->size;
        drop_kept(false, KEEP_BYTES);
    }
};
Blocks g_blocks;                                        // all zeros before anything runs
struct Hold {
    Hold() { sceKernelLockLwMutex(&g_blocks.lock, 1, nullptr); }
    ~Hold() { sceKernelUnlockLwMutex(&g_blocks.lock, 1); }
};
__attribute__((constructor(101))) void blocks_ready()
{
    g_blocks.ready = sceKernelCreateLwMutex(&g_blocks.lock, "ror blocks", 0, 0, nullptr) >= 0;
}
size_t size_if_ours(const void *at)                     // 0: newlib's
{
    if (!g_blocks.ready || !at || (uintptr_t)at & 4095)
        return 0;
    Hold hold;
    const Blocks::Block *const b = g_blocks.find(at);
    return b ? b->size : 0;
}
}  // namespace

extern "C" {
void *malloc(size_t n)
{
    if (g_blocks.ready && n >= Blocks::LARGE && n < (size_t)1 << 30) {
        Hold hold;
        if (void *const at = g_blocks.take(n))
            return at;
    }
    void *const at = _malloc_r(_REENT, n);
    if (!at)
        g_blocks.refused = n;
    return at;
}
void free(void *at)
{
    if (g_blocks.ready && at && !((uintptr_t)at & 4095)) {
        Hold hold;
        if (Blocks::Block *const b = g_blocks.find(at))
            return g_blocks.give(b);
    }
    _free_r(_REENT, at);
}
void *calloc(size_t many, size_t each)
{
    size_t n;
    if (__builtin_mul_overflow(many, each, &n)) {
        errno = ENOMEM;
        return nullptr;
    }
    void *const at = malloc(n);
    if (at)
        memset(at, 0, n);
    return at;
}
void *realloc(void *at, size_t n)
{
    if (!at)
        return malloc(n);
    const size_t had = size_if_ours(at);
    if (!had && n < Blocks::LARGE)
        return _realloc_r(_REENT, at, n);
    if (had && n <= had && n >= had / 2)
        return at;
    if (!n) {
        free(at);
        return nullptr;
    }
    void *const more = malloc(n);
    if (more) {
        memcpy(more, at, std::min(n, had ? had : malloc_usable_size(at)));
        free(at);
    }
    return more;
}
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

// In use, and taken from the system; and the free pieces in it.
void heap_now(size_t &used, size_t &taken, unsigned &pieces)
{
    pieces = 0;
#ifdef __vita__
    const struct mallinfo m = mallinfo();
#elif defined(__GLIBC__)
    const struct mallinfo2 m = mallinfo2();
#endif
#if defined(__vita__) || defined(__GLIBC__)
    used = (size_t)m.uordblks + (size_t)m.hblkhd;
    taken = (size_t)m.arena + (size_t)m.hblkhd;
    pieces = (unsigned)m.ordblks;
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
    unsigned pieces;
    heap_now(used, taken, pieces);
    g_heap_most = std::max(g_heap_most, taken);
}

void room_heap(size_t &used, size_t &taken)
{
    unsigned pieces;
    heap_now(used, taken, pieces);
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
    unsigned pieces;
    heap_now(used, taken, pieces);
    log("room: heap %.1f MB in use, %.1f taken, at most %.1f taken; %u free pieces; stacks in KB: %s", (double)used / 1048576, (double)taken / 1048576,
        (double)g_heap_most / 1048576, pieces, all.c_str());
#ifdef __vita__
    log("room: large blocks: %.1f MB in use, %.1f with those kept (%u), at most %.1f; asked the system for %u", g_blocks.used / 1048576.0, g_blocks.bytes / 1048576.0,
        (unsigned)g_blocks.count, g_blocks.most / 1048576.0, (unsigned)g_blocks.taken);
    SceKernelFreeMemorySizeInfo left = {};
    left.size = sizeof left;
    if (sceKernelGetFreeMemorySize(&left) >= 0)
        log("room: the system has %.1f MB left for programs and %.1f for pictures", left.size_user / 1048576.0, left.size_cdram / 1048576.0);
#endif
}

// What was asked for when there was no memory, for the last line of the log.
size_t room_refused()
{
#ifdef __vita__
    return g_blocks.refused;
#else
    return 0;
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
