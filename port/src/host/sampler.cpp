// `--sample`: which functions take the time of the game's thread; `--sample=vu1,gs` of those that
// draw (`game`, `vu1`, `gs`, `films`, or `all`). Every millisecond or so another thread looks where one
// of them is, each in its turn, and the 30 functions it was found in most often go beside the pulse
// (start.cpp). Only while the thread is at work: of the game's only its own code counts, for what the
// port does for it has lines of its own (spent.h). Of the others there are the places as well, 32 bytes
// each: their functions are long, with many others inside. tools/sampled_lines.py says which lines of
// the source they are.
//
// Two ways to look:
// - On a PS Vita, by stopping the thread and asking the system for its registers. The three
//   calls are the system's own for virtual machines. vitasdk has their names and no header;
//   what they take and give is as Vita3K's source has it (GPL-2: read, not copied). They take
//   only a thread that was made for it, so with --sample the game gets one (run_sampled), and so
//   do the stages asked for (stage.h). A console gives them to this package as it is
//   (2026-12-29). If the system refuses, a line says so, with its number, and the game goes on.
// - Built with -DROR_CALLS=ON, on any system, for the game's thread alone: every function of the
//   game says when it begins and ends (GCC's -finstrument-functions). Slower, and small functions
//   look larger than they are, but there is nothing to refuse.
#include "runtime.h"
#include "spent.h"
#include "stage.h"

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
#include <vitasdk/utils.h>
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
    std::unordered_map<uint32_t, uint32_t> places;          // address / 32
    uint32_t looks, own, refused;                           // all; at its own code; and that failed
    uint32_t stops, stopped, moved_on;                      // it was stopped, for so many microseconds; and had begun to wait just before
    uint32_t left, again;                                   // the system did not let it go on at once; it was found stopped
};
const struct { int thread; const char *asked, *name, *at; } kThreads[] = {
    {SPENT_T_GAME, "game", "game", "the game's own code"}, {SPENT_T_VU, "vu1", "VU1", "work"}, {SPENT_T_GS, "gs", "GS", "work"}, {SPENT_T_FILM, "films", "films", "work"}};
enum { THREADS = 4 };
Table g_tables[2][THREADS];
bool g_wanted[THREADS];
std::atomic<int> g_table{0};                // where the sampler writes
std::atomic<bool> g_on{false};
uint32_t g_since, g_moved;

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
    g_moved = anchor ? moved : 0;
    for (Function &one : g_functions)
        one.at += moved;
    if (!anchor || moved)
        log("sampler: %s: the program is %08X from where it was linked", path.c_str(), anchor ? moved : 0);
    return anchor != 0;
}

enum : uint32_t { OUTSIDE = 0xFFFFFFFF, WAITS = 0xFFFFFFFE };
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
    if (function == WAITS)
        return "(waits, for the system or a lock)";
    if (!g_functions.empty())
        return g_functions[function].name;
    char at[16];
    snprintf(at, sizeof at, "%08X..", function << 8);
    return at;
}

[[maybe_unused]] bool at_own_code(int thread)
{
    const int part = *(const volatile int *)&g_spent[thread].part;
    if (thread == SPENT_T_GAME)
        return part == SPENT_GAME || part == SPENT_I3D;
    return part != SPENT_IDLE && part != SPENT_WAIT && part != SPENT_CHIP && part != SPENT_SCREEN && part != SPENT_PAUSED;
}

#ifdef __vita__
// The first word says how large it is; the system refuses another size.
struct Registers { uint32_t size, cpsr, r[16], other[4]; };

// What the system says of a thread; `status` 0 if it says nothing.
SceKernelThreadInfo state_of(SceUID id)
{
    SceKernelThreadInfo info = {};
    info.size = sizeof info;
    if (sceKernelGetThreadInfo(id, &info) < 0)
        info.status = 0;
    return info;
}
bool let_go(Table &t, SceUID id)
{
    if (sceKernelResumeThreadForVM(id) >= 0)
        return true;
    t.left++;
    for (int k = 0; k < 100; k++) {
        if (sceKernelResumeThreadForVM(id) >= 0 || !(state_of(id).status & SCE_THREAD_SUSPENDED))
            return true;
        sceKernelDelayThread(100);
    }
    return false;
}

uint32_t g_stops[SPENT_THREADS];            // since the start
int look(Table &t, int thread)
{
    if (!g_spent[thread].known)
        return 0;
    const SceUID id = g_spent[thread].id;
    const uint32_t before = state_of(id).status;
    if (before & SCE_THREAD_SUSPENDED) {        // by us, and it should not be
        t.again++;
        let_go(t, id);
        return 0;
    }
    // A thread that waits is never stopped. On a console the GS's stayed in its first wait for ever (2026-12-29), and the stages
    // wait most of the time: nearly every look fell there, and told nothing.
    if (!at_own_code(thread))
        return 0;
    if (before & SCE_THREAD_WAITING) {          // at its work, for the system or for a lock
        t.own++;
        t.found[(uint64_t)WAITS << 32 | OUTSIDE]++;
        return 0;
    }
    Registers now = {};
    now.size = sizeof now;
    const uint32_t from = spent_now();
    // Between the two calls nothing that may wait: the game may have what it would wait for.
    const int stopped = sceKernelSuspendThreadForVM(id);
    if (stopped < 0)
        return stopped;
    const int got = sceKernelGetThreadContextForVM(id, &now, nullptr);
    const bool own = at_own_code(thread);
    const bool goes_on = let_go(t, id);
    t.stops++;
    g_stops[thread]++;
    t.stopped += spent_now() - from;
    if (!goes_on)
        log("sampler: the system does not let a thread go on that it had stopped");
    if (got < 0)
        return got;
    t.moved_on += !own;
    if (own) {
        const uint32_t function = function_of(now.r[15]), caller = function_of(now.r[14] - 4);
        t.own++;
        // Once a function has called another, its lr is in itself.
        t.found[(uint64_t)function << 32 | (caller == function ? OUTSIDE : caller)]++;
        if (thread != SPENT_T_GAME)
            t.places[now.r[15] / 32]++;
    }
    return 0;
}
#endif
#ifdef ROR_CALLS
int look_calls(Table &t)
{
    if (!at_own_code(SPENT_T_GAME))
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

#ifdef __vita__
// When the game's vsyncs stand still: what each thread is at, for the log. Twice, a second apart: with the sampler still
// looking, and without it.
void tell_states(const char *when)
{
    Stage::State stages[2];
    gfx_states(stages);
    for (int t = 0; t < SPENT_THREADS; t++) {
        const Spent &s = g_spent[t];
        if (!s.known)
            continue;
        const SceKernelThreadInfo info = state_of(s.id);
        char more[80] = "";
        for (const Stage::State &one : stages)
            if (one.thread == t)
                snprintf(more, sizeof more, "; %d jobs to do, %s", one.pending, one.sleeps ? "it waits for one" : "in one of them");
        log("sampler: %s: thread %d (0 game, 1 VU1, 3 GS, 4 films, 7 on pixels): at part %d, status %X, waits for %X %08X, on processor %d, %u us of it; stopped %u times%s", when, t,
            *(const volatile int *)&s.part, (unsigned)info.status, (unsigned)info.waitType, (unsigned)info.waitId, (int)info.currentCpuId, (unsigned)info.runClocks, (unsigned)g_stops[t], more);
    }
}

// False: the game stands still, do not look at anybody. It goes on when the game does.
bool goes_on()
{
    enum { LONG = 6000000 };
    static long last;
    static uint32_t since;
    static int told;                        // of this standstill
    static int standstills;
    const long now = g_vsyncs;
    const uint32_t at = spent_now();
    if (now != last || !now || g_paused) {
        if (told && now != last)
            log("sampler: the game goes on");
        last = now;
        since = at;
        told = 0;
        return true;
    }
    if (at - since < LONG)
        return true;
    if (!told) {
        told = 1;
        if (++standstills <= 5) {
            log("sampler: no vsync for %d s, at vsync %ld; it looks at nobody until there is one; %u waits ended by themselves in this minute", LONG / 1000000, now, (unsigned)g_not_told);
            tell_states("then");
        }
        for (const auto &one : kThreads)        // it looks at none now: nobody should be stopped
            if (g_spent[one.thread].known && (state_of(g_spent[one.thread].id).status & SCE_THREAD_SUSPENDED))
                log("sampler: %s was stopped; let go: %08X", one.name, (unsigned)sceKernelResumeThreadForVM(g_spent[one.thread].id));
    } else if (told == 1 && at - since > LONG + 1000000) {
        told = 2;
        if (standstills <= 5)
            tell_states("a second later");
    }
    return false;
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
#ifdef __vita__
        if (!goes_on())
            continue;
#endif
        static int turn;
        do
            turn = (turn + 1) % THREADS;
        while (!g_wanted[turn]);
        const int thread = kThreads[turn].thread;
        Table &t = g_tables[g_table.load(std::memory_order_acquire)][turn];
        t.looks++;
        int bad = 0;
#ifdef ROR_CALLS
        if (thread == SPENT_T_GAME)
            look_calls(t);
#endif
#ifdef __vita__
#ifdef ROR_CALLS
        if (thread != SPENT_T_GAME)
#endif
            bad = look(t, thread);
#endif
        static int in_a_row[THREADS];
        in_a_row[turn] = bad < 0 ? in_a_row[turn] + 1 : 0;
        if (bad >= 0)
            continue;
        t.refused++;
        if (in_a_row[turn] == 100) {
            log("sampler: %s: the system does not let it look: %08X%s", kThreads[turn].name, (unsigned)bad, thread == SPENT_T_GAME ? ". Build with -DROR_CALLS=ON for the slower way" : "");
            g_wanted[turn] = false;
            if (std::find(g_wanted, g_wanted + THREADS, true) == g_wanted + THREADS) {
                g_on = false;
                return;
            }
        }
    }
}
#endif

}  // namespace

namespace {
// What --sample asks for, into g_wanted. False: nothing.
bool asked()
{
    if (g_opt.sample.empty())
        return false;
    for (int k = 0; k < THREADS; k++)
        for (const std::string &one : {std::string("all"), std::string(kThreads[k].asked)})
            g_wanted[k] |= ("," + g_opt.sample + ",").find("," + one + ",") != std::string::npos;
    return true;
}
}  // namespace

// Called by the game's thread, before the game.
void start_sampler()
{
    if (!asked())
        return;
#ifndef __vita__
    g_wanted[1] = g_wanted[2] = g_wanted[3] = false;
#endif
#if defined(__vita__) || defined(ROR_CALLS)
    if (std::find(g_wanted, g_wanted + THREADS, true) == g_wanted + THREADS)
        return;
    read_functions();
#ifdef ROR_CALLS
    g_stack_high = (uintptr_t)__builtin_frame_address(0);
    g_stack_low = g_stack_high - (1 << 20);
    log("sampler: the game's functions say when they begin and end");
#endif
    g_since = spent_now();
    g_on = true;
    std::thread(sample).detach();
#else
    log("--sample: not on this system, but for a build with -DROR_CALLS=ON");
#endif
}

static void report_thread(int which, const Table &t, double ms)
{
    if (!t.looks)
        return;
    const char *const name = kThreads[which].name;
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
    log("sampler: %s: %u looks, %u of them at %s, %.1f ms a vsync, in %zu functions; stopped %u times, for %.0f us; %u failed", name, t.looks, t.own, kThreads[which].at,
        ms * t.own / t.looks, lines.size(), t.stops, t.stops ? (double)t.stopped / t.stops : 0, t.refused);
    if (t.moved_on || t.left || t.again)
        log("sampler: %s: %u times it had just begun to wait; %u times the system did not let it go on at once, %u times it was found stopped", name, t.moved_on, t.left, t.again);
    for (size_t k = 0; k < lines.size() && k < 30; k++) {
        const Line &l = lines[k];
        char from[200] = "";
        if (l.most * 10 >= l.n)
            snprintf(from, sizeof from, "  (%.0f%% called by %.150s)", 100.0 * l.most / l.n, name_of(l.caller).c_str());
        log("sampler: %s: %5.1f%% %6.2f ms  %s%s", name, 100.0 * l.n / t.own, ms * l.n / t.looks, name_of(l.function).c_str(), from);
    }
    // The places, by the addresses that the program was linked with.
    std::vector<std::pair<uint32_t, uint32_t>> places;
    for (const auto &one : t.places)
        places.push_back({one.second, one.first * 32 - g_moved});
    if (places.empty())
        return;
    std::sort(places.begin(), places.end(), [](const auto &a, const auto &b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
    std::string line;
    for (size_t k = 0; k < places.size() && k < 160; k++) {
        char one[32];
        snprintf(one, sizeof one, " %08X %.2f", places[k].second, 100.0 * places[k].first / t.own);
        line += one;
        if (k % 16 == 15 || k + 1 == places.size() || k + 1 == 160) {
            log("sampler: %s: places, %%:%s", name, line.c_str());
            line.clear();
        }
    }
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
    for (int k = 0; k < THREADS; k++) {
        report_thread(k, g_tables[full][k], ms);
        g_tables[full][k] = Table();
    }
    if (const uint32_t late = g_not_told.exchange(0))
        log("sampler: %u waits ended by themselves: what they waited for was there, and nobody had told them", (unsigned)late);
}

#ifdef __vita__
enum { MAY_BE_STOPPED = 0x04000000 };       // what the calls ask of a thread
// What the C library's threads have and one of the system's own has not. A wait with a time limit reads it without
// asking, at address 8 when there is none; pthread_create makes the same three words for the threads it starts.
static void like_a_pthread()
{
    struct Data { void *function, *arg; SceUID cancelled; };
    void **const at = (void **)vitasdk_get_pthread_data(0);
    if (!*at)
        *at = new Data{nullptr, nullptr, sceKernelCreateEventFlag("", 0, 0, nullptr)};
}
// A stage's thread (stage.cpp), as std::thread makes them but for that. False: not one to look at.
static bool sampled_stage(int thread, void (*run)(void *), void *arg)
{
    bool wanted = false;
    for (int k = 0; k < THREADS; k++)
        wanted |= g_wanted[k] && kThreads[k].thread == thread;
    if (!wanted)
        return false;
    SceKernelThreadInfo usual = {};
    usual.size = sizeof usual;
    std::thread([&] { sceKernelGetThreadInfo(sceKernelGetThreadId(), &usual); }).join();
    struct Start { void (*run)(void *); void *arg; } start = {run, arg};
    const SceUID id = sceKernelCreateThread("stage", [](SceSize, void *p) { const Start s = *(const Start *)p; like_a_pthread(); s.run(s.arg); return 0; }, usual.initPriority, (SceSize)usual.stackSize,
        MAY_BE_STOPPED, usual.initCpuAffinityMask, nullptr);
    if (id >= 0 && sceKernelStartThread(id, sizeof start, &start) >= 0)
        return true;
    log("sampler: no thread that may be stopped: %08X", (unsigned)id);
    return false;
}
#endif

// `game` on a thread that the sampler may stop.
void run_sampled(void (*game)())
{
#ifdef __vita__
    if (asked()) {
        g_stage_thread = sampled_stage;
        g_look_again = 20;
#ifndef ROR_CALLS
        if (g_wanted[0]) {
            static void (*run)();
            run = game;
            SceKernelThreadInfo me = {};
            me.size = sizeof me;
            sceKernelGetThreadInfo(sceKernelGetThreadId(), &me);
            const SceUID thread = sceKernelCreateThread("game", [](SceSize, void *) { like_a_pthread(); run(); return 0; }, me.currentPriority, 1 << 20, MAY_BE_STOPPED,
                me.currentCpuAffinityMask, nullptr);
            if (thread >= 0 && sceKernelStartThread(thread, 0, nullptr) >= 0) {
                sceKernelWaitThreadEnd(thread, nullptr, nullptr);
                return;
            }
            log("sampler: no thread that may be stopped: %08X", (unsigned)thread);
        }
#endif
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
