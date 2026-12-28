// Guest memory: the game's code reads and writes its data at the addresses
// the PS2 executable links it to (D_XXXXXXXX are absolute symbols, see
// port/tools/gen_link.py), so the port reserves the PS2's RAM at the same
// addresses and copies the user's own ELF there. Nothing of the game is in
// the repository: without --elf the memory stays zero, which is enough to
// see how far init gets.
//
// Also mapped, zeroed: the hardware registers and memories the game's C
// code touches directly (timer and DMA registers, VU0 memory, the GS
// privileged registers, the scratchpad). Writes to them do nothing.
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
    {0x10000000, 0x10000, "EE registers (timers, DMA, IPU, GIF/VIF)"},
    {0x11000000, 0x10000, "VU0/VU1 memories"},
    {0x12000000, 0x2000, "GS privileged registers"},
    {0x70000000, 0x4000, "scratchpad"},
};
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
#else
    int flags = MAP_PRIVATE | MAP_ANONYMOUS;
#ifdef MAP_FIXED_NOREPLACE
    flags |= MAP_FIXED_NOREPLACE;
#endif
    // Not executable, except the code guest_code_install writes.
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

// The views of the RAM that are not cached on the PS2. Our code and ee.cpp use
// only the first one; nothing may be placed at these, so that a use shows.
static void close_views()
{
    for (uint32_t v : {0x20000000u, 0x30000000u}) {
        void *at = (void *)(uintptr_t)(GUEST_BASE + v);
#ifdef _WIN32
        VirtualAlloc(at, GUEST_END - GUEST_BASE, MEM_RESERVE, PAGE_NOACCESS);
#else
        void *p = mmap(at, GUEST_END - GUEST_BASE, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
        if (p != at && p != MAP_FAILED)
            munmap(p, GUEST_END - GUEST_BASE);
#endif
    }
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
    if ((uint32_t)(uintptr_t)ror_guest_ram == GUEST_BASE + kHeaders)
        return true;
    err = "the program is not at its address (see tools/pe_script.py)";
    return false;
}
#else
static const uint32_t kHeaders = 0;
static bool map_ram(std::string &err) { return map_fixed(GUEST_BASE, GUEST_END - GUEST_BASE, err); }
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
    for (const Region &r : kRegions) {
        if (!map_fixed(r.start, r.size, err)) {
            err = std::string(r.what) + ": " + err;
            return false;
        }
    }
    g_reserved = true;
    return true;
}

bool guest_is_reserved() { return g_reserved; }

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
        uint32_t *v = (uint32_t *)(uintptr_t)at;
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
        if (vaddr < GUEST_BASE || (uint64_t)vaddr + memsz > GUEST_END || off + (uint64_t)filesz > elf.size()) {
            char b[128];
            snprintf(b, sizeof b, "segment %d (0x%08X, 0x%X bytes) is outside guest memory", i, vaddr, memsz);
            err = b;
            return false;
        }
        const uint32_t skip = vaddr < GUEST_BASE + kHeaders ? GUEST_BASE + kHeaders - vaddr : 0;
        if (filesz > skip)
            memcpy((void *)(uintptr_t)(vaddr + skip), &elf[off + skip], filesz - skip);
        memset((void *)(uintptr_t)(vaddr + filesz), 0, memsz - filesz);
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

static void empty_slot() { ror_missing_virtual("(past the end of a PS2 vtable)", -1); }

// Constructors written as C point the object at the ELF's own vtable, which
// the PC compiler's virtual calls cannot use. gen_link.py gives those names a
// table of ours; this fills it. Slots keep the PS2 address of the function,
// where guest_code_install puts a jump.
void guest_vtables_install()
{
    const int max_slots = 64;
    for (int i = 0; i < ror_guest_vtable_count; i++) {
        const ror_guest_vtable &vt = ror_guest_vtables[i];
        const uint32_t *entry = (const uint32_t *)(uintptr_t)vt.addr + 2;
        int n = 0;
        for (; n + 2 <= max_slots; entry += 2) {
            uint32_t fn = entry[1];
            if (fn < GUEST_BASE || fn >= kGuestCodeEnd)
                break;
            const ror_guest_destructor *d = nullptr;
            for (int k = 0; k < ror_guest_destructor_count && !d; k++)
                if (ror_guest_destructors[k].addr == fn)
                    d = &ror_guest_destructors[k];
            if (d) {
                vt.slots[n++] = d->complete;
                vt.slots[n++] = d->deleting;
            } else {
                vt.slots[n++] = (const void *)(uintptr_t)fn;
            }
        }
        while (n < max_slots)
            vt.slots[n++] = (const void *)empty_slot;
    }
}

// Whether guest_code_install puts a jump at this address (the table is sorted).
static bool is_function(uint32_t addr)
{
    const ror_guest_function *begin = ror_guest_functions, *end = begin + ror_guest_function_count;
    const ror_guest_function *f = std::lower_bound(
        begin, end, addr, [](const ror_guest_function &a, uint32_t b) { return a.addr < b; });
    return f != end && f->addr == addr;
}

// Tables of pointers to member functions in the ELF's data (a character's
// getters, a task's states). GCC 2's are {short delta, short index, function},
// with index -1 for a function that is not virtual; the PC compiler's, also 8
// bytes, are {function, delta}. All the ELF has are of that kind, with delta 0.
// Only the address of a function counts: the motion tables (D_002961E0) have
// shorts that read as 0xFFFF0000 0x00210000, "no motion" and "next state 33",
// and with those moved Jennifer never got up from a fall.
void guest_member_pointers_install()
{
    const uint32_t data = 0x00295F00, end = 0x00307FFC;     // the second segment's bytes
    int n = 0;
    for (uint32_t at = data; at + 8 <= end; at += 4) {
        uint32_t *p = (uint32_t *)(uintptr_t)at;
        if (p[0] == 0xFFFF0000 && is_function(p[1])) {
            p[0] = p[1];
            p[1] = 0;
            n++;
            at += 4;
        }
    }
    log("%d member function pointers converted", n);
}

// Pointers to code in the ELF's data (callbacks, vtable slots) hold PS2
// addresses. The MIPS code there is useless here, so it is replaced by
// breakpoints and, where we have the function, a jump to it. The VU1
// microcode that follows (.vutext) is data for the game and stays.
bool guest_code_install()
{
    const uint32_t start = GUEST_BASE + kHeaders, end = kGuestCodeEnd;
#ifdef __arm__
    // PS2 addresses are even, so a call to one enters ARM code, not Thumb.
    // `udf` stops there; a jump is `ldr pc` with its target in the next word
    // (`b` reaches 32 MB, and our code is farther). The smallest function of
    // the PS2, `jr $ra` and its delay slot, has room for the two.
    for (uint32_t at = start; at < end; at += 4)
        *(uint32_t *)(uintptr_t)at = 0xE7F000F0;
    for (int i = 0; i < ror_guest_function_count; i++) {
        const uint32_t at = ror_guest_functions[i].addr;
        if (at < start || at + 8 > end)
            continue;
        uint32_t *p = (uint32_t *)(uintptr_t)at;
        p[0] = 0xE51FF004;  // ldr pc, [pc, #-4]
        p[1] = (uint32_t)(uintptr_t)ror_guest_functions[i].host;
    }
    __builtin___clear_cache((char *)(uintptr_t)start, (char *)(uintptr_t)end);
#else
    memset((void *)(uintptr_t)start, 0xCC, end - start);
    for (int i = 0; i < ror_guest_function_count; i++) {
        uint32_t at = ror_guest_functions[i].addr;
        if (at < start || at + 5 > end)
            continue;
        uint8_t *p = (uint8_t *)(uintptr_t)at;
        uint32_t rel = (uint32_t)(uintptr_t)ror_guest_functions[i].host - (at + 5);
        p[0] = 0xE9;        // jmp rel32
        memcpy(p + 1, &rel, 4);
    }
#endif
    uint32_t size = (end - start + 0xFFF) & ~0xFFFu;
#ifdef _WIN32
    DWORD old;
    return VirtualProtect((void *)(uintptr_t)start, size, PAGE_EXECUTE_READWRITE, &old) != 0;
#else
    return mprotect((void *)(uintptr_t)start, size, PROT_READ | PROT_WRITE | PROT_EXEC) == 0;
#endif
}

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
