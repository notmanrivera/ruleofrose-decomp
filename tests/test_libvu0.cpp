// Host tests of the portable libvu0 (src/port/libvu0.cpp), with known
// input/output vectors. Not game data: every vector is written here.
//
//   c++ -m32 -msse2 -mfpmath=sse -ffp-contract=off -std=gnu++98 -DTARGET_PC -Iinclude
//       src/port/libvu0.cpp tests/test_libvu0.cpp -o /tmp/test-libvu0 && /tmp/test-libvu0
//
// Add -DROR_VU0_ROUND_TO_ZERO to both files for the VU-rounding mode (some
// cases below then expect the VU's results instead of IEEE's). Prints a
// FAIL line per broken check; exit status 1 on any. .github/workflows/
// checks.yml runs it with g++ and clang++, in both modes
// (tests/test_libvu0.sh).
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "sdk/libvu0.h"

static int g_fails = 0;
static int g_checks = 0;

static void check(bool ok, const char *what, int line)
{
    g_checks++;
    if (!ok) {
        g_fails++;
        printf("FAIL line %d: %s\n", line, what);
    }
}
#define CHECK(x) check((x), #x, __LINE__)

static unsigned int bits(float f)
{
    unsigned int u;
    memcpy(&u, &f, sizeof u);
    return u;
}

// bit-exact (so +0 and -0 differ)
static bool same(float a, float b) { return bits(a) == bits(b); }

static bool near(float a, float b, float eps) { return fabsf(a - b) <= eps; }

static bool vec_is(const float *v, float x, float y, float z, float w)
{
    return same(v[0], x) && same(v[1], y) && same(v[2], z) && same(v[3], w);
}

static bool vec_near(const float *v, float x, float y, float z, float w, float eps)
{
    return near(v[0], x, eps) && near(v[1], y, eps) && near(v[2], z, eps) && near(v[3], w, eps);
}

static void set(sceVu0FVECTOR v, float x, float y, float z, float w)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static bool matrix_near_unit(sceVu0FMATRIX m, float eps)
{
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (!near(m[i][j], i == j ? 1.0f : 0.0f, eps)) {
                return false;
            }
        }
    }
    return true;
}

static const float PI_2 = 1.57079632679489662f;

static void test_vectors()
{
    sceVu0FVECTOR a, b, r;
    set(a, 1.0f, 2.0f, 3.0f, 4.0f);
    set(b, 0.5f, -1.0f, 8.0f, 2.0f);

    sceVu0AddVector(r, a, b);
    CHECK(vec_is(r, 1.5f, 1.0f, 11.0f, 6.0f));
    sceVu0SubVector(r, a, b);
    CHECK(vec_is(r, 0.5f, 3.0f, -5.0f, 2.0f));
    sceVu0MulVector(r, a, b);
    CHECK(vec_is(r, 0.5f, -2.0f, 24.0f, 8.0f));
    sceVu0ScaleVector(r, a, 0.5f);
    CHECK(vec_is(r, 0.5f, 1.0f, 1.5f, 2.0f));
    sceVu0ScaleVectorXYZ(r, a, 0.5f);  // w from v1
    CHECK(vec_is(r, 0.5f, 1.0f, 1.5f, 4.0f));
    sceVu0DivVector(r, a, 4.0f);
    CHECK(vec_is(r, 0.25f, 0.5f, 0.75f, 1.0f));
    sceVu0DivVectorXYZ(r, a, 4.0f);
    CHECK(vec_is(r, 0.25f, 0.5f, 0.75f, 4.0f));

    // division by zero: Q = FLT_MAX with the operands' sign, never inf/NaN
    sceVu0FVECTOR z;
    set(z, 1.0f, -1.0f, 0.0f, 0.5f);
    sceVu0DivVector(r, z, 0.0f);
    CHECK(vec_is(r, FLT_MAX, -FLT_MAX, 0.0f, 0.5f * FLT_MAX));
    sceVu0DivVector(r, z, -0.0f);
    CHECK(same(r[0], -FLT_MAX) && same(r[1], FLT_MAX));

    // t = 1 gives v1, t = 0 gives v2
    sceVu0InterVector(r, a, b, 0.25f);
    CHECK(vec_is(r, 0.625f, -0.25f, 6.75f, 2.5f));
    sceVu0InterVector(r, a, b, 1.0f);
    CHECK(vec_is(r, 1.0f, 2.0f, 3.0f, 4.0f));
    sceVu0InterVectorXYZ(r, a, b, 0.25f);
    CHECK(vec_is(r, 0.625f, -0.25f, 6.75f, 4.0f));

    sceVu0ClampVector(r, b, 0.0f, 4.0f);
    CHECK(vec_is(r, 0.5f, 0.0f, 4.0f, 2.0f));

    sceVu0CopyVector(r, b);
    CHECK(vec_is(r, 0.5f, -1.0f, 8.0f, 2.0f));
    set(r, 9.0f, 9.0f, 9.0f, 9.0f);
    sceVu0CopyVectorXYZ(r, a);  // w keeps the destination's
    CHECK(vec_is(r, 1.0f, 2.0f, 3.0f, 9.0f));

    // w is not part of the dot product
    sceVu0FVECTOR c;
    set(c, 4.0f, 5.0f, 6.0f, 100.0f);
    set(r, 1.0f, 2.0f, 3.0f, 100.0f);
    CHECK(same(sceVu0InnerProduct(r, c), 32.0f));

    sceVu0FVECTOR x, y;
    set(x, 1.0f, 0.0f, 0.0f, 5.0f);
    set(y, 0.0f, 1.0f, 0.0f, 5.0f);
    sceVu0OuterProduct(r, x, y);
    CHECK(vec_is(r, 0.0f, 0.0f, 1.0f, 0.0f));
    sceVu0OuterProduct(r, a, b);  // (2*8 - 3*-1, 3*0.5 - 1*8, 1*-1 - 2*0.5)
    CHECK(vec_is(r, 19.0f, -6.5f, -2.0f, 0.0f));
    sceVu0OuterProduct(a, a, b);  // output aliases an input
    CHECK(vec_is(a, 19.0f, -6.5f, -2.0f, 0.0f));
}

static void test_normalize()
{
    sceVu0FVECTOR v, r;
    set(v, 3.0f, 4.0f, 0.0f, 7.0f);
    sceVu0Normalize(r, v);
    CHECK(vec_near(r, 0.6f, 0.8f, 0.0f, 0.0f, 1e-7f) && same(r[3], 0.0f));
    sceVu0Normalize(v, v);
    CHECK(vec_near(v, 0.6f, 0.8f, 0.0f, 0.0f, 1e-7f));

    // a zero vector gives zeros, not NaNs (1/0 is FLT_MAX on the VU)
    set(v, 0.0f, 0.0f, 0.0f, 1.0f);
    sceVu0Normalize(r, v);
    CHECK(vec_is(r, 0.0f, 0.0f, 0.0f, 0.0f));

    set(v, 0.0f, -2.0f, 0.0f, 0.0f);
    sceVu0Normalize(r, v);
    CHECK(vec_is(r, 0.0f, -1.0f, 0.0f, 0.0f));
}

static void test_conversions()
{
    sceVu0FVECTOR f;
    sceVu0IVECTOR i;
    set(f, 1.9f, -1.9f, 1e10f, -1e10f);
    sceVu0FTOI0Vector(i, f);  // toward zero, saturating
    CHECK(i[0] == 1 && i[1] == -1 && i[2] == INT_MAX && i[3] == INT_MIN);

    set(f, 1.5f, -0.03f, 2047.9375f, -3.0f);
    sceVu0FTOI4Vector(i, f);  // 12.4 fixed point
    CHECK(i[0] == 24 && i[1] == 0 && i[2] == 32767 && i[3] == -48);

    i[0] = 24;
    i[1] = -8;
    i[2] = 32767;
    i[3] = 0;
    sceVu0ITOF4Vector(f, i);
    CHECK(vec_is(f, 1.5f, -0.5f, 2047.9375f, 0.0f));

    // the VU converts toward zero: 16777219 is 16777218, not 16777220
    i[0] = 16777217;
    i[1] = 16777219;
    i[2] = -16777219;
    i[3] = INT_MAX;
    sceVu0ITOF0Vector(f, i);
    CHECK(vec_is(f, 16777216.0f, 16777218.0f, -16777218.0f, 2147483520.0f));
}

static void test_matrices()
{
    sceVu0FMATRIX m, n, p;
    sceVu0FVECTOR v, r;

    sceVu0UnitMatrix(m);
    CHECK(matrix_near_unit(m, 0.0f));

    // rows are basis images: v * m = x*m[0] + y*m[1] + z*m[2] + w*m[3]
    for (int k = 0; k < 16; k++) {
        m[k / 4][k % 4] = (float)(k + 1);
    }
    set(v, 1.0f, 2.0f, 3.0f, 1.0f);
    sceVu0ApplyMatrix(r, m, v);
    CHECK(vec_is(r, 51.0f, 58.0f, 65.0f, 72.0f));
    sceVu0ApplyMatrix(v, m, v);  // output aliases the input vector
    CHECK(vec_is(v, 51.0f, 58.0f, 65.0f, 72.0f));

    sceVu0TransposeMatrix(n, m);
    CHECK(same(n[0][1], 5.0f) && same(n[1][0], 2.0f) && same(n[3][2], 12.0f));
    sceVu0TransposeMatrix(m, m);  // in place
    CHECK(same(m[0][1], 5.0f) && same(m[1][0], 2.0f) && same(m[3][2], 12.0f));
    sceVu0CopyMatrix(p, m);
    CHECK(same(p[2][3], 15.0f) && same(p[3][3], 16.0f));

    // TransMatrix adds to row 3's xyz and keeps its w
    sceVu0FVECTOR t;
    set(t, 1.0f, 2.0f, 3.0f, 99.0f);
    sceVu0UnitMatrix(m);
    m[3][3] = 2.0f;
    sceVu0TransMatrix(m, m, t);
    CHECK(vec_is(m[3], 1.0f, 2.0f, 3.0f, 2.0f) && vec_is(m[0], 1.0f, 0.0f, 0.0f, 0.0f));

    // MulMatrix(m0, m1, m2) = m2 * m1: transform by m2 first, then by m1
    sceVu0FMATRIX trans, scale;
    sceVu0UnitMatrix(trans);
    sceVu0TransMatrix(trans, trans, t);  // +(1, 2, 3)
    sceVu0UnitMatrix(scale);
    scale[0][0] = scale[1][1] = scale[2][2] = 2.0f;
    set(v, 0.0f, 0.0f, 0.0f, 1.0f);
    sceVu0MulMatrix(p, scale, trans);
    sceVu0ApplyMatrix(r, p, v);
    CHECK(vec_is(r, 2.0f, 4.0f, 6.0f, 1.0f));  // translated, then scaled
    sceVu0MulMatrix(p, trans, scale);
    sceVu0ApplyMatrix(r, p, v);
    CHECK(vec_is(r, 1.0f, 2.0f, 3.0f, 1.0f));  // scaled, then translated
    sceVu0MulMatrix(scale, scale, trans);  // output aliases m1
    sceVu0ApplyMatrix(r, scale, v);
    CHECK(vec_is(r, 2.0f, 4.0f, 6.0f, 1.0f));

    // the inverse of a pure translation is exact, with +0 elsewhere
    sceVu0InversMatrix(p, trans);
    CHECK(vec_is(p[3], -1.0f, -2.0f, -3.0f, 1.0f));
    CHECK(vec_is(p[0], 1.0f, 0.0f, 0.0f, 0.0f) && vec_is(p[1], 0.0f, 1.0f, 0.0f, 0.0f));

    // a rotation and a translation: M * M^-1 = I
    sceVu0FVECTOR rot;
    set(rot, 0.3f, -0.5f, 0.7f, 0.0f);
    sceVu0UnitMatrix(m);
    sceVu0RotMatrix(m, m, rot);
    sceVu0TransMatrix(m, m, t);
    sceVu0InversMatrix(n, m);
    sceVu0MulMatrix(p, n, m);
    CHECK(matrix_near_unit(p, 1e-6f));
    sceVu0InversMatrix(m, m);  // in place
    CHECK(memcmp(m, n, sizeof m) == 0);
}

static void test_rotations()
{
    sceVu0FMATRIX unit, m, n;
    sceVu0FVECTOR v, r;
    sceVu0UnitMatrix(unit);

    // a quarter turn about z takes x to y; about x, y to z; about y, z to x
    sceVu0RotMatrixZ(m, unit, PI_2);
    set(v, 1.0f, 0.0f, 0.0f, 1.0f);
    sceVu0ApplyMatrix(r, m, v);
    CHECK(vec_near(r, 0.0f, 1.0f, 0.0f, 1.0f, 1e-7f));
    CHECK(same(m[0][1], sinf(PI_2)) && same(m[1][0], -sinf(PI_2)));

    sceVu0RotMatrixX(m, unit, PI_2);
    set(v, 0.0f, 1.0f, 0.0f, 1.0f);
    sceVu0ApplyMatrix(r, m, v);
    CHECK(vec_near(r, 0.0f, 0.0f, 1.0f, 1.0f, 1e-7f));
    CHECK(same(m[1][2], sinf(PI_2)) && same(m[2][1], -sinf(PI_2)));

    sceVu0RotMatrixY(m, unit, PI_2);
    set(v, 0.0f, 0.0f, 1.0f, 1.0f);
    sceVu0ApplyMatrix(r, m, v);
    CHECK(vec_near(r, 1.0f, 0.0f, 0.0f, 1.0f, 1e-7f));
    CHECK(same(m[2][0], sinf(PI_2)) && same(m[0][2], -sinf(PI_2)));

    // -sin(0) is built as 0 - sin: +0, not -0
    sceVu0RotMatrixZ(m, unit, 0.0f);
    CHECK(same(m[1][0], 0.0f) && same(m[0][1], 0.0f));

    // the rotation comes after m1: translate by x, then turn: x goes to y
    sceVu0FVECTOR t;
    set(t, 1.0f, 0.0f, 0.0f, 0.0f);
    sceVu0TransMatrix(n, unit, t);
    sceVu0RotMatrixZ(m, n, PI_2);
    set(v, 0.0f, 0.0f, 0.0f, 1.0f);
    sceVu0ApplyMatrix(r, m, v);
    CHECK(vec_near(r, 0.0f, 1.0f, 0.0f, 1.0f, 1e-7f));
    sceVu0RotMatrixZ(n, n, PI_2);  // in place
    CHECK(memcmp(m, n, sizeof m) == 0);

    // RotMatrix: about z, then y, then x
    sceVu0FVECTOR rot;
    set(rot, 0.3f, -0.5f, 0.7f, 0.0f);
    sceVu0RotMatrix(m, unit, rot);
    sceVu0RotMatrixZ(n, unit, 0.7f);
    sceVu0RotMatrixY(n, n, -0.5f);
    sceVu0RotMatrixX(n, n, 0.3f);
    CHECK(memcmp(m, n, sizeof m) == 0);
}

static void test_scene()
{
    // a camera at (0, 0, -10) looking along +z with +y up: the view space
    // is the world moved by +10 on z
    sceVu0FMATRIX view, screen, ws;
    sceVu0FVECTOR p, zd, yd, v, r;
    set(p, 0.0f, 0.0f, -10.0f, 1.0f);
    set(zd, 0.0f, 0.0f, 1.0f, 0.0f);
    set(yd, 0.0f, 1.0f, 0.0f, 0.0f);
    sceVu0CameraMatrix(view, p, zd, yd);
    set(v, 1.0f, 2.0f, 0.0f, 1.0f);
    sceVu0ApplyMatrix(r, view, v);
    CHECK(vec_is(r, 1.0f, 2.0f, 10.0f, 1.0f));

    // a camera at (5, 0, 0) looking along -x: world -x is view +z
    set(p, 5.0f, 0.0f, 0.0f, 1.0f);
    set(zd, -3.0f, 0.0f, 0.0f, 0.0f);  // need not be unit length
    sceVu0CameraMatrix(view, p, zd, yd);
    set(v, 0.0f, 0.0f, 0.0f, 1.0f);
    sceVu0ApplyMatrix(r, view, v);
    CHECK(vec_near(r, 0.0f, 0.0f, 5.0f, 1.0f, 1e-6f));

    // view -> screen: scrz 512, centre (2048, 2048), z = 1 -> 1000, z = 100 -> 1
    sceVu0ViewScreenMatrix(screen, 512.0f, 1.0f, 0.5f, 2048.0f, 2048.0f, 1.0f, 1000.0f, 1.0f, 100.0f);
    sceVu0IVECTOR s;
    set(v, 10.0f, -20.0f, 4.0f, 1.0f);
    sceVu0RotTransPers(s, screen, v, 0);
    // X = 512*10/4 + 2048 = 3328, Y = 512*0.5*-20/4 + 2048 = 768, w = 4
    CHECK(s[0] == 3328 * 16 && s[1] == 768 * 16 && s[3] == 4 * 16);
    double az = 100.0 * 1.0 * (1000.0 - 1.0) / 99.0, cz = (-1000.0 * 1.0 + 1.0 * 100.0) / 99.0;
    double zexp = az / 4.0 + cz;
    CHECK(fabs(s[2] / 16.0 - zexp) <= 1.0 / 16.0);
    sceVu0RotTransPers(s, screen, v, 1);  // z and w as integers
    CHECK(s[0] == 3328 * 16 && s[2] == (int)zexp && s[3] == 4);

    set(v, 0.0f, 0.0f, 1.0f, 1.0f);  // nearz gives zmax
    sceVu0RotTransPers(s, screen, v, 1);
    CHECK(s[0] == 2048 * 16 && (s[2] == 1000 || s[2] == 999));
    set(v, 0.0f, 0.0f, 100.0f, 1.0f);  // farz gives zmin
    sceVu0RotTransPers(s, screen, v, 1);
    CHECK(s[2] == 1 || s[2] == 0);

    // RotTransPersN = RotTransPers per vector, world -> screen in one matrix
    sceVu0MulMatrix(ws, screen, view);
    sceVu0FVECTOR in[2];
    sceVu0IVECTOR out[2], one;
    set(in[0], 1.0f, 2.0f, 3.0f, 1.0f);
    set(in[1], -4.0f, 0.5f, -2.0f, 1.0f);
    sceVu0RotTransPersN(out, ws, in, 2, 0);
    sceVu0RotTransPers(one, ws, in[1], 0);
    CHECK(memcmp(out[1], one, sizeof one) == 0);

    // lights: intensities are the normal's dot products with -l
    sceVu0FMATRIX nl, lc;
    sceVu0FVECTOR l0, l1, l2, c0, c1, c2, amb, n, i, col;
    set(l0, 0.0f, 0.0f, -2.0f, 0.0f);  // shines toward -z: lights a +z normal
    set(l1, 0.0f, 3.0f, 0.0f, 0.0f);
    set(l2, -1.0f, 0.0f, 0.0f, 0.0f);
    sceVu0NormalLightMatrix(nl, l0, l1, l2);
    set(n, 0.0f, 0.0f, 1.0f, 1.0f);
    sceVu0ApplyMatrix(i, nl, n);
    CHECK(vec_is(i, 1.0f, 0.0f, 0.0f, 1.0f));
    set(n, 1.0f, -1.0f, 0.0f, 1.0f);
    sceVu0ApplyMatrix(i, nl, n);
    // -l1 / 3: 1/3 rounded toward zero makes it 0.99999994 in that mode
    CHECK(vec_near(i, 0.0f, 1.0f, 1.0f, 1.0f, 1e-7f) && same(i[0], 0.0f) && same(i[2], 1.0f));
    set(i, 0.0f, 1.0f, 1.0f, 1.0f);

    set(c0, 0.5f, 0.0f, 0.0f, 0.0f);
    set(c1, 0.0f, 0.25f, 0.0f, 0.0f);
    set(c2, 0.0f, 0.0f, 0.125f, 0.0f);
    set(amb, 0.0625f, 0.0625f, 0.0625f, 1.0f);
    sceVu0LightColorMatrix(lc, c0, c1, c2, amb);
    sceVu0ApplyMatrix(col, lc, i);  // i = (0, 1, 1, 1)
    CHECK(vec_is(col, 0.0625f, 0.3125f, 0.1875f, 1.0f));
}

static void test_clip()
{
    sceVu0FVECTOR in, left, edge, right, back;
    set(in, 100.0f, 200.0f, 5.0f, 1.0f);
    set(left, -1.0f, 200.0f, 5.0f, 1.0f);
    set(edge, 0.0f, 200.0f, 5.0f, 1.0f);
    set(right, 100.0f, 5000.0f, 5.0f, 1.0f);
    set(back, 100.0f, 200.0f, 5.0f, -1.0f);
    CHECK(sceVu0ClipScreen(in) == 0);
    CHECK(sceVu0ClipScreen(left) == 0x80);
    CHECK(sceVu0ClipScreen(edge) == 0x40);
    CHECK(sceVu0ClipScreen(right) == 0x80);
    CHECK(sceVu0ClipScreen(back) == 0x80);
    CHECK(sceVu0ClipScreen3(in, in, in) == 0);
    CHECK(sceVu0ClipScreen3(in, edge, right) == 0xc0);
}

#ifdef ROR_VU0_ROUND_TO_ZERO
static void test_round_to_zero()
{
    sceVu0FVECTOR a, b, r;
    // 1 + 0.75 ulp: to nearest gives 1 + ulp, toward zero 1
    set(a, 1.0f, -1.0f, FLT_MAX, FLT_MIN / 4.0f);
    set(b, 1.5f * FLT_EPSILON / 2.0f, -1.5f * FLT_EPSILON / 2.0f, FLT_MAX, 1.0f);
    sceVu0AddVector(r, a, b);
    CHECK(same(r[0], 1.0f) && same(r[1], -1.0f));
    CHECK(same(r[2], FLT_MAX));  // overflow clamps instead of giving inf
    CHECK(same(r[3], 1.0f));     // a denormal input reads as zero
    sceVu0MulVector(r, a, b);
    CHECK(same(r[3], 0.0f));
    sceVu0ScaleVector(r, a, 0.5f);
    CHECK(same(r[3], 0.0f));
}
#endif

int main()
{
    test_vectors();
    test_normalize();
    test_conversions();
    test_matrices();
    test_rotations();
    test_scene();
    test_clip();
#ifdef ROR_VU0_ROUND_TO_ZERO
    test_round_to_zero();
#endif
    sceVpu0Reset();
    printf("test_libvu0: %d checks, %d failed\n", g_checks, g_fails);
    return g_fails ? 1 : 0;
}
