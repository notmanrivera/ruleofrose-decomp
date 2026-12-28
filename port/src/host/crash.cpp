// Crash and hang reports. A vtable or a function pointer read from the ELF's
// data holds a PS2 address: guest_code_install puts a jump to our function
// there, or a breakpoint when we have none, which ends here. The report says
// which PS2 function that was, the last stubs called and a host backtrace.
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "runtime.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <atomic>
#include <chrono>
#include <thread>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <execinfo.h>
#include <pthread.h>
#include <signal.h>
#include <ucontext.h>
#include <unistd.h>
#endif

namespace ror {

// The functions that were running, by the frame pointers of the game's code.
static void callers(uint32_t sp, uint32_t frame)
{
    char list[16 * 9 + 1] = "";          // no heap: it may be what is broken
    int n = 0;
    const uint32_t end = sp + 0x100000;
    for (int i = 0; i < 16 && frame >= sp && frame < end && !(frame & 3); i++) {
        const uint32_t *f = (const uint32_t *)(uintptr_t)frame;
        n += snprintf(list + n, sizeof list - n, " %08X", f[1]);
        if (f[0] <= frame)
            break;
        frame = f[0];
    }
    if (n)
        log("  called from%s (addr2line -f -C -e <rorpc>)", list);
}

#ifdef __arm__
#define ROR_PC "PC"
static uint32_t g_link;         // the register with the return address, at the signal
#else
#define ROR_PC "EIP"
#endif

static void describe(uint32_t pc, uint32_t fault, uint32_t sp, uint32_t frame, const char *what)
{
    char where[160] = "";
    uint32_t off;
    if (pc >= GUEST_BASE && pc < GUEST_END) {
        const char *name = guest_symbol(pc, &off);
        snprintf(where, sizeof where, " = PS2 code %s+0x%X: a call through a pointer read from the "
                 "game's data (a GCC 2 vtable or a callback) reached a function still in asm",
                 name ? name : "?", name ? off : 0);
    }
    log("%s at " ROR_PC " %08X%s", what, pc, where);
    if (fault || strstr(what, "signal 11") || strstr(what, "0xC0000005"))
        log("  address %08X%s", fault,
            fault < 0x1000 ? " (null pointer: often a guest object that the PS2 fills at start-up, from the ELF or from a global constructor that does not run here; see port/README.md)" : "");
    if (pc >= GUEST_BASE && pc < GUEST_END && sp) {
#ifdef __arm__
        const uint32_t ret = g_link & ~1u;      // bit 0: it was Thumb code
#else
        // The call that got there pushed its return address.
        uint32_t ret = *(volatile uint32_t *)(uintptr_t)sp;
#endif
        log("  called from host code at %08X (addr2line -f -C -e <rorpc> %08X)", ret, ret);
    }
    if (sp && frame)
        callers(sp, frame);
    char stubs[512];
    last_stubs(stubs, sizeof stubs);
    log("  last stubs called (newest first is last): %s", stubs[0] ? stubs : "(none)");
    ee_report();
}

#ifdef _WIN32

static LONG WINAPI on_exception(EXCEPTION_POINTERS *ep)
{
    static std::atomic<int> once;
    if (once++)
        return EXCEPTION_CONTINUE_SEARCH;
    DWORD code = ep->ExceptionRecord->ExceptionCode;
    uint32_t fault = 0;
    if (code == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->NumberParameters >= 2)
        fault = (uint32_t)ep->ExceptionRecord->ExceptionInformation[1];
    char what[64];
    snprintf(what, sizeof what, "exception 0x%08lX", (unsigned long)code);
    describe((uint32_t)ep->ContextRecord->Eip, fault, (uint32_t)ep->ContextRecord->Esp, (uint32_t)ep->ContextRecord->Ebp, what);
    finish(EXIT_CRASH, "crash");
}

void crash_install()
{
    SetUnhandledExceptionFilter(on_exception);
}

static HANDLE g_main_thread;

static void report_main_thread()
{
    if (SuspendThread(g_main_thread) == (DWORD)-1)
        return;
    CONTEXT c;
    c.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
    if (GetThreadContext(g_main_thread, &c))
        describe((uint32_t)c.Eip, 0, (uint32_t)c.Esp, (uint32_t)c.Ebp, "the game thread is");
}

void log_backtrace() {}

#else

void log_backtrace()
{
    void *frames[32];
    const int n = backtrace(frames, 32);
    char **names = backtrace_symbols(frames, n);
    log("  host backtrace:");
    for (int i = 0; i < n; i++)
        log("    %s", names ? names[i] : "?");
    free(names);
}

static uint8_t g_altstack[65536];
static pthread_t g_main_thread;

static void on_signal(int sig, siginfo_t *si, void *ctx)
{
    ucontext_t *uc = (ucontext_t *)ctx;
#ifdef __arm__
    const uint32_t pc = (uint32_t)uc->uc_mcontext.arm_pc, sp = (uint32_t)uc->uc_mcontext.arm_sp;
    g_link = (uint32_t)uc->uc_mcontext.arm_lr;
#else
    uint32_t pc = (uint32_t)uc->uc_mcontext.gregs[REG_EIP];
    uint32_t sp = (uint32_t)uc->uc_mcontext.gregs[REG_ESP];
    if (sig == SIGTRAP && pc > GUEST_BASE && pc < GUEST_END)
        pc--;               // past the breakpoint
#endif
    if (sig == SIGUSR1) {
        describe(pc, 0, 0, 0, "the game thread is");
    } else {
        char what[64];
        snprintf(what, sizeof what, "signal %d (%s)", sig, strsignal(sig));
        if (!(pc >= GUEST_BASE && pc < GUEST_END))
            log("source line of the fault: addr2line -f -C -e <rorpc> %08X", pc);
        describe(pc, (uint32_t)(uintptr_t)si->si_addr, sp, 0, what);
    }
    // Not log_backtrace(): backtrace_symbols allocates, and the heap may be
    // what is broken.
    void *frames[32];
    int n = backtrace(frames, 32);
    log("  host backtrace:");
    backtrace_symbols_fd(frames, n, 2);
    if (sig != SIGUSR1)
        finish(EXIT_CRASH, "crash");
}

void crash_install()
{
    g_main_thread = pthread_self();
    stack_t ss = {};
    ss.ss_sp = g_altstack;
    ss.ss_size = sizeof g_altstack;
    sigaltstack(&ss, nullptr);
    struct sigaction sa = {};
    sa.sa_sigaction = on_signal;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigemptyset(&sa.sa_mask);
    for (int s : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGTRAP, SIGUSR1})
        sigaction(s, &sa, nullptr);
}

static void report_main_thread()
{
    pthread_kill(g_main_thread, SIGUSR1);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
}

#endif

// --timeout: the game spins (a loop of stubs, an endless wait) without a
// vsync. Report where it is and stop.
void watchdog_start()
{
    if (g_opt.timeout <= 0)
        return;
#ifdef _WIN32
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_main_thread,
                    THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, 0);
#endif
    std::thread([] {
        long last = -1;
        auto since = std::chrono::steady_clock::now();
        for (;;) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            long v = g_vsyncs;
            auto now = std::chrono::steady_clock::now();
            if (v != last || g_paused) {
                last = v;
                since = now;
                continue;
            }
            if (std::chrono::duration<double>(now - since).count() >= g_opt.timeout) {
                log("no vsync for %.1f s (vsyncs so far: %ld)", g_opt.timeout, v);
                report_main_thread();
                finish(EXIT_HANG, "--timeout");
            }
        }
    }).detach();
}

}  // namespace ror
