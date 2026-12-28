// The PS2's memory at any place (-DROR_GUEST_AT): each kind of address in the
// game's data, corrected on loading. The ELF is made up here, so this needs no
// disc: a few tables, texts, a vtable, callbacks, a switch, a model's block, and
// some MIPS code for the bridge, at the addresses the real one has such things.
//
//   cmake --build build/port --target guest && build/port/guest
//
// It runs in every build, moved or not, and what it asks is the same but where
// a line says otherwise. One line per thing asked; exit code 1 if one is wrong.
#include "enhance.h"
#include "../src/host/runtime.h"
#include "../src/host/stub_runtime.h"
#include "target.h"

#include "guest.h"

#include <stdarg.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

RorEnhance g_enhance;

namespace ror {
Options g_opt;
volatile bool g_paused;
static std::string g_log;
void log(const char *fmt, ...)
{
    char line[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    g_log += line;
    g_log += '\n';
}
void finish(int code, const char *why)
{
    printf("%sfinish(%d): %s\n", g_log.c_str(), code, why);
    fflush(stdout);
    _Exit(1);
}
void last_stubs(char *out, size_t) { *out = 0; }
VfsDisc::VfsDisc() : m_iso(nullptr) {}
VfsDisc::~VfsDisc() {}
bool VfsDisc::open(const std::string &, std::string &) { return false; }
bool VfsDisc::whole(const std::string &, std::vector<uint8_t> &) { return false; }
}

using namespace ror;

// ------------------------------------------------------------ our side

struct Thing;
struct Animal {                     // as the PC's compiler lays it out
    int m_legs;
    virtual ~Animal() {}
    virtual int legs() { return -1; }
    virtual int legsAnd(int n) { return -n; }
};

static int g_destroyed, g_missing;
extern "C" {
int host_add(int a, int b) { return a + b; }
int host_triple(int a) { return 3 * a; }
int host_legs(Animal *a) { return a->m_legs; }
int host_legs_and(Animal *a, int n) { return a->m_legs + n; }
void host_destroy(Animal *) { g_destroyed += 1; }
void host_destroy_delete(Animal *) { g_destroyed += 100; }
int host_in_library(int) { return -1000; }      // our C++ for a function that the bridge also has

void ror_missing_virtual(const char *, int) { g_missing++; }
void *sceDmaGetChan(int) { return nullptr; }
void sceDmaSend(void *, void *) {}
int sceDmaSync(void *, int, int) { return 0; }
int sceGsSyncPath(int, unsigned short) { return 0; }
}

// Where the made-up ELF has things. The code is where the game's and i3d's are.
enum : uint32_t {
    ADD = 0x00110000, TRIPLE = 0x00110040, LEGS = 0x00110080, LEGS_AND = 0x001100C0, DESTROY = 0x00110100,
    NOBODY = 0x00120000,            // a function of the PS2 that we do not have
    LIB_TEXT = 0x0021A000, LIB_PLACE = 0x0021A040, LIB_CALLBACK = 0x0021A080, LIB_CALL = 0x0021A0C0,
    LIB_UNCACHED = 0x0021A100, LIB_NUMBER = 0x0021A140, LIB_SWITCH = 0x0021A180, LIB_OURS = 0x0021A200,
    LIB_STORE = 0x0021A240, LIB_NESTED = 0x0021A280, LIB_SHIFTED = 0x0021A2C0, LIB_TAG = 0x0021A300,
    LIB_PAD = 0x0021A340, LIB_PAD_DMA = 0x0021A380, LIB_REGISTERS = 0x0021A3C0,

    TEXTS = 0x00296000,             // const char *[4]
    TABLES = 0x00296020,            // pointers to tables
    CALLBACKS = 0x00296040,         // functions
    CASES = 0x00296060,             // a switch's table, for LIB_SWITCH
    METHODS = 0x00296080,           // pointers to member functions
    MOTIONS = 0x002960A0,           // numbers that look like one
    NUMBERS = 0x002960C0,           // a number that looks like an address, not in the list; a float that is
    SLOT = 0x002960E0,              // filled as the program runs
    VTABLE = 0x002D9FF8,            // the last digits of its half are above 0x8000: `lui` has one more
    WORDS = 0x002F0000,             // the texts themselves
    VERTICES = 0x00400000,          // .bss: a model's block, as if read from the disc
};

extern "C" {
#define F(at, fn) {at, (void (*)(void))fn}
const struct ror_guest_function ror_guest_functions[] = {
    F(ADD, host_add), F(TRIPLE, host_triple), F(LEGS, host_legs), F(LEGS_AND, host_legs_and),
    F(LIB_OURS, host_in_library), {0xFFFFFFFFu, 0}};
const int ror_guest_function_count = 5;
const struct ror_guest_name ror_guest_names[] = {{ADD, "add"}, {TRIPLE, "triple"}, {NOBODY, "nobody"}, {0xFFFFFFFFu, 0}};
const int ror_guest_name_count = 3;
const void *g_slots[64];
const struct ror_guest_vtable ror_guest_vtables[] = {{VTABLE, g_slots}, {0xFFFFFFFFu, 0}};
const int ror_guest_vtable_count = 1;
const struct ror_guest_destructor ror_guest_destructors[] = {
    {DESTROY, (const void *)host_destroy, (const void *)host_destroy_delete}, {0xFFFFFFFFu, 0, 0}};
const int ror_guest_destructor_count = 1;
unsigned int ror_stub_calls[1];

// What port/data's lists say of the real one.
const unsigned int ror_guest_data_pointers[] = {TEXTS, TEXTS + 4, TEXTS + 8, TEXTS + 12, TABLES, TABLES + 4, NUMBERS + 4};
const int ror_guest_data_pointer_count = 7;
const unsigned int ror_guest_code_pointers[] = {
    CALLBACKS, CALLBACKS + 4, CALLBACKS + 8, CASES, CASES + 4, METHODS + 4, METHODS + 12, VTABLE + 12, VTABLE + 20,
    VTABLE + 28, VTABLE + 36};
const int ror_guest_code_pointer_count = 11;

// A name of the game's data, as gen_link.py gives it to the linker.
extern const char *const D_00296000[];
}

// ------------------------------------------------------------ the ELF

static std::vector<uint8_t> g_text(0x00295F00 - 0x00100000), g_data(0x00307FFC - 0x00295F00);

static void put(uint32_t at, uint32_t v)
{
    uint8_t *p = at < 0x00295F00 ? &g_text[at - 0x00100000] : &g_data[at - 0x00295F00];
    for (int k = 0; k < 4; k++)
        p[k] = (uint8_t)(v >> 8 * k);
}

static void words(uint32_t at, std::initializer_list<uint32_t> list)
{
    for (uint32_t v : list) {
        put(at, v);
        at += 4;
    }
}

static void text(uint32_t at, const char *s) { memcpy(&g_data[at - 0x00295F00], s, strlen(s) + 1); }

enum { ZERO, AT, V0, V1, A0, A1, A2, T0 = 8, T1, SP = 29, RA = 31 };
static uint32_t rrr(int op, int d, int s, int t, int sa = 0) { return (uint32_t)(s << 21 | t << 16 | d << 11 | sa << 6 | op); }
static uint32_t imm(uint32_t op, int t, int s, uint32_t v) { return op << 26 | (uint32_t)(s << 21 | t << 16) | (v & 0xFFFF); }
static uint32_t lui(int t, uint32_t v) { return imm(0x0F, t, 0, v); }
static uint32_t addiu(int t, int s, uint32_t v) { return imm(0x09, t, s, v); }
static uint32_t ori(int t, int s, uint32_t v) { return imm(0x0D, t, s, v); }
static uint32_t lw(int t, uint32_t off, int s) { return imm(0x23, t, s, off); }
static uint32_t sw(int t, uint32_t off, int s) { return imm(0x2B, t, s, off); }
static uint32_t sd(int t, uint32_t off, int s) { return imm(0x3F, t, s, off); }
static uint32_t ld(int t, uint32_t off, int s) { return imm(0x37, t, s, off); }
static uint32_t jal(uint32_t to) { return 3u << 26 | to >> 2; }
static uint32_t addu(int d, int s, int t) { return rrr(0x21, d, s, t); }
static uint32_t or_(int d, int s, int t) { return rrr(0x25, d, s, t); }
static uint32_t sll(int d, int t, int sa) { return rrr(0x00, d, 0, t, sa); }
static uint32_t srl(int d, int t, int sa) { return rrr(0x02, d, 0, t, sa); }
static uint32_t jr(int s) { return rrr(0x08, 0, s, 0); }
static uint32_t jalr(int s) { return rrr(0x09, RA, s, 0); }
static const uint32_t NOP = 0;
static uint32_t hi(uint32_t a) { return (a + 0x8000) >> 16; }       // as the assembler splits an address

static void make_elf(const char *path)
{
    text(WORDS, "zero");
    text(WORDS + 0x10, "one");
    text(WORDS + 0x8010, "far");
    words(TEXTS, {WORDS, WORDS + 0x10, 0, WORDS + 0x8010});
    words(TABLES, {TEXTS, TABLES});
    words(CALLBACKS, {ADD, NOBODY, LIB_OURS});
    words(CASES, {LIB_SWITCH + 0x20, LIB_SWITCH + 0x28});
    words(METHODS, {0xFFFF0000, LEGS, 0xFFFF0000, NOBODY});
    words(MOTIONS, {0xFFFF0000, 0x00210000, 0xFFFF0000, TEXTS});    // "no motion", "next state 33"
    words(NUMBERS, {0x00296000, 0x3F800000});
    words(VTABLE, {0, 0, 0, DESTROY, 0, LEGS, 0, LEGS_AND, 0, NOBODY, 0, 0});

    // return TEXTS[a0];  the index comes between the two halves of the address
    words(LIB_TEXT, {sll(A0, A0, 2), lui(AT, hi(TEXTS)), addu(AT, AT, A0), lw(V0, TEXTS, AT), jr(RA), NOP});
    // return &VTABLE[a0]:  a whole address, whose upper half is one more
    words(LIB_PLACE, {lui(V0, hi(VTABLE)), addiu(V0, V0, VTABLE), jr(RA), addu(V0, V0, A0)});
    // return add;
    words(LIB_CALLBACK, {lui(V0, hi(ADD)), jr(RA), addiu(V0, V0, ADD)});
    // return a0(a1) + 1;
    words(LIB_CALL, {addiu(SP, SP, (uint32_t)-16), sd(RA, 0, SP), addu(V1, A0, ZERO), jalr(V1), addu(A0, A1, ZERO),
                     addiu(V0, V0, 1), ld(RA, 0, SP), jr(RA), addiu(SP, SP, 16)});
    // return a0 | 0x20000000;
    words(LIB_UNCACHED, {lui(V1, 0x2000), jr(RA), or_(V0, A0, V1)});
    // return a0 << 4 >> 4 | 0x30000000;
    words(LIB_SHIFTED, {sll(A0, A0, 4), srl(A0, A0, 4), lui(V1, 0x3000), jr(RA), or_(V0, A0, V1)});
    // return 0x00296000;  a number, not a place
    words(LIB_NUMBER, {lui(V0, 0x0029), jr(RA), ori(V0, V0, 0x6000)});
    // switch (a0) { case 0: return 10; case 1: return 11; }
    words(LIB_SWITCH, {sll(A0, A0, 2), lui(V0, hi(CASES)), addu(V0, V0, A0), lw(V0, CASES, V0), jr(V0), NOP, NOP, NOP,
                       jr(RA), addiu(V0, ZERO, 10), jr(RA), addiu(V0, ZERO, 11)});
    // return a0 + 7;  our C++ has it too, and gives something else
    words(LIB_OURS, {jr(RA), addiu(V0, A0, 7)});
    // SLOT = add; *a0 = TEXTS;
    words(LIB_STORE, {lui(V0, hi(ADD)), addiu(V0, V0, ADD), lui(AT, hi(SLOT)), sw(V0, SLOT, AT), lui(V1, hi(TEXTS)),
                      addiu(V1, V1, TEXTS), jr(RA), sw(V1, 0, A0)});
    // return ours(a0) + triple(a0);
    words(LIB_NESTED, {addiu(SP, SP, (uint32_t)-32), sd(RA, 0, SP), sd(A0, 8, SP), jal(LIB_OURS), NOP, sd(V0, 16, SP),
                       jal(TRIPLE), ld(A0, 8, SP), ld(V1, 16, SP), ld(RA, 0, SP), addu(V0, V0, V1), jr(RA),
                       addiu(SP, SP, 32)});
    // a DMA tag: return (long)a0 << 32 | 0x30000000 | 5;  its lower half is no pointer
    words(LIB_TAG, {rrr(0x3C, A0, 0, A0, 0), lui(V1, 0x3000), or_(V0, A0, V1), jr(RA), ori(V0, V0, 5)});

    // *(int *)(0x70000010 + a0) = a1; return *(int *)0x70000010;
    words(LIB_PAD, {lui(V1, 0x7000), addu(AT, V1, A0), sw(A1, 0x10, AT), jr(RA), lw(V0, 0x10, V1)});
    // 16 bytes from a1 to a2 in the scratchpad, by its DMA channel: a0, or 0x1000D400 if that is 0
    words(LIB_PAD_DMA, {imm(5, ZERO, A0, 3), NOP, lui(A0, 0x1001), addiu(A0, A0, 0xD400), sw(A1, 0x10, A0),
                        addiu(V0, ZERO, 1), sw(V0, 0x20, A0), sw(A2, 0x80, A0),
                        addiu(V0, ZERO, 0x100), sw(V0, 0, A0), jr(RA), lw(V0, 0, A0)});
    // *T0_MODE = a0; return *T0_COUNT;
    words(LIB_REGISTERS, {lui(V1, 0x1000), sw(A0, 0x10, V1), jr(RA), lw(V0, 0, V1)});

    std::vector<uint8_t> elf(0x1000);
    auto word = [&elf](size_t at, uint32_t v) { memcpy(&elf[at], &v, 4); };
    auto half = [&elf](size_t at, uint16_t v) { memcpy(&elf[at], &v, 2); };
    memcpy(&elf[0], "\x7f" "ELF\x01\x01\x01", 7);
    half(16, 2);
    half(18, 8);
    word(28, 52);
    half(42, 32);
    half(44, 2);
    const uint32_t head[2][8] = {
        {1, 0x1000, 0x00100000, 0x00100000, (uint32_t)g_text.size(), (uint32_t)g_text.size(), 5, 0x1000},
        {1, 0x1000 + (uint32_t)g_text.size(), 0x00295F00, 0x00295F00, (uint32_t)g_data.size(), 0x00828E94 - 0x00295F00, 6, 0x1000}};
    memcpy(&elf[52], head, sizeof head);
    elf.insert(elf.end(), g_text.begin(), g_text.end());
    elf.insert(elf.end(), g_data.begin(), g_data.end());
    FILE *f = fopen(path, "wb");
    if (!f || fwrite(elf.data(), 1, elf.size(), f) != elf.size() || fclose(f)) {
        printf("cannot write %s\n", path);
        exit(1);
    }
}

// ------------------------------------------------------------ the questions

static int g_wrong;

static void ask(const char *what, uint32_t got, uint32_t want)
{
    if (got == want) {
        printf("ok     %s\n", what);
    } else {
        printf("WRONG  %s: %08X, not %08X\n", what, got, want);
        g_wrong++;
    }
}
static void ask(const char *what, bool good) { ask(what, good, 1); }

template <class T> static uint32_t num(T *p) { return (uint32_t)(uintptr_t)p; }
static uint32_t &at(uint32_t ps2) { return *(uint32_t *)guest_at(ps2); }
static uint32_t bridge(uint32_t fn, uint32_t a = 0, uint32_t b = 0)
{
    const unsigned int args[2] = {a, b};
    return (uint32_t)ror_ee_call(0, fn, "iii", args);
}

static void ask_pointers()
{
    const char *const *texts = (const char *const *)guest_at(TEXTS);
    ask("a name of the data is a place in it", num(D_00296000), num(texts));
    ask("table of texts", !strcmp(D_00296000[0], "zero") && !strcmp(D_00296000[1], "one") && !strcmp(D_00296000[3], "far"));
    ask("a null pointer stays one", num(D_00296000[2]), 0);
    ask("a table of tables", at(TABLES), num(guest_at(TEXTS)));
    ask("a pointer to itself", at(TABLES + 4), num(guest_at(TABLES)));
    ask("a number that looks like an address stays", at(NUMBERS), 0x00296000);
    ask("a number that the list calls a pointer stays", at(NUMBERS + 4), 0x3F800000);
    if (GUEST_MOVED)
        ask("... and the log says so", g_log.find("002960C4 holds 3F800000") != std::string::npos);
    typedef int (*Two)(int, int);
    ask("a callback", ((Two)(uintptr_t)at(CALLBACKS))(2, 3), 5);
    if (GUEST_MOVED)
        ask("... is our function itself", at(CALLBACKS), num((void *)host_add));
    ask("a callback that we do not have keeps its name", at(CALLBACKS + 4), NOBODY);
}

static void ask_methods()
{
    ask("a pointer to a member function: no distance", at(METHODS + 4), 0);
    Animal cat;
    *(const void ***)&cat = g_slots;
    cat.m_legs = 4;
    int (Animal::*get)();
    static_assert(sizeof get == 8, "a pointer to a member function");
    memcpy(&get, guest_at(METHODS), 8);
    ask("... which calls ours", (cat.*get)(), 4);
    ask("... that we do not have: as it is", at(METHODS + 8) == 0xFFFF0000 && at(METHODS + 12) == NOBODY);
    ask("numbers that look like one stay", at(MOTIONS + 4) == 0x00210000 && at(MOTIONS + 12) == TEXTS);
    // Through a pointer that the compiler cannot see through.
    Animal *volatile hidden = &cat;
    Animal *a = hidden;
    ask("a virtual function", a->legs(), 4);
    ask("... with an argument", a->legsAnd(10), 14);
    ask("a destructor's two slots", g_slots[0] == (void *)host_destroy && g_slots[1] == (void *)host_destroy_delete);
    ask("a slot that we do not have keeps its name", num(g_slots[4]), NOBODY);
    ((void (*)())g_slots[5])();
    ask("past the table's end", g_missing, 1);
}

static void ask_bridge()
{
    ask("bridge: a text from a table, by index", num(guest_at(WORDS + 0x8010)), bridge(LIB_TEXT, 3));
    ask("bridge: the place of a table", bridge(LIB_PLACE, 8), num(guest_at(VTABLE + 8)));
    typedef int (*Two)(int, int);
    ask("bridge: a function's address, for our C++", ((Two)(uintptr_t)bridge(LIB_CALLBACK))(20, 3), 23);
    ask("bridge: calls a function of ours", bridge(LIB_CALL, num((void *)host_triple), 5), 16);
    ask("bridge: calls one of its own through our data", bridge(LIB_CALL, at(CALLBACKS + 8), 5), 13);
    const uint32_t data = num(guest_at(VERTICES));
    ask("bridge: a pointer made uncached is the plain one", bridge(LIB_UNCACHED, data), data);
    ask("bridge: ... after its top bits were shifted out", bridge(LIB_SHIFTED, data), data);
    ask("bridge: a number that looks like an address stays", bridge(LIB_NUMBER), 0x00296000);
    ask("bridge: a switch", bridge(LIB_SWITCH, 0) == 10 && bridge(LIB_SWITCH, 1) == 11);
    ask("bridge: calls among its own functions", bridge(LIB_NESTED, 6), 13 + 18);
    uint32_t out = 0;
    bridge(LIB_STORE, num(&out));
    ask("bridge: what it leaves in our memory", out, num(guest_at(TEXTS)));
    ask("bridge: ... and in the PS2's", ((Two)(uintptr_t)at(SLOT))(1, 1), 2);
    const unsigned int args[2] = {data, 0};
    const unsigned long long tag = ror_ee_call(0, LIB_TAG, "lii", args);
    ask("bridge: a DMA tag", (uint32_t)tag == 0x30000005 && (uint32_t)(tag >> 32) == data);
}

// The PS2's registers and its scratchpad, by the names the game's code has for
// them, by the bridge's addresses and by the runtime's: one place.
static void ask_hardware()
{
    volatile uint32_t *count = (volatile uint32_t *)EE_REGISTER(0x10000000);
    volatile uint32_t *mode = (volatile uint32_t *)EE_REGISTER(0x10000010);
    uint32_t *pad = (uint32_t *)SCRATCHPAD;
    ask("registers: the game's place is the runtime's", num(count) == num(hardware_at(0x10000000))
        && num((void *)GS_REGISTER(0x12000000)) == num(hardware_at(0x12000000)) && num(pad) == num(hardware_at(0x70000000)));
    ask("registers: there where the PS2 has them, or not", num(count) == 0x10000000 && num(pad) == 0x70000000, !GUEST_MOVED);
    if (GUEST_MOVED) {
        const std::string before = g_log;
        pad[0x4000 / 4 - 1] = 1;
        guest_check_scratchpad();
        ask("scratchpad: its last word is not past its end", g_log == before);
        pad[0x4000 / 4 + 2] = 5;
        guest_check_scratchpad();
        const std::string after = g_log;
        ask("scratchpad: a write past its end is told", after.find("00000005 at 70004008") != std::string::npos);
        guest_check_scratchpad();
        ask("... once", g_log == after);
        pad[0x4000 / 4 + 2] = 0;
    }
    *count = 1234;
    ask("bridge: a register", bridge(LIB_REGISTERS, 0x83) == 1234 && *mode == 0x83);
    pad[4] = 7;
    ask("bridge: the scratchpad", bridge(LIB_PAD, 0x3FE0, 99) == 7 && pad[0x3FF0 / 4] == 99);
    for (int k = 0; k < 2; k++) {           // by the PS2's addresses of the channel and the scratchpad, then by our pointers
        uint32_t *data = (uint32_t *)guest_at(VERTICES + 0x300 + 16 * k);
        for (uint32_t i = 0; i < 4; i++)
            data[i] = 0x1000 * (k + 1) + i;
        const unsigned int args[3] = {k ? num(hardware_at(0x1000D400)) : 0, num(data), k ? num(pad + 16) : 0x70000040};
        const uint32_t left = (uint32_t)ror_ee_call(0, LIB_PAD_DMA, "iiii", args);
        ask(k ? "bridge: ... by our pointers" : "bridge: DMA to the scratchpad", !left && !memcmp(pad + 16, data, 16));
    }
}

// A model as i3d reads it: distances that become pointers, then a chain of DMA
// tags whose addresses lost their top four bits (`<< 4 >> 4`).
static void ask_model()
{
    uint32_t *block = (uint32_t *)guest_at(VERTICES);
    block[0] = 0x40;            // the distance of the vertices
    block[1] = 0;               // none
    block[2] = 0xFFFFFFFF;      // none either
    for (int k = 0; k < 3; k++)
        block[k] = block[k] == 0xFFFFFFFF || !block[k] ? 0 : block[k] + num(block);
    ask("a model's distances become pointers", block[0] == num(guest_at(VERTICES + 0x40)) && !block[1] && !block[2]);

    float *v = (float *)(uintptr_t)block[0];
    for (int k = 0; k < 16; k++)
        v[k] = (float)(k + 1);
    alignas(16) static uint32_t ours[8] = {0x01000101, 0, 0, 0x6C010000 | 40, 0x11111111, 0x22222222, 0x33333333, 0x44444444};
    uint32_t *pad = (uint32_t *)hardware_at(0x70000100);
    const uint32_t unpack[4] = {0x01000101, 0, 0, 0x6C020000 | 16};     // STCYCL, two NOPs, UNPACK V4-32, two of them, to 16
    const uint32_t low = 0x0FFFFFFF, packet = num(guest_at(VERTICES + 0x100));
    uint32_t *p = (uint32_t *)guest_at(VERTICES + 0x100), *q = (uint32_t *)guest_at(VERTICES + 0x200);
    const uint32_t chain[] = {
        1 | 1u << 28, 0, 0, 0, unpack[0], unpack[1], unpack[2], unpack[3],      // cnt: the code
        2 | 3u << 28, block[0] & low, 0, 0,                                     // ref: the vertices, 28 bits
        2 | 3u << 28, num(ours), 0, 0,                                          // ref: our own data, whole
        2 | 3u << 28, 0x80000100, 0, 0,                                         // ref: the scratchpad
        2 | 3u << 28, 0x70000120, 0, 0,                                         // ref: the same, as a pointer
        2 | 3u << 28, num(pad + 16), 0, 0,                                      // ref: by the port's own pointer
        0 | 2u << 28, num(q) & low, 0, 0,                                       // next, 28 bits
    };
    memcpy(p, chain, sizeof chain);
    for (uint32_t k = 0; k < 3; k++) {
        memcpy(pad + 8 * k, unpack, 16);
        pad[8 * k + 3] = 0x6C010000 | (50 + k);
        memset(pad + 8 * k + 4, 0x55 + (int)k, 16);
    }
    const uint32_t end[] = {0 | 7u << 28, 0, 0, 0};
    memcpy(q, end, sizeof end);
    vif1_chain(packet & low);
    ask("DMA: vertices behind a 28-bit address", !memcmp(vu1_word(16), v, 32));
    ask("DMA: data of the program's", *vu1_word(40), 0x11111111);
    ask("DMA: the scratchpad", *vu1_word(50), 0x55555555);
    ask("DMA: ... by its address", *vu1_word(51), 0x56565656);
    ask("DMA: ... by our pointer", *vu1_word(52), 0x57575757);
    ask("DMA: a whole address of the memory", num(gif_guest(block[0])), block[0]);
    ask("DMA: its uncached views", num(gif_guest((block[0] & low) | 0x20000000)) == block[0]
        && num(gif_guest((block[0] & low) | 0x30000000)) == block[0]);
#ifdef ROR_GUEST_IN_PROGRAM
    // As on a PS Vita: the code and the data in two blocks, with other things between
    // them and other top bits.
    const Block real[2] = {g_own_blocks[0], g_own_blocks[1]};
    g_own_blocks[0] = {0x81000000, 0x00640000};
    g_own_blocks[1] = {0x92000000, 0x02800000};
    ask("two blocks: the code's", guest_whole(0x01000010), 0x81000010);
    ask("two blocks: the data's, by a view of the PS2's", guest_whole(0x327FFFFC), 0x927FFFFC);
    ask("two blocks: between them", guest_whole(0x01640000), 0x01640000);
    ask("two blocks: after them", guest_whole(0x04800000), 0x04800000);
    g_own_blocks[0] = real[0];
    g_own_blocks[1] = real[1];
#endif
}

// What a run says that gets where it must not: the case runs in a copy of the
// process, and the answer is all that the copy prints.
static std::string last_words(void (*wrong)())
{
    int ends[2];
    fflush(stdout);
    if (pipe(ends))
        return "";
    const pid_t child = fork();
    if (!child) {
        dup2(ends[1], 1);
        g_log.clear();
        crash_install();
        wrong();
        _Exit(0);
    }
    close(ends[1]);
    std::string said;
    char part[512];
    ssize_t n;
    while ((n = read(ends[0], part, sizeof part)) > 0)
        said.append(part, n);
    close(ends[0]);
    waitpid(child, nullptr, 0);
    return said;
}

static bool says(const std::string &said, const char *word)
{
    if (said.find(word) != std::string::npos)
        return true;
    printf("  no \"%s\" in:\n%s\n", word, said.c_str());
    return false;
}

static void ask_wrong_turns()
{
    ask("calling a function that we do not have: its name", says(last_words([] {
        ((void (*)())(uintptr_t)at(CALLBACKS + 4))();
    }), "PS2 code nobody+0x0"));
    ask("... through a vtable", says(last_words([] { ((void (*)(void *))(uintptr_t)num(g_slots[4]))(nullptr); }),
        "PS2 code nobody+0x0"));
    if (!GUEST_MOVED)
        return;
    ask("calling one of ours by its PS2 address: its name, and why", says(last_words([] {
        ((void (*)())(uintptr_t)TRIPLE)();
    }), "PS2 code triple+0x0: we have this function"));
    ask("calling into the memory itself: the same", says(last_words([] {
        ((void (*)())guest_at(NOBODY + 8))();
    }), "PS2 code nobody+0x8"));
    if (guest_distance())
        ask("reading at an address of the PS2", says(last_words([] {
            printf("%u", *(volatile uint32_t *)(uintptr_t)TEXTS);
        }), "address 00296000 (an address of the PS2's"));
    if (num(guest_at(TEXTS)) >> 28)
        ask("reading at one without its top four bits", says(last_words([] {
            printf("%u", *(volatile uint32_t *)(uintptr_t)(num(guest_at(VERTICES)) & 0x0FFFFFFF));
        }), "without its top four bits"));
    ask("reading the PS2's scratchpad", says(last_words([] {
        printf("%u", *(volatile uint32_t *)(uintptr_t)0x70000100);
    }), "address 70000100 (an address of the PS2's registers or scratchpad"));
    ask("writing a register of the PS2's", says(last_words([] {
        *(volatile uint32_t *)(uintptr_t)0x1000B410 = 1;
    }), "address 1000B410 (an address of the PS2's registers or scratchpad"));

    // The system's own list of this process's memory.
    FILE *f = fopen("/proc/self/maps", "r");
    char line[512], flags[8];
    unsigned long from, to;
    bool inside = false, both = false;
    while (f && fgets(line, sizeof line, f)) {
        if (sscanf(line, "%lx-%lx %7s", &from, &to, flags) != 3 || flags[2] != 'x')
            continue;
        inside |= from < num(guest_at(PS2_RAM)) + PS2_RAM_SIZE && num(guest_at(PS2_RAM)) < to;
        both |= flags[1] == 'w';
    }
    ask("nothing of the PS2's memory can run", f && !inside);
    ask("no memory at all can be both written and run", f && !both);
}

int main(int argc, char **argv)
{
    setvbuf(stdout, nullptr, _IONBF, 0);
    const std::string path = argc > 1 ? argv[1] : "guest-test.elf";
    make_elf(path.c_str());
    std::string err;
    g_opt.allow_bad_elf = true;
    if (!guest_reserve(err) || !guest_load_elf(path, err)) {
        printf("%s: %s\n", path.c_str(), err.c_str());
        return 1;
    }
    remove(path.c_str());
    // As main.cpp does.
    gfx_reset();
    ee_init();
    guest_vtables_install();
    guest_member_pointers_install();
    guest_pointers_install();
    if (!guest_code_install())
        return 1;
    printf("the PS2's 0x00100000 is at 0x%08X\n%s", num(guest_at(PS2_RAM)), g_log.c_str());
    ask_pointers();
    ask_methods();
    ask_bridge();
    ask_hardware();
    ask_model();
    ask_wrong_turns();
    printf(g_wrong ? "guest: %d WRONG\n" : "guest: OK\n", g_wrong);
    fflush(stdout);
    _Exit(g_wrong != 0);        // the drawing's threads still wait for work
}
