// The arithmetic test's part for the bridge's EE: its FPU, with the
// conversions between floats and integers, and its integers. The functions are
// ee.cpp's own, so the file is included.
#include "../src/host/ee.cpp"

#include "arith.h"

extern "C" {
unsigned int ror_stub_calls[1];
const struct ror_guest_function ror_guest_functions[1] = {{0, 0}};
const int ror_guest_function_count = 0;
void *sceDmaGetChan(int) { return nullptr; }
void sceDmaSend(void *, void *) {}
int sceDmaSync(void *, int, int) { return 0; }
int sceGsSyncPath(int, unsigned short) { return 0; }
}

void test_ee()
{
    static const struct { const char *name; uint32_t format, op; } floats[] = {
        {"add.s", 0x10, 0x00}, {"sub.s", 0x10, 0x01}, {"mul.s", 0x10, 0x02}, {"div.s", 0x10, 0x03}, {"sqrt.s", 0x10, 0x04},
        {"abs.s", 0x10, 0x05}, {"mov.s", 0x10, 0x06}, {"neg.s", 0x10, 0x07}, {"rsqrt.s", 0x10, 0x16}, {"adda.s", 0x10, 0x18},
        {"suba.s", 0x10, 0x19}, {"mula.s", 0x10, 0x1A}, {"madd.s", 0x10, 0x1C}, {"msub.s", 0x10, 0x1D}, {"madda.s", 0x10, 0x1E},
        {"msuba.s", 0x10, 0x1F}, {"cvt.w.s", 0x10, 0x24}, {"max.s", 0x10, 0x28}, {"min.s", 0x10, 0x29}, {"c.eq.s", 0x10, 0x32},
        {"c.lt.s", 0x10, 0x34}, {"c.le.s", 0x10, 0x36}, {"cvt.s.w", 0x14, 0x20}};
    Cpu c;
    for (const auto &f : floats) {
        group("ee", f.name);
        Random r(40);
        for (int n = 0; n < kAwkwards * kAwkwards + 3000; n++) {
            memset(&c, 0, sizeof c);
            c.fw[1] = n < kAwkwards * kAwkwards ? kAwkward[n / kAwkwards] : r.number();
            c.fw[2] = n < kAwkwards * kAwkwards ? kAwkward[n % kAwkwards] : r.number();
            uint32_t acc = r.number();
            if (!(acc & 0x7F800000))
                acc &= 0x80000000;
            memcpy(&c.acc, &acc, 4);
            FloatMode mode;
            c.acc = ps2_float(c.acc);       // it only holds results
            if (n % 8 == 0)
                row();
            value(step(c, 0x11u << 26 | f.format << 21 | 2 << 16 | 1 << 11 | 3 << 6 | f.op));
            value(c.fw[3]);
            values(&c.acc, 1);
            value(c.cond);
        }
    }
    // Every code of SPECIAL and of MMI that step() knows, but the jumps, and
    // the immediate ones.
    static const struct { const char *name; uint32_t code; int count, shift; } integers[] = {
        {"special", 0x00000000, 64, 0}, {"mmi", 0x70000000, 64, 0}, {"mmi0", 0x70000008, 32, 6}, {"mmi1", 0x70000028, 32, 6},
        {"mmi2", 0x70000009, 32, 6}, {"mmi3", 0x70000029, 32, 6}};
    for (const auto &i : integers)
        for (int op = 0; op < i.count; op++) {
            char name[32];
            snprintf(name, sizeof name, "%s.%02X", i.name, op);
            Random r(41);
            bool known = false;
            for (int n = 0; n < 200; n++) {
                memset(&c, 0, sizeof c);
                for (int k = 0; k < 4; k++) {
                    c.r[1].w[k] = r.below(3) ? r.bits() : kAwkward[r.below(kAwkwards)];
                    c.r[2].w[k] = r.below(3) ? r.bits() : n % 4 ? kAwkward[r.below(kAwkwards)] : ~0u;
                    c.hi.w[k] = r.bits();
                    c.lo.w[k] = r.bits();
                    c.r[3].w[k] = r.bits();
                }
                const uint32_t sa = i.shift ? 0 : r.below(32) << 6;
                const bool one = step(c, i.code | 1 << 21 | 2 << 16 | 3 << 11 | sa | (uint32_t)op << i.shift);
                if (!one)
                    break;
                if (!known)
                    group("ee", name);
                known = true;
                row();
                values(&c.r[3], 4);
                values(&c.hi, 4);
                values(&c.lo, 4);
            }
        }
    for (uint32_t op = 0x08; op <= 0x0F; op++) {
        char name[32];
        snprintf(name, sizeof name, "immediate.%02X", (unsigned)op);
        group("ee", name);
        Random r(42);
        for (int n = 0; n < 200; n++) {
            memset(&c, 0, sizeof c);
            c.r[1].w[0] = r.bits();
            c.r[1].w[1] = r.below(2) ? r.bits() : 0u - r.below(2);
            step(c, op << 26 | 1 << 21 | 3 << 16 | (r.bits() & 0xFFFF));
            row();
            values(&c.r[3], 4);
        }
    }
}
