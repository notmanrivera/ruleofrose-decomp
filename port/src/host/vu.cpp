// The vector units' instruction set (see vu.h), with the timing a program can
// see: when Q, P and the flags of an instruction become visible, and the old
// integer value a branch reads right after its register is written.
#include "vu.h"

#include "runtime.h"
#include "simd.h"

#include <math.h>
#include <string.h>
#include <algorithm>

// Rows of calls made as the programs run (VuCalls). Elsewhere, and where the
// system gives no memory for them, VuFast::run goes on by itself.
#ifdef __i386__
#define VU_CALLS
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <sys/mman.h>
#endif
#endif

namespace ror {

#ifdef __arm__
// The VFP's register: round towards zero (bits 22 and 23), flush to zero (24),
// which covers operands too. It flushes a result that is too small before it is
// rounded and SSE after, which is the same when rounding never goes up.
FloatMode::FloatMode() : m_old(__builtin_arm_get_fpscr())
{
    __builtin_arm_set_fpscr((m_old & ~0x02C00000u) | 0x01C00000);
}
FloatMode::~FloatMode() { __builtin_arm_set_fpscr(m_old); }
#else
FloatMode::FloatMode() : m_old(_mm_getcsr())
{
    _mm_setcsr(0x1F80 | 0x6000 | 0x8000 | 0x0040);  // truncate, flush to zero, denormals are zero
}
FloatMode::~FloatMode() { _mm_setcsr(m_old); }
#endif

// Destination mask: bit 3 is x, bit 0 is w.
static inline bool has(uint32_t mask, int i) { return mask & (8u >> i); }
static inline uint32_t dest(uint32_t c) { return c >> 21 & 15; }
static inline int ft(uint32_t c) { return c >> 16 & 31; }
static inline int fs(uint32_t c) { return c >> 11 & 31; }
static inline int fd(uint32_t c) { return c >> 6 & 31; }
static inline int special2(uint32_t c) { return (int)((c & 3) | (c >> 4 & 0x7C)); }

// DIV, SQRT, RSQRT and WAITQ wait for the division before them, and the upper
// instruction of the pair with them: it reads the new Q. The clipping
// programs rely on it (WAITQ with ADDq).
static bool waits_q(uint32_t low)
{
    return low >> 25 == 0x40 && (low & 0x3F) >= 0x3C && special2(low) >= 0x38 && special2(low) <= 0x3B;
}

static inline float in(float v) { return ps2_float(v); }

static int32_t to_int(float v, float scale)
{
    v = in(v) * scale;
    if (v >= 2147483648.0f)
        return 0x7FFFFFFF;
    if (v <= -2147483648.0f)
        return (int32_t)0x80000000;
    return (int32_t)v;
}

static float divide(float a, float b)
{
    a = in(a);
    b = in(b);
    if (b == 0.0f)
        return signbit(a) != signbit(b) ? -ps2_float(INFINITY) : ps2_float(INFINITY);
    return ps2_float(a / b);
}

static float root(float v) { return sqrtf(fabsf(in(v))); }

void Vu::reset()
{
    memset(vf, 0, sizeof vf);
    memset(vi, 0, sizeof vi);
    vf[0].f[3] = 1.0f;
    memset(&acc, 0, sizeof acc);
    q = p = i = acc;
    r = 0x3F800000;
    mac = status = clip = 0;
    m_cycle = 16;
    memset(m_vf_ready, 0, sizeof m_vf_ready);
    memset(m_flags, 0, sizeof m_flags);
    m_late = 0;
    m_flag_pos = m_flag_seen = 0;
    m_q_ready = m_p_ready = 0;
    m_vi_old_reg = -1;
    m_out.reg = -1;
    m_micro = false;
    m_new_code = true;
    shown.stale = true;
}

void Vu::result(int reg, uint32_t mask, const VuReg &v)
{
    if (m_micro) {
        m_out.reg = reg;
        m_out.mask = mask;
        m_out.v = v;
        return;
    }
    if (reg)
        for (int k = 0; k < 4; k++)
            if (has(mask, k))
                vf[reg].u[k] = v.u[k];
}

void Vu::set_flags(uint32_t mask, const VuReg &v)
{
    uint32_t m = 0, s = 0;
    for (int k = 0; k < 4; k++) {
        if (!has(mask, k))
            continue;
        if ((v.u[k] & 0x7FFFFFFF) == 0) {
            m |= 0x0008 >> k;
            s |= 1;
        }
        if (v.u[k] & 0x80000000) {
            m |= 0x0080 >> k;
            s |= 2;
        }
        if ((v.u[k] & 0x7FFFFFFF) == 0x7F7FFFFF) {
            m |= 0x8000 >> k;
            s |= 8;
        }
    }
    Flags &f = m_flags[(m_flag_pos - 1) % 8];
    Flags next = {m_cycle + 4, m, (f.status & 0xFF0) | s | s << 6, f.clip, 0, {}};
    if (!m_micro) {
        mac = m;
        status = (status & 0xFF0) | s | s << 6;
        return;
    }
    if (m_flag_pos && f.at == next.at) {
        f = next;
        return;
    }
    m_flags[m_flag_pos++ % 8] = next;
}

void Vu::set_vi(int reg, uint32_t value, bool alu)
{
    if (!reg)
        return;
    if (alu) {
        m_vi_old_reg = reg;
        m_vi_old = vi[reg];
        m_vi_old_at = m_cycle;
    }
    vi[reg] = (uint16_t)value;
}

uint16_t Vu::branch_vi(int reg) const
{
    return m_vi_old_reg == reg && m_vi_old_at + 1 == m_cycle ? m_vi_old : vi[reg];
}

// The flags of a result kept for when something reads them.
void Vu::read_mac()
{
    if (!m_late)
        return;
    mac = 0;
    for (int k = 0; k < 4; k++) {
        const uint32_t v = m_late_of.u[k], magnitude = v & 0x7FFFFFFF;
        if (has(m_late, k))
            mac |= ((magnitude == 0 ? 0x0008 : 0) | (v >> 31 ? 0x0080 : 0) | (magnitude == 0x7F7FFFFF ? 0x8000 : 0)) >> k;
    }
    m_late = 0;
}

// Moves the pipelines to the current cycle.
void Vu::tick()
{
    if (m_flag_pos - m_flag_seen > 8)
        m_flag_seen = m_flag_pos - 8;
    const unsigned before = m_flag_seen;
    while (m_flag_seen != m_flag_pos && m_flags[m_flag_seen % 8].at <= m_cycle)
        m_flag_seen++;
    if (m_flag_seen != before) {
        const Flags &f = m_flags[(m_flag_seen - 1) % 8];
        mac = f.mac;
        status = f.status;
        clip = f.clip;
        m_late = f.late;
        if (m_late)
            m_late_of = f.of;
    }
    tick_q();
    if (m_p_ready && m_p_ready <= m_cycle) {
        p = m_p_next;
        m_p_ready = 0;
    }
}

void Vu::wait_q()
{
    if (m_q_ready > m_cycle)
        m_cycle = m_q_ready;
    tick();
}
void Vu::wait_p()
{
    if (m_p_ready > m_cycle)
        m_cycle = m_p_ready;
    tick();
}
void Vu::set_q(float v, int cycles)
{
    if (!m_micro) {
        q.f[0] = v;
        return;
    }
    wait_q();
    m_q_next.f[0] = v;
    m_q_ready = m_cycle + cycles;
}
void Vu::set_p(float v, int cycles)
{
    wait_p();
    m_p_next.f[0] = v;
    m_p_ready = m_cycle + cycles;
}

// The vector registers an instruction reads, and which of their elements (as
// in dest(): 8 is x). It stalls while one of those is still in the pipeline,
// and only then: the spot light reads Q in the last cycle before the next
// vertex's 1/d comes, so a stall too many lights each vertex with the
// distance of another.
static int reads(uint32_t up, uint32_t low, bool has_low, uint8_t reg[4], uint8_t elements[4])
{
    int n = 0;
    const auto add = [&](int r, uint32_t mask) {
        if (r && mask) {
            reg[n] = (uint8_t)r;
            elements[n++] = (uint8_t)mask;
        }
    };
    const bool to_acc = (up & 0x3F) >= 0x3C;
    const int op = to_acc ? special2(up) : (int)(up & 0x3F);
    if (op == 0x2E) {                                       // OPMULA, OPMSUB
        add(fs(up), 0xE);
        add(ft(up), 0xE);
    } else if (to_acc && op == 0x1F) {                      // CLIP
        add(fs(up), 0xE);
        add(ft(up), 1);
    } else if (!(to_acc && op >= 0x2F)) {                   // not NOP
        add(fs(up), dest(up));
        if (to_acc && ((op >= 0x10 && op < 0x18) || op == 0x1D))
            ;                                               // ITOF, FTOI, ABS: one operand
        else if (op < 0x1C)
            add(ft(up), 8u >> (op & 3));
        else if (op >= 0x28)
            add(ft(up), dest(up));
    }
    if (!has_low)
        return n;
    if (low >> 25 == 0x01) {                                // SQ
        add(fs(low), dest(low));
    } else if (low >> 25 == 0x40 && (low & 0x3F) >= 0x3C) {
        const uint32_t mask = dest(low), fsf = 8u >> (low >> 21 & 3), ftf = 8u >> (low >> 23 & 3);
        switch (special2(low)) {
        case 0x30: case 0x35: case 0x37: add(fs(low), mask); break;             // MOVE, SQI, SQD
        case 0x31: add(fs(low), mask >> 1 | (mask & 1) << 3); break;            // MR32
        case 0x38: case 0x3A: add(fs(low), fsf); add(ft(low), ftf); break;      // DIV, RSQRT
        case 0x39: add(ft(low), ftf); break;                                    // SQRT
        case 0x70: case 0x71: case 0x72: case 0x73: add(fs(low), 0xE); break;   // of x, y and z
        case 0x74: add(fs(low), 0xC); break;                                    // EATANxy
        case 0x75: add(fs(low), 0xA); break;                                    // EATANxz
        case 0x76: add(fs(low), 0xF); break;                                    // ESUM
        case 0x3C: case 0x42: case 0x43:                                        // MTIR, RINIT, RXOR
        case 0x78: case 0x79: case 0x7A: case 0x7C: case 0x7D: case 0x7E: add(fs(low), fsf); break;
        }
    }
    return n;
}

void Vu::wait_vf(uint32_t up, uint32_t low, bool has_low)
{
    uint8_t reg[4], elements[4];
    for (int n = reads(up, low, has_low, reg, elements); n-- > 0;)
        for (int k = 0; k < 4; k++)
            if (has(elements[n], k) && m_vf_ready[reg[n]][k] > m_cycle)
                m_cycle = m_vf_ready[reg[n]][k];
}

// The FMAC instructions: SPECIAL1 0x00-0x2F and SPECIAL2 0x00-0x2F (whose
// results go to the accumulator).
bool Vu::upper(uint32_t c)
{
    int op = c & 0x3F;
    const bool to_acc = op >= 0x3C;
    if (to_acc)
        op = special2(c);
    if (op > 0x30 || (op == 0x30 && !to_acc))
        return false;
    const uint32_t mask = dest(c);
    const VuReg a = vf[fs(c)], t = vf[ft(c)];
    VuReg o = {};

    if (to_acc) {
        if (op == 0x2F || op == 0x30)       // NOP
            return true;
        if (op >= 0x10 && op <= 0x13) {     // ITOF0, 4, 12, 15
            static const float s[4] = {1.0f, 1 / 16.0f, 1 / 4096.0f, 1 / 32768.0f};
            for (int k = 0; k < 4; k++)
                o.f[k] = (float)a.i[k] * s[op - 0x10];
            result(ft(c), mask, o);
            return true;
        }
        if (op >= 0x14 && op <= 0x17) {     // FTOI0, 4, 12, 15
            static const float s[4] = {1.0f, 16.0f, 4096.0f, 32768.0f};
            for (int k = 0; k < 4; k++)
                o.i[k] = to_int(a.f[k], s[op - 0x14]);
            result(ft(c), mask, o);
            return true;
        }
        if (op == 0x1D) {                   // ABS
            for (int k = 0; k < 4; k++)
                o.u[k] = a.u[k] & 0x7FFFFFFF;
            result(ft(c), mask, o);
            return true;
        }
        if (op == 0x1F) {                   // CLIP
            float w = fabsf(in(t.f[3]));
            uint32_t bits = 0;
            for (int k = 0; k < 3; k++) {
                if (in(a.f[k]) > w)
                    bits |= 1u << (2 * k);
                if (in(a.f[k]) < -w)
                    bits |= 2u << (2 * k);
            }
            if (!m_micro) {
                clip = (clip << 6 | bits) & 0xFFFFFF;
                return true;
            }
            Flags &f = m_flags[(m_flag_pos - 1) % 8];
            Flags next = {m_cycle + 4, f.mac, f.status, (f.clip << 6 | bits) & 0xFFFFFF, f.late, f.of};
            if (m_flag_pos && f.at == next.at)
                f = next;
            else
                m_flags[m_flag_pos++ % 8] = next;
            return true;
        }
        if (op == 0x2B)
            return false;
    }

    if (op == 0x2E) {                       // OPMULA, OPMSUB
        o.f[0] = in(a.f[1]) * in(t.f[2]);
        o.f[1] = in(a.f[2]) * in(t.f[0]);
        o.f[2] = in(a.f[0]) * in(t.f[1]);
        for (int k = 0; k < 3; k++)
            o.f[k] = ps2_float(to_acc ? ps2_float(o.f[k]) : in(acc.f[k]) - ps2_float(o.f[k]));
        set_flags(0xE, o);
        if (to_acc)
            memcpy(acc.f, o.f, 12);
        else
            result(fd(c), 0xE, o);
        return true;
    }

    // The second operand: one element, Q, I or the whole register.
    VuReg b;
    enum { ADD, SUB, MADD, MSUB, MAX, MINI, MUL } kind;
    if (op < 0x1C) {
        static const uint8_t kinds[7] = {ADD, SUB, MADD, MSUB, MAX, MINI, MUL};
        kind = (decltype(kind))kinds[op >> 2];
        for (int k = 0; k < 4; k++)
            b.f[k] = t.f[op & 3];
    } else if (op < 0x28) {
        static const uint8_t kinds[12] = {MUL, MAX, MUL, MINI, ADD, MADD, ADD, MADD, SUB, MSUB, SUB, MSUB};
        static const uint8_t from_i[12] = {0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1};
        kind = (decltype(kind))kinds[op - 0x1C];
        for (int k = 0; k < 4; k++)
            b.f[k] = from_i[op - 0x1C] ? i.f[0] : q.f[0];
    } else {
        static const uint8_t kinds[8] = {ADD, MADD, MUL, MAX, SUB, MSUB, 0, MINI};
        kind = (decltype(kind))kinds[op - 0x28];
        b = t;
    }
    for (int k = 0; k < 4; k++) {
        float x = in(a.f[k]), y = in(b.f[k]);
        switch (kind) {
        case ADD: o.f[k] = x + y; break;
        case SUB: o.f[k] = x - y; break;
        case MUL: o.f[k] = x * y; break;
        case MADD: o.f[k] = in(acc.f[k]) + ps2_float(x * y); break;
        case MSUB: o.f[k] = in(acc.f[k]) - ps2_float(x * y); break;
        // The bits, not the floats: as floats GCC 15 makes it one maxss, which
        // gives 0 for a denormal, and small whole numbers go through here.
        case MAX: o.u[k] = a.f[k] > b.f[k] ? a.u[k] : b.u[k]; break;
        case MINI: o.u[k] = a.f[k] < b.f[k] ? a.u[k] : b.u[k]; break;
        }
        o.f[k] = ps2_float(o.f[k]);
    }
    if (kind != MAX && kind != MINI)
        set_flags(mask, o);
    if (to_acc) {
        for (int k = 0; k < 4; k++)
            if (has(mask, k))
                acc.f[k] = o.f[k];
    } else {
        result(fd(c), mask, o);
    }
    return true;
}

// The lower instructions macro mode shares: SPECIAL1 0x30-0x35 and SPECIAL2
// from 0x30 on.
bool Vu::lower_special(uint32_t c)
{
    const int f = c & 0x3F;
    const int it = ft(c) & 15, is = fs(c) & 15, id = fd(c) & 15;
    switch (f) {
    case 0x30: set_vi(id, vi[is] + vi[it], true); return true;
    case 0x31: set_vi(id, vi[is] - vi[it], true); return true;
    case 0x32: set_vi(it, vi[is] + ((int32_t)(c << 21) >> 27), true); return true;
    case 0x34: set_vi(id, vi[is] & vi[it], true); return true;
    case 0x35: set_vi(id, vi[is] | vi[it], true); return true;
    }
    if (f < 0x3C)
        return false;

    const uint32_t mask = dest(c);
    const int fsf = c >> 21 & 3, ftf = c >> 23 & 3;
    const VuReg a = vf[fs(c)], t = vf[ft(c)];
    VuReg o = {};
    bool write = false;
    VuReg *at;
    float sum;
    switch (special2(c)) {
    case 0x30: o = a; write = true; break;                      // MOVE
    case 0x31:                                                  // MR32
        for (int k = 0; k < 4; k++)
            o.u[k] = a.u[(k + 1) & 3];
        write = true;
        break;
    case 0x34:                                                  // LQI
        o = ((VuReg *)mem)[vi[is] & mem_mask];
        write = true;
        set_vi(is, vi[is] + 1, true);
        break;
    case 0x35:                                                  // SQI
        at = &((VuReg *)mem)[vi[it] & mem_mask];
        for (int k = 0; k < 4; k++)
            if (has(mask, k))
                at->u[k] = a.u[k];
        set_vi(it, vi[it] + 1, true);
        break;
    case 0x36:                                                  // LQD
        set_vi(is, vi[is] - 1, true);
        o = ((VuReg *)mem)[vi[is] & mem_mask];
        write = true;
        break;
    case 0x37:                                                  // SQD
        set_vi(it, vi[it] - 1, true);
        at = &((VuReg *)mem)[vi[it] & mem_mask];
        for (int k = 0; k < 4; k++)
            if (has(mask, k))
                at->u[k] = a.u[k];
        break;
    case 0x38: set_q(divide(a.f[fsf], t.f[ftf]), 7); break;     // DIV
    case 0x39: set_q(root(t.f[ftf]), 7); break;                 // SQRT
    case 0x3A: set_q(divide(a.f[fsf], root(t.f[ftf])), 13); break;  // RSQRT
    case 0x3B: wait_q(); break;                                 // WAITQ
    case 0x3C: set_vi(it, a.u[fsf], false); break;              // MTIR
    case 0x3D:                                                  // MFIR
        for (int k = 0; k < 4; k++)
            o.i[k] = (int16_t)vi[is];
        write = true;
        break;
    case 0x3E:                                                  // ILWR
        for (int k = 0; k < 4; k++)
            if (has(mask, k))
                set_vi(it, ((VuReg *)mem)[vi[is] & mem_mask].u[k], false);
        break;
    case 0x3F:                                                  // ISWR
        for (int k = 0; k < 4; k++)
            if (has(mask, k))
                ((VuReg *)mem)[vi[is] & mem_mask].u[k] = vi[it];
        break;
    case 0x40:                                                  // RNEXT
        r = 0x3F800000 | (((r << 1) | ((r >> 4 ^ r >> 22) & 1)) & 0x7FFFFF);
        // fallthrough
    case 0x41:                                                  // RGET
        for (int k = 0; k < 4; k++)
            o.u[k] = r;
        write = true;
        break;
    case 0x42: r = 0x3F800000 | (a.u[fsf] & 0x7FFFFF); break;   // RINIT
    case 0x43: r = 0x3F800000 | ((r ^ a.u[fsf]) & 0x7FFFFF); break;  // RXOR
    default:
        if (!m_micro)
            return false;
        sum = ps2_float(in(a.f[0]) * in(a.f[0]) + in(a.f[1]) * in(a.f[1]) + in(a.f[2]) * in(a.f[2]));
        switch (special2(c)) {
        case 0x64:                                              // MFP
            for (int k = 0; k < 4; k++)
                o.f[k] = p.f[0];
            write = true;
            break;
        case 0x68: set_vi(it, top, false); break;               // XTOP
        case 0x69: set_vi(it, itop, false); break;              // XITOP
        case 0x6C:                                              // XGKICK
            if (xgkick)
                xgkick(*this, vi[is] & mem_mask);
            break;
        case 0x70: set_p(sum, 11); break;                       // ESADD
        case 0x71: set_p(divide(1.0f, sum), 18); break;         // ERSADD
        case 0x72: set_p(root(sum), 18); break;                 // ELENG
        case 0x73: set_p(divide(1.0f, root(sum)), 24); break;   // ERLENG
        case 0x74: set_p(atan2f(in(a.f[1]), in(a.f[0])), 54); break;    // EATANxy
        case 0x75: set_p(atan2f(in(a.f[2]), in(a.f[0])), 54); break;    // EATANxz
        case 0x76: set_p(in(a.f[0]) + in(a.f[1]) + in(a.f[2]) + in(a.f[3]), 12); break;  // ESUM
        case 0x78: set_p(root(a.f[fsf]), 12); break;            // ESQRT
        case 0x79: set_p(divide(1.0f, root(a.f[fsf])), 18); break;      // ERSQRT
        case 0x7A: set_p(divide(1.0f, a.f[fsf]), 12); break;    // ERCPR
        case 0x7B: wait_p(); break;                             // WAITP
        case 0x7C: set_p(sinf(in(a.f[fsf])), 29); break;        // ESIN
        case 0x7D: set_p(atanf(in(a.f[fsf])), 54); break;       // EATAN
        case 0x7E: set_p(expf(-in(a.f[fsf])), 44); break;       // EEXP
        default: return false;
        }
    }
    if (write && ft(c)) {
        for (int k = 0; k < 4; k++)
            if (has(mask, k)) {
                vf[ft(c)].u[k] = o.u[k];
                m_vf_ready[ft(c)][k] = m_cycle + 4;
            }
    }
    return true;
}

bool Vu::lower(uint32_t c, uint32_t pc, int32_t &branch)
{
    const int it = ft(c) & 15, is = fs(c) & 15;
    const uint32_t mask = dest(c);
    const int32_t imm11 = (int32_t)(c << 21) >> 21;
    const uint32_t imm15 = (c >> 10 & 0x7800) | (c & 0x7FF);
    const uint32_t imm12 = (c >> 10 & 0x800) | (c & 0x7FF);
    const uint32_t imm24 = c & 0xFFFFFF;
    const int32_t target = (int32_t)((pc + 1 + imm11) & micro_mask);
    VuReg *at;
    switch (c >> 25) {
    case 0x00:                                                  // LQ
        at = &((VuReg *)mem)[(vi[is] + imm11) & mem_mask];
        if (ft(c)) {
            for (int k = 0; k < 4; k++)
                if (has(mask, k)) {
                    vf[ft(c)].u[k] = at->u[k];
                    m_vf_ready[ft(c)][k] = m_cycle + 4;
                }
        }
        return true;
    case 0x01:                                                  // SQ
        at = &((VuReg *)mem)[(vi[it] + imm11) & mem_mask];
        for (int k = 0; k < 4; k++)
            if (has(mask, k))
                at->u[k] = vf[fs(c)].u[k];
        return true;
    case 0x04:                                                  // ILW
        at = &((VuReg *)mem)[(vi[is] + imm11) & mem_mask];
        for (int k = 0; k < 4; k++)
            if (has(mask, k))
                set_vi(it, at->u[k], false);
        return true;
    case 0x05:                                                  // ISW
        at = &((VuReg *)mem)[(vi[is] + imm11) & mem_mask];
        for (int k = 0; k < 4; k++)
            if (has(mask, k))
                at->u[k] = vi[it];
        return true;
    case 0x08: set_vi(it, vi[is] + imm15, true); return true;   // IADDIU
    case 0x09: set_vi(it, vi[is] - imm15, true); return true;   // ISUBIU
    case 0x10: set_vi(1, clip == imm24, false); return true;    // FCEQ
    case 0x11:                                                  // FCSET
        clip = imm24;
        for (Flags &f : m_flags)
            f.clip = imm24;
        return true;
    case 0x12: set_vi(1, (clip & imm24) != 0, false); return true;              // FCAND
    case 0x13: set_vi(1, ((clip | imm24) & 0xFFFFFF) == 0xFFFFFF, false); return true;  // FCOR
    case 0x14: set_vi(it, (status & 0xFFF) == imm12, false); return true;       // FSEQ
    case 0x15:                                                  // FSSET
        for (Flags &f : m_flags)
            f.status = (f.status & 0x3F) | (imm12 & 0xFC0);
        status = (status & 0x3F) | (imm12 & 0xFC0);
        return true;
    case 0x16: set_vi(it, status & imm12, false); return true;  // FSAND
    case 0x17: set_vi(it, (status & 0xFFF) | imm12, false); return true;        // FSOR
    case 0x18: read_mac(); set_vi(it, mac == vi[is], false); return true;   // FMEQ
    case 0x1A: read_mac(); set_vi(it, mac & vi[is], false); return true;    // FMAND
    case 0x1B: read_mac(); set_vi(it, mac | vi[is], false); return true;    // FMOR
    case 0x1C: set_vi(it, clip & 0xFFF, false); return true;    // FCGET
    case 0x20: branch = target; return true;                    // B
    case 0x21: set_vi(it, pc + 2, false); branch = target; return true;         // BAL
    case 0x24: branch = vi[is] & micro_mask; return true;       // JR
    case 0x25:                                                  // JALR
        branch = vi[is] & micro_mask;
        set_vi(it, pc + 2, false);
        return true;
    case 0x28: if (branch_vi(it) == branch_vi(is)) branch = target; return true;    // IBEQ
    case 0x29: if (branch_vi(it) != branch_vi(is)) branch = target; return true;    // IBNE
    case 0x2C: if ((int16_t)branch_vi(is) < 0) branch = target; return true;        // IBLTZ
    case 0x2D: if ((int16_t)branch_vi(is) > 0) branch = target; return true;        // IBGTZ
    case 0x2E: if ((int16_t)branch_vi(is) <= 0) branch = target; return true;       // IBLEZ
    case 0x2F: if ((int16_t)branch_vi(is) >= 0) branch = target; return true;       // IBGEZ
    case 0x40: return lower_special(c);
    }
    return false;
}

bool Vu::macro(uint32_t c)
{
    m_micro = false;
    int f = c & 0x3F;
    if (f < 0x30 || (f >= 0x3C && special2(c) < 0x30))
        return upper(c);
    return lower_special(c);
}

// A program starts with the pipelines empty.
void Vu::start_run()
{
    m_micro = true;
    m_cycle = 16;
    memset(m_vf_ready, 0, sizeof m_vf_ready);
    m_q_ready = m_p_ready = 0;
    m_vi_old_reg = -1;
    for (Flags &f : m_flags)
        f = {0, mac, status, clip, 0, {}};
    m_flag_pos = m_flag_seen = 8;
}

#ifdef ROR_VU_CHECK
bool Vu::run_plain(uint32_t pc)
{
    pc &= micro_mask;
    m_micro = true;
    start_run();
    int32_t branch = -1, next = -1;     // targets: taken by this instruction, by the one before
    int left = -1;                      // instructions left once E is seen
    for (uint64_t n = 0; n < 4000000 && left != 0; n++) {
        const uint32_t *w = (const uint32_t *)(micro + 8 * pc);
        const uint32_t low = w[0], up = w[1];
        const bool imm = up >> 31;
        bad_pc = pc;
        wait_vf(up, low, !imm);
        if (!imm && waits_q(low))
            wait_q();
        tick();
        branch = -1;
        m_out.reg = -1;
        if (!upper(up))
            return m_micro = false;
        if (imm)
            i.u[0] = low;
        else if (low != 0x8000033C && !lower(low, pc, branch))
            return m_micro = false;
        if (m_out.reg > 0) {
            for (int k = 0; k < 4; k++)
                if (has(m_out.mask, k)) {
                    vf[m_out.reg].u[k] = m_out.v.u[k];
                    m_vf_ready[m_out.reg][k] = m_cycle + 4;
                }
        }
        if (left > 0)
            left--;
        if (up & 0x40000000)
            left = 1;
        pc = next >= 0 ? (uint32_t)next : (pc + 1) & micro_mask;
        next = branch;
        m_cycle++;
    }
    next_pc = pc;
    // What is still in the pipelines comes out.
    m_cycle += 64;
    tick();
    m_micro = false;
    return left == 0;
}
#endif

// ------------------------------------------------------------ run()

// A program's instructions are decoded the first time they run, and work on
// the four elements at once. Only what a program can see is timed: the flags,
// Q and P are brought up to date when an instruction reads them.
#ifdef __i386__
#define VU_OP __attribute__((regparm(2)))       // not through the stack
#else
#define VU_OP
#endif
struct Vu::Op {
    VU_OP __m128 (*up)(Vu &, const Op &);       // null: nothing to do
    VU_OP bool (*low)(Vu &, const Op &);        // the same
    VU_OP __m128 (*quiet)(Vu &, const Op &);    // `up` without its flags, null: it sets none
    uint32_t code;                  // the lower instruction, or I's new value
    int16_t imm;
    uint16_t pc;
    uint8_t fs, ft, bc, dest;       // the upper instruction's
    uint8_t out;                    // the register it writes, 0: none
    uint8_t wait[4], elements[4];   // registers either instruction waits for, and what of them
    uint8_t lfs, lft, lfd, ldest;   // the lower instruction's
    bool waits;                     // any but register 0
    bool wait_q;                    // for the divider: both instructions wait
    bool moves;                     // it can move the cycle
    bool end;
    bool alone;                     // it branches or ends
    bool decoded;
    uint16_t row;                   // instructions from here on that do not
};

struct VuFast {
    typedef Vu::Op Op;

    static __m128 clamp(__m128 v)   // ps2_float
    {
        const __m128i x = _mm_castps_si128(v), magnitude = _mm_set1_epi32(0x7FFFFFFF);
        return _mm_castsi128_ps(_mm_or_si128(_mm_andnot_si128(magnitude, x),
                                             _mm_min_epi32(_mm_and_si128(x, magnitude), _mm_set1_epi32(0x7F7FFFFF))));
    }
    static __m128 load(const VuReg &r) { return _mm_loadu_ps(r.f); }
    static __m128 mask_of(uint32_t dest)
    {
        alignas(16) static const int32_t masks[16][4] = {
            {0, 0, 0, 0}, {0, 0, 0, -1}, {0, 0, -1, 0}, {0, 0, -1, -1}, {0, -1, 0, 0}, {0, -1, 0, -1}, {0, -1, -1, 0}, {0, -1, -1, -1},
            {-1, 0, 0, 0}, {-1, 0, 0, -1}, {-1, 0, -1, 0}, {-1, 0, -1, -1}, {-1, -1, 0, 0}, {-1, -1, 0, -1}, {-1, -1, -1, 0}, {-1, -1, -1, -1}};
        return _mm_load_ps((const float *)masks[dest]);
    }
    static void store(VuReg &r, __m128 v, uint32_t dest)    // the elements of `dest`
    {
        if (dest == 15) {
            _mm_storeu_ps(r.f, v);
            return;
        }
        _mm_storeu_ps(r.f, _mm_blendv_ps(load(r), v, mask_of(dest)));
    }

    static void flags(Vu &v, uint32_t mask, __m128 o)
    {
        if (!v.m_reads_flags)
            return;
        if (!v.m_reads_status) {        // VU1's: read once in some forty
            Vu::Flags &f = v.m_flags[(v.m_flag_pos - 1) % 8];
            const uint32_t at = v.m_cycle + 4;
            Vu::Flags &to = f.at == at ? f : v.m_flags[v.m_flag_pos++ % 8];
            to.clip = f.clip;
            to.status = f.status;
            to.at = at;
            to.late = 16 | mask;
            _mm_storeu_ps(to.of.f, o);
            return;
        }
        static const uint8_t swap[16] = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};
        const __m128i magnitude = _mm_and_si128(_mm_castps_si128(o), _mm_set1_epi32(0x7FFFFFFF));
        const uint32_t sign = swap[_mm_movemask_ps(o)] & mask;
        const uint32_t zero = swap[_mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(magnitude, _mm_setzero_si128())))] & mask;
        const uint32_t over = swap[_mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(magnitude, _mm_set1_epi32(0x7F7FFFFF))))] & mask;
        const uint32_t s = (zero ? 1 : 0) | (sign ? 2 : 0) | (over ? 8 : 0);
        push(v, zero | sign << 4 | over << 12, true, s);
    }
    static void push(Vu &v, uint32_t mac, bool fmac, uint32_t bits)
    {
        Vu::Flags &f = v.m_flags[(v.m_flag_pos - 1) % 8];
        const uint32_t status = fmac ? (f.status & 0xFF0) | bits | bits << 6 : f.status;
        const Vu::Flags next = {v.m_cycle + 4, fmac ? mac : f.mac, status, fmac ? f.clip : (f.clip << 6 | bits) & 0xFFFFFF, fmac ? 0 : f.late, f.of};
        if (f.at == next.at)
            f = next;
        else
            v.m_flags[v.m_flag_pos++ % 8] = next;
    }

    // ---- upper instructions: the result, written after the lower one

    enum Kind { ADD, SUB, MADD, MSUB, MAX, MINI, MUL };
    enum Source { ELEMENT, Q, I, WHOLE };

    template <int KIND, int SOURCE, bool ACC, bool FLAGS> VU_OP static __m128 fmac(Vu &v, const Op &o)
    {
        const __m128 a = load(v.vf[o.fs]);
        __m128 b, r;
        if (SOURCE == Q)
            v.tick_q();
        switch (SOURCE) {
        case ELEMENT: b = _mm_set1_ps(v.vf[o.ft].f[o.bc]); break;
        case Q: b = _mm_set1_ps(v.q.f[0]); break;
        case I: b = _mm_set1_ps(v.i.f[0]); break;
        default: b = load(v.vf[o.ft]); break;
        }
        switch (KIND) {
        case ADD: r = _mm_add_ps(clamp(a), clamp(b)); break;
        case SUB: r = _mm_sub_ps(clamp(a), clamp(b)); break;
        case MUL: r = _mm_mul_ps(clamp(a), clamp(b)); break;
        case MADD: r = _mm_add_ps(load(v.acc), _mm_mul_ps(clamp(a), clamp(b))); break;
        case MSUB: r = _mm_sub_ps(load(v.acc), _mm_mul_ps(clamp(a), clamp(b))); break;
        // Not _mm_max_ps: it would give 0 for a denormal, and small whole
        // numbers go through here.
        case MAX: r = _mm_blendv_ps(b, a, _mm_cmpgt_ps(a, b)); break;
        default: r = _mm_blendv_ps(b, a, _mm_cmplt_ps(a, b)); break;
        }
        // Finite numbers give finite ones: results are truncated (FloatMode),
        // so too large a one is the largest there is. And ACC only has results.
        if (KIND == MAX || KIND == MINI)
            r = clamp(r);
        else if (FLAGS)
            flags(v, o.dest, r);
        if (ACC)
            store(v.acc, r, o.dest);
        return r;
    }
    template <bool ACC, bool FLAGS> VU_OP static __m128 outer(Vu &v, const Op &o)     // OPMULA, OPMSUB
    {
        const __m128 a = clamp(load(v.vf[o.fs])), b = clamp(load(v.vf[o.ft]));
        __m128 r = _mm_mul_ps(_mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1)), _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 1, 0, 2)));
        if (!ACC)
            r = _mm_sub_ps(load(v.acc), r);
        if (FLAGS)
            flags(v, 0xE, r);
        if (ACC)
            store(v.acc, r, o.dest);
        return r;
    }
    VU_OP static __m128 itof(Vu &v, const Op &o)
    {
        static const float s[4] = {1.0f, 1 / 16.0f, 1 / 4096.0f, 1 / 32768.0f};
        return _mm_mul_ps(_mm_cvtepi32_ps(_mm_castps_si128(load(v.vf[o.fs]))), _mm_set1_ps(s[o.bc]));
    }
    VU_OP static __m128 ftoi(Vu &v, const Op &o)
    {
        static const float s[4] = {1.0f, 16.0f, 4096.0f, 32768.0f};
        const __m128 x = _mm_mul_ps(clamp(load(v.vf[o.fs])), _mm_set1_ps(s[o.bc]));
        // Too large gives 0x80000000, which the xor turns into 0x7FFFFFFF.
        return _mm_xor_ps(_mm_castsi128_ps(_mm_cvttps_epi32(x)), _mm_cmpge_ps(x, _mm_set1_ps(2147483648.0f)));
    }
    VU_OP static __m128 absolute(Vu &v, const Op &o)
    {
        return _mm_and_ps(load(v.vf[o.fs]), _mm_castsi128_ps(_mm_set1_epi32(0x7FFFFFFF)));
    }
    VU_OP static __m128 clip(Vu &v, const Op &o)
    {
        static const uint8_t spread[8] = {0x00, 0x01, 0x04, 0x05, 0x10, 0x11, 0x14, 0x15};
        const __m128 a = clamp(load(v.vf[o.fs]));
        const float w = fabsf(in(v.vf[o.ft].f[3]));
        const int above = _mm_movemask_ps(_mm_cmpgt_ps(a, _mm_set1_ps(w))) & 7;
        const int below = _mm_movemask_ps(_mm_cmplt_ps(a, _mm_set1_ps(-w))) & 7;
        push(v, 0, false, spread[above] | spread[below] << 1);
        return a;
    }

    template <int KIND, int SOURCE> static void pick(Op &o, bool acc)
    {
        o.up = acc ? fmac<KIND, SOURCE, true, true> : fmac<KIND, SOURCE, false, true>;
        if (KIND != MAX && KIND != MINI)
            o.quiet = acc ? fmac<KIND, SOURCE, true, false> : fmac<KIND, SOURCE, false, false>;
    }
    template <int SOURCE> static void pick(Op &o, int kind, bool acc)
    {
        switch (kind) {
        case ADD: pick<ADD, SOURCE>(o, acc); break;
        case SUB: pick<SUB, SOURCE>(o, acc); break;
        case MADD: pick<MADD, SOURCE>(o, acc); break;
        case MSUB: pick<MSUB, SOURCE>(o, acc); break;
        case MAX: pick<MAX, SOURCE>(o, acc); break;
        case MINI: pick<MINI, SOURCE>(o, acc); break;
        default: pick<MUL, SOURCE>(o, acc); break;
        }
    }
    static bool decode_upper(Op &o, uint32_t c)     // as Vu::upper
    {
        int op = c & 0x3F;
        const bool acc = op >= 0x3C;
        o.quiet = nullptr;
        if (acc)
            op = special2(c);
        if (op > 0x30 || (op == 0x30 && !acc))
            return false;
        o.fs = (uint8_t)fs(c);
        o.ft = (uint8_t)ft(c);
        o.bc = op & 3;
        o.dest = (uint8_t)dest(c);
        o.out = acc ? 0 : (uint8_t)fd(c);
        if (acc && (op == 0x2F || op == 0x30)) {
            o.up = nullptr;
            o.out = 0;
        } else if (acc && op >= 0x10 && op <= 0x1D && !(op >= 0x18 && op < 0x1C) && op != 0x1C) {
            o.up = op < 0x14 ? itof : op < 0x18 ? ftoi : absolute;
            o.out = o.ft;
        } else if (acc && op == 0x1F) {
            o.up = clip;
        } else if (acc && op == 0x2B) {
            return false;
        } else if (op == 0x2E) {
            o.up = acc ? outer<true, true> : outer<false, true>;
            o.quiet = acc ? outer<true, false> : outer<false, false>;
            o.dest = 0xE;
        } else if (op < 0x1C) {
            static const uint8_t kinds[7] = {ADD, SUB, MADD, MSUB, MAX, MINI, MUL};
            pick<ELEMENT>(o, kinds[op >> 2], acc);
        } else if (op < 0x28) {
            static const uint8_t kinds[12] = {MUL, MAX, MUL, MINI, ADD, MADD, ADD, MADD, SUB, MSUB, SUB, MSUB};
            static const uint8_t from_i[12] = {0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1};
            if (from_i[op - 0x1C])
                pick<I>(o, kinds[op - 0x1C], acc);
            else
                pick<Q>(o, kinds[op - 0x1C], acc);
        } else {
            static const uint8_t kinds[8] = {ADD, MADD, MUL, MAX, SUB, MSUB, 0, MINI};
            pick<WHOLE>(o, kinds[op - 0x28], acc);
        }
        return true;
    }

    // ---- lower instructions: the frequent ones; lower() does the others

    static VuReg &memory(Vu &v, uint32_t at) { return ((VuReg *)v.mem)[at & v.mem_mask]; }
    static void ready(Vu &v, int reg, uint32_t dest, uint32_t at)
    {
        __m128i *const to = (__m128i *)v.m_vf_ready[reg];
        const __m128 old = _mm_castsi128_ps(_mm_loadu_si128(to));
        _mm_storeu_si128(to, _mm_castps_si128(_mm_blendv_ps(old, _mm_castsi128_ps(_mm_set1_epi32((int)at)), mask_of(dest))));
    }
    static void write(Vu &v, const Op &o, __m128 x)
    {
        if (o.lft) {
            store(v.vf[o.lft], x, o.ldest);
            ready(v, o.lft, o.ldest, v.m_cycle + 4);
        }
    }
    VU_OP static bool set_i(Vu &v, const Op &o)
    {
        v.i.u[0] = o.code;
        return true;
    }
    VU_OP static bool other(Vu &v, const Op &o)
    {
        v.tick();
        return v.lower(o.code, o.pc, v.m_branch);
    }
    VU_OP static bool lq(Vu &v, const Op &o) { write(v, o, load(memory(v, v.vi[o.lfs & 15] + o.imm))); return true; }
    VU_OP static bool sq(Vu &v, const Op &o) { store(memory(v, v.vi[o.lft & 15] + o.imm), load(v.vf[o.lfs]), o.ldest); return true; }
    VU_OP static bool lqi(Vu &v, const Op &o)
    {
        const int is = o.lfs & 15;
        write(v, o, load(memory(v, v.vi[is])));
        v.set_vi(is, v.vi[is] + 1, true);
        return true;
    }
    VU_OP static bool sqi(Vu &v, const Op &o)
    {
        const int it = o.lft & 15;
        store(memory(v, v.vi[it]), load(v.vf[o.lfs]), o.ldest);
        v.set_vi(it, v.vi[it] + 1, true);
        return true;
    }
    VU_OP static bool move(Vu &v, const Op &o) { write(v, o, load(v.vf[o.lfs])); return true; }
    VU_OP static bool mr32(Vu &v, const Op &o)
    {
        const __m128 a = load(v.vf[o.lfs]);
        write(v, o, _mm_shuffle_ps(a, a, _MM_SHUFFLE(0, 3, 2, 1)));
        return true;
    }
    VU_OP static bool iadd(Vu &v, const Op &o) { v.set_vi(o.lfd & 15, v.vi[o.lfs & 15] + v.vi[o.lft & 15], true); return true; }
    VU_OP static bool iaddi(Vu &v, const Op &o) { v.set_vi(o.lft & 15, v.vi[o.lfs & 15] + o.imm, true); return true; }
    VU_OP static bool b(Vu &v, const Op &o) { v.m_branch = o.imm; return true; }
    VU_OP static bool ibeq(Vu &v, const Op &o)
    {
        if (v.branch_vi(o.lft & 15) == v.branch_vi(o.lfs & 15))
            v.m_branch = o.imm;
        return true;
    }
    VU_OP static bool ilw(Vu &v, const Op &o) { v.set_vi(o.lft & 15, memory(v, v.vi[o.lfs & 15] + o.imm).u[o.lfd], false); return true; }
    VU_OP static bool isw(Vu &v, const Op &o) { memory(v, v.vi[o.lfs & 15] + o.imm).u[o.lfd] = v.vi[o.lft & 15]; return true; }
    VU_OP static bool isub(Vu &v, const Op &o) { v.set_vi(o.lfd & 15, v.vi[o.lfs & 15] - v.vi[o.lft & 15], true); return true; }
    VU_OP static bool iand(Vu &v, const Op &o) { v.set_vi(o.lfd & 15, v.vi[o.lfs & 15] & v.vi[o.lft & 15], true); return true; }
    VU_OP static bool ior(Vu &v, const Op &o) { v.set_vi(o.lfd & 15, v.vi[o.lfs & 15] | v.vi[o.lft & 15], true); return true; }
    VU_OP static bool bal(Vu &v, const Op &o) { v.set_vi(o.lft & 15, o.pc + 2, false); v.m_branch = o.imm; return true; }
    VU_OP static bool jr(Vu &v, const Op &o) { v.m_branch = v.vi[o.lfs & 15] & v.micro_mask; return true; }
    template <int KIND> VU_OP static bool ibz(Vu &v, const Op &o)     // IBLTZ, IBGTZ, IBLEZ, IBGEZ
    {
        const int16_t i = (int16_t)v.branch_vi(o.lfs & 15);
        if (KIND == 0 ? i < 0 : KIND == 1 ? i > 0 : KIND == 2 ? i <= 0 : i >= 0)
            v.m_branch = o.imm;
        return true;
    }
    VU_OP static bool fmand(Vu &v, const Op &o)
    {
        v.tick();
        v.read_mac();
        v.set_vi(o.lft & 15, v.mac & v.vi[o.lfs & 15], false);
        return true;
    }
    VU_OP static bool fcand(Vu &v, const Op &o)
    {
        v.tick();
        v.set_vi(1, (v.clip & o.code & 0xFFFFFF) != 0, false);
        return true;
    }
    VU_OP static bool div(Vu &v, const Op &o)
    {
        v.set_q(divide(v.vf[o.lfs].f[o.code >> 21 & 3], v.vf[o.lft].f[o.code >> 23 & 3]), 7);
        return true;
    }
    VU_OP static bool ibne(Vu &v, const Op &o)
    {
        if (v.branch_vi(o.lft & 15) != v.branch_vi(o.lfs & 15))
            v.m_branch = o.imm;
        return true;
    }

    static void decode_lower(const Vu &v, Op &o, uint32_t c)
    {
        const int32_t imm11 = (int32_t)(c << 21) >> 21;
        const uint32_t imm15 = (c >> 10 & 0x7800) | (c & 0x7FF);
        o.lfs = (uint8_t)fs(c);
        o.lft = (uint8_t)ft(c);
        o.lfd = (uint8_t)fd(c);
        o.imm = (int16_t)imm11;
        o.ldest = (uint8_t)dest(c);
        o.low = c == 0x8000033C ? nullptr : other;
        switch (c >> 25) {
        case 0x00: o.low = lq; break;
        case 0x01: o.low = sq; break;
        case 0x04: case 0x05: {     // of one element; ILW of more is the last one's
            const int one = o.ldest == 8 ? 0 : o.ldest == 4 ? 1 : o.ldest == 2 ? 2 : o.ldest == 1 ? 3 : -1;
            if (one < 0)
                break;
            o.low = c >> 25 == 0x04 ? ilw : isw;
            o.lfd = (uint8_t)one;
            break;
        }
        case 0x12: o.low = fcand; break;
        case 0x1A: o.low = fmand; break;
        case 0x24: o.low = jr; break;
        case 0x08: o.low = iaddi; o.imm = (int16_t)imm15; break;
        case 0x09: o.low = iaddi; o.imm = (int16_t)-(int32_t)imm15; break;
        case 0x20: case 0x21: case 0x28: case 0x29: case 0x2C: case 0x2D: case 0x2E: case 0x2F:
            switch (c >> 25) {
            case 0x20: o.low = b; break;
            case 0x21: o.low = bal; break;
            case 0x28: o.low = ibeq; break;
            case 0x29: o.low = ibne; break;
            case 0x2C: o.low = ibz<0>; break;
            case 0x2D: o.low = ibz<1>; break;
            case 0x2E: o.low = ibz<2>; break;
            default: o.low = ibz<3>; break;
            }
            o.imm = (int16_t)((o.pc + 1 + imm11) & v.micro_mask);
            break;
        case 0x40:
            if ((c & 0x3F) == 0x30) {
                o.low = iadd;
            } else if ((c & 0x3F) == 0x31) {
                o.low = isub;
            } else if ((c & 0x3F) == 0x34) {
                o.low = iand;
            } else if ((c & 0x3F) == 0x35) {
                o.low = ior;
            } else if ((c & 0x3F) == 0x32) {
                o.low = iaddi;
                o.imm = (int16_t)((int32_t)(c << 21) >> 27);
            } else if ((c & 0x3F) >= 0x3C && c != 0x8000033C) {
                switch (special2(c)) {
                case 0x30: o.low = move; break;
                case 0x31: o.low = mr32; break;
                case 0x34: o.low = lqi; break;
                case 0x35: o.low = sqi; break;
                case 0x38: o.low = div; break;
                }
            }
            break;
        }
    }

    static bool decode(const Vu &v, Op &o, uint32_t pc)
    {
        const uint32_t *w = (const uint32_t *)(v.micro + 8 * pc), low = w[0], up = w[1];
        const bool imm = up >> 31;
        o.code = low;
        o.pc = (uint16_t)pc;
        if (!decode_upper(o, up))
            return false;
        if (imm)
            o.low = set_i;
        else
            decode_lower(v, o, low);
        memset(o.wait, 0, sizeof o.wait);           // register 0 is always ready
        memset(o.elements, 0, sizeof o.elements);
        o.waits = reads(up, low, !imm, o.wait, o.elements) != 0;
        o.wait_q = !imm && waits_q(low);
        o.end = up >> 30 & 1;
        o.alone = o.end || (!imm && low >> 25 >= 0x20 && low >> 25 <= 0x2F);
        o.moves = o.wait_q || o.low == other;
        o.row = 0;
        return o.decoded = true;
    }

    // One instruction. `cycle` is v.m_cycle, which the divider moves too.
    static inline __attribute__((always_inline)) bool step(Vu &v, const Op &o, uint32_t &cycle)
    {
        if (o.waits) {
            const auto at = [&](int w) { return _mm_and_si128(_mm_loadu_si128((const __m128i *)v.m_vf_ready[o.wait[w]]), _mm_castps_si128(mask_of(o.elements[w]))); };
            __m128i m = _mm_max_epi32(_mm_max_epi32(at(0), at(1)), _mm_max_epi32(at(2), at(3)));
            m = _mm_max_epi32(m, _mm_shuffle_epi32(m, _MM_SHUFFLE(1, 0, 3, 2)));
            m = _mm_max_epi32(m, _mm_shuffle_epi32(m, _MM_SHUFFLE(2, 3, 0, 1)));
            uint32_t last[4];
            _mm_storeu_si128((__m128i *)last, m);
            cycle = std::max(cycle, last[0]);
        }
        v.m_cycle = cycle;
        if (o.wait_q)
            v.wait_q();
        const __m128 result = o.up ? o.up(v, o) : _mm_setzero_ps();
        if (o.low && !o.low(v, o))
            return false;
        if (o.moves)
            cycle = v.m_cycle;
        if (o.out) {
            store(v.vf[o.out], result, o.dest);
            ready(v, o.out, o.dest, cycle + 4);
        }
        cycle++;
        return true;
    }

#ifdef VU_CALLS
    // A call to a function read from a table costs some 20 cycles whenever it
    // is not the last one's (measured on a Ryzen under Windows), more than
    // most instructions here; step() makes two. So each row becomes
    // code that only calls: known functions, one after the other. A row goes
    // on to the first branch and the instruction after it.
    struct Calls {
        typedef VU_OP bool (*Row)(Vu &);
        enum { SIZE = 1 << 20, LONGEST = 64 };      // instructions of a row
        uint8_t *code, *at;
        struct { Row row; uint32_t many; } rows[2048];

        static bool allow(uint8_t *p, bool run)     // to write, or to run
        {
#ifdef _WIN32
            DWORD old;
            return VirtualProtect(p, SIZE, run ? PAGE_EXECUTE_READ : PAGE_READWRITE, &old);
#else
            return !mprotect(p, SIZE, run ? PROT_READ | PROT_EXEC : PROT_READ | PROT_WRITE);
#endif
        }
        static Calls *make()
        {
#ifdef _WIN32
            uint8_t *const p = (uint8_t *)VirtualAlloc(nullptr, SIZE, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
#else
            uint8_t *p = (uint8_t *)mmap(nullptr, SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            if (p == MAP_FAILED)
                p = nullptr;
#endif
            if (!p || !allow(p, true)) {
                log("VU1: no memory for code; slower");
                return nullptr;
            }
            Calls *const c = new Calls;             // as long-lived as the unit
            c->code = p;
            c->forget();
            return c;
        }
        void forget()
        {
            at = code;
            memset(rows, 0, sizeof rows);
        }

        void byte(int b) { *at++ = (uint8_t)b; }
        void word(uint32_t w) { memcpy(at, &w, 4); at += 4; }
        void call(const void *f, const Op &o)
        {
            byte(0x89); byte(0xD8);                 // mov eax, ebx
            byte(0xBA); word((uint32_t)(uintptr_t)&o);      // mov edx, o
            byte(0xE8); word((uint32_t)((uintptr_t)f - (uintptr_t)at - 4));  // call f
        }
        // An instruction with one of the unit's members: [ebx + its place].
        void with(Vu &v, int reg, const void *member)
        {
            byte(0x83 | reg << 3);
            word((uint32_t)((const uint8_t *)member - (const uint8_t *)&v));
        }
        enum { EAX = 0, ESI = 6 };                  // and xmm0, xmm1

        // The k-th of a row of n. ESI has the cycle, and v.m_cycle too while a
        // function runs.
        void one(Vu &v, const Op *row, uint32_t k, uint32_t n)
        {
            const Op &o = row[k];
            // An instruction takes a cycle at least, and a result four: only
            // the last three and those before the row can be waited for. What
            // one instruction writes is ready at once: one element tells.
            for (int w = 0; w < 4 && o.wait[w]; w++) {
                uint32_t which = k < 4 ? o.elements[w] : 0;
                for (uint32_t b = k > 3 ? k - 3 : 0; b < k; b++) {
                    const uint32_t by_up = row[b].out == o.wait[w] ? row[b].dest & o.elements[w] : 0;
                    const uint32_t by_low = writes(row[b]) && row[b].lft == o.wait[w] ? row[b].ldest & o.elements[w] : 0;
                    which |= (by_up & (0u - by_up)) | (by_low & (0u - by_low));
                }
                for (int e = 0; e < 4; e++) {
                    if (!has(which, e))
                        continue;
                    byte(0x8B); with(v, EAX, &v.m_vf_ready[o.wait[w]][e]);  // mov eax, [ready]
                    byte(0x39); byte(0xF0);             // cmp eax, esi
                    byte(0x0F); byte(0x47); byte(0xF0); // cmova esi, eax
                }
            }
            byte(0x89); with(v, ESI, &v.m_cycle);   // mov [m_cycle], esi
            if (o.wait_q)
                call((const void *)wait_q, o);
            if (o.up)
                call(o.quiet && unseen(v, row, k, n) ? (const void *)o.quiet : (const void *)o.up, o);
            if (o.low) {
                if (o.out) {
                    byte(0x0F); byte(0x11); with(v, 0, &v.m_result);    // movups [m_result], xmm0
                }
                call((const void *)o.low, o);
                if (o.low == other) {               // it may not exist
                    byte(0x84); byte(0xC0);         // test al, al
                    byte(0x75); byte(LEAVE);        // jne over leave()
                    leave(v);
                }
                if (o.out) {
                    byte(0x0F); byte(0x10); with(v, 0, &v.m_result);    // movups xmm0, [m_result]
                }
            }
            if (o.moves) {
                byte(0x8B); with(v, ESI, &v.m_cycle);   // mov esi, [m_cycle]
            }
            if (o.out) {
                if (o.dest != 15) {                 // blendps's mask has x in bit 0: the elements that stay
                    const int keep = ~(o.dest >> 3 | (o.dest >> 1 & 2) | (o.dest << 1 & 4) | o.dest << 3) & 15;
                    byte(0x0F); byte(0x10); with(v, 1, &v.vf[o.out]);   // movups xmm1, [vf]
                    byte(0x66); byte(0x0F); byte(0x3A); byte(0x0C); byte(0xC1); byte(keep);     // blendps xmm0, xmm1, keep
                }
                byte(0x0F); byte(0x11); with(v, 0, &v.vf[o.out]);       // movups [vf], xmm0
                byte(0x8D); byte(0x46); byte(4);    // lea eax, [esi + 4]
                for (int e = 0; e < 4; e++)
                    if (has(o.dest, e)) {
                        byte(0x89); with(v, EAX, &v.m_vf_ready[o.out][e]);      // mov [ready], eax
                    }
            }
            byte(0x83); byte(0xC6); byte(1);        // add esi, 1
        }
        VU_OP static void wait_q(Vu &v, const Op &) { v.wait_q(); }
        // Can the lower one write a vector register?
        static bool writes(const Op &o) { return o.low == lq || o.low == lqi || o.low == move || o.low == mr32 || o.low == other; }

        // Does no one see the flags of the k-th? The next ones take their
        // place four cycles after the instruction that sets them.
        static bool unseen(const Vu &v, const Op *row, uint32_t k, uint32_t n)
        {
            if (v.m_reads_status)
                return false;
            uint32_t until = 0;                     // where the next flags are seen, 0: none yet
            for (uint32_t i = k; !until || i < until; i++) {
                if (i >= n || row[i].low == other || row[i].low == fmand)
                    return false;
                if (i == k || until)
                    continue;
                if (row[i].up == clip)
                    return false;                   // it takes these along
                if (row[i].quiet)
                    until = i + 5;
            }
            return true;
        }
        enum { LEAVE = 12 };                        // its bytes
        void leave(Vu &v)
        {
            byte(0x89); with(v, ESI, &v.m_cycle);   // mov [m_cycle], esi
            byte(0x83); byte(0xC4); byte(4);        // add esp, 4
            byte(0x5E);                             // pop esi
            byte(0x5B);                             // pop ebx
            byte(0xC3);                             // ret; al says if all went well
        }
        // The row at `pc`; `many` stays 0 if it has to go step by step.
        void add(Vu &v, uint32_t pc)
        {
            Op *const o = v.m_ops + pc;
            const uint32_t last = v.micro_mask;
            uint32_t n = std::min((uint32_t)o->row, (uint32_t)LONGEST);
            if (n == o->row && pc + n + 1 <= last && !o[n].end && o[n].decoded && o[n].alone) {
                if (!o[n + 1].decoded)
                    decode_row(v, pc + n + 1);
                if (o[n + 1].decoded && !o[n + 1].alone)
                    n += 2;                         // the branch, and what runs before it goes
            }
            if (!n || at + 384 * n + 64 > code + SIZE || !allow(code, false))
                return;
            uint8_t *const start = at;
            byte(0x53);                             // push ebx
            byte(0x56);                             // push esi
            byte(0x83); byte(0xEC); byte(4);        // sub esp, 4
            byte(0x89); byte(0xC3);                 // mov ebx, eax
            byte(0x8B); with(v, ESI, &v.m_cycle);   // mov esi, [m_cycle]
            for (uint32_t k = 0; k < n; k++)
                one(v, o, k, n);
            byte(0xB0); byte(1);                    // mov al, 1
            leave(v);
            allow(code, true);
            rows[pc].row = (Row)(void *)start;
            rows[pc].many = n;
        }
    };
#endif

    // Decodes from `pc` up to the first instruction that branches or ends.
    static bool decode_row(Vu &v, uint32_t pc)
    {
        uint32_t end = pc;
        while (end <= v.micro_mask && !v.m_ops[end].decoded && decode(v, v.m_ops[end], end) && !v.m_ops[end].alone)
            end++;
        uint32_t row = end <= v.micro_mask && v.m_ops[end].decoded ? v.m_ops[end].row : 0;
        while (end-- > pc)
            v.m_ops[end].row = (uint16_t)++row;
        return v.m_ops[pc].decoded;
    }

    static bool run(Vu &v, uint32_t pc)
    {
        if (v.m_new_code) {
            v.m_new_code = false;
            if (!v.m_ops)
                v.m_ops = new Op[v.micro_mask + 1];     // as long-lived as the unit
#ifdef VU_CALLS
            static Calls *calls;            // VU1's; VU0's programs are few and short
            if (v.micro_mask == 0x7FF) {
                if (!calls)
                    calls = Calls::make();
                else
                    calls->forget();
                v.m_calls = calls;
            }
#endif
            // The multiplier's flags are worked out only for code that reads
            // them (FS.., FM..): VU1's reads only some of FM... VU0's can go
            // to the EE.
            v.m_reads_flags = v.m_reads_status = v.micro_mask < 0x7FF;
            for (uint32_t k = 0; k <= v.micro_mask; k++) {
                const uint32_t *w = (const uint32_t *)(v.micro + 8 * k);
                v.m_reads_flags |= !(w[1] >> 31) && w[0] >> 25 >= 0x14 && w[0] >> 25 <= 0x1B;
                v.m_reads_status |= !(w[1] >> 31) && w[0] >> 25 >= 0x14 && w[0] >> 25 <= 0x17;
                v.m_ops[k].decoded = false;
            }
        }
        int32_t next = -1;                  // where the branch before this instruction goes
        int left = -1;                      // instructions left once E is seen
        uint32_t cycle = v.m_cycle;
        for (uint32_t n = 0; n < 4000000 && left != 0;) {
            Op *o = &v.m_ops[pc];
            if (!o->decoded && !decode_row(v, pc)) {
                v.bad_pc = pc;
                return false;
            }
#ifdef VU_CALLS
            if (next < 0 && left < 0 && v.m_calls) {
                auto &row = ((Calls *)v.m_calls)->rows[pc];
                if (!row.row && !row.many) {
                    ((Calls *)v.m_calls)->add(v, pc);
                    row.many = std::max(row.many, 1u);      // tried
                }
                if (row.row) {
                    v.m_branch = -1;
                    v.m_cycle = cycle;
                    if (!row.row(v)) {
                        v.bad_pc = pc;
                        return false;
                    }
                    cycle = v.m_cycle;
                    n += row.many;
                    pc = v.m_branch >= 0 ? (uint32_t)v.m_branch : (pc + row.many) & v.micro_mask;
                    continue;
                }
            }
#endif
            if (o->row && next < 0 && left < 0) {   // one after the other: nothing else to look at
                const uint32_t many = o->row;
                for (const Op *const end = o + many; o != end; o++)
                    if (!step(v, *o, cycle)) {
                        v.bad_pc = o->pc;
                        return false;
                    }
                n += many;
                pc = (pc + many) & v.micro_mask;
                continue;
            }
            n++;
            v.m_branch = -1;
            if (!step(v, *o, cycle)) {
                v.bad_pc = pc;
                return false;
            }
            if (left > 0)
                left--;
            if (o->end)
                left = 1;
            pc = next >= 0 ? (uint32_t)next : (pc + 1) & v.micro_mask;
            next = v.m_branch;
        }
        v.m_cycle = cycle;
        v.bad_pc = v.next_pc = pc;
        v.m_cycle += 64;                    // what is still in the pipelines comes out
        v.tick();
        v.read_mac();
        return left == 0;
    }
};

bool Vu::run(uint32_t pc)
{
    pc &= micro_mask;
#ifdef ROR_VU_CHECK
    static thread_local Vu other;           // VU0 and VU1 run in different threads
    alignas(16) static thread_local uint8_t other_mem[0x4000];
    other = *this;
    other.xgkick = nullptr;
    other.mem = other_mem;
    memcpy(other_mem, mem, 16 * (mem_mask + 1));
    other.run_plain(pc);
#endif
    start_run();
    const bool ok = VuFast::run(*this, pc);
    m_micro = false;
#ifdef ROR_VU_CHECK
    static int told;
    const bool same = !memcmp(other.vf, vf, sizeof vf) && !memcmp(other.vi, vi, sizeof vi) && !memcmp(&other.acc, &acc, sizeof acc) &&
        other.q.u[0] == q.u[0] && other.p.u[0] == p.u[0] && other.i.u[0] == i.u[0] && other.r == r &&
        (!m_reads_flags || (other.mac == mac && (!m_reads_status || other.status == status))) && other.clip == clip && other.next_pc == next_pc && !memcmp(other_mem, mem, 16 * (mem_mask + 1));
    if (!same && told++ < 20)
        log("VU check: program %03X (of %u instructions) differs", pc, micro_mask + 1);
#endif
    return ok;
}

}  // namespace ror
