// Logging, and the bookkeeping of the stubs: each logs its first call, and
// the summary at exit lists them in the order the game first reached them,
// which is the order to implement them in.
#include "runtime.h"
#include "spent.h"
#include "stub_runtime.h"

#include <math.h>
#include <SDL3/SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <mutex>
#include <vector>

namespace ror {

// Used by the early constructor in main.cpp (priority 102), so constructed
// before it. Everything else here is constructed at the default priority.
Options g_opt __attribute__((init_priority(101)));
static FILE *g_log_file;
static std::recursive_mutex g_log_mutex __attribute__((init_priority(101)));

void vlog(const char *fmt, va_list ap)
{
    std::lock_guard<std::recursive_mutex> lock(g_log_mutex);
    if (!g_log_file && !g_opt.log_path.empty()) {
        g_log_file = fopen(g_opt.log_path.c_str(), "w");
        if (!g_log_file)
            g_opt.log_path.clear();
    }
    va_list copy;
    va_copy(copy, ap);
    fputs("[ror] ", stderr);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    fflush(stderr);
    if (g_log_file) {
        fputs("[ror] ", g_log_file);
        vfprintf(g_log_file, fmt, copy);
        fputc('\n', g_log_file);
        fflush(g_log_file);
    }
    va_end(copy);
}

void log_close()
{
    std::lock_guard<std::recursive_mutex> lock(g_log_mutex);
    if (g_log_file)
        fclose(g_log_file);
    g_log_file = nullptr;
    g_opt.log_path.clear();
}

void log(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vlog(fmt, ap);
    va_end(ap);
}

// First calls, in order: a generated stub (index >= 0) or an SDK record.
struct FirstCall {
    int stub;
    ror_sdk_record *sdk;
    const char *cls;    // missing virtual: class
    int slot;
    long vsync;         // g_vsyncs at the first call
};
static std::vector<FirstCall> g_first;
static ror_sdk_record *g_sdk_records;
static unsigned g_recent[8];     // ring of the last stubs hit (index + 1, SDK: high bit)
static unsigned g_recent_pos;
static unsigned g_missing_virtual_calls;

static void remember(unsigned code)
{
    g_recent[g_recent_pos++ % 8] = code;
}

void print_summary()
{
    std::lock_guard<std::recursive_mutex> lock(g_log_mutex);
    int game = 0, rx = 0, sdk = 0, other = 0;
    for (const FirstCall &f : g_first) {
        if (f.sdk) {
            sdk++;
        } else if (f.stub >= 0) {
            const char *a = ror_stub_table[f.stub].area;
            if (!strcmp(a, "game")) game++;
            else if (!strcmp(a, "rx")) rx++;
            else if (!strcmp(a, "sdk")) sdk++;
            else other++;
        } else {
            other++;
        }
    }
    log("summary: %ld vsyncs; %zu stubs called (%d game, %d rx, %d sdk, %d other), "
        "%u calls through missing vtables",
        (long)g_vsyncs, g_first.size(), game, rx, sdk, other, g_missing_virtual_calls);
    log("first calls, in order (calls, vsync of the first call, name, PS2 address, file):");
    int n = 0;
    for (const FirstCall &f : g_first) {
        n++;
        if (f.sdk) {
            log("  %3d %7u  @%-5ld %s  [hand-written %s stub]", n, f.sdk->calls, f.vsync,
                f.sdk->name, f.sdk->lib);
        } else if (f.stub >= 0) {
            const ror_stub_info &s = ror_stub_table[f.stub];
            log("  %3d %7u  @%-5ld %s  [%s %08X %s]", n, ror_stub_calls[f.stub], f.vsync, s.name,
                s.area, s.addr, s.file);
        } else {
            log("  %3d       -  @%-5ld virtual slot %d of %s  [vtable of a class still in asm]", n,
                f.vsync, f.slot, f.cls);
        }
    }
}

void last_stubs(char *out, size_t size)
{
    out[0] = 0;
    size_t used = 0;
    for (unsigned i = 0; i < 8; i++) {
        unsigned code = g_recent[(g_recent_pos + i) % 8];
        if (!code)
            continue;
        const char *name;
        if (code & 0x80000000u)
            name = ((ror_sdk_record *)(uintptr_t)(code << 1))->name;
        else
            name = ror_stub_table[code - 1].name;
        int w = snprintf(out + used, size - used, "%s%s", used ? " <- " : "", name);
        if (w < 0 || (size_t)w >= size - used)
            break;
        used += w;
    }
}

[[noreturn]] void finish(int code, const char *why)
{
    log("exit %d: %s", code, why);
    print_summary();
    ee_profile_report();
    gfx_report();
    sound_report();
    room_report();
    fflush(stdout);
    if (g_opt.folder && code != EXIT_FRAMES)
        start_failed(why);
    if (g_opt.from_launcher && code != EXIT_FRAMES) {
        const std::string all = std::string(why) + "\n\nror-log.txt, in the folder of the saved games, says more.";
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Rule of Rose", all.c_str(), nullptr);
    }
    _Exit(code);
}

}  // namespace ror

using namespace ror;

extern "C" void ror_stub_hit(int i)
{
    std::lock_guard<std::recursive_mutex> lock(g_log_mutex);
    remember((unsigned)i + 1);
    if (ror_stub_calls[i]++ != 0)
        return;
    g_first.push_back({i, nullptr, nullptr, 0, g_vsyncs});
    const ror_stub_info &s = ror_stub_table[i];
    if (!g_opt.quiet_stubs) {
        if (s.addr)
            log("first call #%zu: %s (%s, PS2 %08X, %s %s)", g_first.size(), s.name, s.ps2_name,
                s.addr, s.area, s.file);
        else
            log("first call #%zu: %s (no PS2 address known)", g_first.size(), s.name);
    }
    if (g_opt.stop_at_stub)
        finish(EXIT_STUB, "--stop-at-first-stub");
}

extern "C" unsigned long long ror_i3d_call(int i, unsigned int addr, const char *sig, const unsigned int *args)
{
    g_spent_i3d.store(g_spent_i3d.load(std::memory_order_relaxed) + 1, std::memory_order_relaxed);
    const Spend time(SPENT_I3D, g_spent_i3d_now ? &g_spent[SPENT_T_GAME] : nullptr);
    return ror_ee_call(i, addr, sig, args);
}

extern "C" void ror_sdk_hit(ror_sdk_record *r)
{
    std::lock_guard<std::recursive_mutex> lock(g_log_mutex);
    // Records are 4-aligned statics: keep the pointer in the ring, tagged.
    remember(0x80000000u | (unsigned)((uintptr_t)r >> 1));
    if (r->calls++ != 0)
        return;
    r->next = g_sdk_records;
    g_sdk_records = r;
    g_first.push_back({-1, r, nullptr, 0, g_vsyncs});
    r->order = (int)g_first.size();
    if (!g_opt.quiet_stubs)
        log("first call #%zu: %s [%s, hand-written]", g_first.size(), r->name, r->lib);
}

extern "C" void ror_missing_virtual(const char *cls, int slot)
{
    std::lock_guard<std::recursive_mutex> lock(g_log_mutex);
    g_missing_virtual_calls++;
    for (const FirstCall &f : g_first)
        if (f.cls && f.slot == slot && !strcmp(f.cls, cls))
            return;
    g_first.push_back({-1, nullptr, cls, slot, g_vsyncs});
    if (!g_opt.quiet_stubs)
        log("first call #%zu: virtual slot %d of %s (its vtable is still asm)", g_first.size(),
            slot, cls);
    log("virtual slot %d of %s:", slot, cls);
    log_backtrace();
    if (g_opt.stop_at_stub)
        finish(EXIT_STUB, "--stop-at-first-stub");
}

// Where the game asks for the sine and the cosine of one angle, a compiler that optimises asks for
// both at once, by these names. They bring what the two would: not every system's own do. (The angle
// is read twice, or this would become a call to itself.)
extern "C" void sincosf(float angle, float *sine, float *cosine)
{
    volatile float at = angle;
    const float s = sinf(at), c = cosf(at);
    *sine = s;
    *cosine = c;
}

extern "C" void sincos(double angle, double *sine, double *cosine)
{
    volatile double at = angle;
    const double s = sin(at), c = cos(at);
    *sine = s;
    *cosine = c;
}
