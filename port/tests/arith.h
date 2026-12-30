// What the parts of the arithmetic test share (arith.cpp).
#ifndef ROR_TESTS_ARITH_H
#define ROR_TESTS_ARITH_H

#include <stdint.h>

// The numbers that go wrong first: both zeros, the ends of the denormals, one,
// the largest, infinities and NaNs (ordinary numbers to the PS2), the ends of
// the integers and what is next to them.
static const uint32_t kAwkward[] = {
    0x00000000, 0x80000000, 0x00000001, 0x80000001, 0x007FFFFF, 0x807FFFFF, 0x00800000, 0x80800000,
    0x00800001, 0x01000000, 0x1FFFFFFF, 0x34000000, 0x3F7FFFFF, 0x3F800000, 0xBF800000, 0x3F800001,
    0x4AFFFFFF, 0x4B800001, 0x4EFFFFFF, 0x4F000000, 0xCF000000, 0xCF000001, 0x4F800000, 0x5F800000,
    0x7F000000, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F800000, 0xFF800000, 0x7F800001, 0x7FC00000, 0x7FFFFFFF,
};
enum { kAwkwards = sizeof kAwkward / sizeof kAwkward[0] };

void group(const char *name, const char *what);         // what the next values belong to
void row();                                             // the next values go on a line of their own
void value(uint32_t v);
void values(const void *words, int n);

// The same numbers on every machine: xorshift, from a fixed seed for each group.
struct Random {
    uint32_t x;
    explicit Random(uint32_t seed) : x(seed * 2654435761u | 1) {}
    uint32_t bits()
    {
        x ^= x << 13;
        x ^= x >> 17;
        return x ^= x << 5;
    }
    uint32_t below(uint32_t n) { return (uint32_t)((uint64_t)bits() * n >> 32); }
    // A PS2 float: awkward, of a usual size, or any bits at all.
    uint32_t number()
    {
        switch (below(4)) {
        case 0: return kAwkward[below(kAwkwards)];
        case 1: return bits();
        }
        return usual(110, 36);
    }
    // With one of `many` exponents.
    uint32_t usual(uint32_t exponent, uint32_t many)
    {
        const uint32_t v = bits() & 0x807FFFFF;
        return v | (exponent + below(many)) << 23;
    }
};

void test_ee();
void test_unpack();
void test_gif();
void test_vu1_routines();
void test_skin();
void test_film();

#endif
