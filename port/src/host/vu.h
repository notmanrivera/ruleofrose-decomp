// The PS2's vector units, interpreted (vu.cpp). VU0 runs the macro
// instructions and the micro programs that ee.cpp's functions call; a second
// instance can run VU1's.
#ifndef ROR_VU_H
#define ROR_VU_H

#include <stdint.h>

namespace ror {

struct SentCorner;

union VuReg {
    float f[4];     // x, y, z, w
    uint32_t u[4];
    int32_t i[4];
};

// What programs read of VU1's memory that they did not write before, and what they wrote: for one that runs before
// its turn, on a memory that is only thought to be the right one (ahead.h). A bit for each quadword; x, y and z apart
// from w, for a strip leaves some of its packet as it was. Who runs with it goes by vu1.cpp alone.
struct VuTrack {
    enum { XYZ = 1, W = 2, ALL = 3 };
    enum { SCRATCH = 876, SCRATCH_END = 978, KEPT = 1020, KEPT_END = 1023 };    // the cutter's own; no routine reads what another left
    static constexpr uint32_t NOTHING = 0xFFBADBAD;     // in each word there at the start
    uint32_t need[2][32], wrote[2][32];
    bool lost;                          // it cannot be said, or a routine is not there
    bool cutter;                        // something is in the cutter's places
    uint32_t placed, lit, corners, slow, near_edge, cut;      // for the log (spent.h)
    // All of so many quadwords in a row, which nearly always lie in one word or two.
    void reads_all(uint32_t q, uint32_t n)
    {
        const uint32_t bit = q & 31;
        if (n - 1 < 32 - bit)
            reads_some(q >> 5 & 31, ~0u >> (32 - n) << bit);
        else
            each(q, n, [&](uint32_t word, uint32_t bits) { reads_some(word, bits); });
    }
    void writes_all(uint32_t q, uint32_t n)
    {
        const uint32_t bit = q & 31;
        if (n - 1 < 32 - bit)
            writes_some(q >> 5 & 31, ~0u >> (32 - n) << bit);
        else
            each(q, n, [&](uint32_t word, uint32_t bits) { writes_some(word, bits); });
    }
    void reads_some(uint32_t word, uint32_t bits)       // of 32
    {
        need[0][word] |= bits & ~wrote[0][word];
        need[1][word] |= bits & ~wrote[1][word];
    }
    void writes_some(uint32_t word, uint32_t bits)
    {
        wrote[0][word] |= bits;
        wrote[1][word] |= bits;
    }
    void reads(uint32_t q, uint32_t n, unsigned what = ALL)
    {
        each(q, n, [&](uint32_t word, uint32_t bits) {
            for (int k = 0; k < 2; k++)
                if (what >> k & 1)
                    need[k][word] |= bits & ~wrote[k][word];
        });
    }
    void writes(uint32_t q, uint32_t n, unsigned what = ALL)
    {
        each(q, n, [&](uint32_t word, uint32_t bits) {
            for (int k = 0; k < 2; k++)
                if (what >> k & 1)
                    wrote[k][word] |= bits;
        });
    }

private:
    template <class Each> static void each(uint32_t q, uint32_t n, Each what)
    {
        while (n) {
            const uint32_t bit = q & 31, some = n < 32 - bit ? n : 32 - bit;
            what(q >> 5 & 31, ~0u >> (32 - some) << bit);
            q += some;
            n -= some;
        }
    }
};

// What a strip has worked out of its model's vertices, for itself and those after it: a vertex belongs to some two corners, and
// nearly all of a corner is its vertex's (vu1.cpp: show_vertices). Good until somebody writes to where the vertices are, or to
// the values that it is made with: whoever writes to VU1's memory says so here.
struct VuShown {
    enum { VERTICES = 80 };
    enum { PLACED = 636, LIGHT_END = 796, VALUES = 1002, VALUES_END = 1017 };      // in VU1's memory
    struct Vertex { uint32_t z, xy, fog, rgba; float q; uint32_t outside, unused[2]; };     // in the order of a SentCorner
    bool stale;                         // nothing of this is good
    bool cuts;                          // for strips that may need cutting
    bool numbers;                       // the next vertex is all numbers, or not yet looked at
    uint32_t placed;                    // the first so many places are all numbers
    bool lit;                           // `rgba` is there, of all vertices with this one colour
    uint32_t known;                     // so many vertices, from the first on
    uint32_t colour[4], wanted[4];      // the last one, where it was another
    alignas(32) Vertex vertex[VERTICES];
    void begin()
    {
        if (!stale)
            return;
        stale = lit = false;
        numbers = true;
        known = placed = 0;
    }
    void written(uint32_t q, uint32_t n)
    {
        if ((q < LIGHT_END && q + n > PLACED) || (q < VALUES_END && q + n > VALUES) || q + n > 1024)
            stale = true;
    }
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
    // Where the corners of a strip go at once, for who takes them as SentCorners (gs.h) and nothing else of its packet, which
    // then is not made in memory: `n` of them; `unseen` is for the log. Null: nowhere, make the packet. With `n` 0 the last one
    // was nothing.
    SentCorner *(*strip)(Vu &, const uint32_t *tag, uint32_t n, uint32_t unseen);
    VuTrack *track;         // null: nobody wants to know
    VuShown shown;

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
// Whether VU1's program is i3d's. For the thread that runs it.
bool vu1_known(const Vu &v);
void vu1_trust();
// What a program leaves for the next ones besides what it works out: the values that it copies to their places, and
// where the packets go. False: not known.
bool vu1_replay(Vu &v, uint32_t pc);

// Asks for the line of the cache at `p`, to write in it: a Cortex-A9 fetches nothing by itself, and waits when it writes to
// a few lines that it does not have. Not among floats: Vita3K stops at each, and goes on with the usual rounding.
inline void fetch_to_write(const void *p)
{
#ifdef __ARM_NEON
    __asm__(".arch_extension mp\n\tpldw [%0]" : : "r"(p));
#else
    (void)p;
#endif
}

// The PS2's floats: no infinities, NaNs or denormals; results are truncated.
// While a FloatMode lives, the host's SSE unit (ARM's VFP) truncates and flushes too.
struct FloatMode {
    FloatMode();
    ~FloatMode();
    // While one lives, after something that may have called the system, or asked for a line of the cache: in Vita3K a thread
    // comes back from there with the usual rounding now and then, and a strip had a corner of another last bit.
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
