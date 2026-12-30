#include "i3dvu.h"
#include "mw/i3ditem.h"
#include "dog/dogmotionblend.h"
#include "sdk/libdma.h"
#include "sdk/libgraph.h"
#include <math.h>
#ifdef __ARM_NEON
#include <arm_neon.h>
#endif
#ifndef __arm__
#include <xmmintrin.h>     // the unit's rounding mode only
#endif
#include <string.h>

// Match the bridge's VU registers. Each FMAC product and sum is truncated
// separately. A double holds a full product without depending on the host's
// rounding mode or on whether it supports fused multiply-add.
union I3dFloat {
    float value;
    unsigned int bits;
};

static float vuInput(float value)
{
    I3dFloat x;
    x.value = value;
    unsigned int exponent = x.bits & 0x7F800000u;
    if (!exponent)
        x.bits &= 0x80000000u;
    if (exponent == 0x7F800000u)
        x.bits = (x.bits & 0x80000000u) | 0x7F7FFFFFu;
    return x.value;
}

static float vuRound(double value)
{
    I3dFloat x;
    x.value = (float)value;
    if (fabs((double)x.value) > fabs(value))
        --x.bits;
    if ((x.bits & 0x7F800000u) == 0)
        x.bits &= 0x80000000u;
    return x.value;
}

static float vuMul(float a, float b)
{
    return vuRound((double)vuInput(a) * vuInput(b));
}

static float vuAdd(float a, float b)
{
    a = vuInput(a);
    b = vuInput(b);
    double sum = (double)a + b;
    // A tiny opposite-sign operand can disappear even in double precision.
    if ((sum == a && b != 0 && (a < 0) != (b < 0)) ||
        (sum == b && a != 0 && (a < 0) != (b < 0))) {
        I3dFloat x;
        x.value = (float)sum;
        --x.bits;
        return vuInput(x.value);
    }
    return vuRound(sum);
}

static float vuDot(const I3dMatrix matrix, const I3dVector vector, int lane)
{
    float sum = vuMul(matrix[0][lane], vector[0]);
    for (int row = 1; row < 4; ++row)
        sum = vuAdd(sum, vuMul(matrix[row][lane], vector[row]));
    return sum;
}

// The host's unit as the PS2's: it truncates, and denormals are zero. An
// overflow gives the greatest number, so only what comes from memory can be
// infinite. What runs in it is a function of its own, so that no operation
// moves out.
struct VuFloatMode {
#ifdef __arm__
    unsigned int old;
    VuFloatMode() : old(__builtin_arm_get_fpscr()) { __builtin_arm_set_fpscr((old & ~0x02C00000u) | 0x01C00000u); }
    ~VuFloatMode() { __builtin_arm_set_fpscr(old); }
#else
    unsigned int old;
    VuFloatMode() : old(_mm_getcsr()) { _mm_setcsr(0xFFC0); }
    ~VuFloatMode() { _mm_setcsr(old); }
#endif
};

static inline float vuFinite(float value)
{
    I3dFloat x;
    x.value = value;
    if ((x.bits & 0x7F800000u) == 0x7F800000u)
        x.bits = (x.bits & 0x80000000u) | 0x7F7FFFFFu;
    return x.value;
}

// The same of so many vectors at once. As whole numbers: to look at one float after
// the other takes each out of the ARM's float unit and back, longer than the sums do.
static inline void vuFiniteVectors(I3dVector *out, const I3dVector *in, unsigned int count)
{
#ifdef __ARM_NEON
    const uint32x4_t infinite = vdupq_n_u32(0x7F800000u), sign = vdupq_n_u32(0x80000000u);
    const uint32x4_t greatest = vdupq_n_u32(0x7F7FFFFFu);
    for (unsigned int i = 0; i < count; ++i) {
        const uint32x4_t x = vreinterpretq_u32_f32(vld1q_f32(in[i]));
        const uint32x4_t over = vceqq_u32(vandq_u32(x, infinite), infinite);
        vst1q_f32(out[i], vreinterpretq_f32_u32(vbslq_u32(over, vbslq_u32(sign, x, greatest), x)));
    }
#else
    for (unsigned int i = 0; i < count; ++i)
        for (int lane = 0; lane < 4; ++lane)
            out[i][lane] = vuFinite(in[i][lane]);
#endif
}

// vuMul and vuAdd in VuFloatMode, where the unit itself does what they do by hand.
static inline float mulInMode(float a, float b) { return vuFinite(a) * vuFinite(b); }
static inline float addInMode(float a, float b) { return vuFinite(a) + vuFinite(b); }

// In VuFloatMode. The sums are in the unit's order.
static __attribute__((noinline)) void productInMode(I3dMatrix out, const I3dMatrix first, const I3dMatrix second)
{
    I3dMatrix a, b, result;
    vuFiniteVectors(a, first, 4);
    vuFiniteVectors(b, second, 4);
    for (int row = 0; row < 4; ++row) {
        float x = b[row][0], y = b[row][1], z = b[row][2], w = b[row][3];
        for (int lane = 0; lane < 4; ++lane)
            result[row][lane] = a[0][lane] * x + a[1][lane] * y + a[2][lane] * z + a[3][lane] * w;
    }
    memcpy(out, result, sizeof result);
}

static __attribute__((noinline)) void transformInMode(I3dVector out, const I3dMatrix matrix, const I3dVector vector)
{
    float x = vuFinite(vector[0]), y = vuFinite(vector[1]), z = vuFinite(vector[2]), w = vuFinite(vector[3]);
    I3dVector result;
    for (int lane = 0; lane < 4; ++lane)
        result[lane] = vuFinite(matrix[0][lane]) * x + vuFinite(matrix[1][lane]) * y
                     + vuFinite(matrix[2][lane]) * z + vuFinite(matrix[3][lane]) * w;
    memcpy(out, result, sizeof result);
}

// One lane of a box's eight corners, from a product (so nothing infinite): the
// centre and then the third, second and first axis, added where the corner's
// bit is set.
static inline void boxCorners(float out[8], const I3dMatrix box, int lane)
{
    float x = box[0][lane], y = box[1][lane], z = box[2][lane], center = box[3][lane];
    float back = center - z, front = center + z;
    float sums[4] = {back - y, back + y, front - y, front + y};
    for (int i = 0; i < 4; ++i) {
        out[2 * i] = sums[i] - x;
        out[2 * i + 1] = sums[i] + x;
    }
}

static unsigned int vuProduct(void *out, const void *first, const void *second)
{
    VuFloatMode mode;
    productInMode(*(I3dMatrix *)out, *(const I3dMatrix *)first, *(const I3dMatrix *)second);
    return 0;
}

// The two VU programs transform the box, then test opposite corners
// against the six homogeneous clip planes. Keep their FMAC order.
static __attribute__((noinline)) unsigned int clipInMode(const I3dMatrix projection, const I3dMatrix box, bool all)
{
    I3dMatrix transformed;
    float corners[4][8];
    productInMode(transformed, projection, box);
    for (int lane = 0; lane < 4; ++lane)
        boxCorners(corners[lane], transformed, lane);
    unsigned int planes = all ? 0x3F : 0;
    for (int corner = 0; corner < 8; ++corner) {
        unsigned int flags = 0;
        float limit = fabsf(corners[3][corner]);
        for (int axis = 0; axis < 3; ++axis) {
            if (corners[axis][corner] > limit)
                flags |= 1u << (axis * 2);
            if (corners[axis][corner] < -limit)
                flags |= 2u << (axis * 2);
        }
        if (all)
            planes &= flags;
        else
            planes |= flags;
    }
    return planes;
}

static unsigned int clipBox(const I3dMatrix projection, const I3dMatrix box, bool all)
{
    VuFloatMode mode;
    return clipInMode(projection, box, all);
}

static unsigned int classifyBox(void *, const void *first, const void *second)
{
    const I3dViewState &view = *(const I3dViewState *)first;
    const I3dMatrix &box = *(const I3dMatrix *)second;
    if (clipBox(view.m_viewProjMatrix, box, true))
        return 0;
    return clipBox(view.m_fullClipMatrix, box, false) ? 2 : 1;
}

static const I3dKernel classify268B0(0x002268B0, I3dKernel::Integer, 0,
                                     sizeof(I3dViewState), sizeof(I3dMatrix), classifyBox);

int i3dViewStateClassifyBox(I3dViewState *theView, I3dMatrix theMatrix)
{
    return classify268B0.run(0, theView, theMatrix);
}
static unsigned int viewDepth(void *, const void *first, const void *second)
{
    const I3dViewState &view = *(const I3dViewState *)first;
    const I3dVector &position = *(const I3dVector *)second;
    I3dFloat result;
    result.value = vuAdd(0.0f, vuDot(view.m_depthPlaneMatrix, position, 2));
    return result.bits;
}

static const I3dKernel depth26C18(0x00226C18, I3dKernel::Float, 0,
                                  sizeof(I3dViewState), sizeof(I3dVector), viewDepth);

float i3dViewStateComputeDepth(const I3dViewState *theView, const I3dVector thePosition)
{
    I3dFloat result;
    result.bits = depth26C18.run(0, theView, thePosition);
    return result.value;
}

static float vuReciprocal(float value)
{
    I3dFloat x;
    x.value = vuInput(value);
    if (x.value == 0.0f) {
        x.bits |= 0x7F7FFFFFu;
        return x.value;
    }
    return vuRound(1.0 / x.value);
}

static void vuCross(I3dVector out, const I3dVector a, const I3dVector b)
{
    for (int lane = 0; lane < 3; ++lane) {
        int y = (lane + 1) % 3;
        int z = (lane + 2) % 3;
        out[lane] = vuAdd(vuMul(a[y], b[z]), -vuMul(b[y], a[z]));
    }
}

static inline __attribute__((always_inline)) void crossInMode(I3dVector out, const I3dVector a, const I3dVector b)
{
    out[0] = a[1] * b[2] - b[1] * a[2];
    out[1] = a[2] * b[0] - b[2] * a[0];
    out[2] = a[0] * b[1] - b[0] * a[1];
}

static __attribute__((noinline)) void inverseInMode(I3dMatrix out, const I3dMatrix matrix)
{
    I3dMatrix in, cofactors, result;
    vuFiniteVectors(in, matrix, 4);
    crossInMode(cofactors[2], in[0], in[1]);
    crossInMode(cofactors[0], in[1], in[2]);
    crossInMode(cofactors[1], in[2], in[0]);
    float determinant = cofactors[2][0] * in[2][0] + cofactors[2][1] * in[2][1] + cofactors[2][2] * in[2][2];
    float scale = 0.0f + vuReciprocal(determinant);
    for (int row = 0; row < 3; ++row) {
        for (int lane = 0; lane < 3; ++lane)
            result[row][lane] = scale * cofactors[lane][row];
        result[row][3] = 0.0f;
    }
    for (int lane = 0; lane < 3; ++lane) {
        float sum = result[0][lane] * (0.0f - in[3][0]);
        for (int row = 1; row < 3; ++row)
            sum += result[row][lane] * (0.0f - in[3][row]);
        result[3][lane] = sum;
    }
    result[3][3] = 1.0f;
    memcpy(out, result, sizeof result);
}

static unsigned int inverseAffine(void *out, const void *first, const void *)
{
    VuFloatMode mode;
    inverseInMode(*(I3dMatrix *)out, *(const I3dMatrix *)first);
    return 0;
}

static const I3dKernel inverse36BD8(0x00236BD8, I3dKernel::Memory, sizeof(I3dMatrix),
                                    sizeof(I3dMatrix), 0, inverseAffine);

void i3dInvertAffineMatrix(I3dMatrix theOut, const I3dMatrix theIn)
{
    inverse36BD8.run(theOut, theIn, 0);
}

static const I3dKernel product36D30(0x00236D30, I3dKernel::Memory, sizeof(I3dMatrix),
                                    sizeof(I3dMatrix), sizeof(I3dMatrix), vuProduct);

int i3dMultiplyMatrix(I3dMatrix theOut, I3dMatrix theLeft, I3dMatrix theRight)
{
    return product36D30.run(theOut, theLeft, theRight);
}

struct BoundsGroup {
    unsigned int reserved;
    const I3dMatrix *boxes;
    unsigned short flags[3];
    unsigned short count;
};

struct BoundsIndices {
    const unsigned short *indices;
};

static __attribute__((noinline)) void growBoundsInMode(I3dVector minimum, I3dVector maximum, const I3dMatrix bone,
                                                       const I3dMatrix local, bool start)
{
    I3dMatrix box;
    productInMode(box, bone, local);
    if (start) {
        memcpy(minimum, box[3], sizeof(I3dVector));
        memcpy(maximum, box[3], sizeof(I3dVector));
    }
    for (int lane = 0; lane < 3; ++lane) {
        float corners[8];
        boxCorners(corners, box, lane);
        for (int corner = 0; corner < 8; ++corner) {
            if (corners[corner] < minimum[lane])
                minimum[lane] = corners[corner];
            if (corners[corner] > maximum[lane])
                maximum[lane] = corners[corner];
        }
    }
}

static unsigned int indexedBounds(const unsigned int *args)
{
    const I3dViewState &view = *(const I3dViewState *)i3dAddress(args[0]);
    const BoundsIndices &map = *(const BoundsIndices *)i3dAddress(args[1]);
    const BoundsGroup &group = *(const BoundsGroup *)i3dAddress(args[2]);
    const I3dMatrix &world = *(const I3dMatrix *)i3dAddress(args[3]);
    const I3dMatrix *bones = (const I3dMatrix *)i3dAddress(args[4]);
    I3dVector minimum, maximum;
    {
        VuFloatMode mode;
        for (int item = 0; item < group.count; ++item)
            growBoundsInMode(minimum, maximum, bones[map.indices[item]], group.boxes[item], item == 0);
    }
    I3dMatrix result;
    I3dVector center;
    for (int axis = 0; axis < 3; ++axis) {
        float half = vuMul(vuAdd(maximum[axis], -minimum[axis]), 0.5f);
        center[axis] = vuMul(vuAdd(maximum[axis], minimum[axis]), 0.5f);
        for (int lane = 0; lane < 4; ++lane)
            result[axis][lane] = vuMul(world[axis][lane], half);
    }
    center[3] = 1.0f;
    for (int lane = 0; lane < 4; ++lane)
        result[3][lane] = vuDot(world, center, lane);
    return classifyBox(0, &view, &result);
}

static void testBounds(unsigned int test);
static const I3dWideKernel bounds26920(0x00226920, indexedBounds, 0, testBounds);

static void testBounds(unsigned int test)
{
    I3dViewState view = {};
    I3dMatrix bones[4], boxes[4], world;
    unsigned short indices[4] = {2, 3, 0, 1};
    BoundsIndices map = {indices};
    BoundsGroup group = {0, boxes, {0, 0, 0}, (unsigned short)(1 + test % 4)};
    unsigned int seed = test + 1;
    I3dMatrix *matrices[] = {bones, bones+1, bones+2, bones+3, boxes, boxes+1, boxes+2,
                             boxes+3, &world, &view.m_fullClipMatrix, &view.m_viewProjMatrix};
    for (int i = 0; i < 11; ++i)
        for (int row = 0; row < 4; ++row)
            for (int lane = 0; lane < 4; ++lane) {
                seed = 1664525u * seed + 1013904223u;
                (*matrices[i])[row][lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
            }
    unsigned int args[8] = {(unsigned int)&view, (unsigned int)&map, (unsigned int)&group,
                            (unsigned int)&world, (unsigned int)bones, 0, 0, 0};
    bounds26920.run(args);
}

// The quantized animation tables follow the common I3mRoot prefix.
struct QuantizedRoot {
    I3mRoot root;
    unsigned int reserved;
    I3dVector translationScale, translationBase, scaleScale, scaleBase;
};

struct PackedVector {
    short lanes[4];
};

static void decodeKey(I3dVector out, const QuantizedRoot &root, unsigned short index,
                      bool packed, const I3dVector scale, const I3dVector base)
{
    if (!packed) {
        const I3dVector *table = (const I3dVector *)i3dAddress(root.root.m_vectorTable);
        memcpy(out, table[index], sizeof(I3dVector));
        return;
    }
    const PackedVector *table = (const PackedVector *)i3dAddress(root.root.m_packedTable);
    for (int lane = 0; lane < 4; ++lane) {
        float value = table[index].lanes[lane] * (1.0f / 32768.0f);
        out[lane] = scale ? vuAdd(vuAdd(base[lane], 0.0f), vuMul(value, scale[lane])) : value;
    }
}

static void keyOutputs(const unsigned int *args, I3dWrites &writes)
{
    writes.add(i3dAddress(args[0]), 6 * sizeof(I3dVector));
}

static unsigned int decodePair(const unsigned int *args)
{
    I3dVector (*out)[3] = (I3dVector (*)[3])i3dAddress(args[0]);
    const unsigned short *key = (const unsigned short *)i3dAddress(args[1]);
    const QuantizedRoot &root = *(const QuantizedRoot *)i3dAddress(args[2]);
    unsigned int flags = root.root.m_encodingMask;
    for (int i = 0; i < 2; ++i, key += root.root.m_keyStride) {
        decodeKey(out[i][0], root, key[2], flags & 8, root.translationScale, root.translationBase);
        decodeKey(out[i][1], root, key[3], flags & 1, 0, 0);
        if (flags & 2) {
            for (int lane = 0; lane < 4; ++lane)
                out[i][2][lane] = 1.0f;
        } else {
            decodeKey(out[i][2], root, key[4], flags & 16, root.scaleScale, root.scaleBase);
        }
    }
    return 0;
}

static void testKeys(unsigned int test);
static const I3dWideKernel keys2F9D8(0x0022F9D8, decodePair, keyOutputs, testKeys);

void i3dDecodeKeyframePair(I3dVector (*out)[3], const unsigned short *key, const I3mRoot *root)
{
    unsigned int args[8] = {(unsigned int)out, (unsigned int)key, (unsigned int)root, 0, 0, 0, 0, 0};
    keys2F9D8.run(args);
}

static void testKeys(unsigned int test)
{
    QuantizedRoot root = {};
    I3dVector table[8], out[2][3];
    PackedVector packed[8];
    unsigned short key[10] = {0, 0, 1, 3, 5, 0, 0, 2, 4, 6};
    root.root.m_encodingMask = test & 31;
    root.root.m_keyStride = 5;
    root.root.m_vectorTable = (unsigned int)table;
    root.root.m_packedTable = (unsigned int)packed;
    unsigned int seed = test + 1;
    for (int i = 0; i < 8; ++i)
        for (int lane = 0; lane < 4; ++lane) {
            seed = seed * 1664525u + 1013904223u;
            packed[i].lanes[lane] = (short)seed;
            table[i][lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
        }
    memcpy(root.translationScale, table[0], sizeof(I3dVector));
    memcpy(root.translationBase, table[1], sizeof(I3dVector));
    memcpy(root.scaleScale, table[2], sizeof(I3dVector));
    memcpy(root.scaleBase, table[3], sizeof(I3dVector));
    memset(out, 0, sizeof out);
    i3dDecodeKeyframePair(out, key, &root.root);
}

static void modelOutputs(const unsigned int *args, I3dWrites &writes)
{
    const I3rRoot &root = *(const I3rRoot *)i3dAddress(args[0]);
    writes.add(i3dAddress(args[1]), I3D_U24(root.m_itemLists[3].m_typeAndCount) * sizeof(I3dMatrix));
}

static unsigned int modelMatrices(const unsigned int *args)
{
    const I3rRoot &root = *(const I3rRoot *)i3dAddress(args[0]);
    const I3rItemData &nodes = root.m_itemLists[3];
    I3dMatrix *model = (I3dMatrix *)i3dAddress(args[1]);
    const I3dMatrix *local = (const I3dMatrix *)i3dAddress(args[2]);
    for (unsigned int i = 0; i < I3D_U24(nodes.m_typeAndCount); ++i) {
        const short *parent = (const short *)i3dAddress(nodes.m_entries[i].m_unk0);
        if (*parent < 0)
            memcpy(model[i], local[i], sizeof(I3dMatrix));
        else
            vuProduct(model[i], model[*parent], local[i]);
    }
    return 0;
}

static void testModel(unsigned int test);
static const I3dWideKernel model1A760(0x0021A760, modelMatrices, modelOutputs, testModel);

extern "C" void i3rRootComposeModelMatrices(void *root, const void *model, const void *local)
{
    unsigned int args[8] = {(unsigned int)root, (unsigned int)model, (unsigned int)local, 0, 0, 0, 0, 0};
    model1A760.run(args);
}

static void testModel(unsigned int test)
{
    I3rRoot root = {};
    I3rItemData lists[4] = {};
    I3rItemEntry entries[8] = {};
    short parents[8];
    I3dMatrix model[8], local[8];
    root.m_itemLists = lists;
    lists[3].m_typeAndCount = (test % 9) | 0xA0000000u;
    lists[3].m_entries = entries;
    unsigned int seed = test + 1;
    for (int i = 0; i < 8; ++i) {
        seed = seed * 1664525u + 1013904223u;
        parents[i] = (int)(seed % (i + 1)) - 1;
        entries[i].m_unk0 = (int)&parents[i];
        for (int row = 0; row < 4; ++row)
            for (int lane = 0; lane < 4; ++lane) {
                seed = seed * 1664525u + 1013904223u;
                local[i][row][lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
            }
    }
    memset(model, 0, sizeof model);
    i3rRootComposeModelMatrices(&root, test & 1 ? local : model, local);
}

static unsigned int crossTest(const unsigned int *args)
{
    const I3dVector &a = *(const I3dVector *)i3dAddress(args[0]);
    const I3dVector &b = *(const I3dVector *)i3dAddress(args[1]);
    const I3dVector &extent = *(const I3dVector *)i3dAddress(args[2]);
    I3dVector cross;
    vuCross(cross, b, a);
    for (int lane = 0; lane < 3; ++lane) {
        int y = (lane + 1) % 3;
        int z = (lane + 2) % 3;
        float bound = vuAdd(vuMul(extent[y], fabsf(b[z])), vuMul(extent[z], fabsf(b[y])));
        I3dFloat difference;
        difference.value = vuAdd(bound, -fabsf(cross[lane]));
        if (difference.bits & 0x80000000u)
            return 0;
    }
    return (unsigned int)-2;
}

static void testCross(unsigned int test);
static const I3dWideKernel cross34AE8(0x00234AE8, crossTest, 0, testCross);

int i3dTestBoxEdgeCrossAxes(const float *a, const float *b, const float *extent)
{
    unsigned int args[8] = {(unsigned int)a, (unsigned int)b, (unsigned int)extent, 0, 0, 0, 0, 0};
    return cross34AE8.run(args);
}

static void collisionInputs(unsigned int test, I3dVector a, I3dVector b, I3dVector extent)
{
    unsigned int seed = test + 1;
    for (int lane = 0; lane < 4; ++lane) {
        seed = seed * 1664525u + 1013904223u;
        a[lane] = (int)(seed >> 16) / 16384.0f - 2.0f;
        seed = seed * 1664525u + 1013904223u;
        b[lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
        seed = seed * 1664525u + 1013904223u;
        extent[lane] = (seed >> 16) / 65536.0f;
    }
}

static void testCross(unsigned int test)
{
    I3dVector a, b, extent;
    collisionInputs(test, a, b, extent);
    i3dTestBoxEdgeCrossAxes(a, b, extent);
}

static unsigned int directionTest(const unsigned int *args)
{
    const I3dVector &a = *(const I3dVector *)i3dAddress(args[0]);
    const I3dVector &b = *(const I3dVector *)i3dAddress(args[1]);
    const I3dVector &extent = *(const I3dVector *)i3dAddress(args[2]);
    for (int lane = 0; lane < 3; ++lane)
        if (extent[lane] < fabsf(a[lane]) && vuMul(a[lane], b[lane]) >= 0.0f)
            return 0;
    return crossTest(args);
}

static void testDirection(unsigned int test);
static const I3dWideKernel direction34B38(0x00234B38, directionTest, 0, testDirection);

int i3dTestBoxDirectionAxes(const float *a, const float *b, const float *extent)
{
    unsigned int args[8] = {(unsigned int)a, (unsigned int)b, (unsigned int)extent, 0, 0, 0, 0, 0};
    return direction34B38.run(args);
}

static void testDirection(unsigned int test)
{
    I3dVector a, b, extent;
    collisionInputs(test, a, b, extent);
    i3dTestBoxDirectionAxes(a, b, extent);
}

static const I3dKernel inverse37678(0x00237678, I3dKernel::Memory, sizeof(I3dMatrix),
                                    sizeof(I3dMatrix), 0, inverseAffine);

void i3dVuInvertAffineMatrix(I3dMatrix theOut, const I3dMatrix theIn)
{
    inverse37678.run(theOut, theIn, 0);
}

static unsigned int normalizeVector(void *out, const void *first, const void *)
{
    const I3dVector &in = *(const I3dVector *)first;
    float square = vuAdd(vuMul(in[0], in[0]), vuMul(in[1], in[1]));
    square = vuAdd(square, vuMul(in[2], in[2]));
    float scale = vuReciprocal(vuRound(sqrt((double)square)));
    I3dVector result;
    for (int lane = 0; lane < 3; ++lane)
        result[lane] = vuMul(in[lane], scale);
    result[3] = 0.0f;
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel normalize375D8(0x002375D8, I3dKernel::Memory, sizeof(I3dVector),
                                      sizeof(I3dVector), 0, normalizeVector);

void i3dVuNormalizeVector(I3dVector theOut, const I3dVector theIn)
{
    normalize375D8.run(theOut, theIn, 0);
}

// The draft in mw/i3d.cpp already supplies the direct call.
static const I3dKernel normalize36B38(0x00236B38, I3dKernel::Memory, sizeof(I3dVector),
                                      sizeof(I3dVector), 0, normalizeVector);

static const I3dKernel product377D0(0x002377D0, I3dKernel::Memory, sizeof(I3dMatrix),
                                    sizeof(I3dMatrix), sizeof(I3dMatrix), vuProduct);

void i3dVuMultiplyMatrix(I3dMatrix theOut, I3dMatrix theLeft, I3dMatrix theRight)
{
    product377D0.run(theOut, theLeft, theRight);
}

static unsigned int identity(void *out, const void *, const void *)
{
    static const I3dMatrix unit = {
        {1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}
    };
    memcpy(out, unit, sizeof unit);
    return 0;
}

static const I3dKernel identity37340(0x00237340, I3dKernel::Memory, sizeof(I3dMatrix), 0, 0, identity);

void i3dVuIdentityMatrix(I3dMatrix theMatrix)
{
    identity37340.run(theMatrix, 0, 0);
}

static void matrixOutputs(const unsigned int *args, I3dWrites &writes)
{
    writes.add(i3dAddress(args[0]), args[5] * sizeof(I3dMatrix));
    writes.add(i3dAddress(args[1]), args[5] * sizeof(I3dMatrix));
}

static unsigned int indexedMatrices(const unsigned int *args)
{
    I3dMatrix *model = (I3dMatrix *)i3dAddress(args[0]);
    I3dMatrix *normal = (I3dMatrix *)i3dAddress(args[1]);
    const I3dMatrix *bones = (const I3dMatrix *)i3dAddress(args[2]);
    const I3dMatrix *bind = (const I3dMatrix *)i3dAddress(args[3]);
    const unsigned short *indices = (const unsigned short *)i3dAddress(args[4]);
    for (unsigned int i = 0; i < args[5]; ++i) {
        vuProduct(model[i], bones[indices[i]], bind[i]);
        for (int row = 0; row < 3; ++row) {
            normalizeVector(normal[i][row], model[i][row], 0);
            normal[i][row][3] = bind[i][row][3];
        }
    }
    return 0;
}

static void testMatrices(unsigned int test);
static const I3dWideKernel matrices25EC8(0x00225EC8, indexedMatrices, matrixOutputs, testMatrices);

static void testMatrices(unsigned int test)
{
    I3dMatrix model[4] = {}, normal[4] = {}, bones[4], bind[4];
    unsigned short indices[4] = {2, 1, 3, 0};
    unsigned int seed = test + 1;
    for (int i = 0; i < 4; ++i)
        for (int row = 0; row < 4; ++row)
            for (int lane = 0; lane < 4; ++lane) {
                seed = seed * 1664525u + 1013904223u;
                bones[i][row][lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
                seed = seed * 1664525u + 1013904223u;
                bind[i][row][lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
            }
    unsigned int args[8] = {(unsigned int)model, (unsigned int)normal, (unsigned int)bones,
                            (unsigned int)bind, (unsigned int)indices, test % 5, 0, 0};
    matrices25EC8.run(args);
}

static void centerOutputs(const unsigned int *args, I3dWrites &writes)
{
    writes.add(i3dAddress(args[1]), sizeof(I3dVector));
}

static unsigned int centerOfVertices(const unsigned int *args)
{
    const I3dDmaBuffer &buffer = *(const I3dDmaBuffer *)i3dAddress(args[0]);
    const I3dVector *vertices = (const I3dVector *)i3dAddress(buffer.m_bufferAddr);
    I3dVector result = {0.0f, 0.0f, 0.0f, 1.0f};
    unsigned int count = buffer.m_vertexCount;
    for (unsigned int i = 0; i < count; ++i)
        for (int lane = 0; lane < 3; ++lane)
            result[lane] = vuAdd(result[lane], vertices[i][lane]);
    float scale = vuReciprocal(vuRound((double)count));
    for (int lane = 0; lane < 3; ++lane)
        result[lane] = vuMul(result[lane], scale);
    memcpy(i3dAddress(args[1]), result, sizeof result);
    return 0;
}

static void testCenter(unsigned int test);
static const I3dWideKernel center25FD8(0x00225FD8, centerOfVertices, centerOutputs, testCenter);

void i3dComputeVertexCenter(I3dDmaBuffer *buffer, I3dVector out)
{
    unsigned int args[8] = {(unsigned int)buffer, (unsigned int)out, 0, 0, 0, 0, 0, 0};
    center25FD8.run(args);
}

static void testCenter(unsigned int test)
{
    I3dDmaBuffer buffer = {};
    I3dVector vertices[32], out = {};
    buffer.m_bufferAddr = (unsigned int)vertices;
    buffer.m_vertexCount = 1 + test % 32;
    unsigned int seed = test + 1;
    for (unsigned int i = 0; i < buffer.m_vertexCount; ++i)
        for (int lane = 0; lane < 4; ++lane) {
            seed = 1664525u * seed + 1013904223u;
            vertices[i][lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
        }
    i3dComputeVertexCenter(&buffer, out);
}

static void singleKeyOutputs(const unsigned int *args, I3dWrites &writes)
{
    writes.add(i3dAddress(args[0]), 3 * sizeof(I3dVector));
}

static unsigned int singleKey(const unsigned int *args)
{
    I3dVector *out = (I3dVector *)i3dAddress(args[0]);
    const unsigned short *key = (const unsigned short *)i3dAddress(args[1]);
    const QuantizedRoot &root = *(const QuantizedRoot *)i3dAddress(args[2]);
    unsigned int flags = root.root.m_encodingMask;
    decodeKey(out[0], root, key[2], flags & 8, root.translationScale, root.translationBase);
    decodeKey(out[1], root, key[3], flags & 1, 0, 0);
    if (flags & 2) {
        for (int lane = 0; lane < 4; ++lane)
            out[2][lane] = 1.0f;
    } else {
        decodeKey(out[2], root, key[4], flags & 16, root.scaleScale, root.scaleBase);
    }
    return 0;
}

static void testSingle(unsigned int test);
static const I3dWideKernel single2F8D0(0x0022F8D0, singleKey, singleKeyOutputs, testSingle);

void i3dDecodeSingleKeyframe(I3dVector (*out)[3], const unsigned short *key, const I3mRoot *root)
{
    unsigned int args[8] = {(unsigned int)out, (unsigned int)key, (unsigned int)root, 0, 0, 0, 0, 0};
    single2F8D0.run(args);
}

static void testSingle(unsigned int test)
{
    QuantizedRoot root = {};
    I3dVector table[4], out[3] = {};
    PackedVector packed[4];
    unsigned short key[5] = {0, 0, 1, 2, 3};
    root.root.m_encodingMask = test & 31;
    root.root.m_vectorTable = (unsigned int)table;
    root.root.m_packedTable = (unsigned int)packed;
    unsigned int seed = test + 1;
    for (int i = 0; i < 4; ++i)
        for (int lane = 0; lane < 4; ++lane) {
            seed = seed * 1664525u + 1013904223u;
            packed[i].lanes[lane] = (short)seed;
            table[i][lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
        }
    memcpy(root.translationScale, table[0], sizeof(I3dVector));
    memcpy(root.translationBase, table[1], sizeof(I3dVector));
    memcpy(root.scaleScale, table[2], sizeof(I3dVector));
    memcpy(root.scaleBase, table[3], sizeof(I3dVector));
    i3dDecodeSingleKeyframe(&out, key, &root.root);
}

static unsigned int transformVector(void *out, const void *first, const void *second)
{
    const I3dMatrix &matrix = *(const I3dMatrix *)first;
    const I3dVector &vector = *(const I3dVector *)second;
    VuFloatMode mode;
    transformInMode(*(I3dVector *)out, matrix, vector);
    return 0;
}

// Direct calls already have a draft in mw/i3d.cpp.
static const I3dKernel transform36A08(0x00236A08, I3dKernel::Memory, sizeof(I3dVector),
                                       sizeof(I3dMatrix), sizeof(I3dVector), transformVector);

static const I3dKernel transform373A8(0x002373A8, I3dKernel::Memory, sizeof(I3dVector),
                                       sizeof(I3dMatrix), sizeof(I3dVector), transformVector);

void i3dVuTransformVector(I3dVector out, const I3dMatrix matrix, const I3dVector in)
{
    transform373A8.run(out, matrix, in);
}

static unsigned int translateMatrix(void *out, const void *first, const void *second)
{
    const I3dMatrix &matrix = *(const I3dMatrix *)first;
    const I3dVector &delta = *(const I3dVector *)second;
    I3dMatrix result;
    memcpy(result, matrix, sizeof result);
    for (int i = 0; i < 3; ++i)
        result[3][i] = vuAdd(matrix[3][i], delta[i]);
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel translate37640(0x00237640, I3dKernel::Memory, sizeof(I3dMatrix),
                                       sizeof(I3dMatrix), sizeof(I3dVector), translateMatrix);

void i3dVuTranslateMatrix(I3dMatrix out, const I3dMatrix matrix, const I3dVector delta)
{
    translate37640.run(out, matrix, delta);
}

static unsigned int scaleAxes(void *out, const void *first, const void *second)
{
    const I3dMatrix &matrix = *(const I3dMatrix *)first;
    const I3dVector &scale = *(const I3dVector *)second;
    I3dMatrix result;
    for (int row = 0; row < 3; ++row)
        for (int lane = 0; lane < 4; ++lane)
            result[row][lane] = vuMul(matrix[row][lane], scale[row]);
    memcpy(result[3], matrix[3], sizeof(I3dVector));
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel scale37A78(0x00237A78, I3dKernel::Memory, sizeof(I3dMatrix),
                                   sizeof(I3dMatrix), sizeof(I3dVector), scaleAxes);

void i3dVuScaleMatrixAxes(I3dMatrix out, I3dMatrix matrix, const I3dVector scale)
{
    scale37A78.run(out, matrix, scale);
}

static unsigned int scaleAll(void *out, const void *first, const void *second)
{
    const I3dMatrix &matrix = *(const I3dMatrix *)first;
    const I3dVector &scale = *(const I3dVector *)second;
    I3dMatrix result;
    scaleAxes(result, first, second);
    for (int lane = 0; lane < 4; ++lane)
        result[3][lane] = vuMul(matrix[3][lane], scale[3]);
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel scale37A40(0x00237A40, I3dKernel::Memory, sizeof(I3dMatrix),
                                   sizeof(I3dMatrix), sizeof(I3dVector), scaleAll);

void i3dVuScaleMatrixAll(I3dMatrix out, I3dMatrix matrix, const I3dVector scale)
{
    scale37A40.run(out, matrix, scale);
}

static unsigned int subtractVector(void *out, const void *first, const void *second)
{
    const I3dVector &a = *(const I3dVector *)first;
    const I3dVector &b = *(const I3dVector *)second;
    I3dVector result;
    for (int lane = 0; lane < 4; ++lane)
        result[lane] = vuAdd(a[lane], -b[lane]);
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel subtract37408(0x00237408, I3dKernel::Memory, sizeof(I3dVector),
                                      sizeof(I3dVector), sizeof(I3dVector), subtractVector);

void i3dVuSubtractVector(I3dVector out, const I3dVector a, const I3dVector b)
{
    subtract37408.run(out, a, b);
}

static unsigned int crossVector(void *out, const void *first, const void *second)
{
    I3dVector result;
    vuCross(result, *(const I3dVector *)first, *(const I3dVector *)second);
    result[3] = 0.0f;
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel cross37560(0x00237560, I3dKernel::Memory, sizeof(I3dVector),
                                   sizeof(I3dVector), sizeof(I3dVector), crossVector);

void i3dVuCrossVector(I3dVector out, const I3dVector a, const I3dVector b)
{
    cross37560.run(out, a, b);
}

static unsigned int dot3(void *, const void *first, const void *second)
{
    const I3dVector &a = *(const I3dVector *)first;
    const I3dVector &b = *(const I3dVector *)second;
    I3dFloat result;
    result.value = vuAdd(vuAdd(vuMul(a[0], b[0]), vuMul(a[1], b[1])), vuMul(a[2], b[2]));
    return result.bits;
}

static const I3dKernel dot37580(0x00237580, I3dKernel::Float, 0, sizeof(I3dVector), sizeof(I3dVector), dot3);

float i3dVecDot(const I3dVector a, const I3dVector b)
{
    I3dFloat result;
    result.bits = dot37580.run(0, a, b);
    return result.value;
}

static unsigned int addVector(void *out, const void *first, const void *second)
{
    const I3dVector &a = *(const I3dVector *)first;
    const I3dVector &b = *(const I3dVector *)second;
    I3dVector result;
    for (int lane = 0; lane < 4; ++lane)
        result[lane] = vuAdd(a[lane], b[lane]);
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel add373D8(0x002373D8, I3dKernel::Memory, sizeof(I3dVector),
                                sizeof(I3dVector), sizeof(I3dVector), addVector);

void i3dVuAddVector(I3dVector out, const I3dVector a, const I3dVector b)
{
    add373D8.run(out, a, b);
}

static unsigned int negateVector(void *out, const void *first, const void *)
{
    const I3dVector &in = *(const I3dVector *)first;
    I3dVector result;
    for (int lane = 0; lane < 4; ++lane)
        result[lane] = vuAdd(0.0f, -in[lane]);
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel negate37468(0x00237468, I3dKernel::Memory, sizeof(I3dVector),
                                    sizeof(I3dVector), 0, negateVector);

void i3dVuNegateVector(I3dVector out, const I3dVector in)
{
    negate37468.run(out, in, 0);
}

static void scaleOutputs(const unsigned int *args, I3dWrites &writes)
{
    writes.add(i3dAddress(args[0]), sizeof(I3dVector));
}

static unsigned int scaleVector(const unsigned int *args)
{
    const I3dVector &in = *(const I3dVector *)i3dAddress(args[1]);
    I3dFloat factor;
    factor.bits = args[2];
    I3dVector result;
    for (int lane = 0; lane < 4; ++lane)
        result[lane] = vuMul(in[lane], factor.value);
    memcpy(i3dAddress(args[0]), result, sizeof result);
    return 0;
}

static void testScale(unsigned int test);
static const I3dWideKernel scale37360(0x00237360, scaleVector, scaleOutputs, testScale, 2);

void i3dVuScaleVector(I3dVector out, const I3dVector in, float factor)
{
    I3dFloat value;
    value.value = factor;
    unsigned int args[8] = {(unsigned int)out, (unsigned int)in, value.bits, 0, 0, 0, 0, 0};
    scale37360.run(args);
}

static void testScale(unsigned int test)
{
    I3dVector in, out = {};
    unsigned int seed = test + 1;
    for (int lane = 0; lane < 4; ++lane) {
        seed = 1664525u * seed + 1013904223u;
        in[lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
    }
    i3dVuScaleVector(test & 1 ? in : out, in, (int)(test % 65) - 32.0f);
}

static unsigned int transformRay(void *out, const void *first, const void *second)
{
    const I3dMatrix &matrix = *(const I3dMatrix *)first;
    const I3dVector *in = (const I3dVector *)second;
    I3dVector result[2];
    for (int row = 0; row < 2; ++row) {
        for (int lane = 0; lane < 3; ++lane) {
            float value = vuMul(matrix[0][lane], in[row][0]);
            for (int axis = 1; axis < 3; ++axis)
                value = vuAdd(value, vuMul(matrix[axis][lane], in[row][axis]));
            result[row][lane] = row ? value : vuAdd(value, matrix[3][lane]);
        }
        result[row][3] = in[row][3];
    }
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel ray312A0(0x002312A0, I3dKernel::Memory, 2 * sizeof(I3dVector),
                                 sizeof(I3dMatrix), 2 * sizeof(I3dVector), transformRay);

void i3dTransformRay(I3dVector *out, const I3dMatrix matrix, const float *ray)
{
    ray312A0.run(out, matrix, ray);
}

// Skinning. The program keeps its vertices in the scratchpad, and three of them
// in the unit's registers: a vertex's sum is read before the one two places
// back is written, so a vertex that comes again too soon loses an addition.
struct SkinPad {
    I3dVector positions[128], normals[128], skinnedPositions[128], skinnedNormals[128];
};

struct SkinInfluence {
    unsigned int offset;            // of the vertex, in bytes
    float weight;
};

struct SkinPart {
    const SkinInfluence *influences;
    unsigned short matrix;
    unsigned char count;            // with two more at the end that only fill the registers
};

// Whether a vertex comes again before its sum is written: one or two places later.
static inline bool skinComesAgain(const SkinInfluence *influence, int count)
{
    unsigned int before = ~0u, last = ~0u, again = 0;
    for (int i = 0; i < count; ++i) {
        unsigned int now = influence[i].offset / sizeof(I3dVector);
        again |= (now == last) | (now == before);
        before = last;
        last = now;
    }
    return again;
}

// In VuFloatMode. `finite`: nothing in the pad's two sources is infinite.
static __attribute__((noinline)) void skinPart(SkinPad *pad, const SkinPart &part, const I3dMatrix position,
                                               const I3dMatrix normal, bool finite)
{
    const SkinInfluence *influence = (const SkinInfluence *)i3dAddress((unsigned int)part.influences);
    struct Sum {
        float *position, *normal;
        I3dVector newPosition, newNormal;
    } sums[2];
    I3dMatrix p, n;
    int count = part.count - 2;

    vuFiniteVectors(p, position, 4);
    vuFiniteVectors(n, normal, 4);
    if (finite && !skinComesAgain(influence, count)) {
        // Each sum can go to its place at once.
        for (int i = 0; i < count; ++i, ++influence) {
            unsigned int vertex = influence->offset / sizeof(I3dVector);
            float weight = vuFinite(influence->weight);
            const float *in = pad->positions[vertex];
            float x = in[0] * weight, y = in[1] * weight, z = in[2] * weight, w = in[3] * weight;
            in = pad->normals[vertex];
            float nx = in[0] * weight, ny = in[1] * weight, nz = in[2] * weight;
            float *toPosition = pad->skinnedPositions[vertex], *toNormal = pad->skinnedNormals[vertex];
            for (int lane = 0; lane < 4; ++lane) {
                toPosition[lane] = p[0][lane] * x + p[1][lane] * y + p[2][lane] * z + p[3][lane] * w + toPosition[lane];
                toNormal[lane] = n[0][lane] * nx + n[1][lane] * ny + n[2][lane] * nz + toNormal[lane];
            }
        }
        return;
    }
    for (int i = 0; i < count; ++i, ++influence) {
        unsigned int vertex = influence->offset / sizeof(I3dVector);
        float weight = vuFinite(influence->weight);
        const float *in = pad->positions[vertex];
        float x = vuFinite(in[0]) * weight, y = vuFinite(in[1]) * weight;
        float z = vuFinite(in[2]) * weight, w = vuFinite(in[3]) * weight;
        in = pad->normals[vertex];
        float nx = vuFinite(in[0]) * weight, ny = vuFinite(in[1]) * weight, nz = vuFinite(in[2]) * weight;
        float *toPosition = pad->skinnedPositions[vertex], *toNormal = pad->skinnedNormals[vertex];
        I3dVector newPosition, newNormal;

        for (int lane = 0; lane < 4; ++lane) {
            newPosition[lane] = p[0][lane] * x + p[1][lane] * y + p[2][lane] * z + p[3][lane] * w + toPosition[lane];
            newNormal[lane] = n[0][lane] * nx + n[1][lane] * ny + n[2][lane] * nz + toNormal[lane];
        }
        Sum &sum = sums[i & 1];
        if (i >= 2) {
            memcpy(sum.position, sum.newPosition, sizeof(I3dVector));
            memcpy(sum.normal, sum.newNormal, sizeof(I3dVector));
        }
        sum.position = toPosition;
        sum.normal = toNormal;
        memcpy(sum.newPosition, newPosition, sizeof(I3dVector));
        memcpy(sum.newNormal, newNormal, sizeof(I3dVector));
    }
    for (int i = count < 2 ? 0 : count - 2; i < count; ++i) {
        memcpy(sums[i & 1].position, sums[i & 1].newPosition, sizeof(I3dVector));
        memcpy(sums[i & 1].normal, sums[i & 1].newNormal, sizeof(I3dVector));
    }
}

extern unsigned int i3dDmaBufferBindVertexScratch(I3dDmaBuffer *theBuffer, unsigned int theAddress);

static unsigned int skinAligned(unsigned int address)
{
    return (address + 0x7F) & ~0x7Fu;
}

static SkinPad *skinPad()
{
    return (SkinPad *)i3dAddress(0x70000000);
}

// Both functions take two buffers and where to put what they compute, unless
// it was computed before: then it goes back to where it was.
static void skinOutputs(const unsigned int *args, I3dWrites &writes)
{
    const I3dDmaBuffer *buffers[2];
    unsigned int out = skinAligned(args[2]);

    for (int i = 0; i < 2; ++i) {
        buffers[i] = (const I3dDmaBuffer *)i3dAddress(args[i]);
        writes.add(buffers[i], sizeof(I3dDmaBuffer));
    }
    unsigned int size = buffers[0]->m_vertexCount * sizeof(I3dVector);
    for (int i = 0; i < 2; ++i) {
        unsigned int start = buffers[i]->m_bufferAddr;
        if (buffers[i]->m_isDynamic == 0) {
            start = out;
            out += buffers[i]->m_vertexCount * sizeof(I3dVector);
        }
        writes.add(i3dAddress(start), size);
    }
    writes.add(skinPad(), sizeof(SkinPad));
}

static bool vuAllFinite(const I3dVector *in, unsigned int count)
{
#ifdef __ARM_NEON
    const uint32x4_t infinite = vdupq_n_u32(0x7F800000u);
    uint32x4_t over = vdupq_n_u32(0);
    for (unsigned int i = 0; i < count; ++i)
        over = vorrq_u32(over, vceqq_u32(vandq_u32(vreinterpretq_u32_f32(vld1q_f32(in[i])), infinite), infinite));
    return (vgetq_lane_u64(vreinterpretq_u64_u32(over), 0) | vgetq_lane_u64(vreinterpretq_u64_u32(over), 1)) == 0;
#else
    unsigned int over = 0;
    for (unsigned int i = 0; i < count; ++i)
        for (int lane = 0; lane < 4; ++lane) {
            I3dFloat x;
            x.value = in[i][lane];
            over |= (x.bits & 0x7F800000u) == 0x7F800000u;
        }
    return !over;
#endif
}

static SkinPad *skinBegin(const unsigned int *args, bool &finite)
{
    const I3dDmaBuffer &positions = *(const I3dDmaBuffer *)i3dAddress(args[0]);
    const I3dDmaBuffer &normals = *(const I3dDmaBuffer *)i3dAddress(args[1]);
    unsigned int size = positions.m_vertexCount * sizeof(I3dVector);
    SkinPad *pad = skinPad();

    memcpy(pad->positions, i3dAddress(positions.m_bufferAddr), size);
    memset(pad->skinnedPositions, 0, size);
    memcpy(pad->normals, i3dAddress(normals.m_bufferAddr), size);
    memset(pad->skinnedNormals, 0, size);
    finite = vuAllFinite(pad->positions, positions.m_vertexCount) && vuAllFinite(pad->normals, positions.m_vertexCount);
    return pad;
}

static unsigned int skinEnd(const unsigned int *args, const SkinPad *pad)
{
    I3dDmaBuffer *positions = (I3dDmaBuffer *)i3dAddress(args[0]);
    I3dDmaBuffer *normals = (I3dDmaBuffer *)i3dAddress(args[1]);
    unsigned int size = positions->m_vertexCount * sizeof(I3dVector);
    unsigned int end = i3dDmaBufferBindVertexScratch(normals, i3dDmaBufferBindVertexScratch(positions, skinAligned(args[2])));

    memcpy(i3dAddress(positions->m_bufferAddr), pad->skinnedPositions, size);
    memcpy(i3dAddress(normals->m_bufferAddr), pad->skinnedNormals, size);
    return skinAligned(end);
}

static unsigned int skinWithMatrices(const unsigned int *args)
{
    const I3rItemEntry *entry = (const I3rItemEntry *)i3dAddress(args[3]);
    unsigned int count = (args[4] - args[3]) / sizeof(I3rItemEntry);    // the end may be another object's address
    const I3dMatrix *positions = (const I3dMatrix *)i3dAddress(args[5]);
    const I3dMatrix *normals = (const I3dMatrix *)i3dAddress(args[6]);
    bool finite;
    SkinPad *pad = skinBegin(args, finite);
    {
        VuFloatMode mode;
        for (unsigned int i = 0; i < count; ++i) {
            const SkinPart &part = *(const SkinPart *)i3dAddress(entry[i].m_unk0);
            skinPart(pad, part, positions[part.matrix], normals[part.matrix], finite);
        }
    }
    return skinEnd(args, pad);
}

static void testSkin(unsigned int test);
static const I3dWideKernel skin25AF0(0x00225AF0, skinWithMatrices, skinOutputs, testSkin, -1,
                                       I3dWideKernel::Returns);

unsigned int i3dSkinWithMatrices(I3dDmaBuffer *positions, I3dDmaBuffer *normals, unsigned long long *out,
                           const I3rItemEntry *entry, const I3rItemEntry *end, void *positionMatrices,
                           void *normalMatrices)
{
    unsigned int args[8] = {(unsigned int)positions, (unsigned int)normals, (unsigned int)out, (unsigned int)entry,
                            (unsigned int)end, (unsigned int)positionMatrices, (unsigned int)normalMatrices, 0};
    return skin25AF0.run(args);
}

struct SkinTest {
    I3dVector out[80] __attribute__((aligned(128)));
    I3dVector sources[2][32];
    I3dMatrix matrices[2][3];
    SkinInfluence influences[2][40];
    SkinPart parts[2];
    I3rItemEntry entries[2];
    I3dDmaBuffer buffers[2];
    unsigned short indices[3];
};

// Not on the stack: the program takes the top four bits off its addresses.
static SkinTest skinData;

static SkinTest &skinTest(unsigned int test)
{
    SkinTest &data = skinData;
    unsigned int seed = test + 1;
    memset(&data, 0, sizeof data);
    float *numbers = data.sources[0][0];
    for (int i = 0; i < 2 * 32 * 4 + 2 * 3 * 16; ++i) {
        float *to = i < 2 * 32 * 4 ? numbers + i : data.matrices[0][0][0] + (i - 2 * 32 * 4);
        seed = seed * 1664525u + 1013904223u;
        *to = (int)(seed >> 16) / 16384.0f - 2.0f;
        I3dFloat special;
        special.bits = seed;
        if (test % 8 == 7 && i % 16 == 3)
            *to = special.value;    // any number at all, infinities and denormals too
    }
    for (int i = 0; i < 2; ++i) {
        data.buffers[i].m_bufferAddr = (unsigned int)data.sources[i];
        data.buffers[i].m_qwordCount = data.buffers[i].m_vertexCount = 1 + test % 32;
        data.buffers[i].m_isDynamic = test >> (5 + i) & 1;
        data.parts[i].influences = data.influences[i];
        data.parts[i].matrix = (test + i) % 3;
        data.parts[i].count = 3 + (test + 7 * i) % 37;
        data.entries[i].m_unk0 = (int)&data.parts[i];
        for (int j = 0; j < 40; ++j) {
            seed = seed * 1664525u + 1013904223u;
            data.influences[i][j].offset = (seed >> 16) % data.buffers[0].m_vertexCount * sizeof(I3dVector);
            data.influences[i][j].weight = (seed >> 8 & 0xFF) / 255.0f;
        }
    }
    for (int i = 0; i < 3; ++i)
        data.indices[i] = (test + 2 * i) % 3;
    return data;
}

static void testSkin(unsigned int test)
{
    SkinTest &data = skinTest(test);
    i3dSkinWithMatrices(&data.buffers[0], &data.buffers[1], (unsigned long long *)&data.out[test & 3], data.entries,
                  data.entries + 1 + (test & 1), data.matrices[0], data.matrices[1]);
}

// The same from a bone's matrix and the part's place under it: positions go
// through the product, normals through its rows at length one. Their fourth
// numbers stay the bone's.
static __attribute__((noinline)) void skinBone(SkinPad *pad, const SkinPart &part, const I3dMatrix bone,
                                               const I3dMatrix bind, bool finite)
{
    I3dMatrix position, normal;

    productInMode(position, bone, bind);
    for (int row = 0; row < 3; ++row) {
        const float *in = position[row];
        float length = sqrtf(in[0] * in[0] + in[1] * in[1] + in[2] * in[2]);
        float scale = vuReciprocal(length);
        for (int lane = 0; lane < 3; ++lane)
            normal[row][lane] = in[lane] * scale;
        normal[row][3] = bone[row][3];
    }
    memset(normal[3], 0, sizeof normal[3]);     // not used
    skinPart(pad, part, position, normal, finite);
}

static unsigned int skinWithBones(const unsigned int *args)
{
    const I3rItemEntry *entry = (const I3rItemEntry *)i3dAddress(args[3]);
    unsigned int count = (args[4] - args[3]) / sizeof(I3rItemEntry);
    const I3dMatrix *bones = (const I3dMatrix *)i3dAddress(args[5]);
    const I3dMatrix *binds = (const I3dMatrix *)i3dAddress(args[6]);
    const unsigned short *indices = (const unsigned short *)i3dAddress(args[7]);
    bool finite;
    SkinPad *pad = skinBegin(args, finite);
    {
        VuFloatMode mode;
        for (unsigned int i = 0; i < count; ++i) {
            const SkinPart &part = *(const SkinPart *)i3dAddress(entry[i].m_unk0);
            skinBone(pad, part, bones[indices[part.matrix]], binds[part.matrix], finite);
        }
    }
    return skinEnd(args, pad);
}

static void testSkinBones(unsigned int test);
static const I3dWideKernel skin25670(0x00225670, skinWithBones, skinOutputs, testSkinBones, -1,
                                       I3dWideKernel::Returns);

unsigned int i3dSkinWithBones(I3dDmaBuffer *positions, I3dDmaBuffer *normals, unsigned long long *out,
                           const I3rItemEntry *entry, const I3rItemEntry *end, I3dMatrix *bones,
                           unsigned int binds, unsigned int indices)
{
    unsigned int args[8] = {(unsigned int)positions, (unsigned int)normals, (unsigned int)out, (unsigned int)entry,
                            (unsigned int)end, (unsigned int)bones, binds, indices};
    return skin25670.run(args);
}

static void testSkinBones(unsigned int test)
{
    SkinTest &data = skinTest(test);
    i3dSkinWithBones(&data.buffers[0], &data.buffers[1], (unsigned long long *)&data.out[test & 3], data.entries,
                  data.entries + 1 + (test & 1), data.matrices[0], (unsigned int)data.matrices[1],
                  (unsigned int)data.indices);
}

// The routines from here on build packets with the game's own functions, so
// they are checked by what they leave in memory (AnyMemory).
extern void *i3dDrawAllocTailQuadwords(I3dDraw *theDraw, unsigned int theCount);
extern unsigned int i3dDrawGetWriteCursor(I3dDraw *theDraw);
extern int i3dDrawSetWriteCursor(I3dDraw *theDraw, unsigned int theAddress);
extern unsigned int *func_0021A270(unsigned int *thePacket, const u_long128 *theFog);

// The unit of the main processor: a division by zero gives the greatest number.
static float fpuDivide(float a, float b)
{
    I3dFloat x, y;
    x.value = vuInput(a);
    y.value = vuInput(b);
    if (y.value == 0.0f) {
        x.bits = ((x.bits ^ y.bits) & 0x80000000u) | 0x7F7FFFFFu;
        return x.value;
    }
    return vuRound((double)x.value / y.value);
}

// Its colour, where it is nearest and farthest, and how strong it is at each.
struct FogSettings {
    I3dVector color;
    float nearest, nearestLight, farthest, farthestLight;
};

static unsigned int makeFog(const unsigned int *args)
{
    I3dDraw *draw = (I3dDraw *)args[0];
    const FogSettings &settings = *(const FogSettings *)args[1];
    I3dFogState *fog = (I3dFogState *)i3dDrawAllocTailQuadwords(draw, 2);
    I3dFloat color;

    color.bits = 0;
    for (int lane = 0; lane < 3; ++lane) {
        float value = vuInput(settings.color[lane]);
        value = value > 0.0f ? value : 0.0f;
        value = value < 1.0f ? value : 1.0f;
        color.bits |= (unsigned int)(int)vuMul(value, 255.0f) << (8 * lane);
    }
    fog->m_fogColor = color.value;
    fog->m_fogColorHigh = 0.0f;

    float base = vuMul(vuAdd(1.0f, -settings.nearestLight), 255.0f);
    float range = vuAdd(base, -vuMul(vuAdd(1.0f, -settings.farthestLight), 255.0f));
    float slope = fpuDivide(vuMul(settings.farthest, range), vuAdd(settings.farthest, -settings.nearest));
    fog->m_fogParams[0] = 0.0f;
    fog->m_fogParams[1] = 0.0f;
    fog->m_fogParams[2] = vuAdd(base, -slope);
    fog->m_fogParams[3] = vuMul(settings.nearest, slope);

    unsigned int packet = i3dDrawGetWriteCursor(draw);
    fog->m_packet = (packet << 4) >> 4;     // for a DMA tag
    i3dDrawSetWriteCursor(draw, (unsigned int)func_0021A270((unsigned int *)packet, (const u_long128 *)fog));
    return (unsigned int)fog;
}

static const I3dWideKernel fog1A158(0x0021A158, makeFog, 0, 0, -1, I3dWideKernel::AnyMemory);

extern "C" I3dFogState *i3dBuildFogState(I3dDraw *theDraw, const void *theFog)
{
    unsigned int args[8] = {(unsigned int)theDraw, (unsigned int)theFog, 0, 0, 0, 0, 0, 0};
    return (I3dFogState *)fog1A158.run(args);
}

extern const I3dMatrix D_00303800;

// How an entry's texture gets its place: by a matrix, by the view's (what the
// surface reflects) or by a scale and an offset.
struct TextureMap {
    I3dMatrix matrix;
    unsigned char target;       // 1, 2: which of the two textures
    unsigned char kind;
};

static unsigned int *addMapMatrix(unsigned int *packet, const I3dMatrix matrix, unsigned int program)
{
    unsigned long long tag[2] = {(0x3F2ull << 32) | 0x190, 0x3EE};
    unsigned int words[2] = {program, 0x3EE};

    memcpy(packet, tag, sizeof tag);
    memcpy(packet + 4, matrix, sizeof(I3dMatrix));
    memcpy(packet + 20, words, sizeof words);
    return packet + 24;
}

static unsigned int textureMaps(const unsigned int *args)
{
    unsigned int *start = (unsigned int *)args[0];
    const I3rItemData &list = ((const I3rItemEntry *)args[1])->m_itemData[3];
    const I3dViewState &view = *(const I3dViewState *)args[2];
    unsigned int count = I3D_U24(list.m_typeAndCount);
    unsigned int *packet = start;
    bool used = false;

    if (count != 0) {
        unsigned int i = 0;

        start[2] = 0x01000101;
        packet += 3;
        do {
            unsigned int end = i + 4 < count ? i + 4 : count;
            unsigned int *code = packet++;

            for (; i < end; ++i) {
                const TextureMap &map = *(const TextureMap *)list.m_entries[i].m_unk0;
                if (map.kind == 0 || map.target == 0)
                    continue;
                used = true;
                if (map.kind == 2) {
                    packet[0] = 0x34D;
                    memcpy(packet + 4, map.matrix, 2 * sizeof(I3dVector));
                    packet += 12;
                } else if (map.kind <= 4 && map.target <= 2) {
                    I3dMatrix matrix;
                    if (map.kind == 1) {
                        I3dMatrix turn = {{0}, {0}, {0}, {0.0f, 0.0f, 0.0f, 1.0f}};
                        memcpy(turn, view.m_viewMatrix, 3 * sizeof(I3dVector));
                        vuProduct(matrix, D_00303800, turn);
                    } else {
                        memcpy(matrix, map.matrix, sizeof matrix);
                    }
                    unsigned int program = map.target == 1 ? 0x320 : 0x398;
                    if (map.kind == 3)
                        program = map.target == 1 ? 0x321 : 0x39B;
                    packet = addMapMatrix(packet, matrix, program);
                }
            }
            packet[0] = 0;
            packet += 4;
            *code = (unsigned int)(packet - code - 1) / 4 << 16 | 0x6C008000;
            packet[0] = 0x14000001;
            packet[1] = 0;
            packet[2] = 0;
            packet += 3;
        } while (i < count);
        *packet++ = 0;
        unsigned long long tag = (unsigned int)(packet - start - 4) / 4 | 0x10000000;
        memcpy(start, &tag, sizeof tag);
    }
    *(unsigned char *)args[3] = used;
    return (unsigned int)packet;
}

static const I3dWideKernel maps29B70(0x00229B70, textureMaps, 0, 0, -1, I3dWideKernel::AnyMemory);

unsigned long long *i3dWriteTextureMapsPacket(unsigned long long *thePacket, const I3rItemEntry *theEntry,
                                  const I3dViewState *theView, unsigned char *theUsed)
{
    unsigned int args[8] = {(unsigned int)thePacket, (unsigned int)theEntry, (unsigned int)theView,
                            (unsigned int)theUsed, 0, 0, 0, 0};
    return (unsigned long long *)maps29B70.run(args);
}

extern unsigned long long *i3dWriteGsTestRegister(unsigned long long *thePacket, const I3rRenderItemInfo *theInfo);
extern unsigned long long *i3dWriteGsAlphaRegister(unsigned long long *thePacket, const I3rRenderItemInfo *theInfo);
extern unsigned long long *i3dPackDmaVifTag(unsigned long long *thePacket, unsigned short theCount, unsigned int theTag,
                                         unsigned int theAddress, unsigned int theVif0, unsigned int theVif1);

// What an entry sets of the material: its description as this function reads it.
struct MaterialInfo {
    I3dVector ambient;
    unsigned char pad10[0x20];
    unsigned char shading;
    unsigned char pad31;
    unsigned char lighting;     // 0: none, 2: with a light of its own
    unsigned char pad33[3];
    unsigned char ambientLight;
};

// A GS register of the entry's own: the bits of the mask come from the stage.
struct RegisterSetting {
    unsigned int index, pad04;
    unsigned int value[2];
    unsigned int mask[2];
};

struct RegisterList {
    const RegisterSetting *settings;
    unsigned char count;
};

static unsigned long long twoWords(const unsigned int words[2])
{
    return words[0] | (unsigned long long)words[1] << 32;
}

static unsigned int materialPacket(const unsigned int *args)
{
    unsigned long long *start = (unsigned long long *)args[0];
    const I3dRenderStage &stage = *(const I3dRenderStage *)args[1];
    const I3rItemEntry &entry = *(const I3rItemEntry *)args[2];
    bool fog = args[3] != 0, textured = args[5] != 0, again = (args[6] & 0xFF) != 0;
    const I3dLightState *light = (const I3dLightState *)args[4];
    const I3rRenderItemInfo *info = (const I3rRenderItemInfo *)entry.m_unk0;
    const MaterialInfo &material = *(const MaterialInfo *)info;
    static const I3dVector half = {128.0f, 128.0f, 128.0f, 128.0f}, full = {255.0f, 255.0f, 255.0f, 128.0f};
    static const I3dVector white = {1.0f, 1.0f, 1.0f, 1.0f}, black = {0.0f, 0.0f, 0.0f, 1.0f};
    unsigned long long *registers = start + 6;
    unsigned long long *packet;

    ((unsigned int *)start)[4] = 0x11;
    packet = i3dWriteGsAlphaRegister(i3dWriteGsTestRegister(registers, info), info);

    const I3rItemData &extra = entry.m_itemData[2];
    if (extra.m_unk0 != 0) {
        const I3rItemData *lists = ((const I3rItem *)&extra)->m_data;
        if (lists->m_unk0 != 0) {
            const RegisterList &list = *(const RegisterList *)lists->m_unk0;
            for (unsigned int i = 0; i < list.count; ++i) {
                const RegisterSetting &setting = list.settings[i];
                const I3dRenderStageEntry &fixed = stage.m_gsRegDefaults[setting.index];
                unsigned long long mask = twoWords(setting.mask) | fixed.m_maskBits;
                packet[0] = (fixed.m_defaultBits & mask) | (twoWords(setting.value) & ~mask);
                packet[1] = setting.index;
                packet += 2;
            }
        }
    }

    int count = (packet - registers) / 2;
    ((unsigned int *)start)[5] = count + 1;
    start[4] = (long long)(count | 0x8000) | 1ull << 60;
    start[5] = 0xE;

    unsigned int *words = (unsigned int *)packet;
    words[0] = 0x190;
    words[1] = material.lighting != 2 ? 0x3F7 : 0x3F8;
    words[2] = 0x3F4;
    unsigned long long primitive = (unsigned long long)args[5] << 4 | (material.shading == 3 ? 5 : 0xD) |
                                   (fog ? 0x60 : 0x40);
    packet[2] = primitive << 47 | 0x4000400000008000ull;
    packet[3] = 0x512A;
    memcpy(packet + 4, textured ? half : full, sizeof(I3dVector));
    if (material.lighting == 0)
        memcpy(packet + 6, white, sizeof(I3dVector));
    else if (material.ambientLight != 0)
        memcpy(packet + 6, &light->m_ambientColor, sizeof(I3dVector));
    else
        memcpy(packet + 6, black, sizeof(I3dVector));
    packet += 8;
    if (material.lighting == 2) {
        memcpy(packet, material.ambient, sizeof(I3dVector));
        packet += 2;
    }
    if (again) {
        *(unsigned int *)packet = 0x15E;
        packet += 2;
    }

    int size = (packet - start) / 2;
    words = (unsigned int *)packet;
    words[0] = (size - 1) | 0x60028000;
    words[1] = 0xA;
    words[2] = 0;
    words[3] = 0x14000001;
    i3dPackDmaVifTag(start, size, 0x10, 0, 0x01000101, (size - 1) << 16 | 0x6C008000);
    return (unsigned int)(packet + 2);
}

static const I3dWideKernel material29380(0x00229380, materialPacket, 0, 0, -1, I3dWideKernel::AnyMemory);

unsigned long long *i3dWriteMaterialPacket(unsigned long long *thePacket, I3dRenderStage *theStage,
                                  const I3rItemEntry *theEntry, const I3dFogState *theFog,
                                  const I3dLightState *theLight, int theTexture, int theSecond)
{
    unsigned int args[8] = {(unsigned int)thePacket, (unsigned int)theStage, (unsigned int)theEntry,
                            (unsigned int)theFog, (unsigned int)theLight, (unsigned int)theTexture,
                            (unsigned int)theSecond, 0};
    return (unsigned long long *)material29380.run(args);
}

extern void i3dRenderStageDrawSkinnedSorted(I3dRenderStage *theStage, const I3rItemEntry *theItem, const I3rItemEntry *theEnd,
                          int theMode, int theFlags, I3dRenderItemContext *theContext);
extern void i3dRenderStageDrawSkinnedUnsorted(I3dRenderStage *theStage, const I3rItemEntry *theItem, const I3rItemEntry *theEnd,
                          int theMode, int theFlags, I3dRenderItemContext *theContext);
extern void i3dTransposeMatrix(I3dMatrix theOut, const I3dMatrix theIn);

// The bones of an item: which matrix each one takes.
struct BoneIndices {
    const unsigned short *indices;
    unsigned short pad04;
    unsigned short count;
};

struct ItemGroup {
    const unsigned short *bone;
    unsigned char pad04;
    unsigned char flags;        // 8: it hangs from one bone
};

// The world matrix of what comes next, its inverse, and its directions at
// length one, by rows and by columns.
static void addItemMatrices(I3dDraw *draw, I3dRenderItemContext *context, const I3dMatrix world)
{
    unsigned int start = (i3dDrawGetWriteCursor(draw) + 15) & ~15u;
    I3dMatrix directions;

    context->m_unk90 = (start << 4) >> 4;       // for a DMA tag
    unsigned int *words = (unsigned int *)i3dPackDmaVifTag((unsigned long long *)start, 0x11, 0x60, 0, 0x01000101,
                                                        0x6C108000);
    words[0] = 0x190;
    words[1] = 0x3E1;
    words[2] = 0x3D2;
    for (int row = 0; row < 3; ++row)
        normalizeVector(directions[row], world[row], 0);
    memset(directions[3], 0, sizeof directions[3]);
    memcpy(words + 4, world, sizeof(I3dMatrix));
    inverseAffine(words + 20, world, 0);
    memcpy(words + 36, directions, 3 * sizeof(I3dVector));
    i3dTransposeMatrix((I3dVector *)(words + 48), directions);
    words[64] = 0x14000008;
    words[65] = words[66] = words[67] = 0;
    i3dDrawSetWriteCursor(draw, (unsigned int)(words + 68));
}

static unsigned int drawItem(const unsigned int *args)
{
    I3dRenderStage *stage = (I3dRenderStage *)args[0];
    const I3rItem &item = *(const I3rItem *)args[1];
    int mode = args[2];
    I3dRenderItemContext *context = (I3dRenderItemContext *)args[3];
    unsigned int binds = (unsigned int)item.m_info;

    context->m_bindMatrixDesc = binds;
    if (mode == 2) {
        unsigned int bounds[8] = {(unsigned int)stage->m_viewState, context->m_boneDesc, binds,
                                  (unsigned int)context->m_unk94, (unsigned int)context->m_unk98, 0, 0, 0};
        mode = bounds26920.run(bounds);
        if (mode == 0)
            return 0;
    }

    const BoneIndices &bones = *(const BoneIndices *)context->m_boneDesc;
    context->m_skinPosMatrices = (void *)0x70002000;     // the scratchpad's; skinning looks for them there
    context->m_skinNormMatrices = (void *)0x70003000;
    context->m_unk250 = bones.count <= 0x40;
    if (bones.count <= 0x40) {
        unsigned int matrices[8] = {0x70002000, 0x70003000, (unsigned int)context->m_unk98,
                                    *(const unsigned int *)binds, (unsigned int)bones.indices, bones.count, 0, 0};
        matrices25EC8.run(matrices);
    }

    const I3rItemEntry *entry = item.m_data->m_entries;
    const I3rItemEntry *end = entry + I3D_U24(item.m_data->m_typeAndCount);
    do {
        const ItemGroup &group = *(const ItemGroup *)entry->m_unk0;
        bool oneBone = (group.flags & 8) != 0;
        const I3dMatrix &world = *(const I3dMatrix *)context->m_unk94;

        if (oneBone)
            vuProduct(context->m_itemMatrix, world, context->m_unk98[bones.indices[*group.bone]]);
        addItemMatrices(stage->m_draw, context, oneBone ? context->m_itemMatrix : world);

        const I3rItemData &parts = *entry->m_itemData;
        const I3rItemEntry *partsEnd = parts.m_entries + I3D_U24(parts.m_typeAndCount);
        // Both are in C, but the PC may round a depth differently. A check is of
        // this function only, so there they are the original's.
        if (i3dChecking) {
            unsigned int words[8] = {(unsigned int)stage, (unsigned int)parts.m_entries, (unsigned int)partsEnd,
                                     (unsigned int)mode, group.flags, (unsigned int)context, 0, 0};
            i3dOriginal(oneBone ? 0x00220CF8 : 0x00220B58, words);
        } else if (oneBone) {
            i3dRenderStageDrawSkinnedSorted(stage, parts.m_entries, partsEnd, mode, group.flags, context);
        } else {
            i3dRenderStageDrawSkinnedUnsorted(stage, parts.m_entries, partsEnd, mode, group.flags, context);
        }
    } while (++entry != end);
    return mode;
}

static const I3dWideKernel item20290(0x00220290, drawItem, 0, 0, -1, I3dWideKernel::AnyMemory);

int i3dRenderStageDrawItemImmediate(I3dRenderStage *theStage, const I3rItem *theItem, int theMode, I3dRenderItemContext *theContext)
{
    unsigned int args[8] = {(unsigned int)theStage, (unsigned int)theItem, (unsigned int)theMode,
                            (unsigned int)theContext, 0, 0, 0, 0};
    return item20290.run(args);
}

// The blend uses the weight of the first key. The VU does the two
// products and both additions separately, including in the linear case.
static void interpolateLinear(I3dVector out, const I3dVector a, const I3dVector b, float weight)
{
    for (int lane = 0; lane < 4; ++lane) {
        float sum = vuAdd(vuMul(a[lane], weight), b[lane]);
        out[lane] = vuAdd(sum, -vuMul(b[lane], weight));
    }
}

static float rotationDot(const I3dVector a, const I3dVector b)
{
    float sum = vuMul(a[0], b[0]);
    for (int i = 1; i < 4; ++i)
        sum = vuAdd(sum, vuMul(a[i], b[i]));
    return sum;
}

static void interpolateRotation(I3dVector out, const I3dVector first, const I3dVector second,
                                float weight, bool shortest)
{
    I3dVector a;
    memcpy(a, first, sizeof a);
    float dot = rotationDot(a, second);
    if (shortest && dot < 0.0f) {
        dot = -dot;
        for (int i = 0; i < 4; ++i)
            a[i] = -a[i];
    }
    if (shortest ? dot < 0.9f : fabsf(dot) <= 0.9f) {
        float angle = acosf(dot);
        float inverse = vuReciprocal(sinf(angle));
        float left = sinf(vuMul(angle, weight));
        float right = sinf(vuMul(angle, vuAdd(1.0f, -weight)));
        for (int i = 0; i < 4; ++i)
            out[i] = vuMul(vuAdd(vuMul(a[i], left), vuMul(second[i], right)), inverse);
        if (shortest)
            return;
    } else {
        interpolateLinear(out, a, second, weight);
    }
    float scale = vuReciprocal(vuRound(sqrt((double)rotationDot(out, out))));
    for (int i = 0; i < 4; ++i)
        out[i] = vuMul(out[i], scale);
}

static void func_0022FC38(I3dVector out, const I3dVector a, const I3dVector b, float weight)
{
    interpolateRotation(out, a, b, weight, true);
}

static const I3dRotationKernel rotation2FC38(0x0022FC38, func_0022FC38);

extern const I3dMatrix D_00303A80;

static void interpolateVector(I3dVector out, const I3dVector a, const I3dVector b,
                              const I3dVector ta, const I3dVector tb, float weight, int mode)
{
    if (mode == 1) {
        interpolateLinear(out, a, b, weight);
    } else if (mode == 2) {
        float square = vuMul(weight, weight);
        I3dVector powers = {vuMul(square, weight), square, weight, 1.0f};
        I3dVector coeff;
        for (int i = 0; i < 4; ++i)
            coeff[i] = vuDot(D_00303A80, powers, i);
        for (int i = 0; i < 4; ++i) {
            float sum = vuAdd(vuMul(b[i], coeff[0]), vuMul(a[i], coeff[1]));
            sum = vuAdd(sum, vuMul(tb[i], coeff[2]));
            out[i] = vuAdd(sum, vuMul(ta[i], coeff[3]));
        }
    } else {
        memcpy(out, !mode && weight <= 0.5f ? b : a, sizeof(I3dVector));
    }
}

static void poseOutputs(const unsigned int *args, I3dWrites &writes)
{
    writes.add(i3dAddress(args[2]), 3 * sizeof(I3dVector));
}

static __attribute__((noinline)) void blendKeys(I3dVector *out, const I3dVector (*frames)[3],
                                                 unsigned int flags, bool unitScale, float weight)
{
    interpolateVector(out[0], frames[0][0], frames[1][0], frames[2][0], frames[3][0],
                      weight, flags & 15);
    int rotation = (flags >> 4) & 15;
    if (rotation == 1 || rotation == 2) {
        if (rotation == 1) {
            rotation2FC38.run(out[1], frames[0][1], frames[1][1], weight);
        } else {
            interpolateRotation(out[1], frames[0][1], frames[1][1], weight, false);
            I3dVector tangent;
            interpolateRotation(tangent, frames[2][1], frames[3][1], weight, false);
            float blend = vuMul(vuAdd(weight, weight), vuAdd(1.0f, -weight));
            interpolateRotation(out[1], tangent, out[1], blend, false);
        }
    } else {
        memcpy(out[1], !rotation && weight <= 0.5f ? frames[1][1] : frames[0][1], sizeof(I3dVector));
    }
    if (unitScale)
        memcpy(out[2], frames[0][2], sizeof(I3dVector));
    else
        interpolateVector(out[2], frames[0][2], frames[1][2], frames[2][2], frames[3][2],
                          weight, (flags >> 8) & 15);
}

static unsigned int interpolatePose(const unsigned int *args)
{
    const unsigned short *key = (const unsigned short *)i3dAddress(args[0]);
    const I3mRoot &root = *(const I3mRoot *)i3dAddress(args[1]);
    I3dVector *out = (I3dVector *)i3dAddress(args[2]);
    unsigned int flags = args[3];
    I3dFloat weight;
    weight.bits = args[4];
    I3dVector frames[4][3];
    unsigned int decode[8] = {(unsigned int)frames, args[0], args[1], 0, 0, 0, 0, 0};
    decodePair(decode);
    bool unitScale = (root.m_encodingMask & 2) != 0;
    if (flags & 0x222) {
        // The tangent indices are interleaved with the values of the two keys.
        decode[0] = (unsigned int)frames[2];
        decode[1] = (unsigned int)(key + (unitScale ? 4 : 6));
        singleKey(decode);
        decode[0] = (unsigned int)frames[3];
        decode[1] = (unsigned int)(key + (unitScale ? 2 : 3));
        singleKey(decode);
    }
    VuFloatMode mode;
    blendKeys(out, frames, flags, unitScale, weight.value);
    return 0;
}

static void testPose(unsigned int test);
static const I3dWideKernel pose2FD58(0x0022FD58, interpolatePose, poseOutputs, testPose, 4);

void func_0022FD58(const unsigned short *key, const I3mRoot *root, I3dVector (*out)[3], int flags, float weight)
{
    I3dFloat value;
    value.value = weight;
    unsigned int args[8] = {(unsigned int)key, (unsigned int)root, (unsigned int)out,
                            (unsigned int)flags, value.bits, 0, 0, 0};
    pose2FD58.run(args);
}

static void testPose(unsigned int test)
{
    QuantizedRoot root = {};
    I3dVector table[8], out[3] = {};
    unsigned short keys[16] = {0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 1, 2, 3, 4};
    root.root.m_vectorTable = (unsigned int)table;
    root.root.m_keyStride = 5;
    unsigned int seed = test + 1;
    for (int i = 0; i < 8; ++i) {
        for (int lane = 0; lane < 4; ++lane) {
            seed = seed * 1664525u + 1013904223u;
            table[i][lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
        }
        float scale = vuReciprocal(vuRound(sqrt((double)rotationDot(table[i], table[i]))));
        for (int lane = 0; lane < 4; ++lane)
            table[i][lane] = vuMul(table[i][lane], scale);
    }
    int flags = test % 3 | ((test / 3) % 3 << 4) | ((test / 9) % 3 << 8);
    func_0022FD58(keys, &root.root, &out, flags, (test % 257) / 256.0f);
}

static void postureOutputs(const unsigned int *args, I3dWrites &writes)
{
    const unsigned short *assign = (const unsigned short *)i3dAddress(args[2]);
    I3dMatrix *local = (I3dMatrix *)i3dAddress(args[1]);
    for (unsigned int i = 1; i <= assign[0]; ++i)
        if (assign[i] != 0xFFFF)
            writes.add(&local[assign[i]], sizeof(I3dMatrix));
}

static __attribute__((noinline)) void postureInMode(const unsigned int *args)
{
    const I3mPosture *poses = (const I3mPosture *)i3dAddress(args[0]);
    const unsigned short *assign = (const unsigned short *)i3dAddress(args[2]);
    // The w lanes are set once, then scaled along with each basis row.
    float w[3] = {0, 0, 0};
    for (unsigned int i = 0; i < assign[0]; ++i) {
        if (assign[i+1] == 0xFFFF)
            continue;
        I3dVector pose[3];
        memcpy(pose, poses[i].m_elems, sizeof pose);
        const I3dVector &q = pose[1];
        float x = addInMode(q[0], q[0]), y = addInMode(q[1], q[1]), z = addInMode(q[2], q[2]);
        float xx = mulInMode(x, q[0]), yy = mulInMode(y, q[1]), zz = mulInMode(z, q[2]);
        float xy = mulInMode(y, q[0]), xz = mulInMode(z, q[0]), yz = mulInMode(z, q[1]);
        float wx = mulInMode(x, q[3]), wy = mulInMode(y, q[3]), wz = mulInMode(z, q[3]);
        I3dMatrix matrix = {
            {addInMode(addInMode(1.0f, -zz), -yy), addInMode(xy, wz), addInMode(xz, -wy), 0},
            {addInMode(addInMode(0.0f, xy), -wz), addInMode(0.0f, addInMode(addInMode(1.0f, -zz), -xx)), addInMode(yz, wx), 0},
            {addInMode(addInMode(0.0f, xz), wy), addInMode(addInMode(0.0f, yz), -wx), addInMode(addInMode(1.0f, -xx), -yy), 0}
        };
        for (int row = 0; row < 3; ++row) {
            matrix[row][3] = w[row];
            for (int lane = 0; lane < 4; ++lane)
                matrix[row][lane] = mulInMode(matrix[row][lane], pose[2][row]);
            w[row] = matrix[row][3];
        }
        memcpy(matrix[3], pose[0], sizeof(I3dVector));
        void *out = i3dAddress(args[1] + assign[i+1] * sizeof(I3dMatrix));
        memcpy(out, matrix, sizeof matrix);
    }
}

static unsigned int postureMatrices(const unsigned int *args)
{
    VuFloatMode mode;
    postureInMode(args);
    return 0;
}

static void testPosture(unsigned int test);
static const I3dWideKernel posture2F7A0(0x0022F7A0, postureMatrices, postureOutputs, testPosture);

extern "C" void func_0022F7A0(I3mPosture *poses, void *local, short *assign)
{
    unsigned int args[8] = {(unsigned int)poses, (unsigned int)local, (unsigned int)assign, 0, 0, 0, 0, 0};
    posture2F7A0.run(args);
}

static void testPosture(unsigned int test)
{
    I3mPosture poses[4];
    I3dMatrix local[4] = {};
    short assign[5] = {(short)(test % 5), 2, -1, 3, 0};
    unsigned int seed = test + 1;
    for (int i = 0; i < 4; ++i)
        for (int lane = 0; lane < 12; ++lane) {
            seed = seed * 1664525u + 1013904223u;
            poses[i].m_elems[lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
        }
    func_0022F7A0(poses, local, assign);
}

static unsigned int scaleXYZ(const unsigned int *args)
{
    const I3dVector &in = *(const I3dVector *)i3dAddress(args[1]);
    I3dFloat factor;
    factor.bits = args[2];
    I3dVector result;
    for (int i = 0; i < 3; ++i)
        result[i] = vuMul(in[i], factor.value);
    result[3] = in[3];
    memcpy(i3dAddress(args[0]), result, sizeof result);
    return 0;
}

static void testScaleXYZ(unsigned int test);
static const I3dWideKernel scale37390(0x00237390, scaleXYZ, scaleOutputs, testScaleXYZ, 2);

void func_00237390(I3dVector out, const I3dVector in, float factor)
{
    I3dFloat value;
    value.value = factor;
    unsigned int args[8] = {(unsigned int)out, (unsigned int)in, value.bits, 0, 0, 0, 0, 0};
    scale37390.run(args);
}

static void testScaleXYZ(unsigned int test)
{
    I3dVector in, out = {};
    unsigned int seed = test + 1;
    for (int lane = 0; lane < 4; ++lane) {
        seed = 1664525u * seed + 1013904223u;
        in[lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
    }
    func_00237390(test & 1 ? in : out, in, (int)(test % 65) - 32.0f);
}

// The game already defines this routine. Calls inside an interpreted
// routine enter by address and otherwise run its ELF body again.
extern int I3rRoot__CheckIdString(I3rRoot *);

static unsigned int checkRoot(void *, const void *first, const void *)
{
    return I3rRoot__CheckIdString((I3rRoot *)first);
}

static const I3dKernel root2B228(0x0022B228, I3dKernel::Integer, 0, sizeof(I3rRoot), 0, checkRoot);

static const I3dKernel subtract36A50(0x00236A50, I3dKernel::Memory, sizeof(I3dVector),
                                     sizeof(I3dVector), sizeof(I3dVector), subtractVector);

static unsigned int sphereBounds(const unsigned int *args)
{
    const I3dVector &sphere = *(const I3dVector *)i3dAddress(args[0]);
    const I3dVector &extent = *(const I3dVector *)i3dAddress(args[2]);
    I3dVector center, delta;
    for (int i = 0; i < 4; ++i)
        center[i] = fabsf(sphere[i]);
    subtract36A50.run(delta, center, extent);
    // Only the axes on which the center is outside the box contribute.
    float sum = 0.0f;
    for (int i = 0; i < 3; ++i) {
        if (delta[i] > 0.0f)
            sum = vuAdd(sum, vuMul(delta[i], delta[i]));
    }
    return sum <= vuMul(sphere[3], sphere[3]);
}

static void testSphere(unsigned int test);
static const I3dWideKernel sphere348F8(0x002348F8, sphereBounds, 0, testSphere);

int func_002348F8(const float *sphere, const float *axis, const float *extent)
{
    unsigned int args[8] = {(unsigned int)sphere, (unsigned int)axis, (unsigned int)extent, 0, 0, 0, 0, 0};
    return sphere348F8.run(args);
}

static void testSphere(unsigned int test)
{
    I3dVector sphere, axis, extent;
    collisionInputs(test, sphere, axis, extent);
    if (test % 8 == 0)
        sphere[3] = 0.0f;
    func_002348F8(sphere, axis, extent);
}

// The callback may write through m_user. In check mode capture its
// arguments on both sides, then deliver the verified hit just once.
struct RayHit {
    void *node;
    unsigned short *triangle;
    I3dVector *vertices;
    I3dVector normal, hit;
};

static int captureRay(I3cQuery *query, void *node, unsigned short *triangle, I3dVector *vertices,
                      float *normal, float *hit)
{
    RayHit &data = *(RayHit *)i3dAddress((unsigned int)query->m_user);
    data.node = node;
    data.triangle = triangle;
    data.vertices = vertices;
    memcpy(data.normal, normal, sizeof data.normal);
    memcpy(data.hit, hit, sizeof data.hit);
    return 1;
}

static void rayOutputs(const unsigned int *args, I3dWrites &writes)
{
    const I3cQuery *query = (const I3cQuery *)i3dAddress(args[3]);
    if (query && query->m_func == captureRay)
        writes.add(query->m_user, sizeof(RayHit));
}

extern float D_002DB630;

static float dotXYZ(const I3dVector a, const I3dVector b)
{
    return vuAdd(vuAdd(vuMul(a[0], b[0]), vuMul(a[1], b[1])), vuMul(a[2], b[2]));
}

static unsigned int intersectRay(const unsigned int *args)
{
    const I3dVector *ray = (const I3dVector *)i3dAddress(args[0]);
    unsigned short *tri = (unsigned short *)i3dAddress(args[1]);
    I3dVector *vertices = (I3dVector *)i3dAddress(args[2]);
    I3cQuery *query = (I3cQuery *)i3dAddress(args[3]);
    I3dVector edge[2], normal, offset, hit;
    for (int lane = 0; lane < 3; ++lane) {
        edge[0][lane] = vuAdd(vertices[tri[1]][lane], -vertices[tri[0]][lane]);
        edge[1][lane] = vuAdd(vertices[tri[2]][lane], -vertices[tri[1]][lane]);
        offset[lane] = vuAdd(vertices[tri[0]][lane], -ray[0][lane]);
    }
    vuCross(normal, edge[0], edge[1]);
    normal[3] = dotXYZ(normal, ray[1]);
    if (normal[3] == 0.0f || (!(args[5] & 255) && normal[3] < 0.0f))
        return 0;
    hit[3] = vuMul(dotXYZ(normal, offset), vuReciprocal(normal[3]));
    if ((args[6] & 1) && hit[3] < 0.0f)
        return 0;
    if ((args[6] & 2) && hit[3] > 1.0f)
        return 0;
    for (int lane = 0; lane < 3; ++lane)
        hit[lane] = vuAdd(vuMul(ray[1][lane], hit[3]), ray[0][lane]);
    I3dVector relative[3], cross[3];
    for (int i = 0; i < 3; ++i)
        for (int lane = 0; lane < 3; ++lane)
            relative[i][lane] = vuAdd(vertices[tri[i]][lane], -hit[lane]);
    for (int i = 0; i < 3; ++i)
        vuCross(cross[i], relative[i], relative[(i+1)%3]);
    for (int i = 0; i < 3; ++i) {
        int a = i;
        int b = i == 0 ? 1 : 0;
        int c = i == 2 ? 1 : 2;
        const I3dVector &left = cross[i];
        const I3dVector &right = cross[(i+1)%3];
        float sum = vuAdd(vuMul(left[a], right[a]), vuMul(left[b], right[b]));
        sum = vuAdd(sum, vuMul(left[c], right[c]));
        I3dFloat sign;
        sign.value = vuAdd(sum, D_002DB630);
        if (sign.bits & 0x80000000u)
            return 0;
    }
    if (!query || !query->m_func)
        return 1;
    void *node = (void *)((args[4] << 16) | 3);
    return query->m_func(query, node, tri, vertices, normal, hit) ? 1 : (unsigned int)-1;
}

// Compare the callback arguments before delivering the hit to the game once.
static unsigned int checkRay(const I3dWideKernel &kernel, const unsigned int *args)
{
    I3cQuery *query = (I3cQuery *)i3dAddress(args[3]);
    if (!query || !query->m_func)
        return kernel.verify(args);
    I3cQuery probe = *query;
    RayHit data = {};
    probe.m_user = &data;
    probe.m_func = captureRay;
    unsigned int shadow[8];
    memcpy(shadow, args, sizeof shadow);
    shadow[3] = (unsigned int)&probe;
    int result = kernel.verify(shadow);
    if (result && !query->m_func(query, data.node, data.triangle, data.vertices, data.normal, data.hit))
        return -1;
    return result;
}

static void testTriangle(unsigned int test);
static const I3dWideKernel triangle312E0(0x002312E0, intersectRay, rayOutputs, testTriangle, -1,
                                          I3dWideKernel::Returns, checkRay);

int func_002312E0(const float *ray, unsigned short *triangle, I3dVector *vertices, I3cQuery *query,
                  int node, unsigned char twoSided, int flags)
{
    unsigned int args[8] = {(unsigned int)ray, (unsigned int)triangle, (unsigned int)vertices,
                            (unsigned int)query, (unsigned int)node, twoSided, (unsigned int)flags, 0};
    return triangle312E0.run(args);
}

static void testTriangle(unsigned int test)
{
    I3dVector vertices[3] = {{0, 0, 0, 1}, {1, 0, 0, 1}, {0, 1, 0, 1}};
    I3dVector ray[2] = {};
    unsigned short indices[3] = {0, 1, 2};
    I3cQuery query = {};
    RayHit hit = {};
    query.m_user = &hit;
    query.m_func = captureRay;
    unsigned int seed = test + 1;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 3; ++j) {
            seed = seed * 1664525u + 1013904223u;
            ray[i][j] = (int)(seed >> 16) / 32768.0f - 1.0f;
        }
    func_002312E0(ray[0], indices, vertices, &query, test, test & 1, test % 4);
}

static unsigned int blendPosture(const unsigned int *args)
{
    const I3dVector *a = (const I3dVector *)i3dAddress(args[1]);
    const I3dVector *b = (const I3dVector *)i3dAddress(args[2]);
    I3dFloat weight;
    weight.bits = args[3];
    I3dVector result[3];
    VuFloatMode mode;
    interpolateRotation(result[1], a[1], b[1], weight.value, true);
    interpolateLinear(result[0], a[0], b[0], weight.value);
    interpolateLinear(result[2], a[2], b[2], weight.value);
    memcpy(i3dAddress(args[0]), result, sizeof result);
    return 0;
}

static void testBlend(unsigned int test);
static const I3dWideKernel blend2F610(0x0022F610, blendPosture, singleKeyOutputs, testBlend, 3);

void func_0022F610(I3dVector (*out)[3], I3dVector (*a)[3], I3dVector (*b)[3], float weight)
{
    I3dFloat value;
    value.value = weight;
    unsigned int args[8] = {(unsigned int)out, (unsigned int)a, (unsigned int)b, value.bits, 0, 0, 0, 0};
    blend2F610.run(args);
}

static void testBlend(unsigned int test)
{
    I3dVector frames[2][3], out[3] = {};
    unsigned int seed = test + 1;
    for (int i = 0; i < 2; ++i) {
        for (int row = 0; row < 3; ++row)
            for (int lane = 0; lane < 4; ++lane) {
                seed = 1664525u * seed + 1013904223u;
                frames[i][row][lane] = (int)(seed >> 16) / 32768.0f - 1.0f;
            }
        I3dVector &q = frames[i][1];
        float scale = vuReciprocal(vuRound(sqrt((double)rotationDot(q, q))));
        for (int lane = 0; lane < 4; ++lane)
            q[lane] = vuMul(q[lane], scale);
    }
    func_0022F610(test & 1 ? &frames[0] : &out, &frames[0], &frames[1], (test % 257) / 256.0f);
}

static unsigned int segmentBounds(const unsigned int *args)
{
    const I3dVector &start = *(const I3dVector *)i3dAddress(args[0]);
    const I3dVector &axis = *(const I3dVector *)i3dAddress(args[1]);
    const I3dVector &extent = *(const I3dVector *)i3dAddress(args[2]);
    I3dVector center, half;
    for (int lane = 0; lane < 3; ++lane) {
        half[lane] = vuMul(axis[lane], 0.5f);
        center[lane] = vuAdd(start[lane], half[lane]);
        float bound = vuAdd(extent[lane], fabsf(half[lane]));
        I3dFloat difference;
        difference.value = vuAdd(bound, -fabsf(center[lane]));
        if (difference.bits & 0x80000000u)
            return 0;
    }
    unsigned int crossArgs[8] = {(unsigned int)center, (unsigned int)half, args[2], 0, 0, 0, 0, 0};
    return crossTest(crossArgs);
}

static void testSegment(unsigned int test);
static const I3dWideKernel segment34A50(0x00234A50, segmentBounds, 0, testSegment);

int func_00234A50(const float *start, const float *axis, const float *extent)
{
    unsigned int args[8] = {(unsigned int)start, (unsigned int)axis, (unsigned int)extent, 0, 0, 0, 0, 0};
    return segment34A50.run(args);
}

static void testSegment(unsigned int test)
{
    I3dVector start, axis, extent;
    collisionInputs(test, start, axis, extent);
    func_00234A50(start, axis, extent);
}

extern void *i3dStackFrame(unsigned int size);
extern void i3dSendPacket(void *channel, void *packet);
extern void i3dScratchpadTransfer(unsigned int channel);
extern unsigned int i3dCheckStartup(const I3dWideKernel &, const unsigned int *);
extern void func_00237178();
extern int i3dFlushDataCache();
extern unsigned long long *i3dWriteVuStartupTag(unsigned long long *);

static unsigned int buildVif1(const unsigned int *args)
{
    unsigned long long *packet = (unsigned long long *)i3dAddress(args[0]);
    unsigned long long *end = i3dWriteVuStartupTag(packet);
    return args[0] + (end - packet) * sizeof(*packet);
}

static void vif1Outputs(const unsigned int *args, I3dWrites &writes)
{
    // REF, CNT, STCOL data, STROW command and STROW data.
    writes.add(i3dAddress(args[0]), 5 * sizeof(I3dPacketCommand));
}

static const I3dWideKernel vif1Packet(0x0021F0D8, buildVif1, vif1Outputs, 0, -1, I3dWideKernel::Returns);

// The PC's type_info stub is not the end of the VU0 code in guest memory.
extern unsigned long long i3dVu0Tag();

static unsigned int buildVif0(const unsigned int *args)
{
    unsigned long long *packet = (unsigned long long *)i3dAddress(args[0]);
    packet[0] = i3dVu0Tag();
    packet[1] = 0;
    return args[0] + sizeof(I3dPacketCommand);
}

static void vif0Outputs(const unsigned int *args, I3dWrites &writes)
{
    writes.add(i3dAddress(args[0]), sizeof(I3dPacketCommand));
}

static const I3dWideKernel vif0Packet(0x0021F098, buildVif0, vif0Outputs, 0, -1, I3dWideKernel::Returns);

struct StartupFrame {
    unsigned long long vif1[32], vif0[32];
    I3dVector scratch;
    unsigned long long saved[4];
};

static unsigned int flushCache(const unsigned int *)
{
    return i3dFlushDataCache();
}

static const I3dWideKernel flush37CC8(0x00237CC8, flushCache, 0, 0);

static void sendPrograms(int id, unsigned long long *packet, unsigned long long *end)
{
    end[0] = 0x70000000;
    end[1] = 0;
    unsigned int args[8] = {};
    flush37CC8.run(args);
    sceGsSyncPath(0, 0);
    sceDmaChan *channel = sceDmaGetChan(id);
    channel->chcr.TTE = 1;
    sceDmaSync(channel, 0, 0);
    i3dSendPacket(channel, packet);
    sceDmaSync(channel, 0, 0);
    sceGsSyncPath(0, 0);
}

static void transferScratchpad(int id, I3dVector &data)
{
    sceDmaChan *channel = sceDmaGetChan(id);
    channel->qwc = 1;
    channel->sadr = (void *)0x70000000;
    channel->madr = data;
    channel->chcr = tD_CHCR();
    channel->chcr.STR = 1;
    i3dScratchpadTransfer((unsigned int)channel);
}

static unsigned int initVu(const unsigned int *)
{
    func_00237178();
    return 0;
}

static const I3dWideKernel init37178(0x00237178, initVu, 0, 0, -1, I3dWideKernel::AnyMemory);

static unsigned int startVu(const unsigned int *)
{
    StartupFrame &frame = *(StartupFrame *)i3dStackFrame(sizeof(StartupFrame));
    unsigned int args[8] = {};
    init37178.run(args);
    unsigned int &control = *(unsigned int *)i3dAddress(0x1000E000);
    unsigned int &status = *(unsigned int *)i3dAddress(0x1000E010);
    unsigned int &priority = *(unsigned int *)i3dAddress(0x1000E020);
    control |= 2;
    args[0] = (unsigned int)frame.vif1;
    sendPrograms(SCE_DMA_VIF1, frame.vif1, (unsigned long long *)vif1Packet.run(args));
    args[0] = (unsigned int)frame.vif0;
    sendPrograms(0, frame.vif0, (unsigned long long *)vif0Packet.run(args));
    priority |= 0x300;
    status = 0x300;
    transferScratchpad(8, frame.scratch);
    transferScratchpad(9, frame.scratch);
    return 0;
}

static const I3dWideKernel startup21EB28(0x0021EB28, startVu, 0, 0, -1,
                                       I3dWideKernel::AnyMemory, i3dCheckStartup);

int i3dIsInitialized()
{
    unsigned int args[8] = {};
    return startup21EB28.run(args);
}

static unsigned int multiplyVector(void *out, const void *first, const void *second)
{
    const I3dVector &a = *(const I3dVector *)first;
    const I3dVector &b = *(const I3dVector *)second;
    I3dVector result;
    for (int lane = 0; lane < 4; ++lane)
        result[lane] = vuMul(a[lane], b[lane]);
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel multiply37438(0x00237438, I3dKernel::Memory, sizeof(I3dVector),
                                    sizeof(I3dVector), sizeof(I3dVector), multiplyVector);

void func_00237438(I3dVector out, const I3dVector a, const I3dVector b)
{
    multiply37438.run(out, a, b);
}

static const I3dKernel multiply37450(0x00237450, I3dKernel::Memory, sizeof(I3dVector),
                                    sizeof(I3dVector), sizeof(I3dVector), multiplyVector);

void func_00237450(I3dVector out, const I3dVector a, const I3dVector b)
{
    multiply37450.run(out, a, b);
}

static int fixedComponent(float value, float scale)
{
    float scaled = vuInput(value) * scale;
    if (scaled >= 2147483648.0f)
        return 0x7FFFFFFF;
    if (scaled <= -2147483648.0f)
        return -2147483647 - 1;
    return (int)scaled;
}

static unsigned int toInteger(void *out, const void *first, const void *)
{
    const I3dVector &in = *(const I3dVector *)first;
    int result[4];
    for (int lane = 0; lane < 4; ++lane)
        result[lane] = fixedComponent(in[lane], 1.0f);
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel integer37600(0x00237600, I3dKernel::Memory, sizeof(I3dVector),
                                    sizeof(I3dVector), 0, toInteger);

void func_00237600(int out[4], const I3dVector in)
{
    integer37600.run(out, in, 0);
}

static unsigned int toFixed(void *out, const void *first, const void *)
{
    const I3dVector &in = *(const I3dVector *)first;
    int result[4];
    for (int lane = 0; lane < 4; ++lane)
        result[lane] = fixedComponent(in[lane], 16.0f);
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel fixed37610(0x00237610, I3dKernel::Memory, sizeof(I3dVector),
                                    sizeof(I3dVector), 0, toFixed);

void func_00237610(int out[4], const I3dVector in)
{
    fixed37610.run(out, in, 0);
}

static unsigned int quaternionDot(void *, const void *first, const void *second)
{
    I3dFloat result;
    result.value = rotationDot((const float *)first, (const float *)second);
    return result.bits;
}

static const I3dKernel dot30610(0x00230610, I3dKernel::Float, 0,
                               sizeof(I3dVector), sizeof(I3dVector), quaternionDot);

float func_00230610(const I3dVector a, const I3dVector b)
{
    I3dFloat result;
    result.bits = dot30610.run(0, a, b);
    return result.value;
}

static unsigned int normalizeQuaternion(void *out, const void *first, const void *)
{
    const I3dVector &in = *(const I3dVector *)first;
    float scale = vuReciprocal(vuRound(sqrt((double)rotationDot(in, in))));
    I3dVector result;
    for (int lane = 0; lane < 4; ++lane)
        result[lane] = vuMul(in[lane], scale);
    memcpy(out, result, sizeof result);
    return 0;
}

static const I3dKernel normalize30660(0x00230660, I3dKernel::Memory, sizeof(I3dVector),
                                     sizeof(I3dVector), 0, normalizeQuaternion);

void func_00230660(I3dVector out, const I3dVector in)
{
    normalize30660.run(out, in, 0);
}

static unsigned int vectorLength(void *, const void *first, const void *)
{
    const I3dVector &in = *(const I3dVector *)first;
    I3dFloat result;
    result.value = vuRound(sqrt((double)dotXYZ(in, in)));
    return result.bits;
}

static const I3dKernel length375A8(0x002375A8, I3dKernel::Float, 0, sizeof(I3dVector), 0, vectorLength);

float func_002375A8(const I3dVector in)
{
    I3dFloat result;
    result.bits = length375A8.run(0, in, 0);
    return result.value;
}

static unsigned int distanceSquared(void *, const void *first, const void *second)
{
    I3dVector delta;
    subtractVector(delta, first, second);
    return dot3(0, delta, delta);
}

static const I3dKernel distance33628(0x00233628, I3dKernel::Float, 0,
                                    sizeof(I3dVector), sizeof(I3dVector), distanceSquared);

float func_00233628(const I3dVector a, const I3dVector b)
{
    I3dFloat result;
    result.bits = distance33628.run(0, a, b);
    return result.value;
}

static unsigned int weightedVector(const unsigned int *args)
{
    const I3dVector &a = *(const I3dVector *)i3dAddress(args[1]);
    const I3dVector &b = *(const I3dVector *)i3dAddress(args[2]);
    I3dFloat weight;
    weight.bits = args[3];
    float other = vuAdd(1.0f, -weight.value);
    I3dVector result;
    for (int lane = 0; lane < 4; ++lane)
        result[lane] = vuAdd(vuMul(a[lane], weight.value), vuMul(b[lane], other));
    memcpy(i3dAddress(args[0]), result, sizeof result);
    return 0;
}

static void testWeightedVector(unsigned int test);
static const I3dWideKernel weight37480(0x00237480, weightedVector, scaleOutputs, testWeightedVector, 3);

void func_00237480(I3dVector out, const I3dVector a, const I3dVector b, float weight)
{
    I3dFloat factor;
    factor.value = weight;
    unsigned int args[8] = {(unsigned int)out, (unsigned int)a, (unsigned int)b, factor.bits};
    weight37480.run(args);
}

static void testWeightedVector(unsigned int test)
{
    I3dVector a, b, out;
    collisionInputs(test, a, b, out);
    float weight = (int)(test % 257) / 256.0f;
    if (test < 4) {
        const unsigned int bits[] = {0, 0x7FC00000u, 0x7F7FFFFFu, 0xFF7FFFFFu};
        I3dFloat value;
        value.bits = bits[test];
        weight = value.value;
        a[0] = weight;
        b[1] = -weight;
    }
    func_00237480(test & 1 ? a : out, a, b, weight);
}

// Two endpoint values followed by the affine coefficients for each interval.
struct I3dVectorCurve {
    I3dVector after, before;
    unsigned int m_unk20;
    const I3dVector (*segments)[2];
    const float *times;
    unsigned int m_unk2C;
    unsigned short count;
};

extern int i3dSearchKeyTimes(const float *, int, float);

static unsigned int evaluateVector(const unsigned int *args)
{
    const I3dVectorCurve &curve = *(const I3dVectorCurve *)i3dAddress(args[0]);
    I3dFloat time;
    time.bits = args[2];
    int index = curve.count ? i3dSearchKeyTimes(curve.times, curve.count, vuInput(time.value)) : -1;
    I3dVector result;
    if (index < 0)
        memcpy(result, curve.before, sizeof result);
    else if (index >= curve.count - 1)
        memcpy(result, curve.after, sizeof result);
    else {
        const I3dVector *line = curve.segments[index];
        for (int lane = 0; lane < 4; ++lane)
            result[lane] = vuAdd(vuMul(line[0][lane], time.value), line[1][lane]);
    }
    memcpy(i3dAddress(args[1]), result, sizeof result);
    return 0;
}

static void curveOutputs(const unsigned int *args, I3dWrites &writes)
{
    writes.add(i3dAddress(args[1]), sizeof(I3dVector));
}

static void testVectorCurve(unsigned int test);
static const I3dWideKernel curve25148(0x00225148, evaluateVector, curveOutputs, testVectorCurve, 2);

void func_00225148(const I3dVectorCurve *curve, I3dVector out, float time)
{
    I3dFloat value;
    value.value = time;
    unsigned int args[8] = {(unsigned int)curve, (unsigned int)out, value.bits};
    curve25148.run(args);
}

static void testVectorCurve(unsigned int test)
{
    I3dVectorCurve curve = {};
    I3dVector segments[4][2], out;
    float times[5] = {-1.0f, 0.0f, 0.5f, 2.0f, 4.0f};
    curve.count = test % 6;
    curve.times = times;
    curve.segments = segments;
    collisionInputs(test, curve.before, curve.after, out);
    for (int i = 0; i < 4; ++i)
        collisionInputs(test + i, segments[i][0], segments[i][1], out);
    I3dFloat time;
    time.value = (int)(test % 129) / 16.0f - 2.0f;
    if (test == 10)
        time.bits = 0x7FC00000u;
    if (test == 11)
        time.bits = 0x7F7FFFFFu;
    func_00225148(&curve, out, time.value);
}

static unsigned int sweptBounds(const unsigned int *args)
{
    const I3dVector &sphere = *(const I3dVector *)i3dAddress(args[0]);
    const I3dVector &axis = *(const I3dVector *)i3dAddress(args[1]);
    const I3dVector &extent = *(const I3dVector *)i3dAddress(args[2]);
    I3dVector expanded, negativeAxis, cross;
    vuCross(cross, axis, sphere);
    for (int lane = 0; lane < 3; ++lane) {
        expanded[lane] = vuAdd(extent[lane], sphere[3]);
        negativeAxis[lane] = vuAdd(0.0f, -fabsf(axis[lane]));
    }
    for (int lane = 0; lane < 3; ++lane) {
        int y = (lane + 1) % 3;
        int z = (lane + 2) % 3;
        float bound = vuAdd(vuMul(expanded[y], fabsf(axis[z])), -vuMul(negativeAxis[y], expanded[z]));
        I3dFloat difference;
        difference.value = vuAdd(bound, -fabsf(cross[lane]));
        if (difference.bits & 0x80000000u)
            return 0;
    }
    return (unsigned int)-2;
}

static void testSwept(unsigned int test);
static const I3dWideKernel swept34CE8(0x00234CE8, sweptBounds, 0, testSwept);

int func_00234CE8(const float *sphere, const float *axis, const float *extent)
{
    unsigned int args[8] = {(unsigned int)sphere, (unsigned int)axis, (unsigned int)extent};
    return swept34CE8.run(args);
}

static void sweptInputs(unsigned int test, I3dVector sphere, I3dVector axis, I3dVector extent)
{
    collisionInputs(test, sphere, axis, extent);
    if (test < 8) {
        const unsigned int bits[] = {0, 0x80000000u, 0x7FC00000u, 0x7F7FFFFFu,
                                     0xFF7FFFFFu, 0x3F800000u, 0x40000000u, 0xBF800000u};
        I3dFloat value;
        value.bits = bits[test];
        sphere[0] = value.value;
        sphere[3] = value.value;
        axis[0] = value.value;
        axis[1] = axis[2] = 0;
    }
    if (test % 16 == 8)
        memset(axis, 0, sizeof(I3dVector));
    if (test % 16 == 9)
        memcpy(axis, sphere, sizeof(I3dVector));
    if (test % 16 == 10)
        memset(sphere, 0, sizeof(I3dVector));
}

static void testSwept(unsigned int test)
{
    I3dVector sphere, axis, extent;
    sweptInputs(test, sphere, axis, extent);
    func_00234CE8(sphere, axis, extent);
}

static unsigned int forwardSweptBounds(const unsigned int *args)
{
    const I3dVector &sphere = *(const I3dVector *)i3dAddress(args[0]);
    const I3dVector &axis = *(const I3dVector *)i3dAddress(args[1]);
    const I3dVector &extent = *(const I3dVector *)i3dAddress(args[2]);
    for (int lane = 0; lane < 3; ++lane) {
        float offset = vuAdd(fabsf(sphere[lane]), -extent[lane]);
        if (vuInput(sphere[3]) < offset && vuMul(sphere[lane], axis[lane]) >= 0.0f)
            return 0;
    }
    return sweptBounds(args);
}

static void testForwardSwept(unsigned int test);
static const I3dWideKernel forward34C30(0x00234C30, forwardSweptBounds, 0, testForwardSwept);

int func_00234C30(const float *sphere, const float *axis, const float *extent)
{
    unsigned int args[8] = {(unsigned int)sphere, (unsigned int)axis, (unsigned int)extent};
    return forward34C30.run(args);
}

static void testForwardSwept(unsigned int test)
{
    I3dVector sphere, axis, extent;
    sweptInputs(test, sphere, axis, extent);
    func_00234C30(sphere, axis, extent);
}

static unsigned int clipPoint(const I3dVector point)
{
    float limit = fabsf(vuInput(point[3]));
    unsigned int flags = 0;
    for (int axis = 0; axis < 3; ++axis) {
        float x = vuInput(point[axis]);
        if (x > limit)
            flags |= 1u << (2 * axis);
        if (x < -limit)
            flags |= 2u << (2 * axis);
    }
    return flags;
}

extern unsigned int i3dClipPair(unsigned int flags);

static unsigned int clipSegment(void *, const void *first, const void *second)
{
    unsigned int flags = clipPoint((const float *)first) << 6 | clipPoint((const float *)second);
    return i3dClipPair(flags);
}

static const I3dKernel clip1DB60(0x0021DB60, I3dKernel::Integer, 0,
                                sizeof(I3dVector), sizeof(I3dVector), clipSegment);

unsigned int func_0021DB60(const I3dVector a, const I3dVector b)
{
    return clip1DB60.run(0, a, b);
}

extern const I3dVector D_003026B0, D_003026C0;
extern unsigned long long i3dPackXyzWord(int, int, int);
extern unsigned long long i3dPackRgbaqWord(int, int, int, int, float);
extern unsigned long long i3dPackFloatPairWord(float, float);
extern unsigned long long *i3dWriteFlatLinePacket(unsigned long long *, unsigned long long, unsigned long long, unsigned long long);
extern unsigned long long *i3dWriteGouraudLinePacket(unsigned long long *, unsigned long long,
                                                      unsigned long long, unsigned long long, unsigned long long);
extern unsigned long long *i3dWriteGouraudStLinePacket(unsigned long long *, unsigned long long,
                                                       unsigned long long, unsigned long long, unsigned long long,
                                                       unsigned long long, unsigned long long);

// Clip position and the enabled attributes together. The VU rounds each
// product before summing it, including the two contributions to w.
static bool clipStrip(I3dVector first[3], I3dVector second[3], bool textured, bool colored)
{
    for (int plane = 5; plane >= 0; --plane) {
        unsigned int flags = func_0021DB60(first[0], second[0]);
        bool a = (flags & (64u << plane)) != 0;
        bool b = (flags & (1u << plane)) != 0;
        if (a && b)
            return false;
        if (!a && !b)
            continue;
        int axis = plane / 2;
        float sign = plane & 1 ? 1.0f : -1.0f;
        float left = vuAdd(first[0][axis], vuMul(first[0][3], sign));
        float right = vuAdd(second[0][axis], vuMul(second[0][3], sign));
        float weight = fabsf(vuRound((double)left / vuAdd(right, -left)));
        I3dVector *out = a ? first : second;
        func_00237480(out[0], second[0], first[0], weight);
        if (textured)
            func_00237480(out[1], second[1], first[1], weight);
        if (colored)
            func_00237480(out[2], second[2], first[2], weight);
    }
    return true;
}

static unsigned long long stripPosition(const I3dMatrix viewport, const I3dVector position)
{
    I3dVector screen;
    transformVector(screen, viewport, position);
    float inverse = vuReciprocal(screen[3]);
    int xyz[3];
    for (int i = 0; i < 3; ++i)
        xyz[i] = fixedComponent(vuMul(screen[i], inverse), 16.0f);
    return i3dPackXyzWord(xyz[0], xyz[1], xyz[2]);
}

static unsigned int emitStrip(const unsigned int *args)
{
    unsigned long long *packet = (unsigned long long *)i3dAddress(args[0]);
    const I3dRenderStage &stage = *(const I3dRenderStage *)i3dAddress(args[1]);
    const I3dMatrix *local = (const I3dMatrix *)i3dAddress(args[2]);
    int count = args[3];
    const I3dVector *st = (const I3dVector *)i3dAddress(args[4]);
    const I3dVector *colors = (const I3dVector *)i3dAddress(args[5]);
    const I3dVector *points = (const I3dVector *)i3dAddress(args[6]);
    const unsigned char *hidden = (const unsigned char *)i3dAddress(args[7]);
    const I3dViewState &view = *stage.m_viewState;
    I3dMatrix matrix;
    if (local) {
        vuProduct(matrix, view.m_viewMatrix, *local);
        vuProduct(matrix, view.m_projMatrix, matrix);
    } else {
        vuProduct(matrix, view.m_projMatrix, view.m_viewMatrix);
    }
    VuFloatMode mode;
    for (int i = 1; i < count; ++i) {
        if (hidden && hidden[i])
            continue;
        I3dVector endpoints[2][3];
        for (int j = 0; j < 2; ++j) {
            int index = i - 1 + j;
            transformVector(endpoints[j][0], matrix, points[index]);
            if (st)
                memcpy(endpoints[j][1], st[index], sizeof(I3dVector));
            if (colors) {
                const float *scale = st ? D_003026B0 : D_003026C0;
                for (int lane = 0; lane < 4; ++lane) {
                    float color = colors[index][lane];
                    color = color > 0.0f ? color : 0.0f;
                    endpoints[j][2][lane] = vuMul(color < 1.0f ? color : 1.0f, scale[lane]);
                }
            }
        }
        if (endpoints[0][0][3] < 0 && endpoints[1][0][3] < 0)
            continue;
        if (!clipStrip(endpoints[0], endpoints[1], st != 0, colors != 0))
            continue;
        unsigned long long xyz[2], rgba[2], tex[2];
        for (int j = 0; j < 2; ++j) {
            xyz[j] = stripPosition(view.m_viewportMatrix, endpoints[j][0]);
            int channels[4] = {255, 255, 255, 128};
            if (colors)
                toInteger(channels, endpoints[j][2], 0);
            float q = st ? endpoints[j][1][2] : 1.0f;
            rgba[j] = i3dPackRgbaqWord(channels[0], channels[1], channels[2], channels[3], q);
            if (st)
                tex[j] = i3dPackFloatPairWord(endpoints[j][1][0], endpoints[j][1][1]);
        }
        if (st)
            packet = i3dWriteGouraudStLinePacket(packet, xyz[0], xyz[1], tex[0], tex[1], rgba[0], rgba[1]);
        else if (colors)
            packet = i3dWriteGouraudLinePacket(packet, xyz[0], xyz[1], rgba[0], rgba[1]);
        else
            packet = i3dWriteFlatLinePacket(packet, xyz[0], xyz[1], rgba[0]);
    }
    return args[0] + (packet - (unsigned long long *)i3dAddress(args[0])) * sizeof(*packet);
}

static void stripOutputs(const unsigned int *args, I3dWrites &writes)
{
    int count = args[3];
    unsigned int words = args[4] ? 12 : args[5] ? 10 : 8;
    if (count > 1)
        writes.add(i3dAddress(args[0]), (count - 1) * words * sizeof(unsigned long long));
}

static void testStrip(unsigned int test);
static const I3dWideKernel strip1DD10(0x0021DD10, emitStrip, stripOutputs, testStrip,
                                     -1, I3dWideKernel::Returns);

extern "C" void *func_0021DD10(void *packet, I3dRenderStage *stage, const I3dMatrix *local, int count,
                              const I3dVector *st, const I3dVector *colors, const I3dVector *points,
                              const unsigned char *hidden)
{
    unsigned int args[8] = {(unsigned int)packet, (unsigned int)stage, (unsigned int)local, (unsigned int)count,
                            (unsigned int)st, (unsigned int)colors, (unsigned int)points, (unsigned int)hidden};
    return (void *)strip1DD10.run(args);
}

static void testStrip(unsigned int test)
{
    I3dRenderStage stage = {};
    I3dViewState view = {};
    stage.m_viewState = &view;
    identity(view.m_viewMatrix, 0, 0);
    identity(view.m_projMatrix, 0, 0);
    identity(view.m_viewportMatrix, 0, 0);
    view.m_viewportMatrix[3][0] = view.m_viewportMatrix[3][1] = 2048.0f;
    I3dVector points[5], colors[5], st[5];
    unsigned char flags[5] = {};
    unsigned long long packet[48] = {};
    for (int i = 0; i < 5; ++i) {
        collisionInputs(test + i, points[i], st[i], colors[i]);
        points[i][3] = 1;
        flags[i] = (test + i) % 7 == 0;
    }
    if (test < 4)
        memset(points[0], 0, sizeof(I3dVector));
    if (test == 4)
        points[0][0] = 1.0e30f;
    if (test == 5) {
        I3dFloat value;
        value.bits = 0x7FC00000u;
        colors[0][0] = value.value;
    }
    func_0021DD10(packet, &stage, test & 4 ? &view.m_viewMatrix : 0, test % 6,
                  test & 1 ? st : 0, test & 2 ? colors : 0, points, test & 8 ? flags : 0);
}

// Squared distance between two finite segments. The EE evaluates a
// different quadratic on each edge of the unit square of parameters.
struct SegmentDistance {
    float a, b, c, d, e, f;
    float s, t;

    float corner(bool first)
    {
        float twice = first ? vuAdd(vuAdd(b, e), d) : vuAdd(vuAdd(b, d), e);
        return vuAdd(vuAdd(vuAdd(a, c), f), -vuAdd(twice, twice));
    }

    float firstEdge(bool end)
    {
        s = end ? 1.0f : 0.0f;
        float projection = end ? vuAdd(b, e) : e;
        if (projection <= 0.0f) {
            t = 0.0f;
            return end ? vuAdd(vuAdd(a, -vuAdd(d, d)), f) : f;
        }
        if (projection >= c) {
            t = 1.0f;
            return end ? corner(true) : vuAdd(vuAdd(c, -vuAdd(e, e)), f);
        }
        t = vuRound((double)projection / c);
        float term = vuMul(projection, t);
        return end ? vuAdd(vuAdd(vuAdd(a, -term), -vuAdd(d, d)), f) : vuAdd(f, -term);
    }

    float secondEdge(bool end)
    {
        t = end ? 1.0f : 0.0f;
        float projection = end ? vuAdd(b, d) : d;
        if (projection <= 0.0f) {
            s = 0.0f;
            return end ? vuAdd(vuAdd(c, -vuAdd(e, e)), f) : f;
        }
        if (projection >= a) {
            s = 1.0f;
            return end ? corner(false) : vuAdd(vuAdd(a, -vuAdd(d, d)), f);
        }
        s = vuRound((double)projection / a);
        float term = vuMul(projection, s);
        return end ? vuAdd(vuAdd(vuAdd(c, -term), -vuAdd(e, e)), f) : vuAdd(f, -term);
    }

    float parallel()
    {
        s = t = 0;
        if (b <= 0.0f) {
            if (d < 0.0f)
                return f;
            if (d <= a) {
                // The EE division saturates even for the degenerate 0/0 case.
                s = a == 0.0f ? vuReciprocal(d) : vuRound((double)d / a);
                return vuAdd(f, -vuMul(d, s));
            }
            s = 1;
            float excess = vuAdd(a, -d);
            if (excess <= b) {
                t = 1;
                return corner(false);
            }
            t = vuRound((double)excess / b);
            float base = vuAdd(vuAdd(a, -vuAdd(d, d)), f);
            float term = vuAdd(vuMul(c, t), -vuAdd(vuAdd(b, e), vuAdd(b, e)));
            return vuAdd(base, vuMul(t, term));
        }
        if (d >= a) {
            s = 1;
            return vuAdd(vuAdd(a, -vuAdd(d, d)), f);
        }
        if (d >= 0)
            return secondEdge(false);
        if (b <= -d) {
            t = 1;
            return vuAdd(vuAdd(c, -vuAdd(e, e)), f);
        }
        t = vuRound((double)-d / b);
        return vuAdd(f, vuMul(t, vuAdd(vuMul(c, t), -vuAdd(e, e))));
    }

    float solve()
    {
        float determinant = fabsf(vuAdd(vuMul(a, c), -vuMul(b, b)));
        if (determinant < 0.0001f)
            return parallel();
        s = vuAdd(vuMul(c, d), vuMul(b, e));
        t = vuAdd(vuMul(a, e), vuMul(b, d));
        if (s < 0.0f) {
            if (t < 0.0f && d >= 0.0f)
                return secondEdge(false);
            if (t > determinant && vuAdd(b, d) >= 0.0f)
                return secondEdge(true);
            return firstEdge(false);
        }
        if (s > determinant) {
            if (t < 0.0f && d < a)
                return secondEdge(false);
            if (t > determinant && vuAdd(b, d) < a)
                return secondEdge(true);
            return firstEdge(true);
        }
        if (t < 0.0f || t > determinant)
            return secondEdge(t > determinant);
        float inverse = vuReciprocal(determinant);
        s = vuMul(s, inverse);
        t = vuMul(t, inverse);
        float u = vuAdd(vuAdd(vuMul(a, s), -vuMul(b, t)), -vuAdd(d, d));
        float v = vuAdd(vuAdd(vuMul(c, t), -vuMul(b, s)), -vuAdd(e, e));
        return vuAdd(vuAdd(vuMul(s, u), vuMul(t, v)), f);
    }
};

static unsigned int segmentDistance(const unsigned int *args)
{
    const float *p = (const float *)i3dAddress(args[0]);
    const float *u = (const float *)i3dAddress(args[1]);
    const float *q = (const float *)i3dAddress(args[2]);
    const float *v = (const float *)i3dAddress(args[3]);
    I3dVector delta;
    subtractVector(delta, q, p);
    SegmentDistance distance = {dotXYZ(u, u), dotXYZ(u, v), dotXYZ(v, v),
                                dotXYZ(delta, u), -dotXYZ(delta, v), dotXYZ(delta, delta), 0, 0};
    I3dFloat result;
    result.value = fabsf(distance.solve());
    if (args[4])
        *(float *)i3dAddress(args[4]) = distance.s;
    if (args[5])
        *(float *)i3dAddress(args[5]) = distance.t;
    return result.bits;
}

static void distanceOutputs(const unsigned int *args, I3dWrites &writes)
{
    for (int i = 4; i < 6; ++i)
        if (args[i])
            writes.add(i3dAddress(args[i]), sizeof(float));
}

static void testSegmentDistance(unsigned int test);
static const I3dWideKernel distance34390(0x00234390, segmentDistance, distanceOutputs, testSegmentDistance,
                                        -1, I3dWideKernel::Returns | I3dWideKernel::FloatReturn);

float func_00234390(const I3dVector p, const I3dVector u, const I3dVector q, const I3dVector v,
                    float *s, float *t)
{
    unsigned int args[8] = {(unsigned int)p, (unsigned int)u, (unsigned int)q, (unsigned int)v,
                            (unsigned int)s, (unsigned int)t};
    I3dFloat result;
    result.bits = distance34390.run(args);
    return result.value;
}

static void testSegmentDistance(unsigned int test)
{
    I3dVector p, u, q, v, extent;
    sweptInputs(test, p, u, extent);
    collisionInputs(test + 1001, q, v, extent);
    if (test % 16 == 9)
        memcpy(v, u, sizeof v);
    if (test % 16 == 10)
        for (int i = 0; i < 3; ++i)
            v[i] = -u[i];
    if (test % 16 == 11)
        memset(v, 0, sizeof v);
    if (test % 16 == 12)
        memcpy(q, p, sizeof q);
    float s = 0, t = 0;
    func_00234390(p, u, q, v, test % 5 ? &s : 0, test % 7 ? &t : 0);
}

struct TriangleShape {
    I3dVector vertex[3], edge[3], normal;
    const float *shape;
    unsigned short *triangle;
    I3dVector *vertices;
    I3cQuery *query;
    unsigned int node;
    bool twoSided;

    void load(const unsigned int *args)
    {
        shape = (const float *)i3dAddress(args[0]);
        triangle = (unsigned short *)i3dAddress(args[1]);
        vertices = (I3dVector *)i3dAddress(args[2]);
        query = (I3cQuery *)i3dAddress(args[3]);
        node = args[4] << 16;
        twoSided = (args[5] & 255) != 0;
        const float *scale = (const float *)i3dAddress(args[6]);
        for (int i = 0; i < 3; ++i) {
            memcpy(vertex[i], vertices[triangle[i]], sizeof(I3dVector));
            if (scale)
                for (int lane = 0; lane < 3; ++lane)
                    vertex[i][lane] = vuMul(vertex[i][lane], scale[lane]);
        }
        for (int i = 0; i < 3; ++i)
            subtractVector(edge[i], vertex[(i+1)%3], vertex[i]);
        vuCross(normal, edge[0], edge[1]);
        normal[3] = 0;
    }

    unsigned int report(int feature, I3dVector hit)
    {
        if (!query->m_func)
            return 1;
        return query->m_func(query, (void *)(node | feature), triangle, vertices, normal, hit)
            ? 1 : (unsigned int)-1;
    }
};

static unsigned int sphereTriangle(const unsigned int *args)
{
    TriangleShape tri;
    tri.load(args);
    I3dVector &normal = tri.normal;
    float scale = vuReciprocal(vuRound(sqrt((double)dotXYZ(normal, normal))));
    for (int lane = 0; lane < 3; ++lane)
        normal[lane] = vuMul(normal[lane], scale);
    float distance = vuAdd(dotXYZ(normal, tri.shape), -dotXYZ(normal, tri.vertex[0]));
    float radius = vuInput(tri.shape[3]);
    if (distance < -radius || distance > (tri.twoSided ? radius : 0.0f))
        return 0;
    normal[3] = -distance;
    I3dVector relative[3], hit;
    bool inside = true;
    for (int i = 0; i < 3; ++i) {
        subtractVector(relative[i], tri.shape, tri.vertex[i]);
        I3dVector side;
        vuCross(side, tri.edge[i], normal);
        if (dotXYZ(side, relative[i]) >= 0.0f)
            inside = false;
    }
    if (inside) {
        for (int lane = 0; lane < 3; ++lane)
            hit[lane] = vuAdd(tri.shape[lane], -vuMul(normal[lane], distance));
        hit[3] = radius == 0 ? 0 : vuRound((double)fabsf(distance) / radius);
        return tri.report(3, hit);
    }
    float radiusSq = vuMul(radius, radius);
    float best = radiusSq;
    int feature = -1;
    for (int i = 0; i < 3; ++i) {
        float projection = dotXYZ(relative[i], tri.edge[i]);
        I3dVector point;
        int kind = i;
        if (projection <= 0)
            memcpy(point, tri.vertex[i], sizeof point);
        else {
            float length = dotXYZ(tri.edge[i], tri.edge[i]);
            if (length == 0)
                continue;
            if (projection >= length)
                memcpy(point, tri.vertex[(i+1)%2], sizeof point);
            else {
                float t = vuRound((double)projection / length);
                for (int lane = 0; lane < 4; ++lane)
                    point[lane] = vuAdd(vuMul(tri.edge[i][lane], t), tri.vertex[i][lane]);
                kind += 16;
            }
        }
        I3dFloat value;
        value.bits = distanceSquared(0, tri.shape, point);
        if (value.value <= best) {
            best = value.value;
            feature = kind;
            memcpy(hit, point, sizeof hit);
        }
    }
    if (feature < 0)
        return 0;
    hit[3] = radiusSq == 0 ? vuReciprocal(0) : vuRound((double)best / radiusSq);
    return tri.report(feature, hit);
}

static void testSphereTriangle(unsigned int test);
static const I3dWideKernel sphere31528(0x00231528, sphereTriangle, rayOutputs, testSphereTriangle, -1,
                                      I3dWideKernel::Returns, checkRay);

int func_00231528(const float *shape, unsigned short *triangle, I3dVector *vertices, I3cQuery *query,
                  int node, unsigned char twoSided, I3dMatrix *scale)
{
    unsigned int args[8] = {(unsigned int)shape, (unsigned int)triangle, (unsigned int)vertices,
                            (unsigned int)query, (unsigned int)node, twoSided, (unsigned int)scale};
    return sphere31528.run(args);
}

static void testShapeTriangle(const I3dWideKernel &kernel, unsigned int test)
{
    I3dVector vertices[3] = {{0, 0, 0, 1}, {1, 0, 0, 1}, {0, 1, 0, 1}};
    I3dVector shape[2], extent;
    I3dMatrix scale = {};
    identity(scale, 0, 0);
    unsigned short indices[3] = {0, 1, 2};
    I3cQuery query = {};
    RayHit hit = {};
    query.m_user = &hit;
    query.m_func = captureRay;
    sweptInputs(test, shape[0], shape[1], extent);
    if (test >= 8)
        shape[0][3] = fabsf(shape[0][3]);
    if (test % 16 == 11)
        memcpy(vertices[2], vertices[1], sizeof(I3dVector));
    if (test % 16 == 12) {
        shape[0][0] = shape[0][1] = 0.25f;
        shape[0][2] = 0;
    }
    if (test % 16 == 13)
        shape[0][3] = 0;
    if (test & 4)
        scale[0][0] = 1.5f;
    unsigned int args[8] = {(unsigned int)shape, (unsigned int)indices, (unsigned int)vertices,
                            (unsigned int)&query, test, test & 1, test & 4 ? (unsigned int)&scale : 0, test % 3};
    kernel.run(args);
}

static void testSphereTriangle(unsigned int test)
{
    testShapeTriangle(sphere31528, test);
}

static float edgeDistance(const TriangleShape &tri, int edge, int mode, float &position)
{
    const float *direction = tri.shape + 4;
    const float *side = tri.edge[edge];
    I3dVector delta;
    subtractVector(delta, tri.vertex[edge], tri.shape);
    SegmentDistance line = {dotXYZ(direction, direction), dotXYZ(direction, side), dotXYZ(side, side),
                            dotXYZ(delta, direction), -dotXYZ(delta, side), dotXYZ(delta, delta), 0, 0};
    float determinant = fabsf(vuAdd(vuMul(line.a, line.c), -vuMul(line.b, line.b)));
    float result;
    if (mode == 2) {
        result = line.solve();
    } else if (determinant < 0.0001f) {
        if (mode == 0 || line.b < 0) {
            line.t = 0;
            line.s = mode && line.d <= 0 ? 0 : vuRound((double)line.d / line.a);
            result = vuAdd(line.f, -vuMul(line.d, line.s));
        } else {
            float projection = vuAdd(line.b, line.d);
            line.t = 1;
            line.s = projection <= 0 ? 0 : vuRound((double)projection / line.a);
            result = vuAdd(vuAdd(vuAdd(line.c, -vuMul(projection, line.s)), -vuAdd(line.e, line.e)), line.f);
        }
    } else {
        line.s = vuAdd(vuMul(line.c, line.d), vuMul(line.b, line.e));
        line.t = vuAdd(vuMul(line.a, line.e), vuMul(line.b, line.d));
        if (mode && line.s < 0 && (line.t <= 0 ? line.d < 0 : line.t <= determinant || vuAdd(line.b, line.d) <= 0)) {
            result = line.firstEdge(false);
        } else if (line.t < 0 || line.t > determinant) {
            bool end = line.t > determinant;
            float projection = end ? vuAdd(line.b, line.d) : line.d;
            line.t = end ? 1 : 0;
            line.s = mode && projection <= 0 ? 0 : vuRound((double)projection / line.a);
            float term = vuMul(projection, line.s);
            result = end ? vuAdd(vuAdd(vuAdd(line.c, -term), -vuAdd(line.e, line.e)), line.f)
                         : vuAdd(line.f, -term);
        } else {
            float inverse = vuReciprocal(determinant);
            line.s = vuMul(line.s, inverse);
            line.t = vuMul(line.t, inverse);
            float u = vuAdd(vuAdd(vuMul(line.a, line.s), -vuMul(line.b, line.t)), -vuAdd(line.d, line.d));
            float v = vuAdd(vuAdd(vuMul(line.c, line.t), -vuMul(line.b, line.s)), -vuAdd(line.e, line.e));
            result = vuAdd(vuAdd(vuMul(line.s, u), vuMul(line.t, v)), line.f);
        }
    }
    position = line.t;
    return fabsf(result);
}

static void pointAlong(I3dVector point, const float *start, const float *axis, float t)
{
    for (int i = 0; i < 4; ++i)
        point[i] = vuAdd(vuMul(axis[i], t), start[i]);
}

static bool insideTriangle(const TriangleShape &tri, const I3dVector point, int &outside, bool includeBoundary)
{
    for (int i = 0; i < 3; ++i) {
        I3dVector side, delta;
        vuCross(side, tri.edge[i], tri.normal);
        subtractVector(delta, point, tri.vertex[i]);
        float distance = dotXYZ(side, delta);
        if (distance > 0 || (!includeBoundary && distance == 0)) {
            outside = i;
            return false;
        }
    }
    return true;
}

static unsigned int sweptTriangle(const unsigned int *args)
{
    TriangleShape tri;
    tri.load(args);
    const float *axis = tri.shape + 4;
    int mode = args[7];
    float approach = mode ? 0 : dotXYZ(tri.normal, axis);
    if (!tri.twoSided && approach < 0)
        return 0;
    float plane = dotXYZ(tri.normal, tri.vertex[0]);
    float start = vuAdd(dotXYZ(tri.normal, tri.shape), -plane);
    if (!tri.twoSided && start > 0)
        return 0;
    if (mode)
        approach = -start;
    I3dVector end, point, hit;
    pointAlong(end, tri.shape, axis, 1.0f);
    float finish = vuAdd(dotXYZ(tri.normal, end), -plane);
    float denominator = vuAdd(start, -finish);
    float t = 0;
    if (mode == 2 && vuMul(start, finish) >= 0) {
        float limit = vuMul(tri.shape[3], vuRound(sqrt((double)dotXYZ(tri.normal, tri.normal))));
        if (limit < fabsf(start) && limit < fabsf(finish))
            return 0;
        t = fabsf(start) < fabsf(finish) ? 0 : 1;
    } else if (denominator != 0) {
        t = vuRound((double)start / denominator);
    }
    pointAlong(point, tri.shape, axis, t);
    float time = t;
    int feature;
    // In line mode the preceding dot-product call has overwritten vf4
    // with the normal. The first edge test then has a zero cross product.
    if (mode != 0 && insideTriangle(tri, point, feature, false)) {
        I3dVector delta;
        subtractVector(delta, point, tri.vertex[0]);
        normalizeVector(tri.normal, tri.normal, 0);
        float distance = dotXYZ(tri.normal, delta);
        for (int i = 0; i < 3; ++i)
            hit[i] = vuAdd(point[i], -vuMul(tri.normal[i], distance));
        feature = 3;
    } else {
        float radiusSq = vuMul(tri.shape[3], tri.shape[3]);
        for (feature = 0; feature < 3; ++feature) {
            I3dVector cross;
            vuCross(cross, tri.edge[feature], axis);
            if (dotXYZ(cross, cross) < D_002DB630)
                continue;
            if (edgeDistance(tri, feature, mode, t) > radiusSq)
                continue;
            pointAlong(hit, tri.vertex[feature], tri.edge[feature], t);
            if (t != 0 && t != 1)
                feature |= 16;
            break;
        }
        if (feature == 3)
            return 0;
    }
    const I3dMatrix *scale = (const I3dMatrix *)i3dAddress(args[6]);
    if (scale)
        for (int i = 0; i < 3; ++i)
            hit[i] = vuMul(hit[i], (*scale)[1][i]);
    hit[3] = time;
    tri.normal[3] = approach;
    return tri.report(feature, hit);
}

static void testSweptTriangle(unsigned int test);
static const I3dWideKernel triangle31948(0x00231948, sweptTriangle, rayOutputs, testSweptTriangle, -1,
                                        I3dWideKernel::Returns, checkRay);

int func_00231948(const float *shape, unsigned short *triangle, I3dVector *vertices, I3cQuery *query,
                  int node, unsigned char twoSided, I3dMatrix *scale, int mode)
{
    unsigned int args[8] = {(unsigned int)shape, (unsigned int)triangle, (unsigned int)vertices,
                            (unsigned int)query, (unsigned int)node, twoSided, (unsigned int)scale,
                            (unsigned int)mode};
    return triangle31948.run(args);
}

static void testSweptTriangle(unsigned int test)
{
    testShapeTriangle(triangle31948, test);
}

static float rayCapsuleTime(const I3dVector start, const I3dVector direction,
                           const I3dVector capsule, const I3dVector axis)
{
    I3dVector u, v, w, delta, ray, local;
    normalizeVector(w, axis, 0);
    int k = fabsf(w[0]) >= fabsf(w[1]) ? 0 : 1;
    float scale = vuReciprocal(vuRound(sqrt((double)vuAdd(vuMul(w[k], w[k]), vuMul(w[2], w[2])))));
    u[1-k] = 0;
    u[k] = vuMul(k == 0 ? -w[2] : w[2], scale);
    u[2] = vuMul(k == 0 ? w[0] : -w[1], scale);
    vuCross(v, w, u);
    ray[0] = dotXYZ(u, direction);
    ray[1] = dotXYZ(v, direction);
    ray[2] = dotXYZ(w, direction);
    float length = vuRound(sqrt((double)dotXYZ(ray, ray)));
    float inverse = vuReciprocal(length);
    for (int i = 0; i < 3; ++i)
        ray[i] = vuMul(ray[i], inverse);
    subtractVector(delta, start, capsule);
    local[0] = dotXYZ(u, delta);
    local[1] = dotXYZ(v, delta);
    local[2] = dotXYZ(w, delta);
    float radiusSq = vuMul(capsule[3], capsule[3]);
    float axisLength = vuRound(sqrt((double)dotXYZ(axis, axis)));
    float z = local[2], dz = ray[2];
    float xy = vuAdd(vuMul(local[0], local[0]), vuMul(local[1], local[1]));
    if (fabsf(dz) >= 0.9999998808f || length < 1e-7f) {
        float dot = dotXYZ(direction, axis);
        float disc = vuAdd(vuAdd(radiusSq, -vuMul(local[0], local[0])), -vuMul(local[1], local[1]));
        if (disc < 0 || dot == 0)
            return 0;
        float root = vuRound(sqrt((double)disc));
        float near = dot < 0 ? vuAdd(vuAdd(z, -root), -axisLength) : -vuAdd(root, z);
        return near < 0 ? 0 : vuMul(near, inverse);
    }
    float a = vuAdd(vuMul(ray[0], ray[0]), vuMul(ray[1], ray[1]));
    float b = vuAdd(vuMul(local[0], ray[0]), vuMul(local[1], ray[1]));
    float c = vuAdd(xy, -radiusSq);
    float nearest = 0;
    bool found = false;
    for (int part = 0; part < 3; ++part) {
        if (part == 1) {
            a = 1;
            b = vuAdd(b, vuMul(z, dz));
            c = vuAdd(c, vuMul(z, z));
        } else if (part == 2) {
            b = vuAdd(b, -vuMul(dz, axisLength));
            c = vuAdd(c, vuMul(axisLength, vuAdd(axisLength, -vuAdd(z, z))));
        }
        float disc = vuAdd(vuMul(b, b), -vuMul(a, c));
        if (disc < 0) {
            if (part == 0)
                return 0;
            continue;
        }
        float root = vuRound(sqrt((double)disc));
        for (int sign = -1; sign <= 1; sign += 2) {
            float numerator = vuAdd(-b, sign < 0 ? -root : root);
            float t = disc == 0 ? vuRound((double)numerator / a) : vuMul(numerator, vuReciprocal(a));
            float height = vuAdd(z, vuMul(t, dz));
            bool valid = part == 0 ? height >= 0 && height <= axisLength
                       : part == 1 ? height <= 0 : height >= axisLength;
            if (valid && (!found || t < nearest)) {
                found = true;
                nearest = t;
            }
        }
    }
    return found && nearest >= 0 ? vuMul(nearest, inverse) : 0;
}

static unsigned int alternateTriangle(const unsigned int *args)
{
    TriangleShape tri;
    tri.load(args);
    const float *axis = tri.shape + 4;
    const I3dMatrix *scale = (const I3dMatrix *)i3dAddress(args[6]);
    if (scale)
        for (int i = 0; i < 3; ++i)
            tri.vertex[i][3] = vuMul(tri.vertex[i][3], (*scale)[0][3]);
    if (dotXYZ(tri.normal, axis) < 0)
        return 0;
    normalizeVector(tri.normal, tri.normal, 0);
    I3dVector delta, end, plane, center, hit;
    subtractVector(delta, tri.shape, tri.vertex[0]);
    if (dotXYZ(tri.normal, delta) > 0)
        return 0;
    float radius = vuInput(tri.shape[3]);
    pointAlong(plane, tri.vertex[0], tri.normal, -radius);
    pointAlong(end, tri.shape, axis, 1.0f);
    float offset = dotXYZ(tri.normal, plane);
    float start = vuAdd(dotXYZ(tri.normal, tri.shape), -offset);
    float finish = vuAdd(dotXYZ(tri.normal, end), -offset);
    float denominator = vuAdd(start, -finish);
    float time = denominator == 0 ? vuReciprocal(copysignf(start, denominator) * copysignf(1.0f, start))
                                  : vuRound((double)start / denominator);
    if (time < 0)
        time = 0;
    pointAlong(center, tri.shape, axis, time);
    int feature;
    if (insideTriangle(tri, center, feature, true)) {
        subtractVector(delta, center, tri.vertex[0]);
        float distance = dotXYZ(tri.normal, delta);
        pointAlong(hit, center, tri.normal, -distance);
        feature = 3;
    } else {
        float radiusSq = vuMul(radius, radius);
        for (; feature < 3; ++feature) {
            float position;
            if (edgeDistance(tri, feature, 1, position) >= radiusSq)
                continue;
            int side = feature;
            I3dVector capsule;
            memcpy(capsule, tri.vertex[feature], sizeof capsule);
            capsule[3] = radius;
            if (position <= 0)
                memcpy(hit, tri.vertex[feature], sizeof hit);
            else if (position >= 1) {
                memcpy(hit, tri.vertex[(feature+1)%3], sizeof hit);
                feature = (feature+1)%3;
            } else {
                pointAlong(hit, tri.vertex[feature], tri.edge[feature], position);
                feature |= 16;
            }
            time = rayCapsuleTime(tri.shape, axis, capsule, tri.edge[side]);
            break;
        }
        if (feature == 3)
            return 0;
    }
    if (scale)
        for (int i = 0; i < 3; ++i)
            hit[i] = vuMul(hit[i], (*scale)[1][i]);
    hit[3] = time;
    tri.normal[3] = 1;
    return tri.report(feature, hit);
}

static void testAlternateTriangle(unsigned int test);
static const I3dWideKernel triangle32BE8(0x00232BE8, alternateTriangle, rayOutputs, testAlternateTriangle, -1,
                                        I3dWideKernel::Returns, checkRay);

int func_00232BE8(const float *shape, unsigned short *triangle, I3dVector *vertices, I3cQuery *query,
                  int node, unsigned char twoSided, I3dMatrix *scale)
{
    unsigned int args[8] = {(unsigned int)shape, (unsigned int)triangle, (unsigned int)vertices,
                            (unsigned int)query, (unsigned int)node, twoSided, (unsigned int)scale};
    return triangle32BE8.run(args);
}

static void testAlternateTriangle(unsigned int test)
{
    testShapeTriangle(triangle32BE8, test);
}
