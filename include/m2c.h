// Helper types from m2c drafts that matched code still uses.
//
// m2c writes a block copy of N bytes as a struct assignment of an
// m2c_blockN; keeping the struct keeps ee-gcc's copy sequence. These are
// placeholders, not game types: a match should replace them with the real
// member type once it is known.
#ifndef M2C_H
#define M2C_H

struct m2c_block12 { int w[3]; };
struct m2c_block16 { int w[4]; };

#endif
