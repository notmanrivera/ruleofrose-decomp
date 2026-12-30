// The PS2's vector units, interpreted (vu.cpp). VU0 runs the macro
// instructions and the micro programs that ee.cpp's functions call; a second
// instance can run VU1's.
#ifndef ROR_VU_H
#define ROR_VU_H

#include <stdint.h>

namespace ror {

union VuReg {
    float f[4];     // x, y, z, w
    uint32_t u[4];
    int32_t i[4];
};

struct Vu {
    VuReg vf[32];
    VuReg acc;
    uint16_t vi[16];
    VuReg q, p, i;          // element 0
    uint32_t r;
    uint32_t mac, status, clip;

    uint8_t *micro, *mem;   // micro (instructions) and data memory
    uint32_t micro_mask;    // in instructions
    uint32_t mem_mask;      // in quadwords
    uint16_t top, itop;     // XTOP, XITOP
    void (*xgkick)(Vu &, uint32_t quadword);

    void reset();
    void new_code() { m_new_code = true; }  // the micro memory was written
    // One macro mode instruction (COP2 with the CO bit), without CALLMS.
    // False if it does not exist.
    bool macro(uint32_t code);
    // Runs the micro program at `pc` (in instructions) up to its E bit.
    // False (with the place in bad_pc) at an instruction that does not exist
    // or after too many cycles.
    bool run(uint32_t pc);
    uint32_t bad_pc;
    uint32_t next_pc;       // after the last instruction (VIF's MSCNT goes on there)
#ifdef ROR_VU_CHECK
    // The same, one element at a time and without decoding ahead: slow, and
    // what run() is compared with.
    bool run_plain(uint32_t pc);
#endif

private:
    friend struct VuFast;   // run()'s decoded instructions
    struct Op;
    Op *m_ops;              // by address, decoded since new_code()
    void *m_calls;          // VuFast::Calls, null: none
    VuReg m_result;         // the upper instruction's, while the lower one runs
    bool m_new_code, m_reads_flags, m_reads_status;
    struct Write {          // the upper instruction's result, committed last
        int reg;            // -1: none
        uint32_t mask;
        VuReg v;
    } m_out;
    // Results that become visible some cycles later.
    struct Flags {
        uint32_t at;
        uint32_t mac, status, clip;
        uint32_t late;      // not 0: `mac` is not worked out, but of these elements (and 16) of `of`
        VuReg of;
    } m_flags[8];
    uint32_t m_late;        // the same, for the visible `mac`
    VuReg m_late_of;
    void read_mac();
    unsigned m_flag_pos, m_flag_seen;   // the next to fill, the next to become visible
    uint32_t m_cycle, m_vf_ready[32][4], m_q_ready, m_p_ready;
    VuReg m_q_next, m_p_next;
    int m_vi_old_reg;       // integer register the last instruction wrote...
    uint16_t m_vi_old;      // ...and its value before
    uint32_t m_vi_old_at;
    bool m_micro;
    int32_t m_branch;       // where the instruction run() is at goes, -1: nowhere

    bool upper(uint32_t code);
    bool lower(uint32_t code, uint32_t pc, int32_t &branch);
    bool lower_special(uint32_t code);
    void result(int reg, uint32_t mask, const VuReg &v);
    void set_flags(uint32_t mask, const VuReg &v);
    void set_vi(int reg, uint32_t value, bool alu);
    uint16_t branch_vi(int reg) const;
    void wait_vf(uint32_t up, uint32_t low, bool has_low);
    void wait_q();
    void wait_p();
    void set_q(float v, int cycles);
    void set_p(float v, int cycles);
    void tick();
    void tick_q()
    {
        if (m_q_ready && m_q_ready <= m_cycle) {
            q = m_q_next;
            m_q_ready = 0;
        }
    }
    void start_run();
};

// VU1's programs: i3d's routines in C++ where they are written (vu1.cpp), else
// v.run(pc). vu1_new_code: its instructions were written.
bool vu1_run(Vu &v, uint32_t pc);
void vu1_new_code();

// The PS2's floats: no infinities, NaNs or denormals; results are truncated.
// While a FloatMode lives, the host's SSE unit (ARM's VFP) truncates and flushes too.
struct FloatMode {
    FloatMode();
    ~FloatMode();
    // While one lives, after something that may have called the system: in Vita3K a thread comes back from there with the
    // usual rounding now and then, and a strip had a corner of another last bit.
    static void again()
    {
#ifdef __arm__
        __builtin_arm_set_fpscr(0x01C00000);
#endif
    }
    unsigned m_old;
};
static inline float ps2_float(float v)
{
    union { float f; uint32_t u; } x;
    x.f = v;
    if ((x.u & 0x7F800000) == 0x7F800000)
        x.u = (x.u & 0x80000000) | 0x7F7FFFFF;
    return x.f;
}

}  // namespace ror

#endif
