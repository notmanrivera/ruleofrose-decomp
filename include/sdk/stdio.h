// Newlib stdio declarations used by the EE build.
#ifndef SDK_STDIO_H
#define SDK_STDIO_H

#include "target.h"

#ifdef TARGET_PS2
typedef __builtin_va_list va_list;
#define va_start(args, last) __builtin_stdarg_start((args), (last))
#define va_end(args) __builtin_va_end(args)

typedef struct __sFILE FILE;

// Prefix of the per-thread libc state.
struct _reent {
    int _errno;
    FILE *_stdin;
    FILE *_stdout;
};

#ifdef __cplusplus
extern "C" {
#endif

int printf(const char *, ...);
int scePrintf(const char *, ...);
int sprintf(char *, const char *, ...);
int snprintf(char *, unsigned int, const char *, ...);
int vsprintf(char *, const char *, va_list);
int fflush(FILE *);

#ifdef __cplusplus
}
#endif
#else
#include <stdarg.h>
#include <stdio.h>

extern "C" int scePrintf(const char *, ...);
#endif

#endif
