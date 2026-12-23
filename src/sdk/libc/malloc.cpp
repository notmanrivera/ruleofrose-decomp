#include <malloc.h>
#include <reent.h>

extern void __malloc_lock(struct _reent *);
extern void __malloc_unlock(struct _reent *);

void *malloc(size_t nbytes)
{
    void *p;

    __malloc_lock(_REENT);
    p = _malloc_r(_REENT, nbytes);
    __malloc_unlock(_REENT);
    return p;
}

void free(void *aptr)
{
    __malloc_lock(_REENT);
    _free_r(_REENT, aptr);
    __malloc_unlock(_REENT);
}
