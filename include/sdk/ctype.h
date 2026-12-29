// libc (SDK 3.0, newlib), reconstructed: only what the game's code uses.
// newlib's ctype macros index _ctype_ + 1 (entry -1 is EOF) with the char
// itself, sign-extended.
#ifndef SDK_CTYPE_H
#define SDK_CTYPE_H

#define _U 01
#define _L 02
#define _N 04
#define _P 020
#define _X 0100
#define _B 0200

#ifdef __cplusplus
extern "C" {
#endif

extern const char _ctype_[];

#ifdef __cplusplus
}
#endif

#define isupper(c) ((_ctype_ + 1)[(unsigned)(c)] & _U)
#define islower(c) ((_ctype_ + 1)[(unsigned)(c)] & _L)
#define isdigit(c) ((_ctype_ + 1)[(unsigned)(c)] & _N)
#define isxdigit(c) ((_ctype_ + 1)[(unsigned)(c)] & (_X | _N))
#define isprint(c) ((_ctype_ + 1)[(unsigned)(c)] & (_P | _U | _L | _N | _B))

#define toupper(c) \
    __extension__ ({ int __x = (c); islower(__x) ? (__x - 'a' + 'A') : __x; })
#define tolower(c) \
    __extension__ ({ int __x = (c); isupper(__x) ? (__x - 'A' + 'a') : __x; })

#endif
