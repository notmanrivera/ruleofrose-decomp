// Guest memory: the game's code reads and writes its data at the addresses
// the PS2 executable links it to (D_XXXXXXXX are absolute symbols, see
// port/tools/gen_link.py), so the port reserves the PS2's RAM at the same
// addresses and copies the user's own ELF there. Everything here goes from an
// address of the PS2 to its place through guest_at (runtime.h). Nothing of the game is in
// the repository: without --elf the memory stays zero, which is enough to
// see how far init gets.
//
// Also there, zeroed: the hardware registers and memories the game's C
// code touches directly (timer and DMA registers, VU0 memory, the GS
// privileged registers, the scratchpad). Writes to them do nothing. They are
// mapped where the PS2 has them or, with ROR_GUEST_AT, are arrays of the
// program; hardware_at (runtime.h) knows which.
#include "runtime.h"
#include "sha1.h"
#include "stub_runtime.h"

#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#elif defined(__vita__)
#ifndef ROR_GUEST_IN_PROGRAM
#error "A Vita gives no memory at an address of our choice: -DROR_GUEST_AT=program"
#endif
#include <psp2/kernel/modulemgr.h>
#else
#include <errno.h>
#include <sys/mman.h>
#include <unistd.h>
#endif

namespace ror {

// The decomp's executable (README, tools/): SLUS_214.48, Rule of Rose (USA).
static const char kElfSha1[] = "f9abd6dc53070750dfcae3b44184fb9852e603fb";

struct Region {
    uint32_t start, size;
    const char *what;
};
static const Region kRegions[] = {
    {PS2_EE_REGISTERS, PS2_EE_REGISTERS_SIZE, "EE registers (timers, DMA, IPU, GIF/VIF)"},
    {PS2_VU_MEMORY, PS2_VU_MEMORY_SIZE, "VU0/VU1 memories"},
    {PS2_GS_REGISTERS, PS2_GS_REGISTERS_SIZE, "GS privileged registers"},
    {PS2_SCRATCHPAD, PS2_SCRATCHPAD_SIZE, "scratchpad"},
};
#ifdef ROR_GUEST_MOVED
// What follows the scratchpad stays zero (guest_check_scratchpad).
static const uint32_t kPastPad = 0x1000;
extern "C" {
alignas(0x1000) uint8_t ror_scratchpad[PS2_SCRATCHPAD_SIZE + kPastPad];
alignas(0x1000) uint8_t ror_ee_registers[PS2_EE_REGISTERS_SIZE];
alignas(0x1000) uint8_t ror_vu_memory[PS2_VU_MEMORY_SIZE];
alignas(0x1000) uint8_t ror_gs_registers[PS2_GS_REGISTERS_SIZE];
}
#endif
static bool g_reserved;

static bool map_fixed(uint32_t addr, uint32_t size, std::string &err)
{
#ifdef _WIN32
    void *p = VirtualAlloc((void *)(uintptr_t)addr, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (p != (void *)(uintptr_t)addr) {
        char buf[256];
        MEMORY_BASIC_INFORMATION mbi;
        VirtualQuery((void *)(uintptr_t)addr, &mbi, sizeof mbi);
        snprintf(buf, sizeof buf,
                 "VirtualAlloc(0x%08X, 0x%X) failed (error %lu); the range starts in a region of "
                 "state 0x%lX at 0x%p (something of the process is already there: see port/README.md)",
                 addr, size, GetLastError(), (unsigned long)mbi.State, mbi.AllocationBase);
        err = buf;
        return false;
    }
#elif defined(__vita__)
    char buf[96];
    snprintf(buf, sizeof buf, "0x%08X, 0x%X bytes: the system gives no memory at an address of our choice",
             (unsigned)addr, (unsigned)size);
    err = buf;
    return false;
#else
    int flags = MAP_PRIVATE | MAP_ANONYMOUS;
#ifdef MAP_FIXED_NOREPLACE
    flags |= MAP_FIXED_NOREPLACE;
#endif
    // Not executable, except the code guest_code_install writes (never with
    // ROR_GUEST_MOVED).
    void *p = mmap((void *)(uintptr_t)addr, size, PROT_READ | PROT_WRITE, flags, -1, 0);
    if (p != (void *)(uintptr_t)addr) {
        char buf[256];
        snprintf(buf, sizeof buf, "mmap(0x%08X, 0x%X) failed: %s", addr, size,
                 p == MAP_FAILED ? strerror(errno) : "the kernel placed it elsewhere");
        if (p != MAP_FAILED)
            munmap(p, size);
        err = buf;
        return false;
    }
#endif
    return true;
}

// Nothing may be placed here, so that a use shows.
static void close_range(uint8_t *at)
{
#ifdef _WIN32
    VirtualAlloc(at, PS2_RAM_SIZE, MEM_RESERVE, PAGE_NOACCESS);
#elif defined(__vita__)
    (void)at;
#else
    void *p = mmap(at, PS2_RAM_SIZE, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (p != at && p != MAP_FAILED)
        munmap(p, PS2_RAM_SIZE);
#endif
}

// The views of the RAM that are not cached on the PS2: our code and ee.cpp use
// only the first one. If the RAM was moved, also where the PS2 has it.
static void close_views()
{
    if (guest_distance()) {
        close_range((uint8_t *)(uintptr_t)PS2_RAM);
        return;
    }
    close_range(guest_at(PS2_RAM) + 0x20000000);
    close_range(guest_at(PS2_RAM) + 0x30000000);
}

#ifdef _WIN32
// The RAM is the program's own first section (tools/pe_script.py), after the
// page with its headers, which has to stay as it is: the PS2 has only code there.
static const uint32_t kHeaders = 0x1000;
__asm__(".section .guest,\"bw\"\n"
        ".globl _ror_guest_ram\n"
        "_ror_guest_ram: .space 0x5EFF000\n"
        ".text\n");
extern "C" uint8_t ror_guest_ram[];

static bool map_ram(std::string &err)
{
    if (ror_guest_ram == guest_at(PS2_RAM + kHeaders))
        return true;
    err = "the program is not at its address (see tools/pe_script.py)";
    return false;
}
#else
static const uint32_t kHeaders = 0;
#ifdef ROR_GUEST_IN_PROGRAM
extern "C" {
alignas(0x1000) uint8_t ror_guest_ram[PS2_RAM_SIZE];
}
#endif

#ifdef ROR_GUEST_MOVED
extern "C" char __executable_start[], _end[];      // the linker's: the program

// Whether two ranges have an address in common.
static bool meet(uint32_t a, uint32_t a_end, uint32_t b, uint32_t b_end) { return a < b_end && b < a_end; }

// Where the program lies: its code (with what is constant) and its data, or both in one.
static void program_blocks(Block at[2])
{
    const uint32_t first = (uint32_t)(uintptr_t)__executable_start, end = (uint32_t)(uintptr_t)_end;
    at[0] = {first, end - first};
    at[1] = {0, 0};
#ifdef __vita__
    SceKernelModuleInfo info = {};
    info.size = sizeof info;
    const SceUID self = sceKernelGetModuleIdByAddr((void *)&program_blocks);
    if (self >= 0 && sceKernelGetModuleInfo(self, &info) >= 0 && info.segments[0].memsz && info.segments[1].memsz)
        for (int k = 0; k < 2; k++)
            at[k] = {(uint32_t)(uintptr_t)info.segments[k].vaddr, info.segments[k].memsz};
    else
        log("the system does not say where the program is (%08X): taken as one block", (unsigned)self);
#endif
}
#ifdef ROR_GUEST_IN_PROGRAM
Block g_own_blocks[2];
#endif

// What guest_whole and the pointers' correction count on.
static bool place_is_good(std::string &err)
{
    const uint32_t first = (uint32_t)(uintptr_t)ror_guest_ram, last = first + PS2_RAM_SIZE - 1;
    Block program[2];
    program_blocks(program);
    const uint32_t mask = 0x0FFFFFFF;
    char b[240];
    const char *why = nullptr;
    if (first & 0xFFF)
        why = "is not a multiple of 0x1000";
    else if (first >> 28 != last >> 28)
        why = "crosses a multiple of 0x10000000";
    else if (first != PS2_RAM && meet(first, last + 1, PS2_RAM, PS2_RAM_END))
        why = "covers a part of where the PS2 has it";
    for (const Block &p : program) {
        if (why || !p.size)
            continue;
#ifdef ROR_GUEST_IN_PROGRAM
        if (p.first >> 28 != (p.first + p.size - 1) >> 28)
            why = "is in a program that crosses a multiple of 0x10000000";
#endif
        if (first >> 28 != p.first >> 28 && meet(first & mask, (last & mask) + 1, p.first & mask, ((p.first + p.size - 1) & mask) + 1))
            why = "has the low 28 bits of the program's own addresses";
    }
#ifdef ROR_GUEST_IN_PROGRAM
    memcpy(g_own_blocks, program, sizeof program);
#endif
    if (!why)
        return true;
    snprintf(b, sizeof b, "0x%08X-0x%08X %s (the program is at 0x%08X-0x%08X and 0x%08X-0x%08X; see ROR_GUEST_AT)", first, last, why,
             program[0].first, program[0].first + program[0].size, program[1].first, program[1].first + program[1].size);
    err = b;
    return false;
}

static bool map_ram(std::string &err)
{
    if (!place_is_good(err))
        return false;
#ifdef ROR_GUEST_IN_PROGRAM
    return true;
#else
    return map_fixed((uint32_t)(uintptr_t)ror_guest_ram, PS2_RAM_SIZE, err);
#endif
}
#else
static bool map_ram(std::string &err) { return map_fixed((uint32_t)(uintptr_t)guest_at(PS2_RAM), PS2_RAM_SIZE, err); }
#endif
#endif

bool guest_reserve(std::string &err)
{
    if (g_reserved)
        return true;
    if (!map_ram(err)) {
        err = "EE RAM: " + err;
        return false;
    }
    close_views();
#ifndef __vita__
    for (const Region &r : kRegions) {
        if (!map_fixed(r.start, r.size, err)) {
            err = std::string(r.what) + ": " + err;
            return false;
        }
#ifdef ROR_GUEST_MOVED
        // Taken, and closed: ours are elsewhere, so a use of the PS2's address
        // shows, and nothing of the program's can lie there and be mistaken
        // for them (the bridge's mem()).
        mprotect((void *)(uintptr_t)r.start, r.size, PROT_NONE);
#endif
    }
#endif
    g_reserved = true;
    return true;
}

bool guest_is_reserved() { return g_reserved; }

std::string guest_places()
{
#ifdef ROR_GUEST_MOVED
    Block at[2];
    char b[96];
    program_blocks(at);
    const int n = snprintf(b, sizeof b, "program at %08X-%08X", at[0].first, at[0].first + at[0].size);
    if (at[1].size)
        snprintf(b + n, sizeof b - (size_t)n, ", its data at %08X-%08X", at[1].first, at[1].first + at[1].size);
    return b;
#else
    return "program where it was linked";
#endif
}

// Where the PS2 has the scratchpad nothing follows it, and writing too far stops
// the program. After our array lies something else of the program's, so
// there it would go unseen.
void guest_check_scratchpad()
{
#ifdef ROR_GUEST_MOVED
    static bool told;
    if (told)
        return;
    const uint32_t *past = (const uint32_t *)(ror_scratchpad + PS2_SCRATCHPAD_SIZE);
    for (uint32_t i = 0; i < kPastPad / 4; i++) {
        if (past[i]) {
            told = true;
            log("scratchpad: something wrote past its end, %08X at %08X (told once)", past[i],
                PS2_SCRATCHPAD + PS2_SCRATCHPAD_SIZE + 4 * i);
            return;
        }
    }
#endif
}

static uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }

const char *game_sha1() { return kElfSha1; }

static bool load_elf(const std::vector<uint8_t> &elf, const std::string &path, std::string &err);

bool guest_load_disc(std::string &err)
{
    std::vector<uint8_t> elf;
    if (g_opt.iso.empty())
        return guest_load_elf(g_opt.disc + "/SLUS_214.48", err);
    VfsDisc disc;               // the runtime's own is not constructed yet
    if (!disc.open(g_opt.iso, err))
        return false;
    if (!disc.whole("SLUS_214.48", elf)) {
        err = "it has no SLUS_214.48: not the American disc of Rule of Rose";
        return false;
    }
    return load_elf(elf, g_opt.iso, err);
}

bool guest_load_elf(const std::string &path, std::string &err)
{
    FILE *f = fopen(path.c_str(), "rb");
    if (!f) {
        err = "cannot open " + path;
        return false;
    }
    std::vector<uint8_t> elf;
    uint8_t buf[65536];
    size_t n;
    while ((n = fread(buf, 1, sizeof buf, f)) > 0)
        elf.insert(elf.end(), buf, buf + n);
    fclose(f);
    return load_elf(elf, path, err);
}

// The EE has no infinity and no NaN: 0x7FFFFFFF is its largest float, and the
// game starts from it where it looks for the nearest or sorts by depth. On a
// PC that is a NaN and every comparison with it is false. These are all the
// ones its code loads as a float from its data; two more are constants in the
// source (DogLightPool::getNearestPoint, the camera's nearest path).
static void largest_floats()
{
    for (uint32_t at : {0x002F1ED0u, 0x002F2240u, 0x002F2FB0u}) {
        uint32_t *v = (uint32_t *)guest_at(at);
        if ((*v & 0x7FFFFFFF) == 0x7FFFFFFF)
            *v &= 0xFF7FFFFF;
    }
}

static bool load_elf(const std::vector<uint8_t> &elf, const std::string &path, std::string &err)
{
    std::string sum = sha1_hex(elf.data(), elf.size());
    if (sum != kElfSha1) {
        log("%s: SHA-1 %s, expected %s (SLUS_214.48)", path.c_str(), sum.c_str(), kElfSha1);
        if (!g_opt.allow_bad_elf) {
            err = "not the decomp's executable (--allow-unknown-elf loads it anyway)";
            return false;
        }
    }
    if (elf.size() < 52 || memcmp(elf.data(), "\x7f" "ELF\x01\x01", 6) != 0 || rd16(&elf[18]) != 8) {
        err = "not a 32-bit little-endian MIPS ELF";
        return false;
    }
    uint32_t phoff = rd32(&elf[28]);
    uint16_t phentsize = rd16(&elf[42]), phnum = rd16(&elf[44]);
    int loaded = 0;
    for (int i = 0; i < phnum; i++) {
        size_t o = phoff + (size_t)i * phentsize;
        if (o + 32 > elf.size()) {
            err = "truncated program headers";
            return false;
        }
        const uint8_t *ph = &elf[o];
        if (rd32(ph) != 1)  // PT_LOAD
            continue;
        uint32_t off = rd32(ph + 4), vaddr = rd32(ph + 8), filesz = rd32(ph + 16), memsz = rd32(ph + 20);
        if (vaddr < PS2_RAM || (uint64_t)vaddr + memsz > PS2_RAM_END || off + (uint64_t)filesz > elf.size()) {
            char b[128];
            snprintf(b, sizeof b, "segment %d (0x%08X, 0x%X bytes) is outside guest memory", i, vaddr, memsz);
            err = b;
            return false;
        }
        const uint32_t skip = vaddr < PS2_RAM + kHeaders ? PS2_RAM + kHeaders - vaddr : 0;
        if (filesz > skip)
            memcpy(guest_at(vaddr + skip), &elf[off + skip], filesz - skip);
        memset(guest_at(vaddr + filesz), 0, memsz - filesz);
        log("ELF segment %d: 0x%08X-0x%08X (0x%X bytes from the file)", i, vaddr, vaddr + memsz, filesz);
        loaded++;
    }
    if (!loaded) {
        err = "no PT_LOAD segment";
        return false;
    }
    largest_floats();
    return true;
}

// The end of the ELF's MIPS code (.text); VU1 microcode follows.
static const uint32_t kGuestCodeEnd = 0x00291230;

// Our function for the one of the PS2 that starts at this address, or null
// (the table is sorted).
const void *guest_function(uint32_t ps2)
{
    const ror_guest_function *begin = ror_guest_functions, *end = begin + ror_guest_function_count;
    const ror_guest_function *f = std::lower_bound(
        begin, end, ps2, [](const ror_guest_function &a, uint32_t b) { return a.addr < b; });
    return f != end && f->addr == ps2 ? (const void *)f->host : nullptr;
}

// What a pointer to that function has to be. If the RAM was moved and we have
// no such function it stays as it is: a call ends in crash.cpp, which names it.
static const void *code_pointer(uint32_t ps2)
{
    const void *host = GUEST_MOVED ? guest_function(ps2) : nullptr;
    return host ? host : (const void *)(uintptr_t)ps2;
}

static void empty_slot() { ror_missing_virtual("(past the end of a PS2 vtable)", -1); }

// Constructors written as C point the object at the ELF's own vtable, which
// the PC compiler's virtual calls cannot use. gen_link.py gives those names a
// table of ours; this fills it. Slots keep the PS2 address of the function,
// where guest_code_install puts a jump; if the RAM was moved, they get ours.
void guest_vtables_install()
{
    const int max_slots = 64;
    for (int i = 0; i < ror_guest_vtable_count; i++) {
        const ror_guest_vtable &vt = ror_guest_vtables[i];
        const uint32_t *entry = (const uint32_t *)guest_at(vt.addr) + 2;
        int n = 0;
        for (; n + 2 <= max_slots; entry += 2) {
            uint32_t fn = entry[1];
            if (fn < PS2_RAM || fn >= kGuestCodeEnd)
                break;
            const ror_guest_destructor *d = nullptr;
            for (int k = 0; k < ror_guest_destructor_count && !d; k++)
                if (ror_guest_destructors[k].addr == fn)
                    d = &ror_guest_destructors[k];
            if (d) {
                vt.slots[n++] = d->complete;
                vt.slots[n++] = d->deleting;
            } else {
                vt.slots[n++] = code_pointer(fn);
            }
        }
        while (n < max_slots)
            vt.slots[n++] = (const void *)empty_slot;
    }
}

// Tables of pointers to member functions in the ELF's data (a character's
// getters, a task's states). GCC 2's are {short delta, short index, function},
// with index -1 for a function that is not virtual; the PC compiler's, also 8
// bytes, are {function, delta}. All the ELF has are of that kind, with delta 0.
// Only the address of a function counts: the motion tables (s_pcMotionStates) have
// shorts that read as 0xFFFF0000 0x00210000, "no motion" and "next state 33",
// and with those moved Jennifer never got up from a fall.
void guest_member_pointers_install()
{
    const uint32_t data = 0x00295F00, end = 0x00307FFC;     // the second segment's bytes
    int n = 0;
    for (uint32_t at = data; at + 8 <= end; at += 4) {
        uint32_t *p = (uint32_t *)guest_at(at);
        if (p[0] == 0xFFFF0000 && guest_function(p[1])) {
            p[0] = (uint32_t)(uintptr_t)code_pointer(p[1]);
            p[1] = 0;
            n++;
            at += 4;
        }
    }
    log("%d member function pointers converted", n);
}

#ifdef ROR_GUEST_MOVED
// The ELF's data hold addresses of the PS2: tables of tables, texts, callbacks,
// vtables. The linker of the matching build knows where (guest_pointers.py);
// each is made one of ours here, once. A pointer to a function we do not have
// stays (code_pointer), and so do the tables of the PS2 code's switches, which
// only that code reads (ee.cpp). Nothing is guessed from a value: it has to be
// in the list, and it has to be what the list says.
void guest_pointers_install()
{
    int moved = 0, functions = 0, left = 0, empty = 0, odd = 0;
    auto strange = [&odd](uint32_t at, uint32_t to, const char *kind) {
        if (odd++ < 8)
            log("guest_pointers: %08X holds %08X, not a pointer to %s: left as it is", at, to, kind);
    };
    for (int i = 0; i < ror_guest_data_pointer_count; i++) {
        const uint32_t at = ror_guest_data_pointers[i];
        uint32_t *p = (uint32_t *)guest_at(at);
        if (!*p) {
            empty++;
        } else if (ps2_has(*p)) {
            *p = (uint32_t)(uintptr_t)guest_at(*p);
            moved++;
        } else {
            strange(at, *p, "data");
        }
    }
    for (int i = 0; i < ror_guest_code_pointer_count; i++) {
        const uint32_t at = ror_guest_code_pointers[i];
        uint32_t *p = (uint32_t *)guest_at(at);
        if (!*p) {
            empty++;            // guest_member_pointers_install has been there
        } else if (*p >= PS2_RAM && *p < kGuestCodeEnd) {
            const void *host = guest_function(*p);
            if (host)
                *p = (uint32_t)(uintptr_t)host;
            (host ? functions : left)++;
        } else {
            strange(at, *p, "code");
        }
    }
    log("pointers corrected: %d to data, %d to functions of ours; left: %d to code we do not have, %d null, %d strange",
        moved, functions, left, empty, odd);
}
#else
void guest_pointers_install() {}
#endif

// Pointers to code in the ELF's data (callbacks, vtable slots) hold PS2
// addresses. The MIPS code there is useless here, so it is replaced by
// breakpoints and, where we have the function, a jump to it. The VU1
// microcode that follows (.vutext) is data for the game and stays.
#ifdef ROR_GUEST_MOVED
// Not here: every pointer to a function of ours has our address by now, and a
// normal program of a PS Vita gets no memory to write code in. The MIPS code
// stays as loaded, in memory that is not executable. A call that still goes to
// an address of the PS2 stops there, and crash.cpp says which function it is.
bool guest_code_install() { return true; }
#else
bool guest_code_install()
{
    const uint32_t start = PS2_RAM + kHeaders, end = kGuestCodeEnd;
#ifdef __arm__
    // PS2 addresses are even, so a call to one enters ARM code, not Thumb.
    // `udf` stops there; a jump is `ldr pc` with its target in the next word
    // (`b` reaches 32 MB, and our code is farther). The smallest function of
    // the PS2, `jr $ra` and its delay slot, has room for the two.
    for (uint32_t at = start; at < end; at += 4)
        *(uint32_t *)guest_at(at) = 0xE7F000F0;
    for (int i = 0; i < ror_guest_function_count; i++) {
        const uint32_t at = ror_guest_functions[i].addr;
        if (at < start || at + 8 > end)
            continue;
        uint32_t *p = (uint32_t *)guest_at(at);
        p[0] = 0xE51FF004;  // ldr pc, [pc, #-4]
        p[1] = (uint32_t)(uintptr_t)ror_guest_functions[i].host;
    }
    __builtin___clear_cache((char *)guest_at(start), (char *)guest_at(end));
#else
    memset(guest_at(start), 0xCC, end - start);
    for (int i = 0; i < ror_guest_function_count; i++) {
        uint32_t at = ror_guest_functions[i].addr;
        if (at < start || at + 5 > end)
            continue;
        uint8_t *p = guest_at(at);
        uint32_t rel = (uint32_t)(uintptr_t)ror_guest_functions[i].host - (uint32_t)(uintptr_t)(p + 5);
        p[0] = 0xE9;        // jmp rel32
        memcpy(p + 1, &rel, 4);
    }
#endif
    uint32_t size = (end - start + 0xFFF) & ~0xFFFu;
#ifdef _WIN32
    DWORD old;
    return VirtualProtect(guest_at(start), size, PAGE_EXECUTE_READWRITE, &old) != 0;
#else
    return mprotect(guest_at(start), size, PROT_READ | PROT_WRITE | PROT_EXEC) == 0;
#endif
}
#endif

const char *guest_symbol(uint32_t addr, uint32_t *offset)
{
    int lo = 0, hi = ror_guest_name_count - 1, best = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (ror_guest_names[mid].addr <= addr) {
            best = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    if (best < 0)
        return nullptr;
    *offset = addr - ror_guest_names[best].addr;
    return ror_guest_names[best].name;
}

}  // namespace ror
