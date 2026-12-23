#ifndef _STDDEF_H
#define _STDDEF_H
#ifndef _SIZE_T
#define _SIZE_T
typedef __SIZE_TYPE__ size_t;
#endif
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#ifndef __cplusplus
#ifndef _WCHAR_T
#define _WCHAR_T
typedef __WCHAR_TYPE__ wchar_t;
#endif
#endif
#ifndef NULL
#define NULL ((void *)0)
#endif
#define offsetof(T, m) ((size_t)&((T *)0)->m)
#endif
