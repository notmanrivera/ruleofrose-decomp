# newlib 1.10.0 (part)

The C and maths libraries of the SDK the game was linked with are newlib.
These are the original source files, unmodified, of the parts that compile
to the game's bytes; `src/sdk/libc/*.cpp` and `src/sdk/libm/*.cpp` only
`#include` them.

- Source: `newlib-1.10.0.tar.gz` (sourceware.org/newlib), except
  `libm/math/ef_asin.c`, `libc/string/strrchr.c`, `libc/stdlib/strtod.c`
  and `libc/stdio/vsprintf.c`, which are 1.9.0's, and
  `libc/stdio/vfprintf.c`, which is 1.8.2's (`src/sdk/libc/vfprintf.cpp`
  holds the modified copy with 2000-02-21 `CHECK_INIT` and 2001-01-23
  `expt || ndig` without the 2000-12-06/07 long-double and union changes).
- `gcc/` is ours: the few compiler headers (`stdarg.h`, `stddef.h`,
  `limits.h`, `float.h`) the sources ask for.
- Licence: `COPYING.NEWLIB` and the notice at the top of each file (BSD,
  Sun, AT&T, Cygnus and public domain; no GPL file is used). The project's
  MIT licence does not cover this directory.

## Which version

A CVS snapshot between 4 and 17 April 2001, by newlib's ChangeLog: it has
the `FLT_UWORD_IS_*` macros of 2001-04-04 and not yet the `ef_asin.c`
constants of 2001-04-17 (the game's .rodata has the older ones).

## Flags

`ee-gcc2.96 -O2 -g -G0 -fno-builtin`, with newlib's own options
`_FLT_LARGEST_EXPONENT_IS_NORMAL`, `_FLT_NO_DENORMALS` (the EE's FPU) and
`MISSING_SYSCALL_NAMES`; `_IEEE_LIBM` for the `wf_*` wrappers. `-g` changes
the code: without it about 13 KB of double arithmetic (`dtoa`, `s_sin`,
`k_rem_pio2`) does not match.

## Not here

All remaining C library asm is the hand-written `mem*` and `str*`
functions using multimedia instructions.
