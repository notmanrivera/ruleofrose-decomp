// What the generated stubs (build/.../ror_stubs.c) and the hand-written SDK
// stubs (port/src/sdk/) call. C, because the generated file is C.
#ifndef ROR_STUB_RUNTIME_H
#define ROR_STUB_RUNTIME_H

#ifdef __cplusplus
extern "C" {
#endif

// One row per generated stub: a function the game calls that nothing defines.
struct ror_stub_info {
    const char *name;       // as C++ spells it (demangled), for the log
    const char *ps2_name;   // the game's own (GCC 2.x) name or func_XXXXXXXX
    unsigned int addr;      // its address in the PS2 executable, 0 if unknown
    const char *area;       // game, rx (the engine's runtime), sdk, unknown
    const char *file;       // source file it belongs to (config/splits.tsv)
};
extern const struct ror_stub_info ror_stub_table[];
extern const int ror_stub_count;
extern unsigned int ror_stub_calls[];

// Generated stubs: count the call, log the first one.
void ror_stub_hit(int index);
// The stub of a function the bridge (ee.cpp) runs from the user's ELF: `sig`
// has a letter for the result and one per argument (v, i, l, f, q).
unsigned long long ror_ee_call(int index, unsigned int addr, const char *sig, const unsigned int *args);
// The same, with the time it takes counted (spent.h).
unsigned long long ror_i3d_call(int index, unsigned int addr, const char *sig, const unsigned int *args);
// A virtual call through a vtable of a class whose key method is still asm.
void ror_missing_virtual(const char *cls, int slot);

// Hand-written SDK stubs (port/src/sdk): one record per function.
struct ror_sdk_record {
    const char *lib;
    const char *name;
    unsigned int calls;
    int order;              // position among first calls, 0 = not called yet
    struct ror_sdk_record *next;
};
void ror_sdk_hit(struct ror_sdk_record *r);

// The guest's function names, sorted by address (generated), for crash reports.
struct ror_guest_name {
    unsigned int addr;
    const char *name;
};
extern const struct ror_guest_name ror_guest_names[];
extern const int ror_guest_name_count;

// The PC function for a PS2 code address (generated): guest_code_install.
struct ror_guest_function {
    unsigned int addr;
    void (*host)(void);
};
extern const struct ror_guest_function ror_guest_functions[];
extern const int ror_guest_function_count;

// A vtable of the ELF (GCC 2: 8-byte entries after an 8-byte head, one entry
// for the destructor) and the table with the PC compiler's layout that
// replaces it; and, by PS2 address, each destructor's two PC entries.
struct ror_guest_vtable {
    unsigned int addr;
    const void **slots;
};
extern const struct ror_guest_vtable ror_guest_vtables[];
extern const int ror_guest_vtable_count;
struct ror_guest_destructor {
    unsigned int addr;
    const void *complete, *deleting;
};
extern const struct ror_guest_destructor ror_guest_destructors[];
extern const int ror_guest_destructor_count;

// The places in the ELF's data that hold a pointer (generated from
// port/data/guest_pointers*.tsv, only with -DROR_GUEST_AT).
extern const unsigned int ror_guest_data_pointers[], ror_guest_code_pointers[];
extern const int ror_guest_data_pointer_count, ror_guest_code_pointer_count;

#ifdef __cplusplus
}

// In a hand-written stub:  ROR_SDK("libgraph");  first thing in the body.
#define ROR_SDK(lib)                                                   \
    static ror_sdk_record ror_rec_ = {lib, __func__, 0, 0, 0};         \
    ror_sdk_hit(&ror_rec_)
#endif

#endif
