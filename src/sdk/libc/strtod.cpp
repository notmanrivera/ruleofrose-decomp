#include <float.h>
#undef FLT_ROUNDS
#define FLT_ROUNDS 0
#include "third_party/newlib/libc/stdlib/strtod.c"
