// The runtime's arithmetic on this processor, printed: the vector units, the
// EE's FPU and integers (arith_ee.cpp), VIF's unpacking (arith_vif.cpp), the GS and
// the SSE operations they use (host/simd.h). Two machines must print the same
// bytes. The numbers are made up here from fixed seeds; nothing is the game's.
//   arith            every value, in hexadecimal, a line per case
//   arith --sums     a line per instruction: how many values, and their checksum
// tests/arith.sh compares the sums with arith.sums, all but the C library's (libm).
// On a Vita it is a package of its own (rorarith.vpk) that does that by itself: it writes
// ux0:data/ruleofrose/arith.txt, and the screen is green if all is right, red if not.
#include "arith.h"

#include "enhance.h"
#include "host/gs.h"
#include "host/runtime.h"
#include "host/simd.h"
#include "host/vu.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <initializer_list>
#ifdef __vita__
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
#include <sys/stat.h>

#include <string>
#include <thread>
#include <vector>
#endif

// ------------------------------------------------------------ on a PS Vita

#ifdef __vita__
// Vita3K forgets the rounding and the flushing of denormals in any call of the system,
// until the register is written again, which still says them all the time (0.2.1: seen
// with a lock, a file and the clock). So the calls that a test makes in the middle, for
// a new group, for memory, for a thread's own variables, for errno and for a copy of
// 16 KB (the system's own there), write it again. A console should not need it: the first
// lines of arith.txt say. (CMakeLists.txt has the linker send them here.)
struct Rounding {
    unsigned mode = __builtin_arm_get_fpscr();
    ~Rounding() { __builtin_arm_set_fpscr(mode); }
};
extern "C" {
void *__real_malloc(size_t);
void __real_free(void *);
void *__wrap_malloc(size_t n) { const Rounding kept; return __real_malloc(n); }
void __wrap_free(void *p) { const Rounding kept; __real_free(p); }
void *__real_memcpy(void *, const void *, size_t);
void *__wrap_memcpy(void *to, const void *from, size_t n) { const Rounding kept; return __real_memcpy(to, from, n); }
int *__real___errno();
int *__wrap___errno() { const Rounding kept; return __real___errno(); }
void *__real___emutls_get_address(void *);
void *__wrap___emutls_get_address(void *v) { const Rounding kept; return __real___emutls_get_address(v); }
}
static FILE *g_report;
static std::vector<std::string> g_wanted;       // arith.sums, which the package has
static size_t g_right, g_wrong;

static void tell(const char *fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    vfprintf(g_report, fmt, a);
    va_end(a);
    fputc('\n', g_report);
    fflush(g_report);           // what is there if the program stops
}
// The screen all in one colour, but for a bar that grows with the groups done.
static void screen(uint32_t colour, size_t done, size_t of)
{
    static uint32_t *pixels;
    const int w = 960, h = 544;
    if (!pixels) {
        const SceUID block = sceKernelAllocMemBlock("arith's screen", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, (4 * w * h + 0x3FFFF) & ~0x3FFFF, nullptr);
        void *at = nullptr;
        if (block < 0 || sceKernelGetMemBlockBase(block, &at) < 0)
            return;
        pixels = (uint32_t *)at;
    }
    const int bar = of ? (int)(w * done / of) : 0;
    for (int k = 0; k < w * h; k++)
        pixels[k] = k / w >= h - 40 && k % w < bar ? 0xFFFFFFFF : colour;
    SceDisplayFrameBuf f = {};
    f.size = sizeof f;
    f.base = pixels;
    f.pitch = f.width = w;
    f.height = h;
    f.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;
    sceDisplaySetFrameBuf(&f, SCE_DISPLAY_SETBUF_NEXTFRAME);
}
static const uint32_t kBusy = 0xFF603010, kGreen = 0xFF20A020, kRed = 0xFF2020C0;

static void compare(const char *line)           // with the line of arith.sums of the same name
{
    const std::string got = line, name = got.substr(0, got.find(' ') + 1);
    if (name.find("libm.") != std::string::npos)
        return;                                 // the system's own, not ours
    bool known = false;
    for (const std::string &w : g_wanted)
        if (!w.compare(0, name.size(), name)) {
            known = true;
            if (w == got) {
                g_right++;
            } else {
                g_wrong++;
                tell("differs: %s, expected %s", got.c_str(), w.c_str() + name.size());
            }
        }
    if (!known) {
        g_wrong++;
        tell("not in arith.sums: %s", got.c_str());
    }
    screen(g_wrong ? kRed : kBusy, g_right + g_wrong, g_wanted.size());
}
#endif

// ------------------------------------------------------------ printing

static bool g_sums, g_open;
static char g_name[96];
static uint64_t g_sum;
static uint32_t g_values;
static int g_told;

static void close_group()
{
    if (g_open && !g_sums)
        putchar('\n');
    if (g_name[0]) {
#ifdef __vita__
        char line[160];
        snprintf(line, sizeof line, "%s %u %08X%08X", g_name, (unsigned)g_values, (unsigned)(g_sum >> 32), (unsigned)g_sum);
        compare(line);
#else
        printf("%s %u %08X%08X\n", g_name, (unsigned)g_values, (unsigned)(g_sum >> 32), (unsigned)g_sum);
#endif
    }
    g_open = false;
}
void group(const char *name, const char *what)
{
#ifdef __vita__
    const Rounding kept;
#endif
    close_group();
    snprintf(g_name, sizeof g_name, "%s.%s", name, what);
    g_sum = 0xCBF29CE484222325ull;
    g_values = 0;
}
void row()
{
    if (g_open && !g_sums)
        putchar('\n');
    g_open = false;
}
void value(uint32_t v)
{
    g_sum = (g_sum ^ v) * 0x100000001B3ull;
    g_sum ^= g_sum >> 29;
    g_values++;
    if (!g_sums)
        printf(g_open ? " %08X" : "  %08X", (unsigned)v);
    g_open = true;
}
void values(const void *words, int n)
{
    uint32_t v;
    for (int k = 0; k < n; k++) {
        memcpy(&v, (const uint8_t *)words + 4 * k, 4);
        value(v);
    }
}

// ------------------------------------------------------------ what the runtime asks of the rest

RorEnhance g_enhance;
namespace ror {
Options g_opt;
void log(const char *fmt, ...)          // the vector units' own check speaks through here
{
    if (!strncmp(fmt, "drawing", 7))    // the GS, and nothing is wrong
        return;
    va_list a;
    va_start(a, fmt);
#ifdef __vita__
    const Rounding kept;
    if (g_told < 20) {
        char line[256];
        vsnprintf(line, sizeof line, fmt, a);
        tell("%s: %s", g_name, line);
    }
#else
    vfprintf(stderr, fmt, a);
    fputc('\n', stderr);
#endif
    va_end(a);
    g_told++;
}
void finish(int code, const char *why)
{
#ifdef __vita__
    tell("%s", why);
#else
    fprintf(stderr, "%s\n", why);
#endif
    exit(code);
}
const char *guest_symbol(uint32_t, uint32_t *) { return nullptr; }
const void *guest_function(uint32_t) { return nullptr; }
}  // namespace ror

using namespace ror;

// ------------------------------------------------------------ simd.h

union Four {
    uint32_t u[4];
    float f[4];
    double d[2];
};
static __m128 ps(const Four &v) { return _mm_loadu_ps(v.f); }
static __m128i si(const Four &v) { return _mm_loadu_si128((const __m128i *)v.u); }
static __m128d pd(const Four &v) { return _mm_setr_pd(v.d[0], v.d[1]); }
static void show(__m128 v) { Four o; _mm_storeu_ps(o.f, v); values(o.u, 4); }
static void show(__m128i v) { Four o; _mm_storeu_si128((__m128i *)o.u, v); values(o.u, 4); }
static void show(__m128d v) { show(_mm_cvttpd_epi32(v)); }      // there is no other way out of a register

// The PS2's numbers, which is all that these are given: no infinity, no NaN.
static Four finite(Four v)
{
    for (float &f : v.f)
        f = ps2_float(f);
    return v;
}
static Four no_denormals(Four v)        // see _mm_min_ps in simd.h
{
    for (uint32_t &u : v.u)
        if (!(u & 0x7F800000))
            u &= 0x80000000;
    return v;
}

#define EACH(name, expression) \
    group("simd", name); \
    for (int n = 0; n < 400; n++) { \
        Random r(1000 + n); \
        Four a, b, m; \
        for (int k = 0; k < 4; k++) { \
            a.u[k] = r.number(); \
            b.u[k] = n % 8 == 7 ? a.u[k] : r.number(); \
            m.u[k] = r.bits(); \
        } \
        (void)b; (void)m; \
        row(); \
        show(expression); \
    }
#define BY(name, count, expression) \
    { \
        enum { N = count }; \
        EACH(name "." #count, expression) \
    }

static void floats()
{
    EACH("add_ps", _mm_add_ps(ps(finite(a)), ps(finite(b))))
    EACH("sub_ps", _mm_sub_ps(ps(finite(a)), ps(finite(b))))
    EACH("mul_ps", _mm_mul_ps(ps(finite(a)), ps(finite(b))))
    EACH("cmpgt_ps", _mm_cmpgt_ps(ps(a), ps(b)))
    EACH("cmpge_ps", _mm_cmpge_ps(ps(a), ps(b)))
    EACH("cmplt_ps", _mm_cmplt_ps(ps(a), ps(b)))
    EACH("cmpneq_ps", _mm_cmpneq_ps(ps(a), ps(b)))
    EACH("min_ps", _mm_min_ps(ps(no_denormals(a)), ps(no_denormals(b))))
    EACH("max_ps", _mm_max_ps(ps(no_denormals(a)), ps(no_denormals(b))))
    EACH("floor_ps", _mm_floor_ps(ps(no_denormals(finite(a)))))
    EACH("cvttps_epi32", _mm_cvttps_epi32(ps(a)))
    EACH("cvtepi32_ps", _mm_cvtepi32_ps(si(a)))
}

static void test_simd()
{
    {
        FloatMode mode;
        floats();
    }
    // As the GS uses them, whose threads round to the nearest.
#ifdef __arm__
    const unsigned before = __builtin_arm_get_fpscr();
    __builtin_arm_set_fpscr(0);         // a Vita's threads may start with denormals flushed
#endif
    group("simd", "nearest");
    {
        Random r(7);
        for (int n = 0; n < 4000; n++) {
            Four a, b, z;
            for (int k = 0; k < 4; k++) {
                a.u[k] = r.number();
                b.u[k] = r.number();
            }
            a = no_denormals(finite(a));
            b = no_denormals(finite(b));
            for (double &d : z.d)
                d = (double)(int32_t)r.bits() * 1.37 + 0.25;
            row();
            show(_mm_add_ps(ps(a), ps(b)));
            show(_mm_mul_ps(ps(a), ps(b)));
            const __m128 some = _mm_cmpneq_ps(ps(b), _mm_setzero_ps());
            show(_mm_and_ps(some, _mm_div_ps(ps(a), ps(b))));
            show(_mm_floor_ps(ps(a)));
            show(_mm_floor_pd(_mm_min_pd(_mm_max_pd(pd(z), _mm_setzero_pd()), _mm_set1_pd(2000000000.5))));
            show(_mm_sub_pd(_mm_mul_pd(pd(z), _mm_set1_pd(0.3)), _mm_set1_pd(1000.7)));
        }
    }
#ifdef __arm__
    __builtin_arm_set_fpscr(before);
#endif
    EACH("min_epi32", _mm_min_epi32(si(a), si(b)))
    EACH("max_epi32", _mm_max_epi32(si(a), si(b)))
    EACH("min_epi16", _mm_min_epi16(si(a), si(b)))
    EACH("max_epi16", _mm_max_epi16(si(a), si(b)))
    EACH("min_epu16", _mm_min_epu16(si(a), si(b)))
    EACH("add_epi32", _mm_add_epi32(si(a), si(b)))
    EACH("add_epi16", _mm_add_epi16(si(a), si(b)))
    EACH("sub_epi16", _mm_sub_epi16(si(a), si(b)))
    EACH("mullo_epi16", _mm_mullo_epi16(si(a), si(b)))
    EACH("mulhi_epi16", _mm_mulhi_epi16(si(a), si(b)))
    EACH("cmpgt_epi32", _mm_cmpgt_epi32(si(a), si(b)))
    EACH("cmpeq_epi32", _mm_cmpeq_epi32(si(a), si(b)))
    EACH("logic", _mm_xor_si128(_mm_or_si128(si(a), si(b)), _mm_andnot_si128(si(a), _mm_and_si128(si(b), si(m)))))
    EACH("xor_ps", _mm_xor_ps(ps(a), ps(b)))
    EACH("blendv_ps", _mm_blendv_ps(ps(a), ps(b), ps(m)))
    EACH("blendv_epi8", _mm_blendv_epi8(si(a), si(b), si(m)))
    EACH("movemask_ps", _mm_set1_epi32(_mm_movemask_ps(ps(m))))
    EACH("unpacklo_epi8", _mm_unpacklo_epi8(si(a), si(b)))
    EACH("unpackhi_epi8", _mm_unpackhi_epi8(si(a), si(b)))
    EACH("unpacklo_epi32", _mm_unpacklo_epi32(si(a), si(b)))
    EACH("unpackhi_epi32", _mm_unpackhi_epi32(si(a), si(b)))
    EACH("unpacklo_epi64", _mm_unpacklo_epi64(si(a), si(b)))
    EACH("cvtepu8_epi32", _mm_cvtepu8_epi32(si(a)))
    EACH("packus_epi16", _mm_packus_epi16(_mm_srli_epi16(si(m), 6), si(b)))
    BY("slli_epi32", 16, _mm_slli_epi32(si(a), N))
    BY("srai_epi32", 31, _mm_srai_epi32(si(a), N))
    BY("slli_epi16", 5, _mm_slli_epi16(si(a), N))
    BY("srli_epi16", 7, _mm_srli_epi16(si(a), N))
    BY("srli_epi64", 48, _mm_srli_epi64(si(a), N))
    BY("shuffle_ps", 0x88, _mm_shuffle_ps(ps(a), ps(b), N))
    BY("shuffle_ps", 0x39, _mm_shuffle_ps(ps(a), ps(b), N))
    BY("shuffle_epi32", 0x44, _mm_shuffle_epi32(si(a), N))
    BY("shuffle_epi32", 0x1B, _mm_shuffle_epi32(si(a), N))
    BY("shufflelo_epi16", 0xFF, _mm_shufflelo_epi16(si(a), N))
    BY("shufflelo_epi16", 0x2D, _mm_shufflelo_epi16(si(a), N))
    BY("shufflehi_epi16", 0xFF, _mm_shufflehi_epi16(si(a), N))
    BY("shufflehi_epi16", 0x2D, _mm_shufflehi_epi16(si(a), N))
}

// ------------------------------------------------------------ the vector units

// With | the compiler may work out the last one first, and take its random
// numbers from the others. Here they go in order.
static uint64_t together(std::initializer_list<uint64_t> parts)
{
    uint64_t v = 0;
    for (uint64_t p : parts)
        v |= p;
    return v;
}

enum : uint32_t { kNopUp = 0x000002FF, kNopLow = 0x8000033C, kEnd = 0x40000000, kUseI = 0x80000000 };
alignas(16) static uint8_t g_micro[16384], g_data[16384];

static uint32_t special2(int op) { return (uint32_t)(0x3C | (op & 3) | (op & 0x7C) << 4); }
static uint32_t regs(int dest, int t, int s, int d) { return (uint32_t)(dest << 21 | t << 16 | s << 11 | d << 6); }

static const char *const kUpper[0x30] = {
    "ADDx", "ADDy", "ADDz", "ADDw", "SUBx", "SUBy", "SUBz", "SUBw", "MADDx", "MADDy", "MADDz", "MADDw",
    "MSUBx", "MSUBy", "MSUBz", "MSUBw", "MAXx", "MAXy", "MAXz", "MAXw", "MINIx", "MINIy", "MINIz", "MINIw",
    "MULx", "MULy", "MULz", "MULw", "MULq", "MAXi", "MULi", "MINIi", "ADDq", "MADDq", "ADDi", "MADDi",
    "SUBq", "MSUBq", "SUBi", "MSUBi", "ADD", "MADD", "MUL", "MAX", "SUB", "MSUB", "OPMSUB", "MINI"};
static const char *const kToAcc[0x30] = {
    "ADDAx", "ADDAy", "ADDAz", "ADDAw", "SUBAx", "SUBAy", "SUBAz", "SUBAw", "MADDAx", "MADDAy", "MADDAz", "MADDAw",
    "MSUBAx", "MSUBAy", "MSUBAz", "MSUBAw", "ITOF0", "ITOF4", "ITOF12", "ITOF15", "FTOI0", "FTOI4", "FTOI12", "FTOI15",
    "MULAx", "MULAy", "MULAz", "MULAw", "MULAq", "ABS", "MULAi", "CLIP", "ADDAq", "MADDAq", "ADDAi", "MADDAi",
    "SUBAq", "MSUBAq", "SUBAi", "MSUBAi", "ADDA", "MADDA", "MULA", nullptr, "SUBA", "MSUBA", "OPMULA", nullptr};

static void put(uint32_t at, uint32_t up, uint32_t low)
{
    memcpy(g_micro + 8 * at, &low, 4);
    memcpy(g_micro + 8 * at + 4, &up, 4);
}
static void show(const Vu &v)
{
    values(v.vf[3].u, 4);
    values(v.acc.u, 4);
    const uint32_t some[] = {v.q.u[0], v.p.u[0], v.mac, v.status, v.clip, v.vi[1], v.vi[2], v.vi[3]};
    values(some, 8);
}

// Registers for the n-th case: the awkward numbers against each other first.
static void fill(Vu &v, int n)
{
    Random r(5000 + n);
    for (int i = 1; i < 32; i++)
        for (uint32_t &u : v.vf[i].u)
            u = r.number();
    if (n < kAwkwards * kAwkwards / 4)
        for (int k = 0; k < 4; k++) {
            v.vf[1].u[k] = kAwkward[n / (kAwkwards / 4)];
            v.vf[2].u[k] = kAwkward[(4 * n + k) % kAwkwards];
        }
    // The accumulator, Q and P only ever hold results.
    for (int k = 0; k < 4; k++) {
        v.acc.u[k] = r.number();
        v.acc.f[k] = ps2_float(v.acc.f[k]);
        if (!(v.acc.u[k] & 0x7F800000))
            v.acc.u[k] &= 0x80000000;
    }
    v.q.f[0] = ps2_float(v.vf[4].f[0]);
    v.p.f[0] = ps2_float(v.vf[4].f[1]);
    v.i.u[0] = v.vf[2].u[0];
    v.vf[3] = v.vf[5];
    for (int i = 1; i < 16; i++)
        v.vi[i] = (uint16_t)r.bits();
    v.vi[4] = (uint16_t)r.below(1024);
    v.r = 0x3F800000 | (r.bits() & 0x7FFFFF);
    v.mac = v.status = 0;
    v.clip = r.bits() & 0xFFFFFF;
}

static Vu g_vu1, g_vu0;

// One instruction in a program of its own, then alone as the EE gives it to VU0.
static void instruction(const char *name, uint32_t up, uint32_t low, int cases)
{
    for (int k = 0; k < 2048; k++)
        put(k, kNopUp, kNopLow);
    put(0, up, low);
    put(1, kNopUp, 0x800003BF);                                 // WAITQ
    put(2, kNopUp, 0x800007BF);                                 // WAITP
    put(8, kNopUp, 0x1Au << 25 | regs(0, 2, 5, 0));             // FMAND VI02, VI05
    put(9, kNopUp, 0x1Cu << 25 | regs(0, 3, 0, 0));             // FCGET VI03
    put(10, kNopUp | kEnd, kNopLow);
    g_vu1.new_code();
    group("vu1", name);
    for (int n = 0; n < cases; n++) {
        const int dest = n % 3 ? 15 : n / 3 % 15 + 1;
        const uint32_t with = (uint32_t)dest << 21;
        if (cases > 1 && n < 48) {              // the mask is part of the code
            put(0, up == kNopUp ? up : (up & ~0x01E00000u) | with, low);
            g_vu1.new_code();
        }
        fill(g_vu1, n);
        g_vu1.vi[5] = 0xFFFF;
        FloatMode mode;
        row();
        value(g_vu1.run(0));
        show(g_vu1);
        if (low >> 25 != 0x40)
            values(g_data + 16 * 64, 4);
    }
    if (low != kNopLow && (low >> 25 != 0x40 || low >> 6 & 1 << 5))
        return;
    group("vu0", name);
    for (int n = 0; n < cases; n++) {
        fill(g_vu0, n);
        FloatMode mode;
        row();
        value(g_vu0.macro(low != kNopLow ? low : (up & ~0x01E00000u) | (uint32_t)(n % 3 ? 15 : n / 3 % 15 + 1) << 21));
        show(g_vu0);
    }
}

static void vu_memory()
{
    Random r(3);
    for (int k = 0; k < 4096; k++) {
        const uint32_t v = r.number();
        memcpy(g_data + 4 * k, &v, 4);
    }
}

// Any instructions one after the other: the pipelines, the flags of one that
// another reads, and on x86 the rows of calls VU1's programs become.
static void programs()
{
    static const uint8_t lows[] = {0x30, 0x31, 0x34, 0x35, 0x36, 0x37, 0x38, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40,
                                   0x41, 0x42, 0x43, 0x64, 0x68, 0x69, 0x70, 0x71, 0x72, 0x73, 0x76, 0x78, 0x79, 0x7A, 0x7B};
    static const uint8_t ops[] = {0x00, 0x00, 0x01, 0x04, 0x05, 0x08, 0x09, 0x10, 0x11, 0x12, 0x13, 0x18, 0x1A, 0x1B, 0x1C};
    static const uint8_t branches[] = {0x20, 0x21, 0x28, 0x29, 0x2C, 0x2D, 0x2E, 0x2F};
    group("vu1", "programs");
    for (int n = 0; n < 600; n++) {
        Random r(90000 + n);
        for (int k = 0; k < 2048; k++)
            put(k, kNopUp, kNopLow);
        const int length = 20 + (int)r.below(60);
        for (int k = 0; k < length; k++) {
            uint32_t up = kNopUp, low = kNopLow;
            const uint32_t any = (uint32_t)together({r.below(16) << 21, (1 + r.below(8)) << 16, (1 + r.below(8)) << 11, (1 + r.below(8)) << 6});
            const uint32_t other = (uint32_t)together({(r.below(4) ? 15 : r.below(16)) << 21, (1 + r.below(8)) << 16, (1 + r.below(8)) << 11, (1 + r.below(8)) << 6});
            const uint32_t op = r.below(0x60);
            if (op < 0x30)
                up = any | op;
            else if (kToAcc[op - 0x30])
                up = (any & ~0x7FFu) | special2(op - 0x30);
            const uint32_t kind = r.below(10);
            if (kind < 4) {
                low = 0x80000000 | (other & 0x01FFF800) | special2(lows[r.below(sizeof lows)]);
            } else if (kind < 5) {
                static const uint8_t integer[] = {0x30, 0x31, 0x32, 0x34, 0x35};
                low = 0x80000000 | other | integer[r.below(5)];
            } else if (kind < 8) {
                low = (uint32_t)together({(uint32_t)ops[r.below(sizeof ops)] << 25, other & 0x01FFF800, r.below(2048)});
            } else if (kind < 9 && k % 3 == 0 && k + 6 < length) {      // forward, and no two together
                low = (uint32_t)together({(uint32_t)branches[r.below(sizeof branches)] << 25, other & 0x001FF800, 1 + r.below(4)});
            } else if (r.below(4) == 0) {
                up |= kUseI;
                low = r.number();
            }
            put(k, up, low);
        }
        put(length, kNopUp | kEnd, kNopLow);
        vu_memory();
        fill(g_vu1, 100000 + n);
        g_vu1.new_code();
        FloatMode mode;
        row();
        value(g_vu1.run(0));
        value(g_vu1.next_pc);
        values(g_vu1.vf, 9 * 4);
        show(g_vu1);
        uint32_t sum = 0;
        for (int k = 0; k < 4096; k++) {
            uint32_t v;
            memcpy(&v, g_data + 4 * k, 4);
            sum = (sum ^ v) * 16777619;
        }
        value(sum);
    }
}

static void test_vu()
{
    vu_memory();
    g_vu1.micro = g_vu0.micro = g_micro;
    g_vu1.mem = g_vu0.mem = g_data;
    g_vu1.micro_mask = 2047;
    g_vu0.micro_mask = 511;
    g_vu1.mem_mask = 1023;
    g_vu0.mem_mask = 255;
    g_vu1.reset();
    g_vu0.reset();
    g_vu1.top = 0x123;
    g_vu1.itop = 0x3FF;
    const uint32_t r = regs(15, 2, 1, 3);
    for (int op = 0; op < 0x30; op++)
        instruction(kUpper[op], r | (uint32_t)op, kNopLow, 400);
    for (int op = 0; op < 0x30; op++)
        if (kToAcc[op]) {
            // These three groups put their result in ft.
            const bool one = op >= 0x10 && op <= 0x1D && !(op >= 0x18 && op < 0x1C) && op != 0x1C;
            instruction(kToAcc[op], (one ? regs(15, 3, 1, 0) : regs(15, 2, 1, 0)) | special2(op), kNopLow, 400);
        }
    static const struct { const char *name; int op; } lows[] = {
        {"MOVE", 0x30}, {"MR32", 0x31}, {"LQI", 0x34}, {"SQI", 0x35}, {"LQD", 0x36}, {"SQD", 0x37}, {"DIV", 0x38},
        {"SQRT", 0x39}, {"RSQRT", 0x3A}, {"MTIR", 0x3C}, {"MFIR", 0x3D}, {"ILWR", 0x3E}, {"ISWR", 0x3F}, {"RNEXT", 0x40},
        {"RGET", 0x41}, {"RINIT", 0x42}, {"RXOR", 0x43}, {"MFP", 0x64}, {"XTOP", 0x68}, {"XITOP", 0x69}, {"XGKICK", 0x6C},
        {"ESADD", 0x70}, {"ERSADD", 0x71}, {"ELENG", 0x72}, {"ERLENG", 0x73}, {"ESUM", 0x76}, {"ESQRT", 0x78},
        {"ERSQRT", 0x79}, {"ERCPR", 0x7A},
        // sinf and the like, of the C library: see arith.sh.
        {"libm.EATANxy", 0x74}, {"libm.EATANxz", 0x75}, {"libm.ESIN", 0x7C}, {"libm.EATAN", 0x7D}, {"libm.EEXP", 0x7E}};
    for (const auto &l : lows) {
        const bool moves = l.op <= 0x37 || (l.op >= 0x3D && l.op <= 0x41) || l.op == 0x64;
        const int t = l.op == 0x35 || l.op == 0x37 ? 4 : l.op >= 0x38 && l.op <= 0x3A ? 2 : 3;
        const int s = l.op == 0x34 || l.op == 0x36 || l.op == 0x3E || l.op == 0x3F ? 4 : 1;
        instruction(l.name, kNopUp, 0x80000000 | regs(moves ? 15 : 0, t, s, 0) | special2(l.op), 300);
    }
    static const struct { const char *name; uint32_t code; } integers[] = {
        {"IADD", 0x80000030}, {"ISUB", 0x80000031}, {"IADDI", 0x80000032}, {"IAND", 0x80000034}, {"IOR", 0x80000035}};
    for (const auto &l : integers)
        instruction(l.name, kNopUp, l.code | regs(0, 2, 1, 3), 60);
    static const struct { const char *name; uint32_t op, rest; } others[] = {
        {"LQ", 0x00, 0x7FF}, {"SQ", 0x01, 0x040}, {"ILW", 0x04, 0x005}, {"ISW", 0x05, 0x040}, {"IADDIU", 0x08, 0x5A5},
        {"ISUBIU", 0x09, 0x7FF}, {"FCEQ", 0x10, 0x123}, {"FCSET", 0x11, 0x155}, {"FCAND", 0x12, 0x3F}, {"FCOR", 0x13, 0x7FF},
        {"FSEQ", 0x14, 0x02}, {"FSSET", 0x15, 0x7C0}, {"FSAND", 0x16, 0x7FF}, {"FSOR", 0x17, 0x0A5}, {"FMEQ", 0x18, 0},
        {"FMAND", 0x1A, 0}, {"FMOR", 0x1B, 0}, {"FCGET", 0x1C, 0}, {"B", 0x20, 1}, {"BAL", 0x21, 1}, {"IBEQ", 0x28, 1},
        {"IBNE", 0x29, 1}, {"IBLTZ", 0x2C, 1}, {"IBGTZ", 0x2D, 1}, {"IBLEZ", 0x2E, 1}, {"IBGEZ", 0x2F, 1}};
    for (const auto &l : others) {
        const int s = l.op == 0x04 || l.op == 0x05 ? 0 : 1, t = l.op == 0x01 ? 0 : 3;
        instruction(l.name, r | 0x28, l.op << 25 | regs(l.op < 8 ? 15 : 0, t, s, 0) | l.rest, 60);
    }
    // The upper instruction and the lower one of a pair, and a branch on what
    // the one before wrote, are in here too.
    programs();
    // Which codes exist at all.
    group("vu0", "exist");
    for (int op = 0; op < 128; op++) {
        FloatMode mode;
        row();
        value(g_vu0.macro(r | (uint32_t)(op & 0x3F)));
        value(g_vu0.macro(regs(15, 2, 1, 0) | special2(op)));
    }
}

// ------------------------------------------------------------ the GS

enum { CT32 = 0x00, CT24 = 0x01, CT16 = 0x02, CT16S = 0x0A, T8 = 0x13, T4 = 0x14, T8H = 0x1B, T4HL = 0x24, T4HH = 0x2C,
       Z32 = 0x30, Z24 = 0x31, Z16 = 0x32, Z16S = 0x3A };

static uint64_t ends(uint32_t a, uint32_t b) { return a | (uint64_t)b << 32; }

static void gs_fill(uint32_t seed)          // the 4 MB: noise, with smooth parts
{
    static uint64_t image[1024 * 1024 / 2];
    Random r(seed);
    for (int k = 0; k < 1024 * 1024 / 2; k++)
        image[k] = k & 4096 ? together({r.bits(), (uint64_t)r.bits() << 32}) : ends(k * 0x01010101u, k * 0x02010103u);
    gs_write(0x50, (uint64_t)16 << 48);
    gs_write(0x51, 0);
    gs_write(0x52, ends(1024, 1024));
    gs_write(0x53, 0);
    gs_image(image, 1024 * 1024 / 2);
}
static uint32_t gs_sum(uint32_t bp, int psm, int w, int h)      // of a part of memory
{
    static uint32_t out[256 * 256];
    memset(out, 0, sizeof out);
    gs_write(0x50, bp | (uint64_t)4 << 16 | (uint64_t)psm << 24);
    gs_write(0x51, 0);
    gs_write(0x52, ends((uint32_t)w, (uint32_t)h));
    gs_write(0x53, 1);
    gs_read_image(out, sizeof out);
    uint32_t sum = 2166136261u;
    for (uint32_t v : out)
        sum = (sum ^ v) * 16777619;
    return sum;
}

struct Look {               // what a group of draws changes
    int texture;            // PSM, -1: none
    int frame, depth;
    int prim;               // 1 line, 3 triangle, 6 sprite
    bool filter, st, slow, wild;
};

// Draws of one kind, everything else at random. After each, a checksum of the
// frame and the depth.
static void draws(const char *name, const Look &look, int count)
{
    group("gs", name);
    gs_reset();
    gs_fill(77);
    for (int n = 0; n < count; n++) {
        Random r((uint32_t)(700000 + n));
        const uint32_t frame = 0, depth = 0x40, texture = 0x2000 + 0x100 * r.below(16), palette = 0x3800 + r.below(64);
        const int size = look.wild ? 3 + (int)r.below(8) : 5 + (int)r.below(3);
        gs_write(0x4C, together({frame >> 5, (uint64_t)4 << 16, (uint64_t)look.frame << 24,
                           r.below(4) ? 0 : (uint64_t)r.bits() << 32}));
        gs_write(0x4E, depth | (uint64_t)(look.depth & 15) << 24 | (uint64_t)(r.below(4) == 0) << 32);
        gs_write(0x40, 3 | (uint64_t)250 << 16 | (uint64_t)2 << 32 | (uint64_t)125 << 48);
        gs_write(0x18, ends(1024 * 16, 1024 * 16));
        gs_write(0x3B, together({r.below(256), (uint64_t)r.below(2) << 15, (uint64_t)r.below(256) << 32}));
        gs_write(0x3D, r.bits() & 0xFFFFFF);
        gs_write(0x42, together({r.below(256), (uint64_t)r.below(256) << 32}));
        gs_write(0x46, look.slow ? r.below(2) : 1);
        gs_write(0x49, look.slow ? r.below(2) : 0);
        gs_write(0x4A, r.below(4) == 0);
        const uint64_t alpha = together({r.below(2), r.below(8) << 1, r.below(256) << 4, r.below(4) << 12});
        const uint32_t dest = r.below(16), depths = r.below(16) ? 1 + r.below(3) : 0;
        gs_write(0x47, (alpha & 1 ? alpha : 0) | (dest < 4 ? 1 << 14 | (dest & 1) << 15 : 0) | 1 << 16 | depths << 17);
        if (look.texture >= 0) {
            static const int cpsm[4] = {CT32, CT32, CT16, CT16S};
            gs_write(0x34, (texture + 0x40) | 4 << 14 | (uint64_t)(texture + 0x50) << 20 | (uint64_t)2 << 34 |
                               (uint64_t)(texture + 0x60) << 40 | (uint64_t)2 << 54);
            const uint64_t filter = together({r.below(2) << 5, r.below(6) << 6});
            gs_write(0x14, together({r.below(2), r.below(4) << 2, look.filter ? filter : 0, r.below(4) << 19,
                                     (uint64_t)r.below(4096) << 32}));
            gs_write(0x08, together({r.below(4), r.below(4) << 2, r.below(64) << 4, (uint64_t)r.below(1024) << 14,
                           (uint64_t)r.below(64) << 24, (uint64_t)r.below(1024) << 34}));
            gs_write(0x06, together({texture, 4 << 14, (uint64_t)look.texture << 20, (uint64_t)size << 26,
                           (uint64_t)(look.wild ? 3 + r.below(8) : 5 + r.below(3)) << 30, (uint64_t)r.below(2) << 34,
                           (uint64_t)r.below(4) << 35, (uint64_t)palette << 37, (uint64_t)cpsm[r.below(4)] << 51,
                           (uint64_t)(look.texture == T8 || look.texture == T8H ? 0 : r.below(16)) << 56,
                           (uint64_t)1 << 61}));
        }
        gs_write(0x00, together({(uint32_t)look.prim, r.below(2) << 3, look.texture >= 0 ? 0x10u : 0, r.below(2) << 5,
                           r.below(2) << 6, look.st ? 0 : 0x100u}));
        const uint32_t flat = look.wild && r.below(3) == 0 ? kAwkward[r.below(kAwkwards)] : 0;
        const int corners = look.prim == 6 || look.prim == 1 ? 2 : 3;
        for (int k = 0; k < corners; k++) {
            Four st;
            uint32_t q = 0x3F800000;
            if (look.st) {
                st.u[0] = r.usual(124, 5);
                st.u[1] = r.usual(124, 5);
                q = r.usual(122, 8) & 0x7FFFFFFF;
                if (look.wild) {
                    st.u[0] = r.number();
                    st.u[1] = r.number();
                    q = r.number();
                    if (flat)                   // one that stays what it is across the primitive
                        q = flat;
                }
                gs_write(0x02, ends(st.u[0], st.u[1]));
            } else {
                gs_write(0x03, together({r.below(16384), r.below(16384) << 16}));
            }
            gs_write(0x01, ends(r.bits(), q));
            const uint32_t x = 1024 * 16 + r.below(260 * 16), y = 1024 * 16 + r.below(130 * 16);
            if (r.below(2)) {
                gs_write(0x0A, (uint64_t)r.below(256) << 56);
                gs_write(0x05, ends(x | y << 16, look.depth == Z32 ? r.bits() : r.bits() >> 8));
            } else {
                gs_write(0x04, together({x | y << 16, (uint64_t)(r.bits() >> 8) << 32, (uint64_t)r.below(256) << 56}));
            }
        }
        row();
        value(gs_sum(frame, look.frame & 0xF ? CT16 == look.frame || CT16S == look.frame ? look.frame : CT32 : CT32, 256, 128));
        value(gs_sum(depth * 32, look.depth, 256, 128));
    }
    row();
    value((uint32_t)gs_pixels_drawn());
}

static void test_gs()
{
#ifdef __vita__
    // A Vita starts every thread with denormals flushed, and the draws of any bits at all
    // have some. The threads that draw see to it themselves.
    __builtin_arm_set_fpscr(0);
#endif
    static const struct { const char *name; Look look; } kinds[] = {
        {"plain", {-1, CT32, Z24, 3, false, false, false, false}},
        {"plain16", {-1, CT16, Z16, 3, false, false, false, false}},
        {"plain16S", {-1, CT16S, Z16S, 6, false, false, false, false}},
        {"plain24", {-1, CT24, Z32, 3, false, false, false, false}},
        {"line", {-1, CT32, Z24, 1, false, false, false, false}},
        {"T8", {T8, CT32, Z24, 6, false, false, false, false}},
        {"T8.filter", {T8, CT32, Z24, 3, true, true, false, false}},
        {"T8.uv", {T8, CT32, Z16, 3, true, false, false, false}},
        {"T4.filter", {T4, CT32, Z24, 3, true, true, false, false}},
        {"T4", {T4, CT16, Z16S, 6, false, true, false, false}},
        {"CT32.filter", {CT32, CT32, Z32, 3, true, true, false, false}},
        {"CT24", {CT24, CT32, Z24, 6, true, false, false, false}},
        {"CT16", {CT16, CT16S, Z16, 3, true, true, false, false}},
        {"CT16S", {CT16S, CT24, Z24, 6, true, true, false, false}},
        {"T8H", {T8H, CT32, Z24, 3, true, true, false, false}},
        {"T4HL", {T4HL, CT32, Z24, 6, true, false, false, false}},
        {"T4HH", {T4HH, CT32, Z24, 3, false, true, false, false}},
        {"Z32", {Z32, CT32, Z24, 6, false, false, false, false}},
        {"Z16", {Z16, CT32, Z24, 6, false, false, false, false}},
        // One pixel at a time: PABE, no COLCLAMP, lines with a texture.
        {"slow", {-1, CT32, Z24, 3, false, false, true, false}},
        {"slow.T8", {T8, CT32, Z24, 3, true, true, true, false}},
        {"slow.CT32", {CT32, CT16, Z16, 6, true, true, true, false}},
        {"line.T8", {T8, CT32, Z24, 1, true, true, false, false}},
        // Any bits at all in S, T and Q.
        {"wild", {CT32, CT32, Z24, 3, true, true, false, true}},
        {"wild.sprite", {T8, CT32, Z24, 6, true, true, false, true}},
        {"wild.slow", {T4, CT32, Z24, 3, true, true, true, true}},
    };
    for (const auto &k : kinds)
        draws(k.name, k.look, k.look.wild ? 400 : 60);
    // Transfers inside memory, from each format to itself.
    static const int formats[] = {CT32, CT24, CT16, CT16S, T8, T4, T8H, T4HL, T4HH, Z32, Z24, Z16, Z16S};
    group("gs", "copy");
    gs_reset();
    gs_fill(78);
    for (int psm : formats) {
        gs_write(0x50, 0x1000 | (uint64_t)4 << 16 | (uint64_t)psm << 24 | (uint64_t)0 << 32 | (uint64_t)4 << 48 | (uint64_t)psm << 56);
        gs_write(0x51, 3 | 5 << 16 | (uint64_t)9 << 32 | (uint64_t)2 << 48);
        gs_write(0x52, ends(100, 50));
        gs_write(0x53, 2);
        row();
        value(gs_sum(0, CT32, 256, 128));
    }
}

// ------------------------------------------------------------ the C library's functions
// Those that the game's own C++ calls. They are the system's, not ours.

static void test_libm()
{
    static const struct { const char *name; float (*one)(float); float (*two)(float, float); int least; } functions[] = {
        {"sinf", sinf, nullptr, 110}, {"cosf", cosf, nullptr, 110}, {"tanf", tanf, nullptr, 110}, {"asinf", asinf, nullptr, 100},
        {"acosf", acosf, nullptr, 100}, {"atanf", atanf, nullptr, 110}, {"expf", expf, nullptr, 110}, {"sqrtf", sqrtf, nullptr, 110},
        {"log2f", log2f, nullptr, 110}, {"atan2f", nullptr, atan2f, 110}, {"powf", nullptr, powf, 115}, {"fmodf", nullptr, fmodf, 110}};
    for (const auto &f : functions) {
        group("libm", f.name);
        Random r(80);
        for (int n = 0; n < 4000; n++) {
            Four a, o;
            a.u[0] = r.usual((uint32_t)f.least, 26);
            a.u[1] = r.usual((uint32_t)f.least, 26);
            if (f.one == log2f || f.two == powf)
                a.f[0] = fabsf(a.f[0]);
            o.f[0] = f.one ? f.one(a.f[0]) : f.two(a.f[0], a.f[1]);
            if (o.f[0] != o.f[0])
                o.u[0] = 0x7FC00000;    // a NaN's sign is the processor's
            row();
            value(o.u[0]);
        }
    }
}

// The PS2's own, for the game's code (src/sdk/ps2math.c): the same everywhere.
extern "C" {
float ror_asinf(float x);
float ror_acosf(float x);
float ror_atanf(float x);
float ror_atan2f(float y, float x);
float ror_tanf(float x);
}
static void test_ps2_math()
{
    static const struct { const char *name; float (*one)(float); float (*two)(float, float); float most; } functions[] = {
        {"asinf", ror_asinf, nullptr, 1}, {"acosf", ror_acosf, nullptr, 1}, {"atanf", ror_atanf, nullptr, 40},
        {"tanf", ror_tanf, nullptr, 40}, {"atan2f", nullptr, ror_atan2f, 2000}};
    static const float ends[] = {0, -0.0f, 1, -1, 0.5f, -0.5f, 1.0000001f, -1.0000001f, 1.5f, 1e-30f, -1e-30f, 1e30f, -1e30f, 1.5707964f, 3.1415927f, -3.1415927f};
    for (const auto &f : functions) {
        group("ps2math", f.name);
        Random r(81);
        for (int n = 0; n < 6000; n++) {
            Four a, o;
            for (int k = 0; k < 2; k++)     // the ends, any size, then the sizes a game has
                a.f[k] = n < 256 ? ends[k ? n / 16 : n % 16] : n < 2000 ? r.usual(100, 40) : ((float)r.below(1 << 24) / (1 << 23) - 1) * f.most;
            o.f[0] = f.one ? f.one(a.f[0]) : f.two(a.f[0], a.f[1]);
            row();
            value(o.u[0]);
        }
    }
}

static const struct { const char *name; void (*test)(); } kTests[] = {
    {"simd", test_simd}, {"vu", test_vu}, {"ee", test_ee}, {"vif", test_unpack}, {"gif", test_gif}, {"vu1", test_vu1_routines}, {"skin", test_skin}, {"film", test_film}, {"gs", test_gs}, {"libm", test_libm}, {"ps2math", test_ps2_math}};

#ifdef __vita__
int main()
{
    scePowerSetArmClockFrequency(444);
    mkdir("ux0:data", 0777);
    mkdir("ux0:data/ruleofrose", 0777);
    g_report = fopen("ux0:data/ruleofrose/arith.txt", "w");
    if (!g_report)
        g_report = stderr;
    tell("made %s %s", __DATE__, __TIME__);
    unsigned thread = 0;
    std::thread([&thread] { thread = __builtin_arm_get_fpscr(); }).join();
    tell("fpscr at the start: %08X, in a new thread %08X", (unsigned)__builtin_arm_get_fpscr(), thread);
    {
        FloatMode mode;
        const volatile float one = 1, little = 1e-7f;       // 1.0000001 to the nearest
        const bool here = one + little == 1;
        sceKernelDelayThread(100);
        sceKernelGetProcessTimeWide();
        const bool after = one + little == 1;
        tell("towards zero: %s, after a call of the system: %s", here ? "yes" : "NO", after ? "yes" : "NO");
    }
    if (FILE *f = fopen("app0:arith.sums", "r")) {
        char line[160];
        while (fgets(line, sizeof line, f)) {
            line[strcspn(line, "\r\n")] = 0;
            if (line[0])
                g_wanted.push_back(line);
        }
        fclose(f);
    }
    g_sums = true;
    for (const auto &t : kTests) {
        const uint64_t from = sceKernelGetProcessTimeWide();
        const size_t right = g_right, wrong = g_wrong;
        tell("%s ...", t.name);         // the last line, if it stops here
        t.test();
        close_group();
        g_name[0] = 0;
        tell("%s: %u right, %u not, %u ms", t.name, (unsigned)(g_right - right), (unsigned)(g_wrong - wrong), (unsigned)((sceKernelGetProcessTimeWide() - from) / 1000));
    }
    if (g_told)
        tell("the vector units' two ways differed %d times", g_told);
    const bool all = !g_wrong && !g_told && g_right && g_right == g_wanted.size();
    if (all)
        tell("all: right, %u groups", (unsigned)g_right);
    else
        tell("all: %u of %u groups right", (unsigned)g_right, (unsigned)g_wanted.size());
    fclose(g_report);
    screen(all ? kGreen : kRed, 0, 0);
    // To be seen: until a button is pressed, or for two minutes.
    for (int k = 0; k < 1200; k++) {
        SceCtrlData pad = {};
        sceCtrlPeekBufferPositive(0, &pad, 1);
        if (k > 10 && pad.buttons & 0xFFFF)
            break;
        sceKernelDelayThread(100000);
    }
    sceKernelExitProcess(all ? 0 : 1);
}
#else
int main(int argc, char **argv)
{
    const char *only = nullptr;
    for (int k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "--sums"))
            g_sums = true;
        else
            only = argv[k];         // simd, vu, ee, vif, gs, libm or ps2math
    }
    for (const auto &t : kTests)
        if (!only || !strcmp(only, t.name))
            t.test();
    close_group();
    if (g_told)
        fprintf(stderr, "arith: run() and run_plain() disagree\n");
    return g_told ? 1 : 0;
}
#endif
