// `--sample`: which of the game's functions take its thread's time. Every millisecond or so
// another thread looks where that one is, and the 30 functions it was found in most often go
// beside the pulse (start.cpp). Only while the thread is at the game's own code: what it waits
// for and what the port does for it have lines of their own (spent.h).
//
// Two ways to look:
// - On a PS Vita, by stopping the thread and asking the system for its registers. The three
//   calls are the system's own for virtual machines. vitasdk has their names and no header;
//   what they take and give is as Vita3K's source has it (GPL-2: read, not copied), and that
//   some consoles refuse them unless a plug-in named CapUnlocker is there is what the
//   galaxy-vita project's own sampler says (read, not copied). They take only a thread that
//   was made for it, so with --sample the game gets one (run_sampled). If the system refuses,
//   a line says so, with its number, and the game goes on.
// - Built with -DROR_CALLS=ON, on any system: every function of the game says when it begins
//   and ends (GCC's -finstrument-functions). Slower, and small functions look larger than they
//   are, but there is nothing to refuse.
#include "runtime.h"
#include "spent.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
extern "C" {
int sceKernelSuspendThreadForVM(SceUID thread);
int sceKernelResumeThreadForVM(SceUID thread);
int sceKernelGetThreadContextForVM(SceUID thread, void *registers, void *floats);
}
#endif

// Where functions.txt has the program, and where it is.
extern "C" __attribute__((noinline, used)) void ror_sampler_anchor() { __asm__ volatile(""); }

namespace ror {
namespace {

struct Function { uint32_t at; std::string name; };
std::vector<Function> g_functions;          // by address; what lies before the first and after the last is not ours

struct Look { uint32_t function, caller; };
struct Table {
    std::unordered_map<uint64_t, uint32_t> found;           // function << 32 | caller: how often
    uint32_t looks, own, stopped, refused;                  // all; at its own code; microseconds that the looks took; and that failed
};
Table g_tables[2];
std::atomic<int> g_table{0};                // where the sampler writes
std::atomic<bool> g_on{false};
uint32_t g_since;

#ifdef ROR_CALLS
enum { DEEP = 256 };
struct Call { void *function; uintptr_t frame; };
Call g_calls[DEEP];
volatile unsigned g_depth;
uintptr_t g_stack_low, g_stack_high;        // the game's thread: others call its functions, too (films)
#endif

// functions.txt (tools/function_names.py): the address and the name of each, in order.
[[maybe_unused]] bool read_functions()
{
#ifdef __vita__
    const std::string path = "app0:functions.txt";
#else
    const char *const from = getenv("ROR_FUNCTIONS");
    const std::string path = from ? from : "functions.txt";
#endif
    FILE *const f = fopen(path.c_str(), "r");
    if (!f) {
        log("sampler: %s is not there; addresses instead of names", path.c_str());
        return false;
    }
    char line[256];
    uint32_t anchor = 0;
    while (fgets(line, sizeof line, f)) {
        char *name;
        const uint32_t at = (uint32_t)strtoul(line, &name, 16);
        if (*name != ' ')
            continue;
        name[strcspn(name, "\r\n")] = 0;
        g_functions.push_back(Function{at, name + 1});
        if (!strcmp(name + 1, "ror_sampler_anchor"))
            anchor = at;
    }
    fclose(f);
    const uint32_t moved = (uint32_t)(uintptr_t)ror_sampler_anchor - anchor;
    for (Function &one : g_functions)
        one.at += moved;
    if (!anchor || moved)
        log("sampler: %s: the program is %08X from where it was linked", path.c_str(), anchor ? moved : 0);
    return anchor != 0;
}

enum : uint32_t { OUTSIDE = 0xFFFFFFFF };
// Its number, or OUTSIDE; without names 256 bytes count as one.
[[maybe_unused]] uint32_t function_of(uint32_t at)
{
    if (g_functions.empty())
        return at >> 8;
    if (at < g_functions.front().at || at > g_functions.back().at + 0x10000)
        return OUTSIDE;
    const auto after = std::upper_bound(g_functions.begin(), g_functions.end(), at, [](uint32_t a, const Function &f) { return a < f.at; });
    return (uint32_t)(after - g_functions.begin()) - 1;
}
std::string name_of(uint32_t function)
{
    if (function == OUTSIDE)
        return "(the system's)";
    if (!g_functions.empty())
        return g_functions[function].name;
    char at[16];
    snprintf(at, sizeof at, "%08X..", function << 8);
    return at;
}

[[maybe_unused]] bool at_own_code()
{
    const int part = *(const volatile int *)&g_spent[SPENT_T_GAME].part;
    return part == SPENT_GAME || part == SPENT_I3D;
}

#if defined(__vita__) && !defined(ROR_CALLS)
// The first word says how large it is; the system refuses another size.
struct Registers { uint32_t size, cpsr, r[16], other[4]; };
SceUID g_game;

int look(Table &t)
{
    Registers now = {};
    now.size = sizeof now;
    const uint32_t from = spent_now();
    // Between the two calls nothing that may wait: the game may have what it would wait for.
    const int stopped = sceKernelSuspendThreadForVM(g_game);
    if (stopped < 0)
        return stopped;
    const int got = sceKernelGetThreadContextForVM(g_game, &now, nullptr);
    const bool own = at_own_code();
    sceKernelResumeThreadForVM(g_game);
    t.stopped += spent_now() - from;
    if (got < 0)
        return got;
    if (own) {
        const uint32_t function = function_of(now.r[15]), caller = function_of(now.r[14] - 4);
        t.own++;
        // Once a function has called another, its lr is in itself.
        t.found[(uint64_t)function << 32 | (caller == function ? OUTSIDE : caller)]++;
    }
    return 0;
}
#elif defined(ROR_CALLS)
int look(Table &t)
{
    if (!at_own_code())
        return 0;
    const unsigned depth = g_depth;
    t.own++;
    if (!depth || depth > DEEP)
        return 0;
    const uint32_t function = function_of((uint32_t)(uintptr_t)g_calls[depth - 1].function);
    const uint32_t caller = depth > 1 ? function_of((uint32_t)(uintptr_t)g_calls[depth - 2].function) : OUTSIDE;
    t.found[(uint64_t)function << 32 | caller]++;
    return 0;
}
#endif

#if defined(__vita__) || defined(ROR_CALLS)
void sample()
{
#ifdef __vita__
    sceKernelChangeThreadPriority(sceKernelGetThreadId(), 64);      // before all others, or it would look only when they let it
#endif
    uint32_t random = 1;
    for (;;) {
        // Not in step with a vsync, or with anything else.
        random = random * 1664525 + 1013904223;
        const uint32_t wait = 700 + (random >> 16) % 600;
#ifdef __vita__
        sceKernelDelayThread(wait);
#else
        std::this_thread::sleep_for(std::chrono::microseconds(wait));
#endif
        Table &t = g_tables[g_table.load(std::memory_order_acquire)];
        t.looks++;
        const int bad = look(t);
        if (bad >= 0)
            continue;
        t.refused++;
        static int in_a_row;
        static uint32_t good;
        in_a_row = good == t.own ? in_a_row + 1 : 1;
        good = t.own;
        if (in_a_row == 100) {
            log("sampler: the system does not let it look at the game's thread: %08X. Build with -DROR_CALLS=ON for the slower way", (unsigned)bad);
            g_on = false;
            return;
        }
    }
}
#endif

}  // namespace

// Called by the game's thread, before the game.
void start_sampler()
{
    if (!g_opt.sample)
        return;
#if defined(__vita__) || defined(ROR_CALLS)
    read_functions();
#ifdef ROR_CALLS
    g_stack_high = (uintptr_t)__builtin_frame_address(0);
    g_stack_low = g_stack_high - (1 << 20);
    log("sampler: the game's functions say when they begin and end");
#else
    g_game = sceKernelGetThreadId();
#endif
    g_since = spent_now();
    g_on = true;
    std::thread(sample).detach();
#else
    log("--sample: not on this system, but for a build with -DROR_CALLS=ON");
#endif
}

void sampler_report(long vsyncs)
{
    if (!g_on || vsyncs <= 0)
        return;
    const int full = g_table;
    g_table.store(full ^ 1, std::memory_order_release);
    const uint32_t now = spent_now();
    const double ms = (double)(uint32_t)(now - g_since) / 1000 / (double)vsyncs;
    g_since = now;
    std::this_thread::sleep_for(std::chrono::milliseconds(20));     // a look that had begun ends
    Table &t = g_tables[full];
    struct Line { uint32_t function, n, caller, most; };
    std::unordered_map<uint32_t, Line> by;
    for (const auto &one : t.found) {
        const uint32_t function = (uint32_t)(one.first >> 32), caller = (uint32_t)one.first;
        Line &l = by.emplace(function, Line{function, 0, OUTSIDE, 0}).first->second;
        l.n += one.second;
        if (caller != OUTSIDE && one.second > l.most) {
            l.caller = caller;
            l.most = one.second;
        }
    }
    std::vector<Line> lines;
    for (const auto &one : by)
        lines.push_back(one.second);
    std::sort(lines.begin(), lines.end(), [](const Line &a, const Line &b) { return a.n != b.n ? a.n > b.n : a.function < b.function; });
    if (t.looks) {
        log("sampler: %u looks, %u of them at the game's own code, %.1f ms a vsync, in %zu functions; a look took %.0f us; %u failed", t.looks, t.own,
            ms * t.own / t.looks, lines.size(), (double)t.stopped / t.looks, t.refused);
        for (size_t k = 0; k < lines.size() && k < 30; k++) {
            const Line &l = lines[k];
            char from[200] = "";
            if (l.most * 10 >= l.n)
                snprintf(from, sizeof from, "  (%.0f%% called by %.150s)", 100.0 * l.most / l.n, name_of(l.caller).c_str());
            log("sampler: %5.1f%% %6.2f ms  %s%s", 100.0 * l.n / t.own, ms * l.n / t.looks, name_of(l.function).c_str(), from);
        }
    }
    t = Table();
}

// `game` on a thread that the sampler may stop.
void run_sampled(void (*game)())
{
#if defined(__vita__) && !defined(ROR_CALLS)
    if (g_opt.sample) {
        enum { MAY_BE_STOPPED = 0x04000000 };       // what the calls ask of a thread
        static void (*run)();
        run = game;
        SceKernelThreadInfo me = {};
        me.size = sizeof me;
        sceKernelGetThreadInfo(sceKernelGetThreadId(), &me);
        const SceUID thread = sceKernelCreateThread("game", [](SceSize, void *) { run(); return 0; }, me.currentPriority, 1 << 20, MAY_BE_STOPPED,
            me.currentCpuAffinityMask, nullptr);
        if (thread >= 0 && sceKernelStartThread(thread, 0, nullptr) >= 0) {
            sceKernelWaitThreadEnd(thread, nullptr, nullptr);
            return;
        }
        log("sampler: no thread that may be stopped: %08X", (unsigned)thread);
    }
#endif
    game();
}

}  // namespace ror

#ifdef ROR_CALLS
extern "C" __attribute__((no_instrument_function)) void __cyg_profile_func_enter(void *function, void *)
{
    const uintptr_t frame = (uintptr_t)__builtin_frame_address(0);
    if (frame < ror::g_stack_low || frame > ror::g_stack_high)
        return;
    unsigned depth = ror::g_depth;
    while (depth && ror::g_calls[(depth - 1) % ror::DEEP].frame <= frame)   // left without a word (longjmp)
        depth--;
    ror::g_calls[depth % ror::DEEP] = ror::Call{function, frame};
    ror::g_depth = depth + 1;
}
extern "C" __attribute__((no_instrument_function)) void __cyg_profile_func_exit(void *, void *)
{
    const uintptr_t frame = (uintptr_t)__builtin_frame_address(0);
    if (frame < ror::g_stack_low || frame > ror::g_stack_high || !ror::g_depth)
        return;
    ror::g_depth = ror::g_depth - 1;
}
#endif
