// rx/rxsys's memory hooks: the game gives the library its own heap, and
// snd/ allocates through the same pointers.
#include "../host/runtime.h"
#include "../host/stub_runtime.h"

typedef void *(*MallocFn)(int);
typedef void *(*ReallocFn)(void *, int);
typedef void (*FreeFn)(void *);

static void *fail_malloc(int) { return 0; }
static void *fail_realloc(void *, int) { return 0; }
static void no_free(void *) {}

// Sets the library's pointer at thePtr (the PS2's address) and returns the old one.
template <class F> static F set_hook(unsigned int thePtr, F theFn, F theDefault)
{
    F *hook = reinterpret_cast<F *>(ror::guest_at(thePtr));
    F old = *hook;
    *hook = theFn ? theFn : theDefault;
    return old;
}

extern "C" {

MallocFn rxSysSetMallocFunc(MallocFn theFn)
{
    ROR_SDK("rx");
    return set_hook<MallocFn>(0x002DBE8C, theFn, fail_malloc);
}

// The second one is the library's own (src/ never calls it).
MallocFn rxSysSetMallocRFunc(MallocFn theFn)
{
    ROR_SDK("rx");
    return set_hook<MallocFn>(0x002DBE90, theFn, fail_malloc);
}

ReallocFn rxSysSetReallocFunc(ReallocFn theFn)
{
    ROR_SDK("rx");
    return set_hook<ReallocFn>(0x002DBE94, theFn, fail_realloc);
}

FreeFn rxSysSetFreeFunc(FreeFn theFn)
{
    ROR_SDK("rx");
    return set_hook<FreeFn>(0x002DBE98, theFn, no_free);
}

}  // extern "C"
