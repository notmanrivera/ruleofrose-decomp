// libc (SDK 3.0, newlib), reconstructed: only what the game's code uses.
#ifndef SDK_STDLIB_H
#define SDK_STDLIB_H

typedef unsigned int size_t;

#ifdef __cplusplus
extern "C" {
#endif

void *malloc(size_t size);
void free(void *ptr);
int atoi(const char *s);
void exit(int status);

#ifdef __cplusplus
}
#endif

#endif
