#define INTERNAL_NEWLIB
#define DEFINE_MALLOC
#define MALLOC_ALIGNMENT 16
#define SIZE_T_SMALLER_THAN_LONG
#include "third_party/newlib/libc/stdlib/mallocr.c"
