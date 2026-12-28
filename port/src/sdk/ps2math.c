// asinf, acosf, atanf, atan2f and tanf as the PS2 has them: newlib's own source
// (src/third_party/newlib), run as the EE's unit runs it, which rounds each result
// towards zero and has neither denormals nor infinities. The game's calls get
// these in place of the C library's (tools/game_symbols.syms), and so every system
// gives the same angles: a C library's differ in the last bit from the PS2's, and from
// each other's. The runtime and SDL keep the system's. Their constants are cut as the
// PS2's compiler cut them (tools/cut_constants.py), and this is all bit for bit what
// ee-gcc 2.96's code for the same sources gives on a unit that rounds so.
#include <float.h>
#if !defined(__arm__)
#include <xmmintrin.h>
#endif

// The sources' functions, each with a name of its own (CMakeLists.txt).
float ror_ps2_e_asinf(float x);
float ror_ps2_e_acosf(float x);
float ror_ps2_e_atan2f(float y, float x);
float ror_ps2_atanf(float x);
float ror_ps2_tanf(float x);

static unsigned ps2_mode(void)
{
#if defined(__arm__)
    const unsigned before = __builtin_arm_get_fpscr();
    __builtin_arm_set_fpscr(0x01C00000);        // towards zero, denormals as zero
#else
    const unsigned before = _mm_getcsr();
    _mm_setcsr(0xFFC0);                         // the same
#endif
    return before;
}
static float back(unsigned mode, float result)
{
#if defined(__arm__)
    __builtin_arm_set_fpscr(mode);
#else
    _mm_setcsr(mode);
#endif
    return result != result ? FLT_MAX : result;     // 0 / 0, outside asinf's -1 to 1: the EE's largest
}

float ror_asinf(float x)
{
    const unsigned mode = ps2_mode();
    return back(mode, ror_ps2_e_asinf(x));
}
float ror_acosf(float x)
{
    const unsigned mode = ps2_mode();
    return back(mode, ror_ps2_e_acosf(x));
}
float ror_atanf(float x)
{
    const unsigned mode = ps2_mode();
    return back(mode, ror_ps2_atanf(x));
}
float ror_atan2f(float y, float x)
{
    const unsigned mode = ps2_mode();
    return back(mode, ror_ps2_e_atan2f(y, x));
}
float ror_tanf(float x)
{
    const unsigned mode = ps2_mode();
    return back(mode, ror_ps2_tanf(x));
}
