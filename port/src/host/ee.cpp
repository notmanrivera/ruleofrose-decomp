// The bridge for functions that are not in C++ yet: an interpreter of the
// EE's instructions that runs them from the user's own ELF. gen_link.py's
// stubs for mw/i3d call ror_ee_call; pointers are the same on both sides,
// so only the arguments move from the PC's stack to registers. Calls that leave the library go to the
// PC's functions. As functions get their C++, their stubs disappear and this
// runs less; it also gives the original's answer to compare ours with.
//
// If the PS2's RAM was moved (GUEST_MOVED), registers and memory hold our
// pointers here too: they come from the C++ and go back to it. The MIPS code
// has addresses of the PS2 in three places, and each is dealt with where it
// comes up, so that none gets into the game's data:
// - a whole one, `lui` and `addiu`, becomes ours when the second makes it;
// - half of one, `lui` with the rest in a load's or a store's offset, perhaps
//   with an index added, is of the PS2 only until mem() adds the distance;
// - $ra, `jal` and the tables of switches stay as they are: the program counter
//   is always the PS2's. A pointer to one of our functions that the library
//   also has (it starts in [kStart, kEnd)) runs here, as it does unmoved.
// Registers and scratchpad have places of ours too (hardware_at). Here their
// addresses stay the PS2's, because `lui 0x7000` alone may as well be a number,
// the last tag of a chain: mem() goes from one to the other, and so does arg_p.
// Pointers to ours that come from the C++ work next to them.
#include "runtime.h"
#include "stub_runtime.h"
#include "vu.h"
#include "i3d/i3dvu.h"

#include <atomic>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <map>
#include <utility>
#include <vector>

extern "C" {
void *sceDmaGetChan(int);
void sceDmaSend(void *, void *);
int sceDmaSync(void *, int, int);
int sceGsSyncPath(int, unsigned short);
}

bool i3dChecking;
bool i3dInterpreting;

extern "C" float ror_acosf(float x);

namespace ror {

// mw/i3d: what runs here instead of in its C++ once the bridge is entered.
static const uint32_t kStart = 0x00218D40, kEnd = 0x00237D00;
// VU0's micro programs, as VIF packets inside .vutext.
static const uint32_t kVu0Code = 0x002949F0, kVu0CodeEnd = 0x002953B0;
static const uint32_t kCodeEnd = 0x00291230;    // of all the PS2's functions
static const uint32_t kReturn = 0xFFFFFFF0;     // $ra of the outermost function

static std::vector<std::pair<uint32_t, uint32_t>> g_ours;   // GUEST_MOVED: our functions for the library's, and theirs
static std::vector<uint32_t> g_code;            // the MIPS code, before guest_code_install
static bool g_ready;
static Vu g_vu0;
static const I3dKernel *native[(kEnd - kStart) / 4];
static const I3dWideKernel *wide[(kEnd - kStart) / 4];
static const I3dRotationKernel *rotation;
static bool useNative;
static uint64_t checked[(kEnd - kStart) / 4];
static void checkRandomInputs();

struct Counts {
    uint64_t calls, instructions;
};
static Counts *profile;

void ee_profile_report()
{
    if (i3dChecking && rotation)
        log("EE verified %08X: %llu game calls exact", rotation->address,
            (unsigned long long)checked[(rotation->address - kStart) / 4]);
    if (i3dChecking)
        for (const I3dKernel *kernel : native)
            if (kernel)
                log("EE verified %08X: %llu game calls exact", kernel->address,
                    (unsigned long long)checked[(kernel->address - kStart) / 4]);
    if (i3dChecking)
        for (const I3dWideKernel *kernel : wide)
            if (kernel)
                log("EE verified %08X: %llu game calls exact", kernel->address,
                    (unsigned long long)checked[(kernel->address - kStart) / 4]);
    if (!profile)
        return;
    std::map<uint32_t, Counts> totals;
    uint64_t all = 0;
    uint32_t start = kStart;
    for (uint32_t pc = kStart; pc < kEnd; pc += 4) {
        const Counts &at = profile[(pc - kStart) / 4];
        if (!at.instructions)
            continue;
        // Some unnamed functions only have an address in the bridge.
        if (at.calls)
            start = pc;
        Counts &function = totals[start];
        function.calls += at.calls;
        function.instructions += at.instructions;
        all += at.instructions;
    }
    std::vector<uint32_t> order;
    for (const auto &entry : totals)
        order.push_back(entry.first);
    std::sort(order.begin(), order.end(), [&](uint32_t a, uint32_t b) {
        return totals.at(a).instructions > totals.at(b).instructions;
    });
    log("EE profile: %llu instructions", (unsigned long long)all);
    for (uint32_t addr : order) {
        uint32_t offset = 0;
        const char *name = guest_symbol(addr, &offset);
        const Counts &n = totals.at(addr);
        log("EE %08X %s %llu calls %llu instructions %.3f%%", addr, name && !offset ? name : "?",
            (unsigned long long)n.calls, (unsigned long long)n.instructions, 100.0 * n.instructions / all);
    }
}

union Reg {
    uint64_t d[2];
    int64_t sd[2];
    uint32_t w[4];
    int32_t sw[4];
    uint16_t h[8];
    uint8_t b[16];
};

struct Cpu {
    Reg r[32];
    Reg hi, lo;
    union { float f[32]; uint32_t fw[32]; };
    float acc;
    bool cond;
    uint32_t pc;
    uint32_t high[32];      // GUEST_MOVED: what `lui` last gave each register
};

static thread_local const Cpu *g_cpu;           // the innermost call's registers
static thread_local uint32_t g_sp;              // of the innermost call, 0 outside
alignas(16) static uint8_t g_stack[256 * 1024];

void ee_init()
{
    if (getenv("ROR_EE_PROFILE"))
        profile = new Counts[(kEnd - kStart) / 4]();
    const uint32_t *text = (const uint32_t *)guest_at(kStart);
    g_code.assign(text, text + (kEnd - kStart) / 4);
    g_ready = false;
    for (uint32_t w : g_code)
        g_ready |= w != 0;
    if (!g_ready)
        return;
    if (GUEST_MOVED) {
        g_ours.clear();
        for (int i = 0; i < ror_guest_function_count; i++)
            if (ror_guest_functions[i].addr >= kStart && ror_guest_functions[i].addr < kEnd)
                g_ours.push_back({(uint32_t)(uintptr_t)ror_guest_functions[i].host, ror_guest_functions[i].addr});
        std::sort(g_ours.begin(), g_ours.end());
    }
    g_vu0.micro = hardware_at(PS2_VU_MEMORY);
    g_vu0.mem = hardware_at(PS2_VU_MEMORY + 0x4000);
    g_vu0.micro_mask = 511;
    g_vu0.mem_mask = 255;
    g_vu0.reset();
    useNative = !getenv("ROR_EE_INTERPRET");
    i3dInterpreting = !useNative;
    i3dChecking = getenv("ROR_EE_CHECK") != nullptr;
    int programs = 0;
    for (uint32_t at = kVu0Code; at + 4 <= kVu0CodeEnd;) {
        uint32_t code = *(const uint32_t *)guest_at(at);
        at += 4;
        if (code >> 24 != 0x4A)     // MPG
            continue;
        uint32_t n = code >> 16 & 0xFF ? code >> 16 & 0xFF : 256, to = code & 511;
        if (at + 8 * n > kVu0CodeEnd || to + n > 512)
            break;
        memcpy(g_vu0.micro + 8 * to, guest_at(at), 8 * n);
        at += 8 * n;
        programs++;
    }
    log("bridge: runs mw/i3d's missing functions from the ELF (%d VU0 programs)", programs);
    if (i3dChecking) {
        // The first program makes the table of decoded instructions. Inside a check
        // it would be lost with the rest of the unit's state, once a call. This
        // one (skinning) only turns zeros into zeros.
        g_vu0.run(0x186);
        checkRandomInputs();
    }
}

// For crash reports: where the bridge was, if it was running.
void ee_report()
{
    if (!g_cpu)
        return;
    const Cpu &c = *g_cpu;
    uint32_t off = 0, from = 0;
    const char *name = guest_symbol(c.pc, &off), *caller = guest_symbol(c.r[31].w[0], &from);
    log("  in the bridge at %08X (%s+0x%X), $ra %08X (%s+0x%X)", c.pc, name ? name : "?", off, c.r[31].w[0],
        caller ? caller : "?", from);
    for (int k = 0; k < 32; k += 8)
        log("  $%-2d %08X %08X %08X %08X %08X %08X %08X %08X", k, c.r[k].w[0], c.r[k + 1].w[0], c.r[k + 2].w[0],
            c.r[k + 3].w[0], c.r[k + 4].w[0], c.r[k + 5].w[0], c.r[k + 6].w[0], c.r[k + 7].w[0]);
}

[[noreturn]] static void unknown(uint32_t pc, uint32_t code)
{
    log("bridge: instruction %08X at %08X is not supported", code, pc);
    finish(EXIT_CRASH, "the bridge met an unknown instruction");
}

// ------------------------------------------------------------ calls to the PC

static float arg_f(const Cpu &c, int i) { return c.f[12 + i]; }
template <class T> static T arg_p(const Cpu &c, int i) { return (T)hardware_at(c.r[4 + i].w[0]); }
static void ret_i(Cpu &c, int32_t v) { c.r[2].sd[0] = v; }

// printf's arguments are 64-bit registers here and 4 or 8 bytes on the PC.
static void format(const Cpu &c, int first, const char *fmt, char *out, size_t size)
{
    size_t n = 0;
    int next = first;
    while (*fmt && n + 1 < size) {
        if (*fmt != '%') {
            out[n++] = *fmt++;
            continue;
        }
        char spec[32];
        size_t s = 0;
        spec[s++] = *fmt++;
        while (*fmt && s < sizeof spec - 1) {
            spec[s++] = *fmt;
            if (strchr("diouxXcsfeEgGp%", *fmt++))
                break;
        }
        spec[s] = 0;
        char kind = spec[s - 1];
        int w;
        if (kind == '%') {
            w = snprintf(out + n, size - n, "%%");
        } else if (strchr("feEgG", kind)) {
            double d;
            memcpy(&d, &c.r[4 + next++], 8);
            w = snprintf(out + n, size - n, spec, d);
        } else if (strstr(spec, "ll")) {
            w = snprintf(out + n, size - n, spec, (long long)c.r[4 + next++].d[0]);
        } else {
            w = snprintf(out + n, size - n, spec, c.r[4 + next++].w[0]);
        }
        if (w > 0)
            n += (size_t)w < size - n ? (size_t)w : size - n - 1;
    }
    out[n] = 0;
}

static void keep_writes(void *at, uint32_t size);     // for a check with AnyMemory
static bool keeping_writes();

// Startup sends two VIF chains from its EE stack. Compare the chains and
// channel controls before passing the verified transfers to the SDK once.
struct StartupTransfer {
    void *channel;
    void *packet;
    uint32_t control;
    uint8_t data[256];
};
struct StartupCheck {
    std::vector<StartupTransfer> original, portable;
};
static thread_local StartupCheck *startup;

static void send_packet(void *channel, void *packet)
{
    if (!startup) {
        sceDmaSend(channel, packet);
        return;
    }
    StartupTransfer transfer = {};
    transfer.channel = channel;
    transfer.packet = packet;
    memcpy(&transfer.control, channel, sizeof transfer.control);
    memcpy(transfer.data, packet, sizeof transfer.data);
    (keeping_writes() ? startup->original : startup->portable).push_back(transfer);
}

static bool call_library(Cpu &c, uint32_t target)
{
    char text[1024];
    switch (target) {
    case 0x0026C970: c.f[0] = sinf(arg_f(c, 0)); return true;
    case 0x0026C7E0: c.f[0] = cosf(arg_f(c, 0)); return true;
    case 0x0026CAD0: c.f[0] = ror_acosf(arg_f(c, 0)); return true;     // the PS2's own (src/sdk/ps2math.c)
    case 0x002792C8: ret_i(c, memcmp(arg_p<void *>(c, 0), arg_p<void *>(c, 1), c.r[6].w[0])); return true;
    case 0x0027935C: keep_writes(arg_p<void *>(c, 0), c.r[6].w[0]); memcpy(arg_p<void *>(c, 0), arg_p<void *>(c, 1), c.r[6].w[0]); c.r[2] = c.r[4]; return true;
    case 0x00279510: keep_writes(arg_p<void *>(c, 0), c.r[6].w[0]); memset(arg_p<void *>(c, 0), c.r[5].sw[0], c.r[6].w[0]); c.r[2] = c.r[4]; return true;
    case 0x0027A100: ret_i(c, strcmp(arg_p<char *>(c, 0), arg_p<char *>(c, 1))); return true;
    case 0x0027A244: keep_writes(arg_p<void *>(c, 0), strlen(arg_p<char *>(c, 1)) + 1); strcpy(arg_p<char *>(c, 0), arg_p<char *>(c, 1)); c.r[2] = c.r[4]; return true;
    case 0x0027A358: ret_i(c, (int32_t)strlen(arg_p<char *>(c, 0))); return true;
    case 0x00278458:                                    // fflush
    case 0x0025DB60: ret_i(c, 0); return true;          // FlushCache
    case 0x0025AF68: ret_i(c, (int32_t)(uintptr_t)sceDmaGetChan(c.r[4].sw[0])); return true;
    case 0x0025B298: send_packet(arg_p<void *>(c, 0), arg_p<void *>(c, 1)); return true;
    case 0x0025B538: ret_i(c, sceDmaSync(arg_p<void *>(c, 0), c.r[5].sw[0], c.r[6].sw[0])); return true;
    case 0x00259AE0: ret_i(c, sceGsSyncPath(c.r[4].sw[0], c.r[5].h[0])); return true;
    case 0x00241F58:                                    // printf
        format(c, 1, arg_p<const char *>(c, 0), text, sizeof text);
        log("i3d: %s", text);
        ret_i(c, (int32_t)strlen(text));
        return true;
    }
    return false;
}

// A function of the PC: ours for a PS2 address, or a pointer the game's C++
// stored. Its arguments are taken to be integers, as every callback of the
// library's are.
static void call_host(Cpu &c, uint32_t target, uint32_t from)
{
    if (call_library(c, target))
        return;
    if (keeping_writes()) {
        log("bridge: %08X calls %08X inside a check that keeps its writes", from, target);
        finish(EXIT_CRASH, "the bridge cannot check a call that leaves the library");
    }
    void *fn = nullptr;
    if (!ps2_has(target)) {
        fn = (void *)(uintptr_t)target;
    } else {
        fn = (void *)guest_function(target);
    }
    if (!fn) {
        uint32_t off = 0;
        const char *name = guest_symbol(target, &off);
        log("bridge: %08X calls %08X (%s+0x%X), which the PC does not have", from, target, name ? name : "?", off);
        finish(EXIT_CRASH, "the bridge called a function that is missing");
    }
    typedef int (*Fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
#ifdef __arm__
    const uint32_t old = __builtin_arm_get_fpscr();
    __builtin_arm_set_fpscr(0);
#else
    const uint32_t mode = 0x1F80;
    uint32_t old;
    __asm__ __volatile__("stmxcsr %0" : "=m"(old));
    __asm__ __volatile__("ldmxcsr %0" : : "m"(mode));
#endif
    const uint32_t sp = g_sp;
    g_sp = c.r[29].w[0];
    {
        GameFloat game;
        ret_i(c, ((Fn)fn)(c.r[4].w[0], c.r[5].w[0], c.r[6].w[0], c.r[7].w[0], c.r[8].w[0], c.r[9].w[0],
                          c.r[10].w[0], c.r[11].w[0]));
    }
    g_sp = sp;
#ifdef __arm__
    __builtin_arm_set_fpscr(old);
#else
    __asm__ __volatile__("ldmxcsr %0" : : "m"(old));
#endif
}

// ------------------------------------------------------------ the processor

// Also through the PS2's uncached views of the RAM, 0x2010.... and 0x3010....
static inline bool uncached(uint32_t a)
{
    const uint32_t ram = a & 0x0FFFFFFF;
    return (a >> 28 == 2 || a >> 28 == 3) && ps2_has(ram);
}
struct OutputCopies : I3dWrites {
    struct Region {
        uint8_t *live;
        std::vector<uint8_t> expected, actual;
    };
    std::vector<Region> regions;
    bool original = true;

    I3D_METHOD void add(const void *address, unsigned int size) override
    {
        if (!size)
            return;
        auto p = (uint8_t *)address;
        regions.push_back({p, {p, p + size}, {p, p + size}});
    }

    uint8_t *redirect(uint8_t *p)
    {
        for (Region &r : regions) {
            uintptr_t offset = (uintptr_t)p - (uintptr_t)r.live;
            if (offset < r.expected.size())
                return (original ? r.expected : r.actual).data() + offset;
        }
        return p;
    }
};
static thread_local OutputCopies *copies;
// Whether any thread compares outputs now. On a PS Vita to ask for a thread's own takes a call or two,
// and each address of i3d's asked.
static std::atomic<int> comparing;

// What an interpreted call wrote and what was there before (I3dWideKernel::AnyMemory).
struct Journal {
    struct Write {
        uint8_t *at;
        uint32_t size, pc;
        uint8_t before[16], after[16];
    };
    std::vector<Write> writes;
    const Cpu *cpu = nullptr;

    void keep(uint8_t *at, uint32_t size)
    {
        if (at - g_stack >= 0 && at - g_stack < (ptrdiff_t)sizeof g_stack)
            return;
        for (; size; at += writes.back().size, size -= writes.back().size) {
            Write w = {};
            w.at = at;
            w.pc = cpu ? cpu->pc : 0;
            w.size = std::min(size, 16u);
            memcpy(w.before, at, w.size);
            writes.push_back(w);
        }
    }
    void undo()
    {
        for (Write &w : writes)
            memcpy(w.after, w.at, w.size);
        for (size_t i = writes.size(); i--;)
            memcpy(writes[i].at, writes[i].before, writes[i].size);
    }
};
static thread_local Journal *journal;
static void keep_writes(void *at, uint32_t size)
{
    if (journal)
        journal->keep((uint8_t *)at, size);
}
static bool keeping_writes() { return journal; }

static inline uint8_t *mem(uint32_t a)
{
    uint8_t *p;
    if (GUEST_MOVED) {
        a = guest_whole(a);
        p = ps2_has(a) ? guest_at(a) : hardware_at(a);
    } else {
        p = (uint8_t *)(uintptr_t)(uncached(a) ? a & 0x0FFFFFFF : a);
    }
    return __builtin_expect(comparing.load(std::memory_order_relaxed), 0) && copies ? copies->redirect(p) : p;
}

// GUEST_MOVED: an address of the PS2 that `lui` and `addiu` just made. (A number
// is made with `lui` and `ori`.)
static uint32_t our_pointer(uint32_t a)
{
    if (!ps2_has(a))
        return a;
    if (const void *fn = guest_function(a))
        return (uint32_t)(uintptr_t)fn;
    return a < kCodeEnd ? a : (uint32_t)(uintptr_t)guest_at(a);
}

// GUEST_MOVED: the pointer that `or` with 0x20000000 or 0x30000000 was to make
// uncached, perhaps after its top four bits were shifted out: the plain one.
static bool plain_pointer(const Reg &s, const Reg &t, uint32_t &out)
{
    // Not the word of a DMA tag, which has an address in its other half.
    if ((s.d[0] >> 32 && s.sd[0] != s.sw[0]) || (t.d[0] >> 32 && t.sd[0] != t.sw[0]))
        return false;
    uint32_t a = s.w[0], b = t.w[0];
    if (a == 0x20000000 || a == 0x30000000)
        std::swap(a, b);
    if (b != 0x20000000 && b != 0x30000000)
        return false;
    a = guest_whole(a);
    out = ps2_has(a) ? (uint32_t)(uintptr_t)guest_at(a) : a;
    return ps2_has(guest_ps2((const void *)(uintptr_t)out));
}
template <class T> static inline T load(uint32_t a)
{
    T v;
    memcpy(&v, mem(a), sizeof v);
    return v;
}
template <class T> static inline void store(uint32_t a, T v)
{
    uint8_t *const at = mem(a);
    if (journal)
        journal->keep(at, sizeof v);
    memcpy(at, &v, sizeof v);
}

// The skinning functions move vertices in and out of the scratchpad with
// these two channels: 0x1000D000 from it, 0x1000D400 to it. Writing the
// channel's control register starts one; here it also ends it.
// The place in the scratchpad: the low 14 bits, or how far a pointer to ours is.
#ifdef ROR_GUEST_MOVED
static uint32_t scratchpad_offset(uint32_t at)
{
    const uint32_t in = at - (uint32_t)(uintptr_t)ror_scratchpad;
    return in < PS2_SCRATCHPAD_SIZE ? in : at;
}
#else
static uint32_t scratchpad_offset(uint32_t at) { return at; }
#endif
static void scratchpad_dma(uint32_t channel)
{
    volatile uint32_t *reg = (volatile uint32_t *)mem(channel);
    if (!(reg[0] & 0x100))
        return;
    uint32_t to = reg[4], n = reg[8] & 0xFFFF, spr = scratchpad_offset(reg[32]);
    for (; n; n--, to += 16, spr += 16) {
        void *pad = mem(PS2_SCRATCHPAD | (spr & 0x3FF0));
        if (journal)
            journal->keep(channel == 0x1000D000 ? mem(to) : (uint8_t *)pad, 16);
        if (channel == 0x1000D000)
            memcpy(mem(to), pad, 16);
        else
            memcpy(pad, mem(to), 16);
    }
    reg[0] = reg[0] & ~0x100u;
    reg[4] = to;
    reg[8] = 0;
    reg[32] = spr & 0x3FF0;
}

static bool mmi(Cpu &c, uint32_t code)
{
    const int rs = code >> 21 & 31, rt = code >> 16 & 31, rd = code >> 11 & 31, sa = code >> 6 & 31;
    const Reg s = c.r[rs], t = c.r[rt];
    Reg o = {};
    int64_t m;
    uint64_t um;
    switch (code & 0x3F) {
    case 0x04:                                          // plzcw
        for (int k = 0; k < 2; k++) {
            uint32_t v = s.sw[k] < 0 ? ~s.w[k] : s.w[k];
            o.w[k] = (v ? __builtin_clz(v) : 32) - 1;
        }
        c.r[rd].d[0] = o.d[0];
        return true;
    case 0x10: c.r[rd].d[0] = c.hi.d[1]; return true;
    case 0x11: c.hi.d[1] = s.d[0]; return true;
    case 0x12: c.r[rd].d[0] = c.lo.d[1]; return true;
    case 0x13: c.lo.d[1] = s.d[0]; return true;
    case 0x18:                                          // mult1
        m = (int64_t)s.sw[0] * t.sw[0];
        c.lo.sd[1] = (int32_t)m;
        c.hi.sd[1] = (int32_t)(m >> 32);
        c.r[rd].d[0] = c.lo.d[1];
        return true;
    case 0x19:                                          // multu1
        um = (uint64_t)s.w[0] * t.w[0];
        c.lo.sd[1] = (int32_t)um;
        c.hi.sd[1] = (int32_t)(um >> 32);
        c.r[rd].d[0] = c.lo.d[1];
        return true;
    case 0x1A:                                          // div1
        c.lo.sd[1] = t.sw[0] ? (int32_t)((int64_t)s.sw[0] / t.sw[0]) : -1;
        c.hi.sd[1] = t.sw[0] ? (int32_t)((int64_t)s.sw[0] % t.sw[0]) : s.sw[0];
        return true;
    case 0x1B:                                          // divu1
        c.lo.sd[1] = t.w[0] ? (int32_t)(s.w[0] / t.w[0]) : -1;
        c.hi.sd[1] = t.w[0] ? (int32_t)(s.w[0] % t.w[0]) : s.sw[0];
        return true;
    case 0x34: for (int k = 0; k < 8; k++) o.h[k] = (uint16_t)(t.h[k] << (sa & 15)); break;
    case 0x36: for (int k = 0; k < 8; k++) o.h[k] = (uint16_t)(t.h[k] >> (sa & 15)); break;
    case 0x37: for (int k = 0; k < 8; k++) o.h[k] = (uint16_t)((int16_t)t.h[k] >> (sa & 15)); break;
    case 0x3C: for (int k = 0; k < 4; k++) o.w[k] = t.w[k] << sa; break;
    case 0x3E: for (int k = 0; k < 4; k++) o.w[k] = t.w[k] >> sa; break;
    case 0x3F: for (int k = 0; k < 4; k++) o.sw[k] = t.sw[k] >> sa; break;
    case 0x08:                                          // MMI0
        switch (sa) {
        case 0x00: for (int k = 0; k < 4; k++) o.w[k] = s.w[k] + t.w[k]; break;
        case 0x01: for (int k = 0; k < 4; k++) o.w[k] = s.w[k] - t.w[k]; break;
        case 0x04: for (int k = 0; k < 8; k++) o.h[k] = (uint16_t)(s.h[k] + t.h[k]); break;
        case 0x05: for (int k = 0; k < 8; k++) o.h[k] = (uint16_t)(s.h[k] - t.h[k]); break;
        case 0x12: for (int k = 0; k < 2; k++) { o.w[2 * k] = t.w[k]; o.w[2 * k + 1] = s.w[k]; } break;
        case 0x13: for (int k = 0; k < 2; k++) { o.w[k] = t.w[2 * k]; o.w[2 + k] = s.w[2 * k]; } break;
        case 0x16: for (int k = 0; k < 4; k++) { o.h[2 * k] = t.h[k]; o.h[2 * k + 1] = s.h[k]; } break;
        case 0x17: for (int k = 0; k < 4; k++) { o.h[k] = t.h[2 * k]; o.h[4 + k] = s.h[2 * k]; } break;
        case 0x1A: for (int k = 0; k < 8; k++) { o.b[2 * k] = t.b[k]; o.b[2 * k + 1] = s.b[k]; } break;
        case 0x1B: for (int k = 0; k < 8; k++) { o.b[k] = t.b[2 * k]; o.b[8 + k] = s.b[2 * k]; } break;
        default: return false;
        }
        break;
    case 0x28:                                          // MMI1
        switch (sa) {
        case 0x12: for (int k = 0; k < 2; k++) { o.w[2 * k] = t.w[2 + k]; o.w[2 * k + 1] = s.w[2 + k]; } break;
        case 0x16: for (int k = 0; k < 4; k++) { o.h[2 * k] = t.h[4 + k]; o.h[2 * k + 1] = s.h[4 + k]; } break;
        case 0x1A: for (int k = 0; k < 8; k++) { o.b[2 * k] = t.b[8 + k]; o.b[2 * k + 1] = s.b[8 + k]; } break;
        default: return false;
        }
        break;
    case 0x09:                                          // MMI2
        switch (sa) {
        case 0x0E: o.d[0] = t.d[0]; o.d[1] = s.d[0]; break;
        case 0x12: o.d[0] = s.d[0] & t.d[0]; o.d[1] = s.d[1] & t.d[1]; break;
        case 0x13: o.d[0] = s.d[0] ^ t.d[0]; o.d[1] = s.d[1] ^ t.d[1]; break;
        default: return false;
        }
        break;
    case 0x29:                                          // MMI3
        switch (sa) {
        case 0x0E: o.d[0] = s.d[1]; o.d[1] = t.d[1]; break;
        case 0x12: o.d[0] = s.d[0] | t.d[0]; o.d[1] = s.d[1] | t.d[1]; break;
        case 0x13: o.d[0] = ~(s.d[0] | t.d[0]); o.d[1] = ~(s.d[1] | t.d[1]); break;
        default: return false;
        }
        break;
    default:
        return false;
    }
    c.r[rd] = o;
    return true;
}

static int32_t round_to_zero(float v)
{
    if (v >= 2147483648.0f)
        return 0x7FFFFFFF;
    if (v <= -2147483648.0f)
        return (int32_t)0x80000000;
    return (int32_t)v;
}

// A denormal is zero in every operation, but the choice between two may be
// made by one (SSE's) or by a comparison and a copy, which leaves it (ARM's).
static float flushed(float v)
{
    union { float f; uint32_t u; } x;
    x.f = v;
    if (!(x.u & 0x7F800000))
        x.u &= 0x80000000;
    return x.f;
}

static bool fpu(Cpu &c, uint32_t code)
{
    const int t = code >> 16 & 31, s = code >> 11 & 31, d = code >> 6 & 31;
    if ((code >> 21 & 31) == 0x14) {                    // W
        if ((code & 0x3F) != 0x20)
            return false;
        c.f[d] = (float)(int32_t)c.fw[s];
        return true;
    }
    const float a = ps2_float(c.f[s]), b = ps2_float(c.f[t]);
    switch (code & 0x3F) {
    case 0x00: c.f[d] = ps2_float(a + b); return true;
    case 0x01: c.f[d] = ps2_float(a - b); return true;
    case 0x02: c.f[d] = ps2_float(a * b); return true;
    case 0x03:
        if (b == 0.0f)
            c.fw[d] = ((c.fw[s] ^ c.fw[t]) & 0x80000000) | 0x7F7FFFFF;
        else
            c.f[d] = ps2_float(a / b);
        return true;
    case 0x04: c.f[d] = sqrtf(fabsf(b)); return true;
    case 0x05: c.fw[d] = c.fw[s] & 0x7FFFFFFF; return true;
    case 0x06: c.fw[d] = c.fw[s]; return true;
    case 0x07: c.fw[d] = c.fw[s] ^ 0x80000000; return true;
    case 0x16: c.f[d] = b == 0.0f ? ps2_float(INFINITY) : ps2_float(a / sqrtf(fabsf(b))); return true;
    case 0x18: c.acc = ps2_float(a + b); return true;
    case 0x19: c.acc = ps2_float(a - b); return true;
    case 0x1A: c.acc = ps2_float(a * b); return true;
    case 0x1C: c.f[d] = ps2_float(c.acc + ps2_float(a * b)); return true;
    case 0x1D: c.f[d] = ps2_float(c.acc - ps2_float(a * b)); return true;
    case 0x1E: c.acc = ps2_float(c.acc + ps2_float(a * b)); return true;
    case 0x1F: c.acc = ps2_float(c.acc - ps2_float(a * b)); return true;
    case 0x24: c.fw[d] = (uint32_t)round_to_zero(a); return true;
    case 0x28: c.f[d] = flushed(a > b ? a : b); return true;
    case 0x29: c.f[d] = flushed(a < b ? a : b); return true;
    case 0x30: c.cond = false; return true;
    case 0x32: c.cond = a == b; return true;
    case 0x34: c.cond = a < b; return true;
    case 0x36: c.cond = a <= b; return true;
    }
    return false;
}

static bool cop2(Cpu &c, uint32_t code)
{
    const int rt = code >> 16 & 31, rd = code >> 11 & 31;
    if (code >> 25 & 1) {
        const int f = code & 0x3F;
        if (f == 0x38 || f == 0x39) {                   // CALLMS, CALLMSR
            uint32_t pc = f == 0x38 ? code >> 6 & 0x7FFF : g_vu0.vi[15];
            if (!g_vu0.run(pc)) {
                log("bridge: VU0 program %03X stopped at %03X", pc, g_vu0.bad_pc);
                return false;
            }
            return true;
        }
        return g_vu0.macro(code);
    }
    switch (code >> 21 & 31) {
    case 1: memcpy(&c.r[rt], &g_vu0.vf[rd], 16); return true;               // QMFC2
    case 5: if (rd) memcpy(&g_vu0.vf[rd], &c.r[rt], 16); return true;       // QMTC2
    case 2:                                                                 // CFC2
        switch (rd) {
        case 16: c.r[rt].sd[0] = (int32_t)g_vu0.status; break;
        case 17: c.r[rt].sd[0] = (int32_t)g_vu0.mac; break;
        case 18: c.r[rt].sd[0] = (int32_t)g_vu0.clip; break;
        case 20: c.r[rt].sd[0] = (int32_t)(g_vu0.r & 0x7FFFFF); break;
        case 21: c.r[rt].sd[0] = (int32_t)g_vu0.i.u[0]; break;
        case 22: c.r[rt].sd[0] = (int32_t)g_vu0.q.u[0]; break;
        default: c.r[rt].sd[0] = rd < 16 ? g_vu0.vi[rd] : 0; break;
        }
        return true;
    case 6:                                                                 // CTC2
        if (rd == 18)
            g_vu0.clip = c.r[rt].w[0] & 0xFFFFFF;
        else if (rd == 20)
            g_vu0.r = 0x3F800000 | (c.r[rt].w[0] & 0x7FFFFF);
        else if (rd == 21)
            g_vu0.i.u[0] = c.r[rt].w[0];
        else if (rd == 22)
            g_vu0.q.u[0] = c.r[rt].w[0];
        else if (rd && rd < 16)
            g_vu0.vi[rd] = c.r[rt].h[0];
        return true;
    }
    return false;
}

// Everything but branches and jumps.
static bool step(Cpu &c, uint32_t code)
{
    const int rs = code >> 21 & 31, rt = code >> 16 & 31, rd = code >> 11 & 31, sa = code >> 6 & 31;
    const int32_t imm = (int16_t)code;
    const uint32_t at = c.r[rs].w[0] + imm;
    Reg &s = c.r[rs], &t = c.r[rt], &d = c.r[rd];
    int64_t m;
    uint64_t um;
    uint32_t w;
    switch (code >> 26) {
    case 0x00:
        switch (code & 0x3F) {
        case 0x00: d.sd[0] = (int32_t)(t.w[0] << sa); return true;
        case 0x02: d.sd[0] = (int32_t)(t.w[0] >> sa); return true;
        case 0x03: d.sd[0] = t.sw[0] >> sa; return true;
        case 0x04: d.sd[0] = (int32_t)(t.w[0] << (s.w[0] & 31)); return true;
        case 0x06: d.sd[0] = (int32_t)(t.w[0] >> (s.w[0] & 31)); return true;
        case 0x07: d.sd[0] = t.sw[0] >> (s.w[0] & 31); return true;
        case 0x0A: if (!t.d[0]) d.d[0] = s.d[0]; return true;
        case 0x0B: if (t.d[0]) d.d[0] = s.d[0]; return true;
        case 0x0F: return true;                         // sync
        case 0x10: d.d[0] = c.hi.d[0]; return true;
        case 0x11: c.hi.d[0] = s.d[0]; return true;
        case 0x12: d.d[0] = c.lo.d[0]; return true;
        case 0x13: c.lo.d[0] = s.d[0]; return true;
        case 0x14: d.d[0] = t.d[0] << (s.w[0] & 63); return true;
        case 0x16: d.d[0] = t.d[0] >> (s.w[0] & 63); return true;
        case 0x17: d.sd[0] = t.sd[0] >> (s.w[0] & 63); return true;
        case 0x18:
            m = (int64_t)s.sw[0] * t.sw[0];
            c.lo.sd[0] = (int32_t)m;
            c.hi.sd[0] = (int32_t)(m >> 32);
            d.d[0] = c.lo.d[0];
            return true;
        case 0x19:
            um = (uint64_t)s.w[0] * t.w[0];
            c.lo.sd[0] = (int32_t)um;
            c.hi.sd[0] = (int32_t)(um >> 32);
            d.d[0] = c.lo.d[0];
            return true;
        case 0x1A:
            m = t.sw[0] ? (int64_t)s.sw[0] % t.sw[0] : s.sw[0];
            c.lo.sd[0] = t.sw[0] ? (int32_t)((int64_t)s.sw[0] / t.sw[0]) : s.sw[0] < 0 ? 1 : -1;
            c.hi.sd[0] = m;
            return true;
        case 0x1B:
            um = t.w[0] ? s.w[0] % t.w[0] : s.w[0];
            c.lo.sd[0] = t.w[0] ? (int32_t)(s.w[0] / t.w[0]) : -1;
            c.hi.sd[0] = (int32_t)um;
            return true;
        case 0x20: case 0x21: d.sd[0] = (int32_t)(s.w[0] + t.w[0]); return true;
        case 0x22: case 0x23: d.sd[0] = (int32_t)(s.w[0] - t.w[0]); return true;
        case 0x24: d.d[0] = s.d[0] & t.d[0]; return true;
        case 0x25:
            if (GUEST_MOVED && plain_pointer(s, t, w)) {
                d.sd[0] = (int32_t)w;
                return true;
            }
            d.d[0] = s.d[0] | t.d[0];
            if (GUEST_MOVED)
                return true;
            // How the packet builders make uncached pointers, which our code
            // takes: they become plain ones (a DMA tag has no such address).
            if (uncached(d.w[0]) && d.d[0] >> 32 == 0)
                d.w[0] &= 0x0FFFFFFF;
            return true;
        case 0x26: d.d[0] = s.d[0] ^ t.d[0]; return true;
        case 0x27: d.d[0] = ~(s.d[0] | t.d[0]); return true;
        case 0x2A: d.d[0] = s.sd[0] < t.sd[0]; return true;
        case 0x2B: d.d[0] = s.d[0] < t.d[0]; return true;
        case 0x2C: case 0x2D: d.d[0] = s.d[0] + t.d[0]; return true;
        case 0x2E: case 0x2F: d.d[0] = s.d[0] - t.d[0]; return true;
        case 0x38: d.d[0] = t.d[0] << sa; return true;
        case 0x3A: d.d[0] = t.d[0] >> sa; return true;
        case 0x3B: d.sd[0] = t.sd[0] >> sa; return true;
        case 0x3C: d.d[0] = t.d[0] << (sa + 32); return true;
        case 0x3E: d.d[0] = t.d[0] >> (sa + 32); return true;
        case 0x3F: d.sd[0] = t.sd[0] >> (sa + 32); return true;
        }
        return false;
    case 0x08: case 0x09:
        if (GUEST_MOVED && rs && s.w[0] && s.w[0] == c.high[rs])
            t.sd[0] = (int32_t)our_pointer(at);
        else
            t.sd[0] = (int32_t)at;
        return true;
    case 0x0A: t.d[0] = s.sd[0] < imm; return true;
    case 0x0B: t.d[0] = s.d[0] < (uint64_t)(int64_t)imm; return true;
    case 0x0C: t.d[0] = s.d[0] & (uint16_t)code; return true;
    case 0x0D: t.d[0] = s.d[0] | (uint16_t)code; return true;
    case 0x0E: t.d[0] = s.d[0] ^ (uint16_t)code; return true;
    case 0x0F:
        t.sd[0] = (int32_t)(code << 16);
        if (GUEST_MOVED)
            c.high[rt] = code << 16;
        return true;
    case 0x10: return true;                             // COP0: ei, di, sync of the DMA
    case 0x11:
        switch (rs) {
        case 0: t.sd[0] = (int32_t)c.fw[rd]; return true;
        case 2: t.sd[0] = rd == 31 ? (int32_t)(c.cond ? 0x01800001 : 0x01000001) : 0x2E30; return true;
        case 4: c.fw[rd] = t.w[0]; return true;
        case 6: return true;
        }
        return fpu(c, code);
    case 0x12: return cop2(c, code);
    case 0x18: case 0x19: t.sd[0] = s.sd[0] + imm; return true;
    case 0x1C: return mmi(c, code);
    case 0x1E: t = load<Reg>(at); return true;
    case 0x1F: store(at, t); return true;
    case 0x20: t.sd[0] = load<int8_t>(at); return true;
    case 0x21: t.sd[0] = load<int16_t>(at); return true;
    case 0x23: t.sd[0] = load<int32_t>(at); return true;
    case 0x24: t.d[0] = load<uint8_t>(at); return true;
    case 0x25: t.d[0] = load<uint16_t>(at); return true;
    case 0x27: t.d[0] = load<uint32_t>(at); return true;
    case 0x28: store(at, t.b[0]); return true;
    case 0x29: store(at, t.h[0]); return true;
    case 0x2B:
        store(at, t.w[0]);
        if (const uint32_t reg = ee_register(at); reg == 0x1000D000 || reg == 0x1000D400)
            scratchpad_dma(reg);
        return true;
    case 0x1A: um = load<uint64_t>(at & ~7u);           // ldl
        {
            int k = 8 * (7 - (at & 7));
            t.d[0] = k ? (um << k) | (t.d[0] & ((1ull << k) - 1)) : um;
        }
        return true;
    case 0x1B: um = load<uint64_t>(at & ~7u);           // ldr
        {
            int k = 8 * (at & 7);
            t.d[0] = k ? (um >> k) | (t.d[0] & ~(~0ull >> k)) : um;
        }
        return true;
    case 0x2C:                                          // sdl
        {
            uint32_t n = (at & 7) + 1;
            for (uint32_t k = 0; k < n; k++)
                store(at - k, t.b[7 - k]);
        }
        return true;
    case 0x2D:                                          // sdr
        for (uint32_t k = 0; k < 8 - (at & 7); k++)
            store(at + k, t.b[k]);
        return true;
    case 0x2F: case 0x33: return true;                  // cache, pref
    case 0x31: c.fw[rt] = load<uint32_t>(at); return true;
    case 0x39: store(at, c.fw[rt]); return true;
    case 0x36: if (rt) g_vu0.vf[rt] = load<VuReg>(at); return true;
    case 0x3E: store(at, g_vu0.vf[rt]); return true;
    case 0x37: t.d[0] = load<uint64_t>(at); return true;
    case 0x3F: store(at, t.d[0]); return true;
    }
    return false;
}

static inline uint32_t fetch(uint32_t pc) { return g_code[(pc - kStart) / 4]; }

static void run(Cpu &c, bool original = false)
{
    bool entry = true;
    while (c.pc != kReturn) {
        const uint32_t pc = c.pc;
        if (pc < kStart || pc >= kEnd || pc % 4) {
            if (GUEST_MOVED && !ps2_has(pc)) {
                const auto it = std::lower_bound(g_ours.begin(), g_ours.end(), std::make_pair(pc, 0u));
                if (it != g_ours.end() && it->first == pc) {
                    c.pc = it->second;
                    continue;
                }
            }
            // A call or a tail call out of the library.
            call_host(c, pc, c.r[31].w[0]);
            entry = false;
            c.pc = c.r[31].w[0];
            continue;
        }
        const I3dKernel *kernel = native[(pc - kStart) / 4];
        if (rotation && pc == rotation->address && useNative && !original) {
            rotation->run(g_vu0.vf[1].f, g_vu0.vf[1].f, g_vu0.vf[2].f, c.f[12]);
            c.pc = c.r[31].w[0];
            entry = false;
            continue;
        }
        const I3dWideKernel *extended = wide[(pc - kStart) / 4];
        if (extended && useNative && !original) {
            unsigned args[8];
            for (int i = 0; i < 8; i++)
                args[i] = c.r[4+i].w[0];
            if (extended->floatIndex >= 0)
                args[extended->floatIndex] = c.fw[12];
            const uint32_t sp = g_sp;
            g_sp = c.r[29].w[0];        // a check runs the original below its caller's frame
            unsigned result = extended->run(args);
            if (extended->flags & I3dWideKernel::FloatReturn)
                c.fw[0] = result;
            else
                ret_i(c, result);
            g_sp = sp;
            c.pc = c.r[31].w[0];
            entry = false;
            continue;
        }
        if (kernel && useNative && !original) {
            int arg = 0;
            void *out = kernel->outputSize ? mem(c.r[4 + arg++].w[0]) : nullptr;
            const void *first = kernel->firstSize ? mem(c.r[4 + arg++].w[0]) : nullptr;
            const void *second = kernel->secondSize ? mem(c.r[4 + arg].w[0]) : nullptr;
            const uint32_t sp = g_sp;
            g_sp = c.r[29].w[0];
            uint32_t result = kernel->run(out, first, second);
            g_sp = sp;
            if (kernel->result == I3dKernel::Float)
                c.fw[0] = result;
            if (kernel->result == I3dKernel::Integer)
                ret_i(c, result);
            c.pc = c.r[31].w[0];
            entry = false;
            continue;
        }
        const uint32_t code = fetch(pc);
        if (profile && !original) {
            Counts &at = profile[(pc - kStart) / 4];
            at.instructions++;
            at.calls += entry;
            entry = false;
        }
        const int rs = code >> 21 & 31, rt = code >> 16 & 31;
        const int64_t s = c.r[rs].sd[0], t = c.r[rt].sd[0];
        uint32_t target = pc + 4 + ((int32_t)(int16_t)code << 2);
        bool jump = false, branch = true, likely = false;
        switch (code >> 26) {
        case 0x00:
            if ((code & 0x3F) == 0x08) {                // jr
                target = (uint32_t)s;
                jump = true;
            } else if ((code & 0x3F) == 0x09) {         // jalr
                entry = true;
                target = (uint32_t)s;
                c.r[code >> 11 & 31].d[0] = pc + 8;
                jump = true;
            } else if ((code & 0x3F) == 0x0D) {
                log("bridge: break at %08X (a division by zero)", pc);
                finish(EXIT_CRASH, "the bridge met a break");
            } else {
                branch = false;
            }
            break;
        case 0x01:
            likely = rt & 2;
            jump = rt & 1 ? s >= 0 : s < 0;
            if (rt & 16)
                c.r[31].d[0] = pc + 8;
            break;
        case 0x03:
            entry = true;
            c.r[31].d[0] = pc + 8;
            // fallthrough
        case 0x02:
            target = (pc & 0xF0000000) | (code & 0x3FFFFFF) << 2;
            jump = true;
            break;
        case 0x04: jump = s == t; break;
        case 0x05: jump = s != t; break;
        case 0x06: jump = s <= 0; break;
        case 0x07: jump = s > 0; break;
        case 0x14: jump = s == t; likely = true; break;
        case 0x15: jump = s != t; likely = true; break;
        case 0x16: jump = s <= 0; likely = true; break;
        case 0x17: jump = s > 0; likely = true; break;
        case 0x10:
            branch = rs == 8;                           // bc0f, bc0t: the DMA is always done
            jump = rt & 1;
            likely = rt & 2;
            break;
        case 0x11:
            branch = rs == 8;
            jump = c.cond == (rt & 1);
            likely = rt & 2;
            break;
        default:
            branch = false;
        }
        if (!branch) {
            if (!step(c, code))
                unknown(pc, code);
            c.r[0].d[0] = c.r[0].d[1] = 0;
            c.pc = pc + 4;
            continue;
        }
        if (jump || !likely) {
            if (profile && !original)
                profile[(pc + 4 - kStart) / 4].instructions++;
            const uint32_t slot = fetch(pc + 4);
            if (!step(c, slot))
                unknown(pc + 4, slot);
            c.r[0].d[0] = c.r[0].d[1] = 0;
        }
        c.pc = jump ? target : pc + 8;
    }
}

static bool randomCheck;

static void dumpWords(const char *name, const void *data, unsigned size)
{
    const uint32_t *words = static_cast<const uint32_t *>(data);
    for (unsigned i = 0; i < size / 4; i += 4)
        log("  %s[%u] %08X %08X %08X %08X", name, i, words[i], words[i+1], words[i+2], words[i+3]);
}

static void checkRandomInputs()
{
    uint32_t seed = 0x12345678;
    for (const I3dKernel *kernel : native) {
        if (!kernel)
            continue;
        randomCheck = true;
        for (unsigned test = 0; test < 1024; test++) {
            alignas(16) uint32_t first[256], second[256], output[16];
            for (auto words : {first, second}) {
                for (int i = 0; i < 256; i++) {
                    seed = seed * 1664525u + 1013904223u;
                    uint32_t bits = seed;
                    if (test < 8)
                        bits = test & 1 ? 0x80000000u : 0;
                    else if (test < 512)
                        bits = (bits & 0x807FFFFF) | ((122 + (bits >> 24) % 11) << 23);
                    if ((bits & 0x7F800000) == 0x7F800000)
                        bits ^= 0x00800000;
                    if (test == 8)
                        bits = i & 1 ? 0xFFC00001u : 0x7FC00000u;
                    if (test == 9)
                        bits = i & 1 ? 0xFF7FFFFFu : 0x7F7FFFFFu;
                    words[i] = bits;
                }
            }
            void *out = test % 3 == 1 && kernel->firstSize ? first :
                        test % 3 == 2 && kernel->secondSize ? second : output;
            kernel->run(out, first, second);
        }
        randomCheck = false;
        log("EE %08X: 1024 random cases exact", kernel->address);
    }
    for (const I3dWideKernel *kernel : wide) {
        if (!kernel || !kernel->randomCase)
            continue;
        randomCheck = true;
        for (unsigned test = 0; test < 1024; ++test)
            kernel->randomCase(test);
        randomCheck = false;
        log("EE %08X: 1024 random cases exact", kernel->address);
    }
    if (rotation) {
        randomCheck = true;
        FloatMode mode;
        for (unsigned test = 0; test < 1024; ++test) {
            VuReg operands[2], result;
            for (VuReg &q : operands) {
                float length = 0;
                for (float &v : q.f) {
                    seed = 1664525u * seed + 1013904223u;
                    v = (int)(seed >> 16) / 32768.0f - 1.0f;
                    length += v * v;
                }
                for (float &v : q.f)
                    v /= sqrtf(length);
            }
            rotation->run(result.f, operands[0].f, operands[1].f, (test % 257) / 256.0f);
        }
        randomCheck = false;
        log("EE %08X: 1024 random cases exact", rotation->address);
    }
}

}  // namespace ror

using namespace ror;

void *i3dAddress(unsigned address)
{
    return mem(address);
}

unsigned i3dClipPair(unsigned flags)
{
    // Two VCLIP instructions leave the previous pair in the high 12 bits.
    g_vu0.clip = (g_vu0.clip << 12 | flags) & 0xFFFFFF;
    return g_vu0.clip;
}

void *i3dStackFrame(unsigned size)
{
    uint8_t *sp = g_sp ? (uint8_t *)(uintptr_t)g_sp : g_stack + sizeof g_stack;
    return sp - size;
}

unsigned long long i3dVu0Tag()
{
    const uint32_t start = (uintptr_t)guest_at(kVu0Code);
    const uint32_t count = (kVu0CodeEnd - kVu0Code + 15) / 16;
    return (uint64_t)start << 32 | 0x30000000u | count;
}

void i3dSendPacket(void *channel, void *packet)
{
    send_packet(channel, packet);
}

void i3dScratchpadTransfer(unsigned channel)
{
    scratchpad_dma(ee_register(channel));
}

unsigned i3dCheckStartup(const I3dWideKernel &kernel, const unsigned *args)
{
    StartupCheck transfers;
    startup = &transfers;
    unsigned result = kernel.verify(args);
    startup = nullptr;
    if (transfers.original.size() != transfers.portable.size())
        finish(EXIT_CRASH, "portable i3d startup: different number of DMA transfers");
    for (size_t i = 0; i < transfers.original.size(); ++i) {
        const StartupTransfer &a = transfers.original[i], &b = transfers.portable[i];
        if (a.channel != b.channel || a.packet != b.packet || a.control != b.control ||
            memcmp(a.data, b.data, sizeof a.data)) {
            log("EE %08X mismatch on startup transfer %u", kernel.address, (unsigned)i);
            dumpWords("EE packet", a.data, 32);
            dumpWords("C++ packet", b.data, 32);
            finish(EXIT_CRASH, "portable i3d startup DMA mismatch");
        }
    }
    for (const StartupTransfer &transfer : transfers.portable)
        sceDmaSend(transfer.channel, transfer.packet);
    return result;
}

static Cpu interpret(unsigned address, const unsigned *args, int count, int floatIndex = -1, bool original = true)
{
    Cpu c = {};
    c.pc = address;
    c.r[31].w[0] = kReturn;
    c.r[29].w[0] = g_sp ? g_sp : (uintptr_t)(g_stack + sizeof g_stack);
    for (int i = 0; i < count; ++i)
        c.r[4+i].sd[0] = (int32_t)args[i];
    if (floatIndex >= 0)
        c.fw[12] = args[floatIndex];
    if (journal)
        journal->cpu = &c;
    FloatMode mode;
    run(c, original);
    return c;
}

unsigned int i3dOriginal(unsigned int address, const unsigned int *args)
{
    return interpret(address, args, 8, -1, false).r[2].w[0];
}

I3dRotationKernel::I3dRotationKernel(unsigned address, void (*compute)(float *, const float *, const float *, float))
    : address(address), compute(compute)
{
    rotation = this;
}

void I3dRotationKernel::run(float *out, const float *first, const float *second, float weight) const
{
    if (!i3dChecking) {
        compute(out, first, second, weight);
        return;
    }
    Vu saved = g_vu0;
    memcpy(g_vu0.vf[1].f, first, sizeof(VuReg));
    memcpy(g_vu0.vf[2].f, second, sizeof(VuReg));
    g_vu0.vf[3].f[0] = weight;
    unsigned bits;
    memcpy(&bits, &weight, sizeof bits);
    interpret(address, &bits, 1, 0);
    VuReg expected = g_vu0.vf[1], actual;
    g_vu0 = saved;
    compute(actual.f, first, second, weight);
    if (memcmp(&expected, &actual, sizeof actual)) {
        log("EE %08X mismatch on %s case, weight %.9g", address, randomCheck ? "random" : "game", weight);
        dumpWords("vf1", first, sizeof actual);
        dumpWords("vf2", second, sizeof actual);
        dumpWords("EE", expected.u, sizeof actual);
        dumpWords("C++", actual.u, sizeof actual);
        finish(EXIT_CRASH, "portable i3d mismatch");
    }
    if (!randomCheck)
        checked[(address - kStart) / 4]++;
    memcpy(out, actual.f, sizeof actual);
}

unsigned int i3dInterpret(const I3dKernel &kernel, void *out, const void *first, const void *second)
{
    unsigned args[3];
    int count = 0;
    if (kernel.outputSize)
        args[count++] = (uintptr_t)out;
    if (kernel.firstSize)
        args[count++] = (uintptr_t)first;
    if (kernel.secondSize)
        args[count++] = (uintptr_t)second;
    Cpu c = interpret(kernel.address, args, count);
    return kernel.result == I3dKernel::Float ? c.fw[0] : c.r[2].w[0];
}

I3dWideKernel::I3dWideKernel(unsigned address, unsigned (*compute)(const unsigned *),
                             void (*outputs)(const unsigned *, I3dWrites &), void (*randomCase)(unsigned),
                             int floatIndex, unsigned flags, Check check)
    : address(address), compute(compute), outputs(outputs), randomCase(randomCase), floatIndex(floatIndex),
      flags(flags), check(check)
{
    wide[(address - kStart) / 4] = this;
}

static void memory_mismatch(const I3dWideKernel &kernel, const unsigned *args, const uint8_t *at, uint32_t expected,
                            uint32_t actual, uint32_t pc)
{
    log("EE %08X mismatch on %s case %llu, at %p (PS2 %08X): EE %02X, C++ %02X", kernel.address,
        randomCheck ? "random" : "game", (unsigned long long)checked[(kernel.address - kStart) / 4], at,
        guest_ps2(at), expected, actual);
    if (pc) {
        uint32_t offset = 0;
        const char *name = guest_symbol(pc, &offset);
        log("  the original writes it at %08X (%s+0x%X)", pc, name ? name : "?", offset);
    }
    dumpWords("arguments", args, 8 * sizeof(unsigned));
    finish(EXIT_CRASH, "portable i3d mismatch");
}

static unsigned check_memory(const I3dWideKernel &kernel, const unsigned *args)
{
    uint64_t &count = checked[(kernel.address - kStart) / 4];
    const bool whole = count % 256 == 0;
    uint8_t *const ram = (uint8_t *)guest_at(PS2_RAM);
    std::vector<uint8_t> after;
    Journal original;
    Vu saved = g_vu0;
    // The original leaves some lanes that nobody reads as its stack had them.
    uint8_t *const sp = g_sp ? (uint8_t *)(uintptr_t)g_sp : g_stack + sizeof g_stack;
    const size_t below = std::min<size_t>(sp - g_stack, 8192);
    memset(sp - below, 0, below);
    Journal *const outer = journal;
    journal = &original;
    const unsigned expected = interpret(kernel.address, args, 8, kernel.floatIndex).r[2].w[0];
    journal = outer;
    g_vu0 = saved;
    if (whole)
        after.assign(ram, ram + PS2_RAM_SIZE);
    original.undo();
    const unsigned actual = kernel.compute(args);
    if (expected != actual) {
        log("EE %08X mismatch on game case %llu, return EE %08X C++ %08X", kernel.address, (unsigned long long)count,
            expected, actual);
        dumpWords("arguments", args, 8 * sizeof(unsigned));
        finish(EXIT_CRASH, "portable i3d mismatch");
    }
    for (const Journal::Write &w : original.writes)
        for (uint32_t i = 0; i < w.size; i++)
            if (w.at[i] != w.after[i])
                memory_mismatch(kernel, args, w.at + i, w.after[i], w.at[i], w.pc);
    if (whole && memcmp(ram, after.data(), PS2_RAM_SIZE))
        for (uint32_t i = 0; i < PS2_RAM_SIZE; i++)
            if (ram[i] != after[i])
                memory_mismatch(kernel, args, ram + i, after[i], ram[i], 0);
    count++;
    return actual;
}

unsigned I3dWideKernel::run(const unsigned *args) const
{
    if (i3dInterpreting) {
        Cpu c = interpret(address, args, 8, floatIndex);
        return flags & FloatReturn ? c.fw[0] : c.r[2].w[0];
    }
    if (!i3dChecking)
        return compute(args);
    return check ? check(*this, args) : verify(args);
}

unsigned I3dWideKernel::verify(const unsigned *args) const
{
    if (flags & AnyMemory)
        return check_memory(*this, args);

    OutputCopies writes;
    if (outputs)
        outputs(args, writes);
    Vu saved = g_vu0;
    OutputCopies *const outer = copies;
    comparing++;
    copies = &writes;
    Cpu reference = interpret(address, args, 8, floatIndex);
    unsigned expected = flags & FloatReturn ? reference.fw[0] : reference.r[2].w[0];
    g_vu0 = saved;
    copies->original = false;
    unsigned actual = compute(args);
    copies = outer;
    comparing--;
    uint64_t &count = checked[(address - kStart) / 4];
    // The random cases' data are the program's, not in the PS2's RAM: there the
    // bridge leaves the bits of the uncached view, 0x30000000, in a pointer.
    if (randomCheck && expected == (actual | 0x30000000))
        expected = actual;
    if ((!outputs || flags & Returns) && expected != actual) {
        log("EE %08X mismatch on %s case %llu, return EE %08X C++ %08X",
            address, randomCheck ? "random" : "game", (unsigned long long)count, expected, actual);
        dumpWords("arguments", args, 8 * sizeof(unsigned));
        finish(EXIT_CRASH, "portable i3d mismatch");
    }
    for (const auto &r : writes.regions) {
        if (r.expected != r.actual) {
            if (r.expected.size() == sizeof(unsigned)) {
                unsigned before, after;
                memcpy(&before, r.expected.data(), sizeof before);
                memcpy(&after, r.actual.data(), sizeof after);
                log("  word EE %08X C++ %08X", before, after);
            }
            log("EE %08X mismatch on %s case %llu", address, randomCheck ? "random" : "game",
                (unsigned long long)count);
            dumpWords("arguments", args, 8 * sizeof(unsigned));
            for (unsigned i = 0; i < r.expected.size(); ++i)
                if (r.expected[i] != r.actual[i]) {
                    log("  output %p byte %u: EE %02X, C++ %02X", r.live, i, r.expected[i], r.actual[i]);
                    break;
                }
            finish(EXIT_CRASH, "portable i3d mismatch");
        }
    }
    for (const auto &r : writes.regions)
        memcpy(r.live, r.actual.data(), r.actual.size());
    if (!randomCheck)
        count++;
    return actual;
}

void i3dRegister(const I3dKernel &kernel)
{
    native[(kernel.address - kStart) / 4] = &kernel;
}

unsigned int i3dVerify(const I3dKernel &kernel, void *out, const void *first, const void *second)
{
    // These leaf routines only write their vector or matrix result. Keep the
    // real inputs intact until both executions have finished, even in-place.
    alignas(16) uint32_t expected[16] = {}, actual[16] = {};
    Cpu c = {};
    c.pc = kernel.address;
    c.r[31].w[0] = kReturn;
    c.r[29].w[0] = g_sp ? g_sp : (uintptr_t)(g_stack + sizeof g_stack);
    int arg = 4;
    if (kernel.outputSize)
        c.r[arg++].w[0] = (uintptr_t)expected;
    if (kernel.firstSize)
        c.r[arg++].w[0] = (uintptr_t)first;
    if (kernel.secondSize)
        c.r[arg].w[0] = (uintptr_t)second;
    Vu saved = g_vu0;
    {
        FloatMode mode;
        run(c, true);
    }
    g_vu0 = saved;
    unsigned result = kernel.compute(actual, first, second);
    unsigned reference = kernel.result == I3dKernel::Float ? c.fw[0] : c.r[2].w[0];
    if (kernel.result != I3dKernel::Memory) {
        expected[0] = reference;
        actual[0] = result;
    }
    unsigned size = kernel.outputSize ? kernel.outputSize : sizeof result;
    uint64_t &count = checked[(kernel.address - kStart) / 4];
    if (memcmp(expected, actual, size)) {
        log("EE %08X mismatch on %s case %llu", kernel.address, randomCheck ? "random" : "game",
            (unsigned long long)count);
        dumpWords("first", first, kernel.firstSize);
        dumpWords("second", second, kernel.secondSize);
        for (unsigned i = 0; i < size / 4; i++)
            if (actual[i] != expected[i]) {
                log("  lane %u: EE %08X, C++ %08X", i, expected[i], actual[i]);
                break;
            }
        finish(EXIT_CRASH, "portable i3d mismatch");
    }
    if (!randomCheck)
        count++;
    if (kernel.outputSize)
        memcpy(out, actual, kernel.outputSize);
    return result;
}

// `sig` is one letter per argument, first the result's: v void, i int, l long
// long, f float, q a quadword by value; `args` has them as the PC passes them.
extern "C" unsigned long long ror_ee_call(int stub, unsigned int addr, const char *sig, const unsigned int *args)
{
    ror_stub_calls[stub]++;
    if (!g_ready || addr < kStart || addr >= kEnd)
        return 0;
    static thread_local Cpu proto;      // registers a function may leave undefined
    Cpu c = proto;
    int gpr = 4, fpr = 12;
    uint32_t sp = g_sp ? g_sp : (uint32_t)(uintptr_t)(g_stack + sizeof g_stack);
    for (const char *k = sig + 1; *k; k++) {
        if (*k == 'f') {
            memcpy(&c.fw[fpr++], args++, 4);
        } else if (*k == 'l') {
            memcpy(&c.r[gpr++].d[0], args, 8);
            args += 2;
        } else if (*k == 'q') {
            memcpy(&c.r[gpr++], args, 16);
            args += 4;
        } else {
            c.r[gpr++].sd[0] = (int32_t)*args++;
        }
        if (gpr > 12 || fpr > 20) {
            log("bridge: %08X takes arguments on the stack", addr);
            finish(EXIT_CRASH, "the bridge cannot pass these arguments");
        }
    }
    const uint32_t old = g_sp;
    g_sp = (sp - 64) & ~15u;
    c.r[29].d[0] = g_sp;
    c.r[31].d[0] = kReturn;
    c.r[0].d[0] = c.r[0].d[1] = 0;
    c.pc = addr;
    const Cpu *outer = g_cpu;
    g_cpu = &c;
    {
        FloatMode mode;
        run(c);
    }
    g_cpu = outer;
    g_sp = old;
    if (sig[0] == 'f')
        return c.fw[0];
    return c.r[2].d[0];
}
