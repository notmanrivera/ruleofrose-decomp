#ifndef ROR_I3DVU_H
#define ROR_I3DVU_H

// On Windows the game's code takes `this` on the stack (-mabi=sysv in
// port/CMakeLists.txt) and the runtime takes it in a register. These methods are
// called from one and defined in the other, so they say which.
#if defined(_WIN32) && defined(__i386__)
#define I3D_METHOD __attribute__((cdecl))
#else
#define I3D_METHOD
#endif

// The bridge can call a portable routine from interpreted code as well as
// from the game's C++. Sizes describe the live inputs for differential tests.
struct I3dKernel {
    enum Result { Memory, Integer, Float };
    typedef unsigned int (*Compute)(void *, const void *, const void *);
    unsigned int address;
    Result result;
    unsigned int outputSize, firstSize, secondSize;
    Compute compute;

    I3D_METHOD I3dKernel(unsigned int address, Result result, unsigned int outputSize,
              unsigned int firstSize, unsigned int secondSize, Compute compute);
    I3D_METHOD unsigned int run(void *out, const void *first, const void *second) const;
};

extern bool i3dChecking;
extern bool i3dInterpreting;
unsigned int i3dInterpret(const I3dKernel &, void *, const void *, const void *);
// The original code of a function of mw/i3d, with eight arguments. The portable
// routines that it calls run, and are checked, as ever.
unsigned int i3dOriginal(unsigned int address, const unsigned int *args);
unsigned int i3dVerify(const I3dKernel &, void *, const void *, const void *);
void i3dRegister(const I3dKernel &);

inline I3dKernel::I3dKernel(unsigned int address, Result result, unsigned int outputSize,
                            unsigned int firstSize, unsigned int secondSize, Compute compute)
    : address(address), result(result), outputSize(outputSize), firstSize(firstSize),
      secondSize(secondSize), compute(compute)
{
    i3dRegister(*this);
}

inline unsigned int I3dKernel::run(void *out, const void *first, const void *second) const
{
    if (i3dChecking)
        return i3dVerify(*this, out, first, second);
    if (i3dInterpreting)
        return i3dInterpret(*this, out, first, second);
    return compute(out, first, second);
}

// Routines with several outputs describe their write set before either
// implementation runs. Addresses here are the words passed in EE registers.
struct I3dWrites {
    I3D_METHOD virtual void add(const void *address, unsigned int size) = 0;
};

// A routine that calls others of the game has no list of outputs: checking it
// with AnyMemory keeps every place that the original writes, undoes it, and
// compares them all after ours; now and then it compares the whole RAM too.
struct I3dWideKernel {
    enum { Returns = 1, AnyMemory = 2 };    // Returns: the result counts, besides the outputs
    unsigned int address;
    unsigned int (*compute)(const unsigned int *);
    void (*outputs)(const unsigned int *, I3dWrites &);
    void (*randomCase)(unsigned int);
    int floatIndex;
    unsigned int flags;
    typedef unsigned int (*Check)(const I3dWideKernel &, const unsigned int *);
    Check check;
    I3D_METHOD I3dWideKernel(unsigned int, unsigned int (*)(const unsigned int *),
                  void (*)(const unsigned int *, I3dWrites &), void (*)(unsigned int), int = -1, unsigned int = 0,
                  Check = 0);
    I3D_METHOD unsigned int run(const unsigned int *) const;
    I3D_METHOD unsigned int verify(const unsigned int *) const;
};

void *i3dAddress(unsigned int address);

// The interpolation helper takes its inputs in VU registers. Its caller
// supplies the same weight in f12 and vf3.x, and reads the result in vf1.
struct I3dRotationKernel {
    unsigned int address;
    void (*compute)(float *, const float *, const float *, float);
    I3D_METHOD I3dRotationKernel(unsigned int, void (*)(float *, const float *, const float *, float));
    I3D_METHOD void run(float *, const float *, const float *, float) const;
};

#endif
