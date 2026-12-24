// The vector units' instruction set (see vu.h), with the timing a program can
// see: when Q, P and the flags of an instruction become visible, and the old
// integer value a branch reads right after its register is written.
#include "vu.h"

#include "runtime.h"

#include <math.h>
#include <string.h>
#include <algorithm>
#include <smmintrin.h>

namespace ror {

FloatMode::FloatMode() : m_old(_mm_getcsr())
{
    _mm_setcsr(0x1F80 | 0x6000 | 0x8000 | 0x0040);  // truncate, flush to zero, denormals are zero
}
FloatMode::~FloatMode() { _mm_setcsr(m_old); }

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
    m_flag_pos = m_flag_seen = 0;
    m_q_ready = m_p_ready = 0;
    m_vi_old_reg = -1;
    m_out.reg = -1;
    m_micro = false;
    m_new_code = true;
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
    Flags next = {m_cycle + 4, m, (f.status & 0xFF0) | s | s << 6, f.clip};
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

// Moves the pipelines to the current cycle.
void Vu::tick()
{
    if (m_flag_pos - m_flag_seen > 8)
        m_flag_seen = m_flag_pos - 8;
    for (; m_flag_seen != m_flag_pos && m_flags[m_flag_seen % 8].at <= m_cycle; m_flag_seen++) {
        const Flags &f = m_flags[m_flag_seen % 8];
        mac = f.mac;
        status = f.status;
        clip = f.clip;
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

// An instruction that reads a vector register still in the pipeline stalls.
// Registers are not split by element: a stall too many only moves the flags,
// Q and P, which the programs read with waits of their own.
void Vu::wait_vf(uint32_t up, uint32_t low, bool has_low)
{
    uint32_t at = m_cycle;
    int f = up & 0x3F;
    bool nop = f >= 0x3C && (special2(up) == 0x2F || special2(up) == 0x30);
    if (!nop) {
        at = at > m_vf_ready[fs(up)] ? at : m_vf_ready[fs(up)];
        bool one = f >= 0x3C && special2(up) >= 0x10 && special2(up) <= 0x1D && !(special2(up) >= 0x18 && special2(up) < 0x1C);
        bool qi = (f >= 0x1C && f <= 0x27) && f < 0x3C;
        if (!one && !qi)
            at = at > m_vf_ready[ft(up)] ? at : m_vf_ready[ft(up)];
    }
    if (has_low) {
        int op = low >> 25;
        if (op == 0x01) {
            at = at > m_vf_ready[fs(low)] ? at : m_vf_ready[fs(low)];
        } else if (op == 0x40 && (low & 0x3F) >= 0x3C) {
            int k = special2(low);
            if (k == 0x30 || k == 0x31 || k == 0x35 || k == 0x37 || k == 0x38 || k == 0x3A || k == 0x3C || (k >= 0x42 && k <= 0x43) || (k >= 0x70 && k <= 0x7E))
                at = at > m_vf_ready[fs(low)] ? at : m_vf_ready[fs(low)];
            if (k == 0x38 || k == 0x39 || k == 0x3A)
                at = at > m_vf_ready[ft(low)] ? at : m_vf_ready[ft(low)];
        }
    }
    m_cycle = at;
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
            Flags next = {m_cycle + 4, f.mac, f.status, (f.clip << 6 | bits) & 0xFFFFFF};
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
        case MAX: o.f[k] = a.f[k] > b.f[k] ? a.f[k] : b.f[k]; break;
        case MINI: o.f[k] = a.f[k] < b.f[k] ? a.f[k] : b.f[k]; break;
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
            if (has(mask, k))
                vf[ft(c)].u[k] = o.u[k];
        m_vf_ready[ft(c)] = m_cycle + 4;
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
                if (has(mask, k))
                    vf[ft(c)].u[k] = at->u[k];
            m_vf_ready[ft(c)] = m_cycle + 4;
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
    case 0x18: set_vi(it, mac == vi[is], false); return true;   // FMEQ
    case 0x1A: set_vi(it, mac & vi[is], false); return true;    // FMAND
    case 0x1B: set_vi(it, mac | vi[is], false); return true;    // FMOR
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
        f = {0, mac, status, clip};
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
                if (has(m_out.mask, k))
                    vf[m_out.reg].u[k] = m_out.v.u[k];
            m_vf_ready[m_out.reg] = m_cycle + 4;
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
struct Vu::Op {
    __m128 (*up)(Vu &, const Op &);
    bool (*low)(Vu &, const Op &);
    uint32_t code;                  // the lower instruction, or I's new value
    int16_t imm;
    uint16_t pc;
    uint8_t fs, ft, bc, dest;       // the upper instruction's
    uint8_t out;                    // the register it writes, 0: none
    uint8_t wait[4];                // registers either instruction waits for
    uint8_t lfs, lft, lfd, ldest;   // the lower instruction's
    bool wait_q;                    // for the divider: both instructions wait
    bool end;
    bool decoded;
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
    static void store(VuReg &r, __m128 v, uint32_t dest)    // the elements of `dest`
    {
        alignas(16) static const int32_t masks[16][4] = {
            {0, 0, 0, 0}, {0, 0, 0, -1}, {0, 0, -1, 0}, {0, 0, -1, -1}, {0, -1, 0, 0}, {0, -1, 0, -1}, {0, -1, -1, 0}, {0, -1, -1, -1},
            {-1, 0, 0, 0}, {-1, 0, 0, -1}, {-1, 0, -1, 0}, {-1, 0, -1, -1}, {-1, -1, 0, 0}, {-1, -1, 0, -1}, {-1, -1, -1, 0}, {-1, -1, -1, -1}};
        _mm_storeu_ps(r.f, _mm_blendv_ps(load(r), v, _mm_load_ps((const float *)masks[dest])));
    }

    static void flags(Vu &v, uint32_t mask, __m128 o)
    {
        if (!v.m_reads_flags)
            return;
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
        const Vu::Flags next = {v.m_cycle + 4, fmac ? mac : f.mac, status, fmac ? f.clip : (f.clip << 6 | bits) & 0xFFFFFF};
        if (f.at == next.at)
            f = next;
        else
            v.m_flags[v.m_flag_pos++ % 8] = next;
    }

    // ---- upper instructions: the result, written after the lower one

    enum Kind { ADD, SUB, MADD, MSUB, MAX, MINI, MUL };
    enum Source { ELEMENT, Q, I, WHOLE };

    template <int KIND, int SOURCE, bool ACC> static __m128 fmac(Vu &v, const Op &o)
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
        case MADD: r = _mm_add_ps(clamp(load(v.acc)), clamp(_mm_mul_ps(clamp(a), clamp(b)))); break;
        case MSUB: r = _mm_sub_ps(clamp(load(v.acc)), clamp(_mm_mul_ps(clamp(a), clamp(b)))); break;
        case MAX: r = _mm_max_ps(a, b); break;
        default: r = _mm_min_ps(a, b); break;
        }
        r = clamp(r);
        if (KIND != MAX && KIND != MINI)
            flags(v, o.dest, r);
        if (ACC)
            store(v.acc, r, o.dest);
        return r;
    }
    template <bool ACC> static __m128 outer(Vu &v, const Op &o)     // OPMULA, OPMSUB
    {
        const __m128 a = clamp(load(v.vf[o.fs])), b = clamp(load(v.vf[o.ft]));
        __m128 r = clamp(_mm_mul_ps(_mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1)), _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 1, 0, 2))));
        if (!ACC)
            r = clamp(_mm_sub_ps(clamp(load(v.acc)), r));
        flags(v, 0xE, r);
        if (ACC)
            store(v.acc, r, o.dest);
        return r;
    }
    static __m128 nop(Vu &, const Op &) { return _mm_setzero_ps(); }
    static __m128 itof(Vu &v, const Op &o)
    {
        static const float s[4] = {1.0f, 1 / 16.0f, 1 / 4096.0f, 1 / 32768.0f};
        return _mm_mul_ps(_mm_cvtepi32_ps(_mm_castps_si128(load(v.vf[o.fs]))), _mm_set1_ps(s[o.bc]));
    }
    static __m128 ftoi(Vu &v, const Op &o)
    {
        static const float s[4] = {1.0f, 16.0f, 4096.0f, 32768.0f};
        const __m128 x = _mm_mul_ps(clamp(load(v.vf[o.fs])), _mm_set1_ps(s[o.bc]));
        // Too large gives 0x80000000, which the xor turns into 0x7FFFFFFF.
        return _mm_xor_ps(_mm_castsi128_ps(_mm_cvttps_epi32(x)), _mm_cmpge_ps(x, _mm_set1_ps(2147483648.0f)));
    }
    static __m128 absolute(Vu &v, const Op &o)
    {
        return _mm_and_ps(load(v.vf[o.fs]), _mm_castsi128_ps(_mm_set1_epi32(0x7FFFFFFF)));
    }
    static __m128 clip(Vu &v, const Op &o)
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
        o.up = acc ? fmac<KIND, SOURCE, true> : fmac<KIND, SOURCE, false>;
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
            o.up = nop;
        } else if (acc && op >= 0x10 && op <= 0x1D && !(op >= 0x18 && op < 0x1C) && op != 0x1C) {
            o.up = op < 0x14 ? itof : op < 0x18 ? ftoi : absolute;
            o.out = o.ft;
        } else if (acc && op == 0x1F) {
            o.up = clip;
        } else if (acc && op == 0x2B) {
            return false;
        } else if (op == 0x2E) {
            o.up = acc ? outer<true> : outer<false>;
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
    static void write(Vu &v, const Op &o, __m128 x)
    {
        if (o.lft) {
            store(v.vf[o.lft], x, o.ldest);
            v.m_vf_ready[o.lft] = v.m_cycle + 4;
        }
    }
    static bool none(Vu &, const Op &) { return true; }
    static bool set_i(Vu &v, const Op &o)
    {
        v.i.u[0] = o.code;
        return true;
    }
    static bool other(Vu &v, const Op &o)
    {
        v.tick();
        return v.lower(o.code, o.pc, v.m_branch);
    }
    static bool lq(Vu &v, const Op &o) { write(v, o, load(memory(v, v.vi[o.lfs & 15] + o.imm))); return true; }
    static bool sq(Vu &v, const Op &o) { store(memory(v, v.vi[o.lft & 15] + o.imm), load(v.vf[o.lfs]), o.ldest); return true; }
    static bool lqi(Vu &v, const Op &o)
    {
        const int is = o.lfs & 15;
        write(v, o, load(memory(v, v.vi[is])));
        v.set_vi(is, v.vi[is] + 1, true);
        return true;
    }
    static bool sqi(Vu &v, const Op &o)
    {
        const int it = o.lft & 15;
        store(memory(v, v.vi[it]), load(v.vf[o.lfs]), o.ldest);
        v.set_vi(it, v.vi[it] + 1, true);
        return true;
    }
    static bool move(Vu &v, const Op &o) { write(v, o, load(v.vf[o.lfs])); return true; }
    static bool mr32(Vu &v, const Op &o)
    {
        const __m128 a = load(v.vf[o.lfs]);
        write(v, o, _mm_shuffle_ps(a, a, _MM_SHUFFLE(0, 3, 2, 1)));
        return true;
    }
    static bool iadd(Vu &v, const Op &o) { v.set_vi(o.lfd & 15, v.vi[o.lfs & 15] + v.vi[o.lft & 15], true); return true; }
    static bool iaddi(Vu &v, const Op &o) { v.set_vi(o.lft & 15, v.vi[o.lfs & 15] + o.imm, true); return true; }
    static bool b(Vu &v, const Op &o) { v.m_branch = o.imm; return true; }
    static bool ibeq(Vu &v, const Op &o)
    {
        if (v.branch_vi(o.lft & 15) == v.branch_vi(o.lfs & 15))
            v.m_branch = o.imm;
        return true;
    }
    static bool ibne(Vu &v, const Op &o)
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
        o.low = c == 0x8000033C ? none : other;
        switch (c >> 25) {
        case 0x00: o.low = lq; break;
        case 0x01: o.low = sq; break;
        case 0x08: o.low = iaddi; o.imm = (int16_t)imm15; break;
        case 0x09: o.low = iaddi; o.imm = (int16_t)-(int32_t)imm15; break;
        case 0x20: case 0x28: case 0x29:
            o.low = c >> 25 == 0x20 ? b : c >> 25 == 0x28 ? ibeq : ibne;
            o.imm = (int16_t)((o.pc + 1 + imm11) & v.micro_mask);
            break;
        case 0x40:
            if ((c & 0x3F) == 0x30) {
                o.low = iadd;
            } else if ((c & 0x3F) == 0x32) {
                o.low = iaddi;
                o.imm = (int16_t)((int32_t)(c << 21) >> 27);
            } else if ((c & 0x3F) >= 0x3C && c != 0x8000033C) {
                switch (special2(c)) {
                case 0x30: o.low = move; break;
                case 0x31: o.low = mr32; break;
                case 0x34: o.low = lqi; break;
                case 0x35: o.low = sqi; break;
                }
            }
            break;
        }
    }

    // The registers an instruction waits for. Registers are not split by
    // element: a stall too many only moves the flags, Q and P, which the
    // programs read with waits of their own.
    static void decode_waits(Op &o, uint32_t up, uint32_t low, bool has_low)
    {
        int n = 0;
        memset(o.wait, 0, sizeof o.wait);           // register 0 is always ready
        const int f = up & 0x3F, s = special2(up);
        if (!(f >= 0x3C && (s == 0x2F || s == 0x30))) {
            o.wait[n++] = (uint8_t)fs(up);
            const bool one = f >= 0x3C && s >= 0x10 && s <= 0x1D && !(s >= 0x18 && s < 0x1C);
            if (!one && !(f >= 0x1C && f <= 0x27))
                o.wait[n++] = (uint8_t)ft(up);
        }
        if (!has_low)
            return;
        if (low >> 25 == 0x01) {
            o.wait[n++] = (uint8_t)fs(low);
        } else if (low >> 25 == 0x40 && (low & 0x3F) >= 0x3C) {
            const int k = special2(low);
            if (k == 0x30 || k == 0x31 || k == 0x35 || k == 0x37 || k == 0x38 || k == 0x3A || k == 0x3C ||
                (k >= 0x42 && k <= 0x43) || (k >= 0x70 && k <= 0x7E))
                o.wait[n++] = (uint8_t)fs(low);
            if (k == 0x38 || k == 0x39 || k == 0x3A)
                o.wait[n++] = (uint8_t)ft(low);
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
        decode_waits(o, up, low, !imm);
        o.wait_q = !imm && waits_q(low);
        o.end = up >> 30 & 1;
        return o.decoded = true;
    }

    static bool run(Vu &v, uint32_t pc)
    {
        if (v.m_new_code) {
            v.m_new_code = false;
            if (!v.m_ops)
                v.m_ops = new Op[v.micro_mask + 1];     // as long-lived as the unit
            // The multiplier's flags are worked out only for code that reads
            // them (FS.., FM..): VU1's never does. VU0's can go to the EE.
            v.m_reads_flags = v.micro_mask < 0x7FF;
            for (uint32_t k = 0; k <= v.micro_mask; k++) {
                const uint32_t *w = (const uint32_t *)(v.micro + 8 * k);
                v.m_reads_flags |= !(w[1] >> 31) && w[0] >> 25 >= 0x14 && w[0] >> 25 <= 0x1B;
                v.m_ops[k].decoded = false;
            }
        }
        int32_t next = -1;                  // where the branch before this instruction goes
        int left = -1;                      // instructions left once E is seen
        for (uint64_t n = 0; n < 4000000 && left != 0; n++) {
            Op &o = v.m_ops[pc];
            if (!o.decoded && !decode(v, o, pc)) {
                v.bad_pc = pc;
                return false;
            }
            const uint32_t *ready = v.m_vf_ready;
            const uint32_t w0 = std::max(ready[o.wait[0]], ready[o.wait[1]]), w1 = std::max(ready[o.wait[2]], ready[o.wait[3]]);
            v.m_cycle = std::max(v.m_cycle, std::max(w0, w1));
            if (o.wait_q)
                v.wait_q();
            v.m_branch = -1;
            const __m128 result = o.up(v, o);
            if (!o.low(v, o)) {
                v.bad_pc = pc;
                return false;
            }
            if (o.out) {
                store(v.vf[o.out], result, o.dest);
                v.m_vf_ready[o.out] = v.m_cycle + 4;
            }
            if (left > 0)
                left--;
            if (o.end)
                left = 1;
            pc = next >= 0 ? (uint32_t)next : (pc + 1) & v.micro_mask;
            next = v.m_branch;
            v.m_cycle++;
        }
        v.bad_pc = v.next_pc = pc;
        v.m_cycle += 64;                    // what is still in the pipelines comes out
        v.tick();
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
        (!m_reads_flags || (other.mac == mac && other.status == status)) && other.clip == clip && other.next_pc == next_pc && !memcmp(other_mem, mem, 16 * (mem_mask + 1));
    if (!same && told++ < 20)
        log("VU check: program %03X (of %u instructions) differs", pc, micro_mask + 1);
#endif
    return ok;
}

}  // namespace ror
