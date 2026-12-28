// What the two parts of the moved memory's test share (guest.cpp).
#ifndef ROR_TESTS_GUEST_H
#define ROR_TESTS_GUEST_H

#include <stdint.h>

const uint32_t *gif_guest(uint32_t addr);       // gif.cpp's guest()
void vif1_chain(uint32_t tag);                  // runs a chain on VIF1, to its end
const uint32_t *vu1_word(uint32_t quadword);    // VU1's memory

#endif
