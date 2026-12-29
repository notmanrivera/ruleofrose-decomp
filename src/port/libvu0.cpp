// Portable libvu0 for the PC and Vita ports (Task 11, R34).
//
// On PS2 the game links Sony's libvu0 (sdk/libvu0/libvu0, 0x0025B658-
// 0x0025C39B), hand-written VU0 macro-mode asm that stays INCLUDE_ASM
// (notes/IMPOSSIBLE.md). This file gives every routine of
// include/sdk/libvu0.h a C++ body for the other targets. It is compiled
// only when TARGET_PS2 is not defined, and tools/configure.py never hands
// src/port/ to ee-gcc (split_files.game_sources()).
//
// Conventions (the VU0's, kept exactly):
//   - A matrix is four rows m[0..3]; a vector is a row and is transformed
//     as v * m, so ApplyMatrix gives v0 = v1.x*m[0] + v1.y*m[1] +
//     v1.z*m[2] + v1.w*m[3] and m[3] is the translation.
//   - MulMatrix(m0, m1, m2) is m0 = m2 * m1: "apply m2, then m1".
//   - Sums are evaluated in the VU's accumulator order, each product rounded
//     on its own before it is added (VMULA/VMADDA chains, no fused
//     multiply-add): ((a*x + b*y) + c*z) + d*w.
//   - w handling of each routine is listed at the routine. Any output may
//     alias any input (all inputs are read before the first store).
//
// Where the PC result can differ from the PS2's:
//   1. Rounding. The VU rounds toward zero, the PC to nearest, so results
//      can differ in the last bit or two. Define ROR_VU0_ROUND_TO_ZERO to
//      round every operation here toward zero (computed in double, then
//      truncated), flush denormals to zero and clamp overflow to +-FLT_MAX
//      as the VU does. That brings most results to the VU's bits, not all:
//      the VU's multiplier is not exactly IEEE (it can be one ulp off), and
//      a sum rounded twice (double, then float) can differ in rare cases.
//   2. Excess precision. 32-bit x86 with x87 keeps 80-bit intermediates;
//      build the port with -msse2 -mfpmath=sse (and -ffp-contract=off, so
//      that no compiler fuses a*b + c) to get float arithmetic.
//   3. Special values. The VU has no infinities, NaNs or denormals (an
//      exponent of 255 is an ordinary, very large number). Inputs like that
//      behave differently here; the game's data is not expected to hold them.
//   4. Division by zero gives +-FLT_MAX on the VU (sign: exclusive or of the
//      operands' signs), and square roots take |x|. Both are reproduced in
//      every mode, because code relies on them: Normalize of a zero vector
//      gives a zero vector, not NaNs.
//   5. Sine and cosine. RotMatrixX/Y/Z take them from _sceVu0ecossin, a VU
//      polynomial whose coefficients are in the library's .data; here they
//      come from sinf/cosf. Expect last-bit differences for angles in
//      [-pi, pi] and larger ones outside it (not measured).
//
// Not provided: sceVu0DropShadowMatrix and sceVu0ClipAll, whose formulas
// are not known well enough to rewrite (a port that calls one fails to
// link, which is better than a silent guess), and the internal
// _sceVu0ecossin.
//
// Sources (facts only, no code copied from any of them):
//   - The library's own asm: instruction counts and mnemonic profiles from
//     config/impossible.tsv; sizes from symbols/symbol_addrs.txt.
//   - ps2sdk (AFL 2.0), ee/libvux/src/vuhw.c at commit
//     f59ffda0353e847c113978693cf4bce13bf6c22b (VuxApplyMatrix's C form,
//     m[0][i]*x + m[1][i]*y + m[2][i]*z + m[3][i]*w, and VuxDotProduct's
//     vmul.xyz / vaddy.x / vaddz.x order).
//   - The order of sceVu0MulMatrix's operands as described in PS2Recomp's
//     pull request #363 ("Fix sceVu0MulMatrix operand order"); PS2Recomp is
//     GPL, so only that description is used.
//   - The VU float behaviour (rounding toward zero, no denormals, sqrt of
//     |x|, division by zero) as described in the holyland decomp's pull
//     request #34.
//   - The matched C in src/mw/i3d.cpp that calls this library in the same
//     order: i3dVuRotateYzx and its siblings (RotMatrix: Z, then Y, then X)
//     and i3dVuBuildCameraMatrix (CameraMatrix's sequence).
// tests/test_libvu0.cpp checks each routine against known vectors.

#include "target.h"

#ifndef TARGET_PS2

#include <float.h>
#include <limits.h>
#include <math.h>
#include <string.h>

#include "sdk/libvu0.h"

// ---- VU0 float operations -------------------------------------------------

static unsigned int vu_bits(float f)
{
    unsigned int u;
    memcpy(&u, &f, sizeof u);
    return u;
}

static float vu_float(unsigned int u)
{
    float f;
    memcpy(&f, &u, sizeof f);
    return f;
}

// double -> float, rounded toward zero. Overflow gives +-FLT_MAX and a
// result below FLT_MIN gives a zero of the same sign, as on the VU.
static float vu_to_float_rz(double d)
{
    if (d != d) {
        return 0.0f;
    }
    if (d >= (double)FLT_MAX) {
        return FLT_MAX;
    }
    if (d <= -(double)FLT_MAX) {
        return -FLT_MAX;
    }
    float f = (float)d;  // to nearest
    if (fabs((double)f) > fabs(d)) {
        // one step toward zero; f != 0 here
        f = vu_float(vu_bits(f) - 1);
    }
    if (fabsf(f) < FLT_MIN) {
        f = vu_float(vu_bits(f) & 0x80000000u);
    }
    return f;
}

#ifdef ROR_VU0_ROUND_TO_ZERO

static float vu_in(float a)  // denormal inputs read as zero
{
    return fabsf(a) < FLT_MIN ? vu_float(vu_bits(a) & 0x80000000u) : a;
}

static float vu_add(float a, float b) { return vu_to_float_rz((double)vu_in(a) + (double)vu_in(b)); }
static float vu_sub(float a, float b) { return vu_to_float_rz((double)vu_in(a) - (double)vu_in(b)); }
static float vu_mul(float a, float b) { return vu_to_float_rz((double)vu_in(a) * (double)vu_in(b)); }
static float vu_sqrt_abs(float a) { return vu_to_float_rz(sqrt(fabs((double)vu_in(a)))); }

#else

static float vu_in(float a) { return a; }
static float vu_add(float a, float b) { return a + b; }
static float vu_sub(float a, float b) { return a - b; }
static float vu_mul(float a, float b) { return a * b; }
static float vu_sqrt_abs(float a) { return sqrtf(fabsf(a)); }

#endif

// VDIV: a / b, with +-FLT_MAX for a zero divisor (also for 0 / 0).
static float vu_div(float a, float b)
{
    a = vu_in(a);
    b = vu_in(b);
    if (b == 0.0f) {
        return ((vu_bits(a) ^ vu_bits(b)) & 0x80000000u) ? -FLT_MAX : FLT_MAX;
    }
#ifdef ROR_VU0_ROUND_TO_ZERO
    return vu_to_float_rz((double)a / (double)b);
#else
    return a / b;
#endif
}

// ACC chain: ((a0*b0 + a1*b1) + a2*b2) + a3*b3, each product rounded first.
static float vu_madd4(float a0, float b0, float a1, float b1, float a2, float b2, float a3, float b3)
{
    float acc = vu_mul(a0, b0);
    acc = vu_add(acc, vu_mul(a1, b1));
    acc = vu_add(acc, vu_mul(a2, b2));
    return vu_add(acc, vu_mul(a3, b3));
}

static float vu_madd3(float a0, float b0, float a1, float b1, float a2, float b2)
{
    float acc = vu_mul(a0, b0);
    acc = vu_add(acc, vu_mul(a1, b1));
    return vu_add(acc, vu_mul(a2, b2));
}

// VFTOI0 / VFTOI4 / VFTOI12 / VFTOI15: truncation toward zero after scaling
// by 2^fraction, saturating to INT_MIN / INT_MAX.
static int vu_ftoi(float f, int fraction)
{
    if (f != f) {  // never on the VU: read the sign as for a huge number
        return (vu_bits(f) & 0x80000000u) ? INT_MIN : INT_MAX;
    }
    double d = (double)f * (double)(1 << fraction);
    if (d >= 2147483647.0) {
        return INT_MAX;
    }
    if (d <= -2147483648.0) {
        return INT_MIN;
    }
    return (int)d;  // C truncates toward zero
}

// VITOF0 / VITOF4: the VU converts toward zero, so integers above 2^24 lose
// their low bits by truncation, not by rounding.
static float vu_itof(int i, int fraction)
{
    return vu_to_float_rz((double)i / (double)(1 << fraction));
}

static void vu_load(float out[4], const float in[4])
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

static void vu_load_matrix(float out[4][4], sceVu0FMATRIX in)
{
    for (int i = 0; i < 4; i++) {
        vu_load(out[i], in[i]);
    }
}

// Rotation about one axis, applied after m1: m0 = m1 * R. R is the unit
// matrix with the plane of rows/lanes c0 and c1 rotated: R[c0][c0] =
// R[c1][c1] = cos, R[c0][c1] = sin, R[c1][c0] = -sin. The VU builds -sin as
// 0 - sin, so -sin(0) is +0, and so does this.
static void vu_rot_matrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float angle, int c0, int c1)
{
    float s = sinf(angle);
    float c = cosf(angle);
    float rot[4][4];
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            rot[i][j] = i == j ? 1.0f : 0.0f;
        }
    }
    rot[c0][c0] = c;
    rot[c0][c1] = s;
    rot[c1][c0] = vu_sub(0.0f, s);
    rot[c1][c1] = c;
    sceVu0MulMatrix(m0, rot, m1);
}

// ---- Vectors ------------------------------------------------------------------

extern "C" {

// v0 = v1 (all four lanes).
void sceVu0CopyVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
    float a[4];
    vu_load(a, v1);
    vu_load(v0, a);
}

// v0.xyz = v1.xyz; v0.w keeps its value.
void sceVu0CopyVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
    float x = v1[0], y = v1[1], z = v1[2];
    v0[0] = x;
    v0[1] = y;
    v0[2] = z;
}

// v0 = v1 + v2 (xyzw).
void sceVu0AddVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2)
{
    float a[4], b[4];
    vu_load(a, v1);
    vu_load(b, v2);
    for (int i = 0; i < 4; i++) {
        v0[i] = vu_add(a[i], b[i]);
    }
}

// v0 = v1 - v2 (xyzw).
void sceVu0SubVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2)
{
    float a[4], b[4];
    vu_load(a, v1);
    vu_load(b, v2);
    for (int i = 0; i < 4; i++) {
        v0[i] = vu_sub(a[i], b[i]);
    }
}

// v0 = v1 * v2 per lane (xyzw).
void sceVu0MulVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2)
{
    float a[4], b[4];
    vu_load(a, v1);
    vu_load(b, v2);
    for (int i = 0; i < 4; i++) {
        v0[i] = vu_mul(a[i], b[i]);
    }
}

// v0 = v1 * s (xyzw).
void sceVu0ScaleVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float s)
{
    float a[4];
    vu_load(a, v1);
    for (int i = 0; i < 4; i++) {
        v0[i] = vu_mul(a[i], s);
    }
}

// v0.xyz = v1.xyz * s; v0.w = v1.w.
void sceVu0ScaleVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float s)
{
    float a[4];
    vu_load(a, v1);
    for (int i = 0; i < 3; i++) {
        v0[i] = vu_mul(a[i], s);
    }
    v0[3] = a[3];
}

// v0 = v1 * (1 / q) (xyzw): the VU divides once (Q = 1 / q) and multiplies.
void sceVu0DivVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float q)
{
    float a[4];
    vu_load(a, v1);
    float r = vu_div(1.0f, q);
    for (int i = 0; i < 4; i++) {
        v0[i] = vu_mul(a[i], r);
    }
}

// v0.xyz = v1.xyz * (1 / q); v0.w = v1.w.
void sceVu0DivVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float q)
{
    float a[4];
    vu_load(a, v1);
    float r = vu_div(1.0f, q);
    for (int i = 0; i < 3; i++) {
        v0[i] = vu_mul(a[i], r);
    }
    v0[3] = a[3];
}

// v0 = v1 * t + v2 * (1 - t) (xyzw): t = 1 gives v1, t = 0 gives v2.
void sceVu0InterVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, float t)
{
    float a[4], b[4];
    vu_load(a, v1);
    vu_load(b, v2);
    float u = vu_sub(1.0f, t);
    for (int i = 0; i < 4; i++) {
        v0[i] = vu_add(vu_mul(a[i], t), vu_mul(b[i], u));
    }
}

// v0.xyz = v1.xyz * t + v2.xyz * (1 - t); v0.w = v1.w (inferred from the
// XYZ siblings; see the coverage notes).
void sceVu0InterVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, float t)
{
    float a[4], b[4];
    vu_load(a, v1);
    vu_load(b, v2);
    float u = vu_sub(1.0f, t);
    for (int i = 0; i < 3; i++) {
        v0[i] = vu_add(vu_mul(a[i], t), vu_mul(b[i], u));
    }
    v0[3] = a[3];
}

// v0 = min(max(v1, min), max) per lane (xyzw): VMAXx, then VMINIx.
void sceVu0ClampVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float min, float max)
{
    float a[4];
    vu_load(a, v1);
    for (int i = 0; i < 4; i++) {
        float x = a[i] > min ? a[i] : min;
        v0[i] = x < max ? x : max;
    }
}

// (v0.x*v1.x + v0.y*v1.y) + v0.z*v1.z; w is not used.
float sceVu0InnerProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
    return vu_madd3(v0[0], v1[0], v0[1], v1[1], v0[2], v1[2]);
}

// v0.xyz = v1 x v2 (each lane: one product minus the other, both rounded);
// v0.w = 0.
void sceVu0OuterProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2)
{
    float a[4], b[4];
    vu_load(a, v1);
    vu_load(b, v2);
    v0[0] = vu_sub(vu_mul(a[1], b[2]), vu_mul(a[2], b[1]));
    v0[1] = vu_sub(vu_mul(a[2], b[0]), vu_mul(a[0], b[2]));
    v0[2] = vu_sub(vu_mul(a[0], b[1]), vu_mul(a[1], b[0]));
    v0[3] = 0.0f;
}

// v0.xyz = v1.xyz / |v1.xyz|, as the VU does it: Q = sqrt(|len^2|), then
// 1 / Q, then three products; v0.w = 0. A zero vector gives a zero vector
// (1 / 0 is FLT_MAX, and 0 * FLT_MAX is 0).
void sceVu0Normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
    float a[4];
    vu_load(a, v1);
    float len2 = vu_madd3(a[0], a[0], a[1], a[1], a[2], a[2]);
    float r = vu_div(1.0f, vu_sqrt_abs(len2));
    v0[0] = vu_mul(a[0], r);
    v0[1] = vu_mul(a[1], r);
    v0[2] = vu_mul(a[2], r);
    v0[3] = 0.0f;
}

// ---- Float <-> integer --------------------------------------------------------

// v0 = (int)v1 (truncated toward zero, saturating), all four lanes.
void sceVu0FTOI0Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1)
{
    float a[4];
    vu_load(a, v1);
    for (int i = 0; i < 4; i++) {
        v0[i] = vu_ftoi(a[i], 0);
    }
}

// v0 = (int)(v1 * 16): 12.4 fixed point, all four lanes.
void sceVu0FTOI4Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1)
{
    float a[4];
    vu_load(a, v1);
    for (int i = 0; i < 4; i++) {
        v0[i] = vu_ftoi(a[i], 4);
    }
}

// v0 = (float)v1, all four lanes.
void sceVu0ITOF0Vector(sceVu0FVECTOR v0, sceVu0IVECTOR v1)
{
    int a[4];
    for (int i = 0; i < 4; i++) {
        a[i] = v1[i];
    }
    for (int i = 0; i < 4; i++) {
        v0[i] = vu_itof(a[i], 0);
    }
}

// v0 = (float)v1 / 16, all four lanes.
void sceVu0ITOF4Vector(sceVu0FVECTOR v0, sceVu0IVECTOR v1)
{
    int a[4];
    for (int i = 0; i < 4; i++) {
        a[i] = v1[i];
    }
    for (int i = 0; i < 4; i++) {
        v0[i] = vu_itof(a[i], 4);
    }
}

// ---- Matrices -----------------------------------------------------------------

void sceVu0UnitMatrix(sceVu0FMATRIX m0)
{
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            m0[i][j] = i == j ? 1.0f : 0.0f;
        }
    }
}

void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1)
{
    float a[4][4];
    vu_load_matrix(a, m1);
    for (int i = 0; i < 4; i++) {
        vu_load(m0[i], a[i]);
    }
}

// m0 = transpose of m1 (4x4); m0 may be m1.
void sceVu0TransposeMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1)
{
    float a[4][4];
    vu_load_matrix(a, m1);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            m0[i][j] = a[j][i];
        }
    }
}

// Inverse of a rigid transform (rotation rows 0-2, translation row 3; no
// scale or shear): the 3x3 part is transposed (w lanes of rows 0-2 = 0) and
// the translation becomes 0 - (T[0]*t.x + T[1]*t.y + T[2]*t.z), T the
// transposed rows; m0[3].w = m1[3].w. Not a general inverse.
void sceVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1)
{
    float a[4][4];
    vu_load_matrix(a, m1);
    float t[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            t[i][j] = a[j][i];
        }
    }
    for (int i = 0; i < 3; i++) {
        m0[3][i] = vu_sub(0.0f, vu_madd3(t[0][i], a[3][0], t[1][i], a[3][1], t[2][i], a[3][2]));
    }
    m0[3][3] = a[3][3];
    for (int i = 0; i < 3; i++) {
        m0[i][0] = t[i][0];
        m0[i][1] = t[i][1];
        m0[i][2] = t[i][2];
        m0[i][3] = 0.0f;
    }
}

// m0 = m2 * m1: each row m0[i] = m2[i].x*m1[0] + m2[i].y*m1[1] +
// m2[i].z*m1[2] + m2[i].w*m1[3] ("transform by m2, then by m1").
void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2)
{
    float a[4][4], b[4][4];
    vu_load_matrix(a, m1);
    vu_load_matrix(b, m2);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            m0[i][j] = vu_madd4(a[0][j], b[i][0], a[1][j], b[i][1], a[2][j], b[i][2], a[3][j], b[i][3]);
        }
    }
}

// v0 = v1 * m0: v1.x*m0[0] + v1.y*m0[1] + v1.z*m0[2] + v1.w*m0[3] (xyzw).
void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1)
{
    float a[4];
    vu_load(a, v1);
    float r[4];
    for (int j = 0; j < 4; j++) {
        r[j] = vu_madd4(m0[0][j], a[0], m0[1][j], a[1], m0[2][j], a[2], m0[3][j], a[3]);
    }
    vu_load(v0, r);
}

// m0 = m1 with tv.xyz added to the translation row: m0[3].xyz =
// m1[3].xyz + tv.xyz, m0[3].w = m1[3].w; rows 0-2 copied.
void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv)
{
    float a[4][4], t[4];
    vu_load_matrix(a, m1);
    vu_load(t, tv);
    for (int i = 0; i < 3; i++) {
        vu_load(m0[i], a[i]);
        m0[3][i] = vu_add(a[3][i], t[i]);
    }
    m0[3][3] = a[3][3];
}

// m0 = m1 * Rx(rx): rotation about x applied after m1. Rx has c at [1][1]
// and [2][2], sin at [1][2], -sin at [2][1].
void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx)
{
    vu_rot_matrix(m0, m1, rx, 1, 2);
}

// m0 = m1 * Ry(ry): sin at [2][0], -sin at [0][2].
void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry)
{
    vu_rot_matrix(m0, m1, ry, 2, 0);
}

// m0 = m1 * Rz(rz): sin at [0][1], -sin at [1][0].
void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz)
{
    vu_rot_matrix(m0, m1, rz, 0, 1);
}

// m0 = m1 * Rz(rot.z) * Ry(rot.y) * Rx(rot.x): about z first, then y, then x.
void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot)
{
    float r[4];
    vu_load(r, rot);
    sceVu0RotMatrixZ(m0, m1, r[2]);
    sceVu0RotMatrixY(m0, m0, r[1]);
    sceVu0RotMatrixX(m0, m0, r[0]);
}

// ---- Scene setup --------------------------------------------------------------

// World -> view matrix for a camera at p looking along zd, yd giving its
// vertical: the camera's own matrix has rows x = |yd x zd|, z = |zd|,
// y = z x x (so y need not be perpendicular to zd on input) and
// translation p; m is its rigid inverse. zd and yd must not be parallel.
void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd)
{
    sceVu0FMATRIX m0;
    sceVu0FVECTOR xd;
    sceVu0UnitMatrix(m0);
    sceVu0OuterProduct(xd, yd, zd);
    sceVu0Normalize(m0[0], xd);
    sceVu0Normalize(m0[2], zd);
    sceVu0OuterProduct(m0[1], m0[2], m0[0]);
    sceVu0TransMatrix(m0, m0, p);
    sceVu0InversMatrix(m, m0);
}

// Light directions -> the matrix that turns a normal into the three
// lights' intensities: rows -l0, -l1, -l2 normalized, row 3 = (0, 0, 0, 1),
// then transposed, so ApplyMatrix(m, n) = (n.-l0, n.-l1, n.-l2, n.w).
void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2)
{
    sceVu0FVECTOR t;
    sceVu0ScaleVector(t, l0, -1.0f);
    sceVu0Normalize(m[0], t);
    sceVu0ScaleVector(t, l1, -1.0f);
    sceVu0Normalize(m[1], t);
    sceVu0ScaleVector(t, l2, -1.0f);
    sceVu0Normalize(m[2], t);
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    sceVu0TransposeMatrix(m, m);
}

// Light colours and ambient as rows: ApplyMatrix(m, (i0, i1, i2, 1)) =
// i0*c0 + i1*c1 + i2*c2 + a. Unlike NormalLightMatrix, no transpose: that
// is what the lighting pipeline needs, but it was not read from the
// library's code (see the coverage notes: one of the points to verify).
void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2,
                            sceVu0FVECTOR a)
{
    sceVu0CopyVector(m[0], c0);
    sceVu0CopyVector(m[1], c1);
    sceVu0CopyVector(m[2], c2);
    sceVu0CopyVector(m[3], a);
}

// View -> screen. A view-space point (x, y, z, 1) goes to
// (scrz*ax*x + cx*z, scrz*ay*y + cy*z, az + cz*z, z); after the division by
// w = z: X = scrz*ax*x/z + cx, Y = scrz*ay*y/z + cy, Z = az/z + cz, with
// az and cz chosen so that z = nearz gives zmax and z = farz gives zmin.
void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy,
                            float zmin, float zmax, float nearz, float farz)
{
    // plain EE FPU arithmetic on the PS2 (no VU0), so plain floats here
    float cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    float az = farz * nearz * (-zmin + zmax) / (-nearz + farz);
    sceVu0FMATRIX mt;

    // projection: x and y scaled by scrz, z moved to w and 1 into z
    sceVu0UnitMatrix(m);
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;

    // screen scale and centre, depth range
    sceVu0UnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[3][0] = cx;
    mt[3][1] = cy;
    mt[3][2] = cz;

    sceVu0MulMatrix(m, mt, m);
}

// ---- Perspective and clipping -------------------------------------------------

// r = v1 * m0; r.xyz /= r.w (multiplied by Q = 1 / r.w, w kept); v0 = 12.4
// fixed point of all four lanes; with mode != 0, v0.z and v0.w are plain
// integers instead (VFTOI0.zw over VFTOI4.xyzw).
void sceVu0RotTransPers(sceVu0IVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1, int mode)
{
    sceVu0FVECTOR r;
    sceVu0ApplyMatrix(r, m0, v1);
    float q = vu_div(1.0f, r[3]);
    r[0] = vu_mul(r[0], q);
    r[1] = vu_mul(r[1], q);
    r[2] = vu_mul(r[2], q);
    int out[4];
    for (int i = 0; i < 4; i++) {
        out[i] = vu_ftoi(r[i], 4);
    }
    if (mode != 0) {
        out[2] = vu_ftoi(r[2], 0);
        out[3] = vu_ftoi(r[3], 0);
    }
    for (int i = 0; i < 4; i++) {
        v0[i] = out[i];
    }
}

// sceVu0RotTransPers for v1[0..n-1] into v0[0..n-1].
void sceVu0RotTransPersN(sceVu0IVECTOR *v0, sceVu0FMATRIX m0, sceVu0FVECTOR *v1, int n, int mode)
{
    for (int i = 0; i < n; i++) {
        sceVu0RotTransPers(v0[i], m0, v1[i], mode);
    }
}

// VU status-flag bits the clip routines return: sticky sign (any checked
// difference negative) and sticky zero (any of them zero).
enum {
    VU_STATUS_ZS = 0x40,
    VU_STATUS_SS = 0x80
};

static int vu_clip_flags(const float v[4])
{
    // v - 0 in lanes x, y, w; (4096, 4096) - v in lanes x, y
    float d[5];
    d[0] = vu_sub(v[0], 0.0f);
    d[1] = vu_sub(v[1], 0.0f);
    d[2] = vu_sub(v[3], 0.0f);
    d[3] = vu_sub(4096.0f, v[0]);
    d[4] = vu_sub(4096.0f, v[1]);
    int flags = 0;
    for (int i = 0; i < 5; i++) {
        if (d[i] == 0.0f) {
            flags |= VU_STATUS_ZS;
        } else if (d[i] < 0.0f) {
            flags |= VU_STATUS_SS;
        }
    }
    return flags;
}

// Nonzero if v0 is not strictly inside the 4096 x 4096 drawing area
// (x or y <= 0 or >= 4096) or its w is <= 0: the VU's sticky sign and zero
// flags (0x80, 0x40) from those subtractions. Inferred from the
// instruction profile (vsub.xyw / vsub.xy and a status read); unverified.
int sceVu0ClipScreen(sceVu0FVECTOR v0)
{
    float a[4];
    vu_load(a, v0);
    return vu_clip_flags(a);
}

// sceVu0ClipScreen's test over three points, flags or-ed: nonzero if any of
// them is outside. Same inference; unverified.
int sceVu0ClipScreen3(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2)
{
    float a[4], b[4], c[4];
    vu_load(a, v0);
    vu_load(b, v1);
    vu_load(c, v2);
    return vu_clip_flags(a) | vu_clip_flags(b) | vu_clip_flags(c);
}

// Resets VU0 on the PS2 (VIF0 and the unit); nothing to do on a PC.
void sceVpu0Reset(void)
{
}

}  // extern "C"

#endif  // !TARGET_PS2
