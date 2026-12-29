// utl/utlbtl.cpp: battle helpers: the game's random numbers (a linear
// congruential generator), queries to GamMan about the player, and two
// geometric tests (a rotated line, a cone/range test). Matching
// decompilation. The asserts sit on lines 60-62, 148, 149 and 153 (the
// original file is denser than ours, so #line places them).
// Names are func_<address> because other files call them that way.
#include "ror.h"
#include "game/gamman.h"
#include "mw/i3d.h"
#include "game/gamtrg.h"
#include "sdk/math.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "utl/utlbtl.h"
#include "include_asm.h"
#include "emy/emy.h"

// The __FILE__ string, shared with the asm functions (INCLUDE_RODATA).
#undef ASSERT_FILE
#define ASSERT_FILE D_002E75F8
extern const char D_002E75F8[];     // "utl/utlbtl.cpp"

// Still in other (asm) files.
extern "C" {
int emyManGetState(EmyManager *obj, int a);
// The game's callers leave out the last argument, a float: on the PS2 it is
// what $f12 holds, their own float argument.
#ifdef TARGET_PS2
void gamSetRadius(GamMan *g, int oid);
#define gamSetRadius(theMan, theOID, theValue) gamSetRadius(theMan, theOID)
#else
void gamSetRadius(GamMan *g, int oid, float theValue);
#endif
int gamFindHit(GamMan *, const u_long128 *, unsigned int, unsigned int, int, GamStatOut *);
float gamGetRadius(GamMan *g, unsigned int oid, int *a);   // unk/001D3B44.cpp
int gamGetValue(GamMan *g, unsigned int oid, int kind, void *value);   // unk/001D1BEC.cpp
int i3dTestRayCylinderHit(float *target, float *v, float *origin, float *q);
int i3dTestSphereRayHit(float *target, float *origin, float *q);
int i3dTestSweptSphereSegmentHit(float *origin, float *target, float *v);
int i3dTestSphereSphereHit(float *origin, float *target);
void sceVu0SubVector(float *dst, float *a, float *b);
float acosf(float x);
}

extern unsigned int s_utlBtlRandSeed;     // the random number state
#define sSeed s_utlBtlRandSeed

// 0x00103EDC
extern "C" void utlSetDogHp(int theValue)
{
    int v = theValue;
    gamSetDogStat(&g_gamMan, 0x1B, &v);
}

// 0x00103F08
extern "C" int utlGetDogHp()
{
    int v = 0;
    gamGetDogStat(&g_gamMan, 0x1B, &v);
    return v;
}

// 0x00103F38
extern "C" int utlGetDogMaxHp()
{
    int v = 0;
    gamGetDogStat(&g_gamMan, 0x1C, &v);
    return v;
}

// 0x00103F68
extern "C" int utlIsClrHide(int a)
{
    return emyManIsClrHide(&g_emyManager, a);
}

// 0x00103F88
extern "C" int utlGetHfmHold(int a)
{
    int v = emyManGetHfmHold(&g_emyManager, a);
    if (v != 0) {
        return v;
    }
    return 0;
}

// 0x00103FAC
extern "C" int utlIsEnemyState7(int a)
{
    return emyManGetState(&g_emyManager, a) == 7;
}

// 0x00103FD8
extern "C" int utlIsEnemyState4(int a)
{
    return emyManGetState(&g_emyManager, a) == 4;
}

// The player's object ID, or 0 (an inline method of GamMan in the game).
static inline int utlPlayerOID(GamMan *g)
{
    ObjStat *p = g->getPlayer();
    return p ? p->getOID() : 0;
}

#include "dog/dogentity.h"

// 0x00104004: whether someone is at thePos (gamFindHit), and who.
extern "C" int utlFindHitAt(DogVector *thePos, unsigned int *theOut, float theA)
{
    GamStatOut out;
    DogVector vec = *thePos;
    int oid = utlPlayerOID(&g_gamMan);
    gamSetRadius(&g_gamMan, oid, theA);
    int ret = gamFindHit(&g_gamMan, (const u_long128 *)&vec, oid, 0, 1, &out);
    if (theOut) *theOut = out.m_oid;
    return ret;
}

// 0x001040A0
extern "C" float utlGetPlayerRadius()
{
    int oid = utlPlayerOID(&g_gamMan);
    return gamGetRadius(&g_gamMan, oid, 0);
}

// 0x001040DC
extern "C" void utlSetPlayerRadius(float theValue)
{
    gamSetRadius(&g_gamMan, utlPlayerOID(&g_gamMan), theValue);
}

// 0x0010411C
extern "C" int utlGetUid(int a)
{
    int v = 0;
    gamGetValue(&g_gamMan, a, 2, &v);
    return v;
}

// 0x00104150
extern "C" void func_00104150(int a)
{
    if (a) {
        gamSetObjFlag(&g_gamMan, utlPlayerOID(&g_gamMan), 0x40);
        return;
    }
    gamSetObjFlag(&g_gamMan, utlPlayerOID(&g_gamMan), 0x40);
}

// 0x001041C4: next random number state.
extern "C" void utlRandNext()
{
    sSeed = sSeed * 0x769 + 0x7CF9;
}

// 0x001041E4: random number in [0, n).
extern "C" int utlRandBelow(int n)
{
    utlRandNext();
    return (int)(((long64)sSeed * n) >> 32);
}

// 0x0010421C
extern "C" void utlRandReset()
{
    sSeed = 0xC45330AF;
}

// 0x00104230
extern "C" void utlRandSetSeed(int theSeed)
{
    sSeed = theSeed;
}

// 0x0010423C: random number in [theMin, theMax].
extern "C" int utlRandRange(int theMin, int theMax)
{
    return utlRandBelow(theMax - theMin + 1) + theMin;
}

// 0x0010426C: average of theNum random numbers in [theMin, theMax].
extern "C" int utlRandMean(int theMin, int theMax, int theNum)
{
    int range = theMax - theMin + 1;
    int sum = 0;
    for (int i = 0; i < theNum; i++) sum += utlRandBelow(range);
    return sum / theNum + theMin;
}

// 0x001042EC
extern "C" int utlRandLow(int theMin, int theMax, int theNum)
{
    int sum = 0;
    int d = theMax - theMin;
    int range = d * 2 + 1;
    for (int i = 0; i < theNum; i++) sum += utlRandBelow(range);
    sum /= theNum;
    if (sum < d) sum = d + (d - sum);
    return theMin + (sum - d);
}

// 0x00104394
extern "C" int utlRandHigh(int theMin, int theMax, int theNum)
{
    int sum = 0;
    int d = theMax - theMin;
    int range = d * 2 + 1;
    for (int i = 0; i < theNum; i++) sum += utlRandBelow(range);
    sum /= theNum;
    if (sum > d) sum = d - (sum - d);
    return sum + theMin;
}

// 0x00104438: skewed around theMid.
extern "C" int utlRandAround(int theMin, int theMax, int theMid, int theNum)
{
    if (theMid < utlRandRange(theMin, theMax)) return utlRandHigh(theMin, theMid, theNum);
    return utlRandLow(theMid, theMax, theNum);
}

// 0x001044B8: random float in [a, b] (0 when the draw is 0).
extern "C" float utlRandFloat(float a, float b)
{
    float d = b - a;
    float s = d * 65536.0f;
    int r = utlRandRange(0, (int)s);
    if (r == 0) return 0.0f;
    return (float)r / s * d + a;
}

// 0x0010452C
extern "C" void utlClearHitLine(void *p)
{
    memset(p, 0, 0x28);
}

// 0x0010454C
extern "C" void utlClearHitCone(void *p)
{
    memset(p, 0, 0x14);
}

INCLUDE_RODATA("asm/nonmatchings/utl/utlbtl", D_002E75F8);

// Whether the line (or capsule) from m_origin_pos hits the sphere m_target_pos.
// 0x0010456C
extern "C" int utlHitLine(UtlHitLine *theHitCheck)
{
#line 60
    ASSERT(theHitCheck);
    ASSERT(theHitCheck->m_origin_pos);
    ASSERT(theHitCheck->m_target_pos);
    if (theHitCheck->m_dir) {
        float q[4];
        i3dVuNormalizeVector(q, theHitCheck->m_dir);
        func_00237390(q, q, theHitCheck->m_angle);
        if (theHitCheck->m_scale == 0.0f) {
            return i3dTestSphereRayHit(theHitCheck->m_target_pos, theHitCheck->m_origin_pos, q);
        } else {
            float v[4];
            v[0] = 0.0f;
            v[1] = theHitCheck->m_scale;
            v[2] = 0.0f;
            v[3] = 0.0f;
            return i3dTestRayCylinderHit(theHitCheck->m_target_pos, v, theHitCheck->m_origin_pos, q);
        }
    } else {
        if (theHitCheck->m_scale != 0.0f) {
            float v[4];
            v[0] = 0.0f;
            v[1] = theHitCheck->m_scale;
            v[2] = 0.0f;
            v[3] = 0.0f;
            return i3dTestSweptSphereSegmentHit(theHitCheck->m_origin_pos, theHitCheck->m_target_pos, v);
        } else {
            return i3dTestSphereSphereHit(theHitCheck->m_origin_pos, theHitCheck->m_target_pos);
        }
    }
}

// 0x001046B4
extern "C" int utlHitCone(UtlHitCone *theHitCheck)
{
    int ret = 0;
#line 148
    ASSERT(theHitCheck->m_pos_self);
    ASSERT(theHitCheck->m_pos_aim);
    float aim[4];
    sceVu0SubVector(aim, theHitCheck->m_pos_aim, theHitCheck->m_pos_self);
    sceVu0Normalize(aim, aim);
    float tgt[4];
#line 153
    ASSERT(theHitCheck->m_pos_target);
    sceVu0SubVector(tgt, theHitCheck->m_pos_target, theHitCheck->m_pos_self);
    float dist = sqrtf(tgt[0] * tgt[0] + tgt[1] * tgt[1] + tgt[2] * tgt[2]);
    sceVu0Normalize(tgt, tgt);
    float dot = sceVu0InnerProduct(aim, tgt);
    switch (theHitCheck->m_type) {
    case 3: {
        if (dist > 500.0f) break;
        if (dot <= 0.0f) break;
        float a = acosf(dot);
        int r = utlRandMean(-10000, 10000, 4);
        float t = (float)r / 100.0f;
        t = t * 3.14159265f / 180.0f;
        a = a + t;
        if (dist * tanf(a) <= theHitCheck->m_size) ret = 1;
        break;
    }
    case 0:
        if (dist > 100.0f) break;
        if (dot <= 0.3f) break;
        ret = 1;
        break;
    case 1:
        if (dist > 120.0f) break;
        if (dot <= 0.3f) break;
        ret = 1;
        break;
    case 2: {
        if (theHitCheck->m_size + (float)theHitCheck->m_range < dist) break;
        if (dot <= 0.0f) break;
        float a = acosf(dot);
        if (dist * tanf(a) <= theHitCheck->m_size) ret = 1;
        break;
    }
    }
    return ret;
}

// 0x00104970: cone test, types 0 and 0x100.
extern "C" int utlHitCone2(UtlHitCone *theHitCheck)
{
    int ret = 0;
    float aim[4];
    sceVu0SubVector(aim, theHitCheck->m_pos_aim, theHitCheck->m_pos_self);
    sceVu0Normalize(aim, aim);
    float tgt[4];
    sceVu0SubVector(tgt, theHitCheck->m_pos_target, theHitCheck->m_pos_self);
    float dist = sqrtf(tgt[0] * tgt[0] + tgt[1] * tgt[1] + tgt[2] * tgt[2]);
    sceVu0Normalize(tgt, tgt);
    float dot = sceVu0InnerProduct(aim, tgt);
    switch (theHitCheck->m_type) {
    case 0x100: {
        if (dist > 250.0f) break;
        if (dot <= 0.0f) break;
        float a = acosf(dot);
        if (dist * tanf(a) <= theHitCheck->m_size) ret = 1;
        break;
    }
    case 0:
        if (dist > 100.0f) break;
        if (dot <= 0.85f) break;
        ret = 1;
        break;
    }
    return ret;
}

// 0x00104AD0: cone test, types 0 and 6.
extern "C" int utlHitCone3(UtlHitCone *theHitCheck)
{
    int ret = 0;
    float aim[4];
    sceVu0SubVector(aim, theHitCheck->m_pos_aim, theHitCheck->m_pos_self);
    sceVu0Normalize(aim, aim);
    float tgt[4];
    sceVu0SubVector(tgt, theHitCheck->m_pos_target, theHitCheck->m_pos_self);
    float dist = sqrtf(tgt[0] * tgt[0] + tgt[1] * tgt[1] + tgt[2] * tgt[2]);
    sceVu0Normalize(tgt, tgt);
    float dot = sceVu0InnerProduct(aim, tgt);
    switch (theHitCheck->m_type) {
    case 6: {
        if (dist > 200.0f && dist < 100.0f) break;
        if (dot <= 0.0f) break;
        float a = acosf(dot);
        if (dist * tanf(a) <= theHitCheck->m_size) ret = 1;
        break;
    }
    case 0:
        if (dist > 50.0f) break;
        if (dot <= 0.85f) break;
        ret = 1;
        break;
    }
    return ret;
}

// 0x00104C44: cone test, types 0, 2, 4 and 5.
extern "C" int utlHitCone4(UtlHitCone *theHitCheck)
{
    int ret = 0;
    float aim[4];
    sceVu0SubVector(aim, theHitCheck->m_pos_aim, theHitCheck->m_pos_self);
    sceVu0Normalize(aim, aim);
    float tgt[4];
    sceVu0SubVector(tgt, theHitCheck->m_pos_target, theHitCheck->m_pos_self);
    float dist = sqrtf(tgt[0] * tgt[0] + tgt[1] * tgt[1] + tgt[2] * tgt[2]);
    sceVu0Normalize(tgt, tgt);
    float dot = sceVu0InnerProduct(aim, tgt);
    switch (theHitCheck->m_type) {
    case 5:
        if (dist > 250.0f) break;
        if (dist < 150.0f) break;
        goto cone;
    case 0:
        if (dist > 50.0f) break;
        if (dot <= 0.5f) break;
        ret = 1;
        break;
    case 4:
        if (dist > 100.0f) break;
        if (dot <= 0.5f) break;
        ret = 1;
        break;
    case 2:
        if ((float)theHitCheck->m_range < dist) break;
    cone: {
        if (dot <= 0.0f) break;
        float a = acosf(dot);
        if (dist * tanf(a) <= theHitCheck->m_size) ret = 1;
        break;
    }
    }
    return ret;
}

// The game's .rodata for this file ends with 8 zero bytes after the last
// string (utl/utltm2's strings start at a multiple of 16). What they were is
// unknown: reproduced as an unused constant with external linkage (so it is
// emitted), which a file puts after everything else.
extern const long long gUtlBtlRodataTail = 0;
