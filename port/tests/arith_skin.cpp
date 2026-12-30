// The arithmetic test's part for the loops of i3d/i3dskin.h: bodies bent by their bones, and products of matrices. A Cortex-A9
// has them written by hand; every processor must give the same, and the quicker loop what the other one gives.
#include "i3d/i3dskin.h"

#include "arith.h"

#include <initializer_list>

static float number(Random &r, bool any)
{
    I3dFloat x;
    x.bits = any ? r.number() : r.usual(110, 24);
    return x.value;
}

void test_skin()
{
    static SkinPad pad __attribute__((aligned(16))), other __attribute__((aligned(16)));
    static SkinInfluence influences[256];
    Random r(4711);
    group("skin", "part");
    for (int test = 0; test < 600; test++) {
        const bool any = test % 4 == 3;                     // infinities and denormals too
        const unsigned int vertices = 3 + r.below(126);
        for (I3dVector *v : {pad.positions, pad.normals})
            for (unsigned int k = 0; k < 4 * vertices; k++)
                v[k / 4][k % 4] = number(r, any && r.below(8) == 0);
        memset(pad.skinnedPositions, 0, sizeof pad.skinnedPositions);
        memset(pad.skinnedNormals, 0, sizeof pad.skinnedNormals);
        for (int part = 0; part < 3; part++) {
            const int count = (int)r.below(test % 8 ? 90 : 5);
            bool again = false;                             // one that comes again too soon loses a sum
            for (int k = 0; k < count; k++) {
                unsigned int vertex = r.below(vertices);
                while (test % 5 && ((k && influences[k - 1].offset / 16 == vertex) || (k > 1 && influences[k - 2].offset / 16 == vertex)))
                    vertex = (vertex + 1) % vertices;
                again |= (k && influences[k - 1].offset / 16 == vertex) || (k > 1 && influences[k - 2].offset / 16 == vertex);
                influences[k].offset = 16 * vertex + r.below(16);
                influences[k].weight = number(r, any && r.below(30) == 0);
            }
            I3dMatrix position, normal;
            for (I3dVector *m : {position, normal})
                for (int k = 0; k < 16; k++)
                    m[k / 4][k % 4] = number(r, any && r.below(8) == 0);
            bool finite = true;
            for (const I3dVector *v : {pad.positions, pad.normals})
                for (unsigned int k = 0; k < 4 * vertices; k++) {
                    I3dFloat x;
                    x.value = v[k / 4][k % 4];
                    finite &= (x.bits & 0x7F800000u) != 0x7F800000u;
                }
            other = pad;
            {
                VuFloatMode mode;
                skinPart(&pad, influences, count, position, normal, finite);
                skinPart(&other, influences, count, position, normal, false);
            }
            value(finite && !again);
            value(memcmp(&pad, &other, sizeof pad) != 0);   // 0: the same
        }
        row();
        values(pad.skinnedPositions, (int)(4 * vertices));
        values(pad.skinnedNormals, (int)(4 * vertices));
    }
    group("skin", "product");
    for (int test = 0; test < 3000; test++) {
        I3dMatrix a, b, out;
        for (I3dVector *m : {a, b})
            for (int k = 0; k < 16; k++)
                m[k / 4][k % 4] = number(r, test % 4 == 3);
        {
            VuFloatMode mode;
            productInMode(test % 3 ? out : b, a, b);
        }
        row();
        values(test % 3 ? out : b, 16);
    }
}
