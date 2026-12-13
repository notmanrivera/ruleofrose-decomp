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
#endif

namespace ror {

// The decomp's executable (README, tools/): SLUS_214.48, Rule of Rose (USA).
static const char kElfSha1[] = "f9abd6dc53070750dfcae3b44184fb9852e603fb";

struct Region {
    uint32_t start, size;
    const char *what;
};
static const Region kRegions[] = {
    {GUEST_BASE, GUEST_END - GUEST_BASE, "EE RAM (the ELF's segments, heap and stack)"},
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
    // Not executable: a call into the PS2's code (a MIPS address from guest
    // data, a vtable of the ELF) faults at once, and the crash report names it.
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

bool guest_reserve(std::string &err)
{
    if (g_reserved)
        return true;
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
        memcpy((void *)(uintptr_t)vaddr, &elf[off], filesz);
        memset((void *)(uintptr_t)(vaddr + filesz), 0, memsz - filesz);
        log("ELF segment %d: 0x%08X-0x%08X (0x%X bytes from the file)", i, vaddr, vaddr + memsz, filesz);
        loaded++;
    }
    if (!loaded) {
        err = "no PT_LOAD segment";
        return false;
    }
    return true;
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
