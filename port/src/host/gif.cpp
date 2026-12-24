// The way to the GS: a DMA chain feeds VIF1, which unpacks data to VU1's
// memory and runs its programs; the GIF reads the packets they build (path
// 1), those inside the VIF stream (path 2) and those sent directly (path 3).
// Everything happens at once, inside the call that starts the transfer.
#include "gs.h"
#include "runtime.h"
#include "vu.h"

#include <string.h>

#include <algorithm>
#include <vector>

namespace ror {

// ------------------------------------------------------------ GIF

static struct GifPath {
    uint64_t regs;
    uint32_t left;          // loops of this tag still to come
    int flg, nreg, reg;
    bool eop;
} g_path[4];
static uint64_t g_gif_tags[4];

static uint64_t word(const uint8_t *p)
{
    uint64_t v;
    memcpy(&v, p, 8);
    return v;
}

static void packed(int reg, uint64_t lo, uint64_t hi)
{
    switch (reg) {
    case 0x1: {
        const float q = gs_q();
        uint32_t bits;
        memcpy(&bits, &q, 4);
        gs_write(0x01, (lo & 0xFF) | (lo >> 32 & 0xFF) << 8 | (hi & 0xFF) << 16 | (hi >> 32 & 0xFF) << 24 |
                           (uint64_t)bits << 32);
        break;
    }
    case 0x2: {
        const uint32_t bits = (uint32_t)hi;
        float q;
        memcpy(&q, &bits, 4);
        gs_set_q(q);
        gs_write(0x02, lo);
        break;
    }
    case 0x3: gs_write(0x03, (lo & 0x3FFF) | (lo >> 32 & 0x3FFF) << 16); break;
    case 0x4: case 0xC:
        gs_write(hi >> 47 & 1 ? 0x0C : reg,
                 (lo & 0xFFFF) | (lo >> 32 & 0xFFFF) << 16 | (hi >> 4 & 0xFFFFFF) << 32 | (hi >> 36 & 0xFF) << 56);
        break;
    case 0x5: case 0xD:
        gs_write(hi >> 47 & 1 ? 0x0D : reg, (lo & 0xFFFF) | (lo >> 32 & 0xFFFF) << 16 | (hi & 0xFFFFFFFF) << 32);
        break;
    case 0xA: gs_write(0x0A, (hi >> 36 & 0xFF) << 56); break;
    case 0xE: gs_write((int)(hi & 0x7F), lo); break;
    case 0xF: break;
    default: gs_write(reg, lo); break;      // PRIM, TEX0_x, CLAMP_x
    }
}

// Takes `qwords` quadwords at `p` (wrapping inside `wrap` bytes when it is
// not 0). With `one`, stops at the end of the packet. Returns the number read.
static uint32_t gif(int path, const uint8_t *base, uint32_t at, uint32_t qwords, uint32_t wrap, bool one)
{
    GifPath &g = g_path[path];
    uint32_t n = 0;
    while (n < qwords) {
        const uint8_t *p = base + (wrap ? (at + 16 * n) % wrap : at + 16 * n);
        const uint64_t lo = word(p), hi = word(p + 8);
        if (!g.left) {
            n++;
            g_gif_tags[path]++;
            g.left = lo & 0x7FFF;
            g.eop = lo >> 15 & 1;
            g.flg = (int)(lo >> 58 & 3);
            g.nreg = (int)(lo >> 60);
            if (!g.nreg)
                g.nreg = 16;
            g.regs = hi;
            g.reg = 0;
            gs_set_q(1.0f);
            if (g.left && g.flg == 0 && (lo >> 46 & 1))
                gs_write(0x00, lo >> 47 & 0x7FF);
        } else if (g.flg == 0) {
            packed((int)(g.regs >> 4 * g.reg & 15), lo, hi);
            n++;
            if (++g.reg == g.nreg) {
                g.reg = 0;
                g.left--;
            }
        } else if (g.flg == 1) {
            const uint64_t half[2] = {lo, hi};
            for (int k = 0; k < 2 && g.left; k++) {
                const int reg = (int)(g.regs >> 4 * g.reg & 15);
                if (reg < 0xE)
                    gs_write(reg, half[k]);
                if (++g.reg == g.nreg) {
                    g.reg = 0;
                    g.left--;
                }
            }
            n++;
        } else {
            uint32_t run = std::min(g.left, qwords - n);
            if (wrap)
                run = std::min(run, (wrap - (at + 16 * n) % wrap) / 16);
            gs_image((const uint64_t *)p, run * 2);
            n += run;
            g.left -= run;
        }
        if (one && !g.left && g.eop)
            break;
    }
    return n;
}

void gif_send(const void *data, uint32_t qwords)
{
    gif(3, (const uint8_t *)data, 0, qwords, 0, false);
}

// ------------------------------------------------------------ VIF1 and VU1

static const uint32_t kVuMem = 0x4000;
alignas(16) static uint8_t g_vu1_micro[kVuMem], g_vu1_mem[kVuMem];
static Vu g_vu1;
static struct {
    uint32_t cl, wl, base, offset, tops, itops, mode, mask;
    uint32_t row[4], col[4];
    bool dbf;
    uint32_t next_pc;
} g_vif;
static uint64_t g_programs, g_kicks;
static bool g_vu1_stopped;

static void kick(Vu &, uint32_t quadword)
{
    g_kicks++;
    g_path[1].left = 0;
    gif(1, g_vu1_mem, quadword * 16, kVuMem / 16, kVuMem, true);
}

static void run_vu1(uint32_t pc)
{
    g_vu1.top = (uint16_t)g_vif.tops;
    g_vu1.itop = (uint16_t)g_vif.itops;
    g_vif.tops = g_vif.dbf ? g_vif.base : (g_vif.base + g_vif.offset) & 0x3FF;
    g_vif.dbf = !g_vif.dbf;
    g_programs++;
    bool ok;
    {
        FloatMode mode;
        ok = g_vu1.run(pc);
    }
    g_vif.next_pc = g_vu1.next_pc;
    if (!ok && !g_vu1_stopped) {
        g_vu1_stopped = true;
        log("VU1: program %03X stopped at %03X", pc, g_vu1.bad_pc);
    }
}

static uint32_t unpack_words(uint32_t vn, uint32_t vl, uint32_t num)
{
    uint32_t n = num;
    if (g_vif.wl > g_vif.cl)
        n = g_vif.cl * (num / g_vif.wl) + std::min(num % g_vif.wl, g_vif.cl);
    const uint32_t bits = vl == 3 && vn == 3 ? 16 : (32 >> vl) * (vn + 1);
    return (n * bits + 31) / 32;
}

static void unpack(uint32_t code, const uint8_t *p, const uint8_t *end)
{
    const uint32_t vn = code >> 26 & 3, vl = code >> 24 & 3, imm = code & 0xFFFF;
    const uint32_t num = code >> 16 & 0xFF ? code >> 16 & 0xFF : 256;
    const bool masked = code >> 28 & 1, usn = imm >> 14 & 1;
    const uint32_t wl = g_vif.wl ? g_vif.wl : 256, cl = g_vif.cl;
    uint32_t to = (imm & 0x3FF) + (imm >> 15 ? g_vif.tops : 0);
    const uint32_t bytes = vl == 3 ? 2 : 4 >> vl;
    uint32_t cycle = 0;
    for (uint32_t n = 0; n < num; n++) {
        uint32_t v[4] = {0, 0, 0, 0};
        if (cycle < cl || cl >= wl) {
            if (vl == 3) {
                uint16_t c = 0;
                if (p + 2 <= end)
                    memcpy(&c, p, 2);
                v[0] = (c & 0x1F) << 3;
                v[1] = (c >> 5 & 0x1F) << 3;
                v[2] = (c >> 10 & 0x1F) << 3;
                v[3] = (c >> 15) << 7;
                p += 2;
            } else {
                for (uint32_t k = 0; k < 4; k++) {
                    // One component goes to all; two repeat; with three, w
                    // is whatever comes next.
                    const uint8_t *q = p + bytes * (vn == 0 ? 0 : vn == 1 ? k & 1 : k);
                    if (q + bytes > end)
                        break;
                    if (bytes == 4) {
                        memcpy(&v[k], q, 4);
                    } else if (bytes == 2) {
                        uint16_t h;
                        memcpy(&h, q, 2);
                        v[k] = usn ? h : (uint32_t)(int32_t)(int16_t)h;
                    } else {
                        v[k] = usn ? *q : (uint32_t)(int32_t)(int8_t)*q;
                    }
                }
                p += bytes * (vn + 1);
            }
        }
        uint32_t *out = (uint32_t *)(g_vu1_mem + (to & 0x3FF) * 16);
        for (uint32_t k = 0; k < 4; k++) {
            const uint32_t m = masked ? g_vif.mask >> (8 * std::min(cycle, 3u) + 2 * k) & 3 : 0;
            if (m == 1) {
                out[k] = g_vif.row[k];
            } else if (m == 2) {
                out[k] = g_vif.col[std::min(cycle, 3u)];
            } else if (m == 0) {
                if (g_vif.mode && vl != 3) {
                    v[k] += g_vif.row[k];
                    if (g_vif.mode == 2)
                        g_vif.row[k] = v[k];
                }
                out[k] = v[k];
            }
        }
        to++;
        if (++cycle == wl) {
            cycle = 0;
            if (cl > wl)
                to += cl - wl;
        }
    }
}

static void vif1(const std::vector<uint32_t> &data)
{
    const uint32_t *w = data.data(), *end = w + data.size();
    static bool reported;
    while (w < end) {
        const uint32_t code = *w++, op = code >> 24 & 0x7F, imm = code & 0xFFFF, num = code >> 16 & 0xFF;
        const uint32_t left = (uint32_t)(end - w);
        if (g_trace && op)
            fprintf(g_trace, "vif %02X num %02X imm %04X  cl%u wl%u mode%u mask%X tops %X  next %08X %08X %08X %08X\n", op, num, imm,
                    g_vif.cl, g_vif.wl, g_vif.mode, g_vif.mask, g_vif.tops, left > 0 ? w[0] : 0, left > 1 ? w[1] : 0,
                    left > 2 ? w[2] : 0, left > 3 ? w[3] : 0);
        if ((op & 0x60) == 0x60) {
            const uint32_t size = unpack_words(code >> 26 & 3, code >> 24 & 3, num ? num : 256);
            unpack(code, (const uint8_t *)w, (const uint8_t *)end);
            if (g_trace)                            // what it wrote, as floats and words
                for (uint32_t i = 0, to = (imm & 0x3FF) + (imm >> 15 ? g_vif.tops : 0); i < std::min(num, 20u); i++, to++) {
                    uint32_t q[4];
                    float v[4];
                    memcpy(q, g_vu1_mem + (to & 0x3FF) * 16, 16);
                    memcpy(v, q, 16);
                    fprintf(g_trace, "  vu %03X  %08X %08X %08X %08X  %g %g %g %g\n", to & 0x3FF, q[0], q[1], q[2], q[3], v[0], v[1], v[2], v[3]);
                }
            w += std::min(size, left);
            continue;
        }
        switch (op) {
        case 0x00: break;
        case 0x01: g_vif.cl = imm & 0xFF; g_vif.wl = imm >> 8; break;
        case 0x02: g_vif.offset = imm & 0x3FF; g_vif.dbf = false; g_vif.tops = g_vif.base; break;
        case 0x03: g_vif.base = imm & 0x3FF; break;
        case 0x04: g_vif.itops = imm & 0x3FF; break;
        case 0x05: g_vif.mode = imm & 3; break;
        case 0x06: case 0x07: case 0x10: case 0x11: case 0x13: break;
        case 0x14: case 0x15: run_vu1(imm); break;
        case 0x17: run_vu1(g_vif.next_pc); break;
        case 0x20: if (left) g_vif.mask = *w++; break;
        case 0x30: case 0x31:
            if (left >= 4)
                memcpy(op == 0x30 ? g_vif.row : g_vif.col, w, 16);
            w += std::min(4u, left);
            break;
        case 0x4A: {
            const uint32_t n = std::min(2 * (num ? num : 256), left);
            for (uint32_t k = 0; k < n; k++)
                memcpy(g_vu1_micro + ((imm & 0x7FF) * 8 + 4 * k) % kVuMem, w + k, 4);
            g_vu1.new_code();
            w += n;
            break;
        }
        case 0x50: case 0x51: {
            const uint32_t n = std::min(4 * (imm ? imm : 65536), left);
            gif(2, (const uint8_t *)w, 0, n / 4, 0, false);
            w += n;
            break;
        }
        default:
            if (!reported) {
                reported = true;
                log("VIF1: unknown code %08X, %u words before the end", code, left);
            }
            return;
        }
    }
}

// ------------------------------------------------------------ DMA

// The scratchpad (bit 31, or 0x7000xxxx), the RAM at any of its views,
// or a PC address: packets can also be on the game's stack.
static const uint32_t *guest(uint32_t addr)
{
    addr &= ~15u;
    if ((addr & 0x80000000) || addr >> 28 == 7)
        return (const uint32_t *)(uintptr_t)(0x70000000 | (addr & 0x3FFF));
    const uint32_t ram = addr & 0x0FFFFFFF, view = addr >> 28;
    if ((view == 0 || view == 2 || view == 3) && ram < GUEST_END)
        return ram >= GUEST_BASE ? (const uint32_t *)(uintptr_t)ram : nullptr;
    return (const uint32_t *)(uintptr_t)addr;
}

// A source chain on VIF1's channel (1) or the GIF's (2), from its first tag.
void dma_chain(int channel, uint32_t tag, bool tte)
{
    std::vector<uint32_t> data;
    uint32_t stack[2];
    int depth = 0;
    for (int n = 0; n < 1000000; n++) {
        const uint32_t *t = guest(tag);
        if (!t) {
            log("DMA %d: tag at %08X is not in memory", channel, tag);
            break;
        }
        const uint32_t qwc = t[0] & 0xFFFF, id = t[0] >> 28 & 7, addr = t[1];
        uint32_t from = tag + 16, next = 0;
        bool last = false;
        switch (id) {
        case 0: from = addr; last = true; break;                        // refe
        case 1: next = from + 16 * qwc; break;                          // cnt
        case 2: next = addr; break;                                     // next
        case 3: case 4: from = addr; next = tag + 16; break;            // ref, refs
        case 5:                                                         // call
            next = addr;
            if (depth < 2)
                stack[depth++] = from + 16 * qwc;
            break;
        case 6:                                                         // ret
            if (depth)
                next = stack[--depth];
            else
                last = true;
            break;
        case 7: last = true; break;                                     // end
        }
        if (tte)
            data.insert(data.end(), t + 2, t + 4);
        if (qwc) {
            const uint32_t *p = guest(from);
            if (!p) {
                log("DMA %d: %u quadwords at %08X are not in memory (tag %u at %08X)", channel, qwc, from, n, tag);
                break;
            }
            data.insert(data.end(), p, p + 4 * qwc);
        }
        if (last)
            break;
        tag = next;
    }
    if (channel == 1)
        vif1(data);
    else
        gif_send(data.data(), (uint32_t)(data.size() / 4));
}

void gfx_reset()
{
    gs_reset();
    memset(g_path, 0, sizeof g_path);
    memset(&g_vif, 0, sizeof g_vif);
    g_vif.cl = g_vif.wl = 1;
    g_vu1.micro = g_vu1_micro;
    g_vu1.mem = g_vu1_mem;
    g_vu1.micro_mask = kVuMem / 8 - 1;
    g_vu1.mem_mask = kVuMem / 16 - 1;
    g_vu1.xgkick = kick;
    g_vu1.reset();
}

void gfx_report()
{
    log("GS: %llu pixels; VU1: %llu programs, %llu packets; GIF tags by path: %llu %llu %llu",
        (unsigned long long)gs_pixels_drawn(), (unsigned long long)g_programs, (unsigned long long)g_kicks,
        (unsigned long long)g_gif_tags[1], (unsigned long long)g_gif_tags[2], (unsigned long long)g_gif_tags[3]);
}

}  // namespace ror
