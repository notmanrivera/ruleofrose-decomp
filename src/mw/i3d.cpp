#include "include_asm.h"
#include "mw/i3ditem.h"
#include "sdk/libvu0.h"
#include "mw/i3dpicture.h"
#include "sdk/eekernel.h"
#include "utl/utltm2.h"
#include "sdk/stdio.h"
#include "sdk/libdma.h"
extern void func_00222850(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, I3dRenderStage *, I3dRenderItemContext *);
extern void func_00222AA0(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, I3dRenderStage *, I3dRenderItemContext *);
extern void func_00222CE0(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, I3dRenderStage *, I3dRenderItemContext *);
extern unsigned long long *func_00220FB0(unsigned long long *, const I3dVector, unsigned char, unsigned int);
extern unsigned long long *func_00221080(unsigned long long *, const signed char *, const unsigned int *, const unsigned int *, unsigned int);
extern I3rItemEntry *func_0022A7D0(I3rItem *);
extern I3rItemEntry *func_0022A7E0(I3rItem *);
extern unsigned long long *func_00223B88(I3dPacketState *, unsigned int, unsigned int, unsigned int);
extern int func_00223BE0(I3dPacketState *, unsigned long long *);
typedef struct I3dPacketCursor16 {
    void *p;
    int m_pad[3];
} I3dPacketCursor16;

// Packet memory is written in program order, so it is volatile for the game's
// compiler (a volatile quadword does not compile as C++ on a PC, nor is it needed).
#ifdef TARGET_PS2
#define PACKET_ORDER volatile
#else
#define PACKET_ORDER
#endif

// Stores a value of the given type where the packet's pointer is, and moves the pointer past it.
#define PUT_PACKET(TYPE, thePointer, theValue) \
    do { \
        *(PACKET_ORDER TYPE *)(thePointer) = (theValue); \
        (thePointer) = (unsigned long long *)((TYPE *)(thePointer) + 1); \
    } while (0)

static __inline__ void fixupNonNullU32(unsigned int *thePtr, unsigned int theBase)
{
    if (*thePtr != 0) {
        *thePtr += theBase;
    }
}
static __inline__ void fixupU32(unsigned int *thePtr, unsigned int theBase)
{
    unsigned int offset = *thePtr;
    if (offset == (unsigned int)-1) {
        *thePtr = 0;
        offset = 0;
    }
    if (offset != 0) {
        *thePtr = offset + theBase;
    }
}
extern const I3dVector D_00302A30[3];
/* The view of the RAM that does not go through the cache; a PC has one view. */
#ifdef TARGET_PC
#define I3D_UNCACHED 0U
#else
#define I3D_UNCACHED 0x30000000U
#endif
extern int func_00228650(I3dTextureCache *, I3dTextureResource **, unsigned int);
extern int func_0022ABC8(I3rItem *);
extern I3rItemData *func_0022ABC0(I3rItem *);
extern int func_0022ABE8(I3rItem *);
extern I3rItemData *func_0022ABD8(I3rItem *);
extern u_long128 *func_0021FB50(const I3rItemEntry *, u_long128 *);
extern const unsigned char D_00302038[32][2];
extern float func_002375A8(const I3dVector);
extern void func_002239B8(I3dPacketState *);
extern int func_0021F4D8(I3dRenderStage *, int);
extern void func_00224AD8(I3dPacketState *, unsigned int, int (*)(I3dRenderStage *, int), I3dRenderStage *, int);
extern void (*D_002DB4C8[90])(void *);
extern float func_00230610(const I3dVector, const I3dVector);
extern void func_00230660(I3dVector, const I3dVector);
extern void func_00237408(I3dVector, const I3dVector, const I3dVector);
extern const unsigned char D_00301E78[32][2];
extern const unsigned char D_00301EB8[128];
extern const unsigned char D_00301F38[128];
extern const int D_00302A68[16];
extern const unsigned char D_00302AA8[16];
extern const float D_00302AB8[5];
extern void func_00236AF0(I3dVector, const I3dVector, const I3dVector);
extern void func_00236B38(I3dVector, const I3dVector);
extern void func_00236BD8(I3dMatrix, const I3dMatrix);
extern const unsigned long long D_00302860;
extern I3dTextureCacheNode *func_002281C0(I3dTextureCache *, unsigned int, I3dTextureCacheNode *);
extern int func_00228B50(I3dTextureCache *, I3dTextureCacheNode *);
extern void func_0021B110(I3dRenderData *);
extern int func_0021AF50(I3dRenderData *, unsigned int, const void *);
extern void func_002248C0(I3dPacketState *, unsigned int);
extern void func_00236A50(I3dVector, const I3dVector, const I3dVector);
extern void func_0022F610(I3dVector (*)[3], I3dVector (*)[3], I3dVector (*)[3], float);
extern void func_0022E840(I3dVector (*)[3], const I3mRoot *, const I3mNode *,
                         const I3mRoot *, const I3mNode *, int, float, float, float);
extern const I3dMatrix *func_00237168(void);
extern unsigned long long *func_0021E1D8(unsigned long long *, I3dRenderStage *,
                                         const I3dMatrix *, int, const I3dVector,
                                         const I3dVector *, const unsigned char *);
extern void func_00226538(const I3dVector, const I3dVector, const I3dVector,
                          const I3dVector, I3dMatrix);
extern void func_002369D8(I3dVector, const I3dVector, float);
extern void func_00236A38(I3dVector, const I3dVector, const I3dVector);
extern float func_00236B10(const I3dVector, const I3dVector);
extern int func_002354B8(const I3dVector, const I3dVector, const I3dVector);
extern int func_00235768(const I3dVector, const I3dVector, const I3dVector,
                        const I3dVector, float *, float *, float, float);
extern void func_00237340(I3dMatrix);
extern void func_00237560(I3dVector, const I3dVector, const I3dVector);
extern void func_00237640(I3dMatrix, const I3dMatrix, const I3dVector);
extern void func_00237678(I3dMatrix, const I3dMatrix);
extern const unsigned long long D_00302888;
extern void func_002375D8(I3dVector, const I3dVector);
extern int I3rRoot__CheckIdString(I3rRoot *);
extern int func_0021A3E8(I3rRoot *);
extern I3rItemData *func_0022B170(I3rItem *);
extern int func_0021A558(I3rRoot *);
extern int func_0022C328(I3rItemData *, const void *);
extern int func_0022C478(I3rItemData *, const void *);
extern I3dRenderNode *func_00223558(I3dRenderStage *, const I3dRenderNodeParams *);
extern const unsigned long long D_00302858;
extern void func_0022F8D0(I3dVector (*)[3], const unsigned short *, const I3mRoot *);
extern void func_0022F9D8(I3dVector (*)[3], const unsigned short *, const I3mRoot *);
extern const unsigned short *func_00230380(const I3mNode *, const float *, float);
extern int func_00230160(const unsigned short *, I3dVector (*)[3], int, const I3mRoot *, float);
extern unsigned long long *func_0021E8F8(unsigned long long *, I3dRenderStage *, const I3dMatrix,
                                         const I3dVector, const I3dVector, const I3dVector);
extern void func_0022F358(I3dVector (*)[3], int, const I3dVector (*)[3], const float *);
extern void func_0022F240(I3dVector (*)[3], int, const I3dVector (*)[3], float);
extern void func_0022F478(I3dVector (*)[3], int);
extern const unsigned char D_00301FB8[64];
extern const unsigned char D_00301FF8[64];
extern unsigned long long *func_0021E9F8(unsigned long long *, I3dRenderStage *,
                                         const I3dMatrix, const I3dMatrix, const I3dVector);
extern I3dRenderNode *func_00223270(I3dRenderStage *);
extern int func_00223228(I3dRenderStage *, I3dRenderNode *);
extern unsigned int func_00223340(I3dRenderStage *, unsigned int);
extern unsigned long long *func_0021E6F8(unsigned long long *, I3dRenderStage *,
                                         const I3dMatrix, const I3dVector, float);
extern int func_00223360(I3dRenderStage *, void *);
extern unsigned long long *func_00218FA8(unsigned long long *, unsigned long long, unsigned long long, unsigned long long, const void *, int);
int func_00228940(I3dTextureCache *theCache, int value);
int func_00228958(I3dTextureCache *theCache, int value);
extern void func_00237360(I3dVector, const I3dVector, float);
extern void *func_0021F280(I3dDraw *, unsigned int);
extern I3dPacketState *func_0021F850(I3dDraw *, int, int, int);
extern int func_002243A0(I3dPacketState *, I3dDraw *, int, int, int);
extern void func_00224D88(unsigned long long [12]);
extern int func_00223878(I3dRenderStage *, I3dDraw *);
extern void func_00224878(I3dPacketState *, unsigned int, I3dPacketState *);
extern void *func_0021F1F8(I3dDraw *);
extern struct I3dPacketList *(*const D_003031F0[])(struct I3dPacketList *, int, int, unsigned int);
extern int func_00237CC8(void);
extern int func_00224798(I3dDraw *);
#ifdef TARGET_PS2
extern struct _reent *_impure_ptr;
#endif
extern void func_00237438(I3dVector, const I3dVector, const I3dVector);
extern void func_002373D8(I3dVector, const I3dVector, const I3dVector);
extern int func_00234A50(const I3dVector, const I3dVector, const I3dVector);
extern float func_00233628(const I3dVector, const I3dVector);
extern const unsigned char D_002949F0[];
extern void *__tf9type_info(void);
extern void func_00225148(const I3dVectorCurve *, I3dVector, float);
extern float func_00225080(const I3dScalarCurve *, float);
extern int func_00227EA8(I3dTextureCache *);
extern void func_00227C58(I3dTextureResource *, I3dTextureCacheNode *);
extern unsigned long long *func_0021B5A0(unsigned long long *, const I3dRenderStage *);
extern unsigned long long *func_0021B5D0(unsigned long long *, const I3dRenderStage *);
extern I3dViewState *func_00223290(I3dRenderStage *);
extern I3dMatrix *func_002263A0(I3dViewState *);
struct I3dPacketList;
extern struct I3dPacketList *func_00224050(struct I3dPacketList *, int);
extern struct I3dPacketList *func_00223E20(struct I3dPacketList *, int);
extern void func_00237450(I3dVector, const I3dVector, const I3dVector);
extern void func_00237600(int [4], const I3dVector);
extern void func_00237610(int theOut[4], const I3dVector theIn);
extern void func_00236960(I3dVector);
extern int func_0021F328(I3dDraw *, unsigned int);
extern unsigned int func_0021F320(I3dDraw *);
extern unsigned long long *func_002190C8(unsigned long long *, int, int, int, int);
extern void func_00237180(I3dVector);
extern void func_00227B70(I3dTextureCacheNode *);
extern unsigned long long *func_0021B600(unsigned long long *, unsigned int);
extern unsigned long long *func_0021B550(unsigned long long *, unsigned long long, unsigned long long);
extern const int D_00302BA0[0x24];
extern unsigned long long *func_002192C8(unsigned long long *, unsigned int, unsigned int, unsigned int);
extern int func_0022B1B0(const char *const *, unsigned int, const char *);
extern int func_00237C68(const char *, ...);
extern int func_002246C8(I3dPacketContext *, I3dPacketState *);
extern I3dTextureCacheNode *func_00227CC8(I3dTextureCache *, int, I3dTextureCacheNode *);
extern const I3dMatrix D_00303C60;
extern const I3dMatrix D_00303C10;
extern unsigned char D_002DB634;
extern float D_002DB630;
#ifdef TARGET_PS2
/* The EE zero register supplies all 128 bits of the store. */
register u_long128 i3dZeroQuadword PS2_REG("$0");
#endif
extern const I3dVector D_003026B0;
extern const I3dVector D_003026C0;
extern void func_0021B740(int theOut[4], const I3dVector theIn);
extern void func_0021B790(int theOut[4], const I3dVector theIn, const I3dVector theScale);
extern int func_00235BE8(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern int func_00235228(const I3dVector, const I3dVector, const I3dVector, float *, float *);
void func_002369B8(I3dMatrix);
extern int func_00236D30(I3dMatrix, I3dMatrix, I3dMatrix);
extern void func_00236980(I3dVector, const I3dVector);
extern int func_00235128(const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern void func_00227A98(I3dTextureCacheNode *, int);
extern unsigned long long *func_0021B490(unsigned long long *, unsigned long long, unsigned int,
                                         unsigned int, unsigned int, unsigned long long);
void func_002372F0(I3dMatrix, const I3dMatrix);
extern int func_00227C90(I3dTextureResource *);
extern int func_00228AE0(I3dTextureCache *);
extern unsigned int func_00223CC0(I3dPacketState *, unsigned int, unsigned int);
extern int func_002244F0(I3dPacketContext *, I3dPacketCommand *);
extern int func_00224620(I3dPacketContext *, I3dPacketCommand *);
extern unsigned int func_00223C10(I3dPacketState *, unsigned int, unsigned int);
extern int func_0022A8D8(I3rItem *);
extern I3rItemData *func_0022A8C8(I3rItem *);
extern int func_0022A8B8(I3rItem *);
extern I3rItemData *func_0022A8A8(I3rItem *);
extern int func_0022A988(I3rItem *);
extern I3rItemData *func_0022A978(I3rItem *);
extern int func_0022A898(I3rItem *);
extern I3rItemData *func_0022A890(I3rItem *);
extern float func_00234390(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern float func_00234050(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern float func_00233C10(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern int func_002362A8(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern int func_00236228(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern float func_002337E0(const I3dVector, const I3dVector, const I3dVector, float *);
extern float func_00233718(const I3dVector, const I3dVector, const I3dVector, float *);
extern int func_00236168(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern float func_00233650(const I3dVector, const I3dVector, const I3dVector, float *);
extern void func_00236D78(I3dMatrix, I3dMatrix, float);
extern void func_00236E00(I3dMatrix, I3dMatrix, float);
extern void func_00236E88(I3dMatrix, I3dMatrix, float);
extern int rxSndChangeThread(int);
typedef struct I3dPacketList I3dPacketList;
extern I3dPacketList *func_00224368(I3dPacketList *, int, int, unsigned int);
typedef struct I3cQuery I3cQuery;
typedef int (*I3cBoundsTest)(const float *, const float *, const float *);
typedef int (*I3cTriangleTest)(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);
extern int func_00232120(I3cQuery *, float *, I3dMatrix *, I3cBoundsTest, I3cTriangleTest, unsigned char);
extern int D_002348F8(const float *, const float *, const float *);
extern int func_00231528(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);
extern int func_0022B280(I3rRoot *, int);
extern int func_00227C60(I3dTextureResource *);
extern void *func_0021C960(void *, const I3dMatrix *, int, const I3dVector *,
                          const I3dVector *, const I3dVector *, const I3dVector *,
                          const unsigned char *);
struct I3dPicture;
extern int func_00219A98(struct I3dPicture *);
extern float D_002DB340[4];
extern void func_002372D0(float *, const float *);
extern float D_002DB330[4];
extern int func_00219C70(I3dClut *);
extern int func_0022C1F8(I3rItemData *, const char *);
extern int func_00228970(I3dTextureCache *);
extern int func_00223D18(I3dPacketState *, void *);
extern int func_00223C78(I3dPacketState *, void *);
void *func_00219D10(I3dClut *, void *, int);

// Writes a 4-bit texel of a packed picture (I3D_I3C): two per byte, low half first.
void func_002184C0(unsigned char *dst, unsigned int idx, unsigned int val)
{
    if ((idx & 1) == 0) {
        dst[idx >> 1] = (dst[idx >> 1] & 0xF0) | (val & 0xF);
    } else {
        dst[idx >> 1] = (dst[idx >> 1] & 0xF) | ((val & 0xF) << 4);
    }
}

unsigned int func_00218500(const unsigned char *theData, unsigned int theIndex)
{
    register const unsigned char *data PS2_REG("$4") = theData;
    register unsigned int offset PS2_REG("$15") = theIndex >> 1;
    register const unsigned char *pair PS2_REG("$15") = data + offset;

    if ((theIndex & 1) == 0) {
        register unsigned int value PS2_REG("$15") = *pair;
        return value & 0xFU;
    } else {
        register unsigned int value PS2_REG("$15") = *pair;
        return value >> 4;
    }
}

void func_00218528(const unsigned char (*theSource)[64], unsigned char (*theDestination)[64])
{
    register const unsigned char (*sourceRows)[64] PS2_REG("$21") = theSource;
    register unsigned char (*destinationRows)[64] PS2_REG("$22") = theDestination;
    unsigned int row;
    for (row = 0; row < 4; ++row) {
        const unsigned char *source = sourceRows[row];
        unsigned char *destination = destinationRows[row];
        unsigned int index;

        if (__builtin_expect((row & 1) == 0, 0)) {
            index = 0;
            const unsigned char *indices = D_00301EB8;
            do {
                unsigned int pixel = func_00218500(source, *(const unsigned char *)((__SIZE_TYPE__)index + (__SIZE_TYPE__)indices));
                func_002184C0(destination, index++, pixel);
            } while (index < 128);
        } else {
            index = 0;
            const unsigned char *indices = D_00301F38;
            do {
                unsigned int pixel = func_00218500(source, *(const unsigned char *)((__SIZE_TYPE__)index + (__SIZE_TYPE__)indices));
                func_002184C0(destination, index++, pixel);
            } while (index < 128);
        }
    }
}

// NON_MATCHING: 2/80 differ, 4 edits
#ifdef NON_MATCHING
extern const unsigned char D_00302078[32][2];
extern void func_00219F18(const unsigned char [4][64], unsigned char [4][64]);
void func_00218638(const unsigned char *theSource, unsigned int *theDestination)
{
    unsigned int scratch[128];
    register unsigned int *destination PS2_REG("$16") = theDestination;
    unsigned int block = 0;
    const unsigned char (*sourcePositions)[2] = D_00302078;
    const unsigned char (*destinationPositions)[2] = D_00301E78;
    register unsigned int *converted PS2_REG("$22") = scratch + 64;

    do {
        register unsigned int row PS2_REG("$8") = 0;
        register unsigned char *target PS2_REG("$9") = (unsigned char *)scratch;
        register unsigned int y PS2_REG("$14") = sourcePositions[block][1];
        register unsigned int x PS2_REG("$13") = sourcePositions[block][0];
        unsigned int start = (y << 7) + x;

        do {
            unsigned int column = 0;
            register unsigned char *targetRow PS2_REG("$11") = target;
            const unsigned char *source = (const unsigned char *)(start + (__SIZE_TYPE__)theSource);

            do {
                targetRow[column++] = *source++;
            } while (column < 16);
            ++row;
            target += 16;
            start += 128;
        } while (row < 16);

        func_00219F18((const unsigned char (*)[64])scratch, (unsigned char (*)[64])converted);

        row = 0;
        y = destinationPositions[block][1];
        x = destinationPositions[block][0];
        start = (y << 6) + x;
        {
            register const unsigned int *source PS2_REG("$9") = scratch;

            do {
                unsigned int column;
                unsigned int *out = (unsigned int *)((__SIZE_TYPE__)(start * sizeof(*out)) +
                                                     (__SIZE_TYPE__)destination);
                register const unsigned int *pixels PS2_REG("$13") = source + 64;

                for (column = 0; column < 8; ++column) {
                    *out = *pixels;
                    ++pixels;
                    ++out;
                }
                ++row;
                source += 8;
                start += 64;
            } while (row < 8);
        }
    } while (++block < 32);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00218638);
#endif

// NON_MATCHING: 352/368 differ, 2 relocs differ, 142 edits
#ifdef NON_MATCHING
extern void func_00218638(const unsigned char *theSource, unsigned int *theDestination);
extern void func_00219FB8(const unsigned char *theSource, unsigned int *theDestination);
int func_00218778(struct I3dPicture *thePicture)
{
    union {
        struct {
            unsigned int rowSrc[512];
            unsigned int rowDst[512];
            unsigned int tileSrc[2048];
            unsigned int tileDst[2048];
        } psmt4;
        struct {
            unsigned int rowSrc[1024];
            unsigned int rowDst[1024];
        } psmt8Row;
        struct {
            unsigned int tileSrc[2048];
            unsigned int tileDst[2048];
        } psmt8Tile;
    } scratch;
    unsigned int levelCount;
    unsigned int level;

    level = 0;
    levelCount = thePicture->m_unk120;
    if (levelCount != 0) {
        do {
            unsigned long long trxreg = thePicture->m_levels[level].m_trxreg;
        unsigned int newW = 0;
        int swizzled = 0;
        unsigned int rows = 0;
        unsigned int *pixels = (unsigned int *)thePicture->m_levels[level].m_pixels;
        int dpsm = (int)((thePicture->m_levels[level].m_bitbltbuf >> 24) & 0x3F);
        int rrw = (int)(trxreg & 0xFFF);
        int rrh = (int)((trxreg >> 32) & 0xFFF);

        switch (dpsm) {
        case 0x14:
            if ((rrw & 0x7F) == 0 && (rrh & 0x7F) == 0) {
                unsigned int blocksX = (unsigned int)rrw >> 7;
                unsigned int blocksY;
                unsigned int row;
                unsigned int by;

                rows = (unsigned int)rrh >> 2;
                blocksY = (unsigned int)rrh >> 7;
                newW = (unsigned int)rrw >> 1;

                row = 0;
                if (rows != 0) {
                    unsigned int offset = 0;
                    do {
                        {
                            unsigned int i;
                            for (i = 0; i < newW; i++) {
                                scratch.psmt4.rowSrc[i] = pixels[offset + i];
                            }
                        }
                        {
                            unsigned int i;
                            for (i = 0; i < newW; i++) {
                                unsigned int idx = (i & 0xF) + ((i >> 4) << 6);
                                scratch.psmt4.rowDst[(idx % newW) | ((i / (newW >> 2)) * 16)] = scratch.psmt4.rowSrc[i];
                            }
                        }
                        {
                            unsigned int i;
                            for (i = 0; i < newW; i++) {
                                pixels[offset + i] = scratch.psmt4.rowDst[i];
                            }
                        }
                        row++;
                        offset += newW;
                    } while (row < rows);
                }

                by = 0;
                if (blocksY != 0) {
                    do {
                        unsigned int bx;
                        for (bx = 0; bx < blocksX; bx++) {
                            unsigned int tileIdx = 0;
                            unsigned int y;
                            for (y = by << 5; y < (by << 5) + 32; y++) {
                                unsigned int x;
                                unsigned int xStart = bx << 6;
                                for (x = xStart; x < xStart + 64; x++) {
                                    scratch.psmt4.tileSrc[tileIdx++] = pixels[y * newW + x];
                                }
                            }
                            func_00219FB8((const unsigned char *)scratch.psmt4.tileSrc, scratch.psmt4.tileDst);
                            tileIdx = 0;
                            for (y = by << 5; y < (by << 5) + 32; y++) {
                                unsigned int x;
                                unsigned int xStart = bx << 6;
                                for (x = xStart; x < xStart + 64; x++) {
                                    pixels[y * newW + x] = scratch.psmt4.tileDst[tileIdx++];
                                }
                            }
                        }
                        by++;
                    } while (by < blocksY);
                }
                swizzled = 1;
            }
            break;

        case 0x13:
            if ((rrw & 0x7F) == 0 && (rrh & 0x3F) == 0) {
                unsigned int blocksX = (unsigned int)rrw >> 7;
                unsigned int blocksY;
                unsigned int row;
                unsigned int by;

                blocksY = (unsigned int)rrh >> 6;
                rows = (unsigned int)rrh >> 1;
                newW = (unsigned int)rrw >> 1;

                row = 0;
                if (rows != 0) {
                    unsigned int offset = 0;
                    do {
                        {
                            unsigned int i;
                            for (i = 0; i < newW; i++) {
                                scratch.psmt8Row.rowSrc[i] = pixels[offset + i];
                            }
                        }
                        {
                            unsigned int i;
                            for (i = 0; i < newW; i++) {
                                unsigned int idx = (i & 0x1F) + ((i >> 5) << 6);
                                scratch.psmt8Row.rowDst[(idx % newW) | ((i / (newW >> 1)) << 5)] = scratch.psmt8Row.rowSrc[i];
                            }
                        }
                        {
                            unsigned int i;
                            for (i = 0; i < newW; i++) {
                                pixels[offset + i] = scratch.psmt8Row.rowDst[i];
                            }
                        }
                        row++;
                        offset += newW;
                    } while (row < rows);
                }

                by = 0;
                if (blocksY != 0) {
                    do {
                        unsigned int bx;
                        for (bx = 0; bx < blocksX; bx++) {
                            unsigned int tileIdx = 0;
                            unsigned int y;
                            for (y = by << 5; y < (by << 5) + 32; y++) {
                                unsigned int x;
                                unsigned int xStart = bx << 6;
                                for (x = xStart; x < xStart + 64; x++) {
                                    scratch.psmt8Tile.tileSrc[tileIdx++] = pixels[y * newW + x];
                                }
                            }
                            func_00218638((const unsigned char *)scratch.psmt8Tile.tileSrc, scratch.psmt8Tile.tileDst);
                            tileIdx = 0;
                            for (y = by << 5; y < (by << 5) + 32; y++) {
                                unsigned int x;
                                unsigned int xStart = bx << 6;
                                for (x = xStart; x < xStart + 64; x++) {
                                    pixels[y * newW + x] = scratch.psmt8Tile.tileDst[tileIdx++];
                                }
                            }
                        }
                        by++;
                    } while (by < blocksY);
                }
                swizzled = 1;
            }
            break;
        }

        if (swizzled != 0) {
            unsigned long long bitbltbuf = thePicture->m_levels[level].m_bitbltbuf;
            unsigned long long dbw = (unsigned int)(newW + 0x3F) >> 6;
            unsigned long long hi = (bitbltbuf & ((unsigned long long)0x3FFF << 32)) | (dbw << 16);
            unsigned long long lo = (bitbltbuf & 0x3FFFULL) | (dbw << 48);
            thePicture->m_levels[level].m_bitbltbuf = lo | hi;
            thePicture->m_levels[level].m_trxreg =
                ((long long)newW & 0x7FF) | ((long long)(int)rows << 32);
        }

        level++;
        } while (level < levelCount);
    }

    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00218778);
#endif

// NON_MATCHING: 14/15 differ, 22 edits
#ifdef NON_MATCHING
int func_00218D40(unsigned int value)
{
    unsigned int bits = value - 1;
    int width = 0;

    bits ^= -(bits >> 31);
    while (bits != 0) {
        bits >>= 1;
        width++;
    }
    return width;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00218D40);
#endif

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00301E78);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00301EB8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00301F38);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00301FB8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00301FF8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302038);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302078);

int func_00218D58(unsigned int theFormat)
{
    register int result PS2_REG("$2") = 0;

    switch (theFormat) {
    case 0:
        return 32;
    case 1:
        return 24;
    case 2:
    case 10:
        return 16;
    case 19:
    case 27:
        return 8;
    case 20:
    case 36:
        return 4;
    default:
        return result;
    case 44:
        return 4;
    }
}

int func_00218DB8(unsigned int theFormat)
{
    register int result PS2_REG("$2") = 0;

    switch (theFormat) {
    case 2:
    case 10:
        return 16;
    case 19:
        return 8;
    case 20:
        return 4;
    case 0:
    case 1:
    case 27:
    case 36:
        return 32;
    default:
        return result;
    case 44:
        return 32;
    }
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302220);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302240);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302260);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302280);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003022A0);

// NON_MATCHING: 2/102 differ, 4 edits
#ifdef NON_MATCHING
extern const unsigned char D_00302220[4][8];
extern const unsigned char D_00302240[8][4];
extern const unsigned char D_00302260[8][4];
extern const unsigned char D_00302280[4][8];
extern const unsigned char D_003022A0[8][4];
unsigned int func_00218E10(unsigned int theBase, int theWidth, int theHeight, unsigned int theFormat)
{
    unsigned int blocks = 0;
    __SIZE_TYPE__ table;
    register __SIZE_TYPE__ row PS2_REG("$14");
    register int column PS2_REG("$13");
    register int width PS2_REG("$15");
    register int height PS2_REG("$14");
    register int fits PS2_REG("$15");
    register const unsigned char *rowAddress PS2_REG("$14");
    register unsigned int blockIndex PS2_REG("$15");

    switch (theFormat) {
    case 0:
    case 1:
    case 27:
    case 36:
    case 44:
        fits = theWidth <= 64;
        if (!fits) {
            width = theWidth + 63;
            goto pages64x32;
        }
        fits = theHeight <= 32;
        if (!fits) {
            width = theWidth + 63;
            goto pages64x32;
        }
        row = (theHeight - 1) >> 3;
        table = (__SIZE_TYPE__)D_00302220;
        column = theWidth - 1;
        row *= sizeof(D_00302220[0]);
        rowAddress = (const unsigned char *)(row + table);
        column >>= 3;
    lookup:
        blockIndex = rowAddress[column];
        blocks = blockIndex + 1;
    done:
        return theBase + blocks;

    pages64x32:
        height = (theHeight + 31) >> 5;
        width >>= 6;
    countPages:
        width *= height;
        blocks = (unsigned int)width << 5;
        goto done;
    case 2:
        fits = theWidth <= 64;
        if (!fits) {
            width = theWidth + 63;
            goto pages64x64;
        }
        fits = theHeight <= 64;
        if (!fits) {
            width = theWidth + 63;
            goto pages64x64;
        }
        row = (theHeight - 1) >> 3;
        column = theWidth - 1;
        row *= sizeof(D_00302240[0]);
        table = (__SIZE_TYPE__)D_00302240;
    lookup16:
        rowAddress = (const unsigned char *)(row + table);
        column >>= 4;
        goto lookup;

    pages64x64:
        height = theHeight + 63;
        width >>= 6;
    countPagesHigh64:
        height >>= 6;
        goto countPages;
    case 10:
        fits = theWidth <= 64;
        if (!fits) {
            width = theWidth + 63;
            goto pages64x64;
        }
        fits = theHeight <= 64;
        if (!fits) {
            width = theWidth + 63;
            goto pages64x64;
        }
        row = (theHeight - 1) >> 3;
        column = theWidth - 1;
        row *= sizeof(D_00302260[0]);
        table = (__SIZE_TYPE__)D_00302260;
        goto lookup16;
    case 19:
        fits = theWidth <= 128;
        if (fits) {
            fits = theHeight <= 64;
            if (fits) {
                row = (theHeight - 1) >> 4;
                column = theWidth - 1;
                row *= sizeof(D_00302280[0]);
                table = (__SIZE_TYPE__)D_00302280;
                goto lookup16;
            }
        }
        width = theWidth + 127;
        height = theHeight + 63;
        width >>= 7;
        goto countPagesHigh64;
    case 20:
        fits = theWidth <= 128;
        if (fits) {
            fits = theHeight <= 128;
            if (fits) {
                row = (theHeight - 1) >> 4;
                column = theWidth - 1;
                row *= sizeof(D_003022A0[0]);
                table = (__SIZE_TYPE__)D_003022A0;
                rowAddress = (const unsigned char *)(row + table);
                column >>= 5;
                goto lookup;
            }
        }
        width = theWidth + 127;
        height = (theHeight + 127) >> 7;
        width >>= 7;
        goto countPages;
    default:
        goto done;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00218E10);
#endif

// NON_MATCHING: 7/72 differ, 7 edits
#ifdef NON_MATCHING
static inline __attribute__((always_inline)) void i3dWriteImageTransfer(unsigned long long **thePacket, unsigned long long theBitbltbuf,
                                         unsigned long long theTrxpos, unsigned long long theTrxreg,
                                         const void *thePixels, int theCount)
{
    unsigned long long *packet = *thePacket;
    __SIZE_TYPE__ pixels = (__SIZE_TYPE__)thePixels;
    packet[0] = 0x10000005ULL;
    packet[1] = 0x5000000500000000ULL;
    packet += 2;
    packet[0] = 0x1000000000008004ULL;
    packet[1] = 0xE;
    packet += 2;
    packet[0] = theBitbltbuf;
    packet[1] = 0x50;
    packet += 2;
    packet[1] = 0x51;
    packet[0] = theTrxpos;
    packet += 2;
    packet[1] = 0x52;
    packet[0] = theTrxreg;
    packet += 2;
    packet[1] = 0x53;
    packet[0] = 0;
    packet += 2;

    do {
        int count = theCount > 0x7FFF ? 0x7FFF : theCount;
        unsigned long long address;
        unsigned long long imageTag;
        unsigned long long directTag;
        unsigned int bytes;
        packet[0] = 0x10000001ULL;
        packet[1] = 0x5000000100000000ULL;
        packet += 2;
        address = (unsigned long long)(__PTRDIFF_TYPE__)pixels << 32;
        imageTag = (unsigned long long)(count | 0x8000);
        imageTag |= 1ULL << 59;
        packet[1] = 0;
        packet[0] = imageTag;
        packet += 2;
        address = (unsigned long long)count | address;
        address |= 0x30000000ULL;
        bytes = (unsigned int)count * 16;
        directTag = (unsigned long long)(count | 0x50000000) << 32;
        packet[0] = address;
        packet[1] = directTag;
        pixels += bytes;
        theCount -= count;
        packet += 2;
    } while (theCount > 0);
    *thePacket = packet;
}

unsigned long long *func_00218FA8(unsigned long long *thePacket, unsigned long long theBitbltbuf,
                                  unsigned long long theTrxpos, unsigned long long theTrxreg,
                                  const void *thePixels, int theCount)
{
    if (theCount == 0) {
        return thePacket;
    }
    i3dWriteImageTransfer(&thePacket, theBitbltbuf, theTrxpos, theTrxreg, thePixels, theCount);
    return thePacket;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00218FA8);
#endif

// Adds the packets that send an image of thePixels to video memory, at most
// 256 blocks per packet: BITBLTBUF, TRXPOS, TRXREG, TRXDIR, then the pixels.
unsigned long long *func_002190C8(unsigned long long *thePacket, int theDest, int theCount,
                                  int theFormat, int thePixels)
{
    I3dPacketCursor16 packet;
    int pixels;
    int dest;
    int bpp;
    int destStep;
    int qwc;
    int maxQwc;
    unsigned long long *p;

    pixels = thePixels;
    dest = theDest;
    packet.p = thePacket;
    bpp = func_00218D58(theFormat);
    destStep = ((func_00218DB8(theFormat) << 8) + 0x7FF) >> 11;
    qwc = (theCount * bpp + 0x7F) >> 7;
    maxQwc = (bpp << 8) >> 7;
    p = (unsigned long long *)packet.p;
    while (qwc > 0) {
        register int count PS2_REG("$8") = qwc;
        register int height PS2_REG("$13") = 16;
        register int direct PS2_REG("$11");
        int bytes;

        if (qwc >= maxQwc) {
            count = maxQwc;
        } else {
            register int bits PS2_REG("$15") = qwc << 7;

            height = bits / (bpp * 16);
        }
        p[0] = 0x10000005ULL;
        p[1] = 0x5000000500000000ULL;
        p += 2;
        p[0] = (1ULL << 60) | 0x8004;
        p[1] = 0xE;
        p += 2;
        p[0] = ((unsigned long long)dest << 32) | ((unsigned long long)theFormat << 56) | (1ULL << 48);
        p[1] = 0x50;
        p += 2;
        p[0] = 0;
        p[1] = 0x51;
        p += 2;
        p[0] = 16 | ((unsigned long long)height << 32);
        p[1] = 0x52;
        p += 2;
        p[0] = 0;
        p[1] = 0x53;
        p += 2;
        p[0] = 0x10000001ULL;
        p[1] = 0x5000000100000000ULL;
        p += 2;
        p[0] = (unsigned long long)count | 0x8000 | (1ULL << 59);
        p[1] = 0;
        p += 2;
        p[0] = (unsigned long long)count | ((unsigned long long)pixels << 32) | 0x30000000ULL;
        direct = count | 0x50000000;
        p[1] = (unsigned long long)direct << 32;
        p += 2;
        bytes = count << 4;
        pixels += bytes;
        qwc -= count;
        dest += destStep;
    }
    *(void *volatile *)&packet.p = p;
    return *(unsigned long long *volatile *)&packet.p;
}

// Adds the packet that moves theCount blocks of 0x20 inside video memory (GS
// BITBLTBUF, TRXPOS, TRXREG and TRXDIR per block), last block first when the
// destination is after the source.
unsigned long long *func_002192C8(unsigned long long *thePacket, unsigned int theSource,
                                  unsigned int theDestination, unsigned int theCount)
{
    I3dPacketCursor16 packet;
    unsigned long long *start;

    packet.p = thePacket;
    start = thePacket;
    if (theCount == 0) {
        return start;
    }
    if (theSource == theDestination) {
        return start;
    }
    {
        register unsigned int tag PS2_REG("$14") = 0x10000000;
        int quads = theCount * 4 + 1;
        register int direct PS2_REG("$15") = 0x50000000;
        register int code PS2_REG("$13");
        int step;
        unsigned int offset;

        tag |= quads;
        thePacket[0] = tag;
        code = quads | direct;
        thePacket[1] = (unsigned long long)code << 32;
        thePacket += 2;
        thePacket[0] = (unsigned long long)(theCount | 0x8000) | (1ULL << 62);
        thePacket[1] = 0xEEEE;
        for (;;) {
            thePacket += 2;
            break;
        }
        if (theDestination < theSource) {
            offset = 0;
            step = 0x20;
        } else {
            step = -0x20;
            offset = theCount * 0x20 - 0x20;
        }
        do {
            thePacket[0] = (unsigned long long)((theSource + offset) | 0x10000) |
                           ((unsigned long long)(theDestination + offset) << 32) | (1ULL << 48);
            thePacket[1] = 0x50;
            thePacket += 2;
            thePacket[0] = 0;
            thePacket[1] = 0x51;
            thePacket += 2;
            thePacket[0] = (1ULL << 37) | 0x40;
            thePacket[1] = 0x52;
            thePacket += 2;
            thePacket[0] = 2;
            thePacket[1] = 0x53;
            thePacket += 2;
            offset += step;
        } while (--theCount != 0);
        packet.p = thePacket;
        return *(unsigned long long *volatile *)&packet.p;
    }
}

// NON_MATCHING: 174/246 differ, 4 relocs differ, 223 edits
#ifdef NON_MATCHING
extern struct Tm2Picture *func_00224E70(struct Tm2Header *, unsigned int);
extern int func_00224ED0(const struct Tm2Picture *, unsigned int, int *, int *);
extern unsigned char *func_00224F58(struct Tm2Picture *, int);
int func_002193F0(struct I3dPicture *thePicture, struct Tm2Header *theFile,
                  unsigned int theIndex, unsigned char theFlag)
{
    register int vramBase PS2_REG("$23") = 0;
    register struct I3dPicture *pic PS2_REG("$19") = thePicture;
    int width;
    int height;
    register struct Tm2Picture *tm2 PS2_REG("$21");
    register int format PS2_REG("$22");
    register unsigned int i PS2_REG("$20");
    long64 tex0;
    int th;
    int tw;

    func_00219A98(pic);
    width = 0;
    height = 0;
    tm2 = func_00224E70(theFile, theIndex);
    func_00224ED0(tm2, 0, &width, &height);
    pic->m_height = height;
    pic->m_width = width;
    pic->m_unk120 = tm2->MipMapTextures;

    if (tm2->ImageType == 1) {
        format = (theFlag != 0) ? 0xA : 2;
    } else if (tm2->ImageType == 2) {
        format = 1;
    } else if (tm2->ImageType == 3) {
        format = 0;
    } else if (tm2->ImageType == 4) {
        format = 0x14;
    } else if (tm2->ImageType == 5) {
        format = 0x13;
    } else {
        format = 0;
    }

    i = 0;
    if (pic->m_unk120 != 0) {
        register I3dPictureLevel *lvl PS2_REG("$17") = pic->m_levels;
        int fmtBits = format & 0x3F;
        long64 fmtShift = (long64)fmtBits << 24;

        do {
            int mipWidth = 0;
            int mipHeight = 0;

            func_00224ED0(tm2, i, &mipWidth, &mipHeight);
            lvl->m_pixels = func_00224F58(tm2, i);
            lvl->m_unk18 = vramBase;
            lvl->m_qwordCount = ((unsigned int)((mipWidth * mipHeight) * func_00218D58(format)) + 0x7F) >> 7;
            vramBase = func_00218E10(vramBase, mipWidth, mipHeight, format);
            if (format == 0x13 || format == 0x14) {
                lvl->m_unk1C = ((mipWidth + 0x7F) >> 7) * 2;
            } else {
                lvl->m_unk1C = (mipWidth + 0x3F) >> 6;
            }
            i++;
            lvl->m_bitbltbuf =
                ((long64)(lvl->m_unk18 & 0x3FFF) | ((long64)fmtBits << 56)) |
                (((long64)(lvl->m_unk18 & 0x3FFF) << 32) | fmtShift) |
                (((long64)(lvl->m_unk1C & 0x3F) << 16) | ((long64)(lvl->m_unk1C & 0x3F) << 48));
            lvl->m_trxreg =
                (long64)(mipWidth & 0xFFF) |
                ((long64)(mipHeight & 0xFFF) << 32);
            lvl++;
        } while (i < pic->m_unk120);
    }

    {
        unsigned int level;

        for (level = pic->m_unk120; level < 7; level++) {
            I3dPictureLevel *lvl = &pic->m_levels[level];

            lvl->m_pixels = 0;
            lvl->m_qwordCount = 0;
            lvl->m_unk18 = 0;
            lvl->m_unk1C = 0;
            lvl->m_bitbltbuf = 0;
            lvl->m_trxreg = 0;
        }
    }

    pic->m_resource.m_unk00 = &pic->m_resource;
    pic->m_resource.m_unk04 = (vramBase + 0x1F) >> 5;
    tex0 = (long64)(pic->m_levels[0].m_unk18 & 0x3FFF) |
           (tm2->GsTex0 & (3ULL << 35));
    th = func_00218D40(height);
    tw = func_00218D40(width);
    tex0 |= ((long64)(th & 0xF) << 30) | ((long64)(tw & 0xF) << 26);
    tex0 |= ((long64)(pic->m_levels[0].m_unk1C & 0x3F) << 14) |
            (tm2->GsTex0 & (1ULL << 34));
    pic->m_tex0 = tex0;
    pic->m_unk28 = (long64)(format & 0x3F) << 20;
    pic->m_tex1 = tm2->GsTex1;
    pic->m_unk14 = 0;
    pic->m_unk30 =
        (long64)(pic->m_levels[1].m_unk18 & 0x3FFF) |
        ((long64)(pic->m_levels[1].m_unk1C & 0x3F) << 14) |
        ((long64)(pic->m_levels[2].m_unk18 & 0x3FFF) << 20) |
        ((long64)(pic->m_levels[2].m_unk1C & 0x3F) << 34) |
        ((long64)(pic->m_levels[3].m_unk18 & 0x3FFF) << 40) |
        ((long64)(pic->m_levels[3].m_unk1C & 0x3F) << 54);
    pic->m_unk38 =
        (long64)(pic->m_levels[4].m_unk18 & 0x3FFF) |
        ((long64)(pic->m_levels[4].m_unk1C & 0x3F) << 14) |
        ((long64)(pic->m_levels[5].m_unk18 & 0x3FFF) << 20) |
        ((long64)(pic->m_levels[5].m_unk1C & 0x3F) << 34) |
        ((long64)(pic->m_levels[6].m_unk18 & 0x3FFF) << 40) |
        ((long64)(pic->m_levels[6].m_unk1C & 0x3F) << 54);
    pic->m_unk10 = 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002193F0);
#endif

// NON_MATCHING: 142/181 differ, 1 reloc differs, 166 edits
#ifdef NON_MATCHING
extern int func_00218D40(unsigned int);
int func_002197C8(struct I3dPicture *thePicture, const I3dPictureDesc *theDesc)
{
    unsigned int level;
    unsigned short levelCount;
    long long tex0;
    int th;
    int tw;

    func_00219A98(thePicture);
    level = 0;
    thePicture->m_width = theDesc->m_width;
    thePicture->m_height = theDesc->m_height;
    levelCount = theDesc->m_levelCount;
    thePicture->m_unk120 = levelCount;

    if (levelCount != 0) {
        const unsigned short *src = theDesc->m_unk06;
        I3dPictureLevel *lvl = thePicture->m_levels;

        do {
            int mipWidth = (int)theDesc->m_width >> level;

            lvl->m_unk18 = *src;
            if (theDesc->m_format == 0x13 || theDesc->m_format == 0x14) {
                lvl->m_unk1C = ((mipWidth + 0x7F) >> 7) * 2;
            } else {
                lvl->m_unk1C = (mipWidth + 0x3F) >> 6;
            }
            lvl->m_trxreg = 0;
            level++;
            lvl->m_pixels = 0;
            src++;
            lvl->m_qwordCount = 0;
            lvl->m_bitbltbuf = 0;
            lvl++;
        } while (level < thePicture->m_unk120);
    }

    for (level = thePicture->m_unk120; level < 7; level++) {
        I3dPictureLevel *lvl = &thePicture->m_levels[level];

        lvl->m_pixels = 0;
        lvl->m_qwordCount = 0;
        lvl->m_unk18 = 0;
        lvl->m_unk1C = 0;
        lvl->m_bitbltbuf = 0;
        lvl->m_trxreg = 0;
    }

    thePicture->m_resource.m_unk04 = 0;
    thePicture->m_resource.m_unk00 = &thePicture->m_resource;

    tex0 = ((long long)thePicture->m_levels[0].m_unk18 & 0x3FFF) |
           (((long long)theDesc->m_unk16 & 3) << 35);
    th = func_00218D40(theDesc->m_height);
    tw = func_00218D40(theDesc->m_width);
    tex0 |= (((long long)th & 0xF) << 30) | (((long long)tw & 0xF) << 26);
    tex0 |= (((long long)thePicture->m_levels[0].m_unk1C & 0x3F) << 14) |
            (((long long)theDesc->m_unk15 & 1) << 34);
    thePicture->m_tex0 = tex0;

    thePicture->m_tex1 =
        ((long long)theDesc->m_unk17 & 1) |
        (((long long)theDesc->m_unk1C & 0xFFF) << 32) |
        (((long long)theDesc->m_levelCount & 7) << 2) |
        (((long long)theDesc->m_unk1A & 1) << 9) |
        (((long long)theDesc->m_unk18 & 1) << 5) |
        (((long long)theDesc->m_unk19 & 7) << 6) |
        (((long long)theDesc->m_unk1B & 3) << 19);

    thePicture->m_unk38 =
        ((long long)thePicture->m_levels[4].m_unk18 & 0x3FFF) |
        (((long long)thePicture->m_levels[4].m_unk1C & 0x3F) << 14) |
        (((long long)thePicture->m_levels[5].m_unk18 & 0x3FFF) << 20) |
        (((long long)thePicture->m_levels[5].m_unk1C & 0x3F) << 34) |
        (((long long)thePicture->m_levels[6].m_unk18 & 0x3FFF) << 40) |
        (((long long)thePicture->m_levels[6].m_unk1C & 0x3F) << 54);

    thePicture->m_unk14 = 1;
    thePicture->m_unk28 = ((long long)theDesc->m_format & 0x3F) << 20;

    thePicture->m_unk30 =
        ((long long)thePicture->m_levels[1].m_unk18 & 0x3FFF) |
        (((long long)thePicture->m_levels[1].m_unk1C & 0x3F) << 14) |
        (((long long)thePicture->m_levels[2].m_unk18 & 0x3FFF) << 20) |
        (((long long)thePicture->m_levels[2].m_unk1C & 0x3F) << 34) |
        (((long long)thePicture->m_levels[3].m_unk18 & 0x3FFF) << 40) |
        (((long long)thePicture->m_levels[3].m_unk1C & 0x3F) << 54);

    thePicture->m_unk10 = 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002197C8);
#endif

int func_00219A98(struct I3dPicture *thePicture)
{
    return func_00227C60(&thePicture->m_resource);
}

// NON_MATCHING: 61/78 differ, 2 relocs differ, 25 edits
#ifdef NON_MATCHING
extern unsigned char *func_00224FF0(struct Tm2Picture *);
extern const unsigned long long D_00302378;
extern const unsigned long long D_00302380;
int func_00219AB0(I3dClut *theClut, struct Tm2Header *theFile, unsigned int theIndex,
                  unsigned char theFlag)
{
    struct Tm2Picture *picture;
    int result;
    int clutType;
    unsigned char imageType;

    func_00219C70(theClut);
    picture = func_00224E70(theFile, theIndex);
    result = 0xB;
    clutType = (int)picture->ClutType & 0x1F;
    imageType = picture->ImageType;
    if (clutType != 0) {
        int format;
        int savedFormat;
        int psm;
        int colors;
        int bpp;
        unsigned int size;
        long long formatBits;

        if (clutType == 1) {
            format = (theFlag != 0) ? 0xA : 2;
        } else {
            format = (clutType == 2);
        }
        if (format == 1) {
            psm = 0;
            savedFormat = 1;
        } else {
            psm = format;
            savedFormat = format;
        }
        theClut->m_unk30 = savedFormat;
        if (imageType == 4) {
            theClut->m_unk28 = (picture->ClutColors + 15) >> 4;
        } else if (imageType == 5) {
            theClut->m_unk28 = (picture->ClutColors + 255) >> 8;
        }
        colors = picture->ClutColors;
        theClut->m_unk2C = colors;
        theClut->m_unk34 = (int)(__SIZE_TYPE__)func_00224FF0(picture);
        bpp = func_00218DB8(psm);
        size = colors * bpp;
        theClut->m_unk14 = 0;
        formatBits = (long long)psm << 51;
        theClut->m_resource.m_unk00 = &theClut->m_resource;
        theClut->m_unk20 = formatBits;
        theClut->m_unk18 = formatBits | D_00302378;
        theClut->m_unk10 = 2;
        theClut->m_resource.m_unk04 = (size + 0x1FFF) >> 13;
        result = 0;
    }
    return result;
}

int func_00219BE8(I3dClut *theClut, const I3dClutDesc *theDesc)
{
    func_00219C70(theClut);
    theClut->m_unk28 = theDesc->m_unk00;
    theClut->m_resource.m_unk04 = 0;
    theClut->m_resource.m_unk00 = &theClut->m_resource;
    theClut->m_unk2C = 0;
    theClut->m_unk34 = 0;
    theClut->m_unk30 = 0;
    theClut->m_unk18 = ((unsigned long long)theDesc->m_unk04 << 51) | D_00302380;
    theClut->m_unk14 = 1;
    theClut->m_unk20 = (unsigned long long)theDesc->m_unk04 << 51;
    theClut->m_unk10 = 2;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00219AB0);
#endif

int func_00219C70(I3dClut *theClut)
{
    return func_00227C60(&theClut->m_resource);
}

unsigned long long *func_00219C88(const struct I3dPicture *thePicture, unsigned long long *thePacket,
                                  int theDestination)
{
    unsigned int level;

    for (level = 0; level < thePicture->m_unk120; ++level) {
        const I3dPictureLevel *image = &thePicture->m_levels[level];

        thePacket = func_00218FA8(thePacket, ((unsigned long long)theDestination << 32) + image->m_bitbltbuf,
                                  0, image->m_trxreg, image->m_pixels, image->m_qwordCount);
    }
    return thePacket;
}

void *func_00219D10(I3dClut *theClut, void *thePacket, int theSize)
{
    return func_002190C8((unsigned long long *)thePacket, theSize, theClut->m_unk2C,
                         theClut->m_unk30, theClut->m_unk34);
}

unsigned long long *func_00219D40(const I3dTextureResource *theResource, unsigned long long *thePacket,
                                  unsigned int theSource, unsigned int theDestination)
{
    register unsigned int count PS2_REG("$15") = theResource->m_unk04;

    return func_002192C8(thePacket, theSource, theDestination, count);
}

void *func_00219D68(I3dClut *theClut, void *thePacket, int theUnused, int theSize)
{
    return func_00219D10(theClut, thePacket, theSize);
}

void func_00219D80(void *thePicture, int theTcc)
{
    struct I3dPicture *picture = (struct I3dPicture *)thePicture;
    register unsigned long long tcc PS2_REG("$5") = (unsigned long long)theTcc << 34;

    picture->m_tex0 = (picture->m_tex0 & ~(1ULL << 34)) | tcc;
}

void func_00219DA8(void *thePicture, int theTfx)
{
    struct I3dPicture *picture = (struct I3dPicture *)thePicture;
    register unsigned long long tfx PS2_REG("$5") = (unsigned long long)theTfx << 35;

    picture->m_tex0 = (picture->m_tex0 & ~(3ULL << 35)) | tfx;
}

void func_00219DD0(struct I3dPicture *thePicture, int theMagFilter)
{
    register unsigned long long magFilter PS2_REG("$5") = (unsigned long long)theMagFilter << 5;

    thePicture->m_tex1 = (thePicture->m_tex1 & ~(1ULL << 5)) | magFilter;
}

void func_00219DF0(struct I3dPicture *thePicture, int theMinFilter)
{
    register unsigned long long minFilter PS2_REG("$5") = (unsigned long long)theMinFilter << 6;

    thePicture->m_tex1 = (thePicture->m_tex1 & ~(7ULL << 6)) | minFilter;
}

void func_00219E10(struct I3dPicture *thePicture, int theLodShift)
{
    register unsigned long long lodShift PS2_REG("$5") = (unsigned long long)theLodShift << 19;

    thePicture->m_tex1 = (thePicture->m_tex1 & ~(3ULL << 19)) | lodShift;
}

void func_00219E30(struct I3dPicture *thePicture, int theLodBias)
{
    register unsigned long long lodBias PS2_REG("$5") = (unsigned long long)theLodBias << 32;

    thePicture->m_tex1 = (thePicture->m_tex1 & ~(0xFFFULL << 32)) | lodBias;
}

int func_00219E58(struct I3dPicture *thePicture)
{
    __builtin_memset(thePicture, 0, sizeof(*thePicture));
    func_00227C90(&thePicture->m_resource);
    thePicture->m_unk10 = 0;
    thePicture->m_unk14 = 0;
    return 0;
}

int func_00219E98(struct I3dPicture *thePicture)
{
    func_00219A98(thePicture);
    return 0;
}

int func_00219EB8(I3dClut *theClut)
{
    __builtin_memset(theClut, 0, sizeof(*theClut));
    func_00227C90(&theClut->m_resource);
    theClut->m_unk10 = 0;
    theClut->m_unk14 = 0;
    return 0;
}

int func_00219EF8(I3dClut *theClut)
{
    func_00219C70(theClut);
    return 0;
}

void func_00219F18(const unsigned char theSource[4][64], unsigned char theDestination[4][64])
{
    unsigned int block;

    for (block = 0; block < 4; ++block) {
        const unsigned char *source = theSource[block];
        unsigned char *destination = theDestination[block];
        unsigned int index;

        if (!(block & 1)) {
            for (index = 0; index < 64; ++index) {
                destination[index] = source[D_00301FB8[index]];
            }
        } else {
            for (index = 0; index < 64; ++index) {
                destination[index] = source[D_00301FF8[index]];
            }
        }
    }
}

void func_00219FB8(const unsigned char *theSource, unsigned int *theDestination)
{
    unsigned int scratch[128];
    unsigned int block = 0;

    do {
        register unsigned int row PS2_REG("$20") = 0;
        register unsigned int x PS2_REG("$21") = D_00302038[block][0];
        register unsigned int y PS2_REG("$22") = D_00302038[block][1];

        do {
            unsigned int column = 0;
            unsigned int rowIndex = row << 5;
            unsigned int sourceIndex = ((y + row) << 7) + x;

            do {
                unsigned int pixel = func_00218500(theSource, sourceIndex++);

                func_002184C0((unsigned char *)scratch, rowIndex + column++, pixel);
            } while (column < 32);
            ++row;
        } while (row < 16);

        func_00218528((const unsigned char (*)[64])scratch, (unsigned char (*)[64])(scratch + 64));

        {
            register unsigned int row PS2_REG("$8") = 0;
            register const unsigned int *source PS2_REG("$9") = scratch;
            unsigned int y = D_00301E78[block][1];
            unsigned int x = D_00301E78[block][0];
            unsigned int start = (y << 6) + x;

            do {
                unsigned int column = 0;
                unsigned int *out =
                    (unsigned int *)((__SIZE_TYPE__)(start * sizeof(*out)) + (__SIZE_TYPE__)theDestination);
                const unsigned int *pixels = source + 64;

                do {
                    *out = *pixels;
                    ++pixels;
                    ++out;
                } while (++column < 8);
                ++row;
                source += 8;
                start += 64;
            } while (row < 8);
        }
    } while (++block < 32);
}

void func_0021A120(I3dFogState *theFog)
{
    func_00236960(theFog->m_unk00);
    theFog->m_unk18 = 0.0f;
    theFog->m_unk1C = 0.0f;
    theFog->m_unk10 = 0.0f;
    theFog->m_unk14 = 0.0f;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302378);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302380);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021A158);

// NON_MATCHING: 32/94 differ, 16 edits: the game keeps the last VIF words (three zeros, 0x60000000 and 0x0C008000) in registers, ours are folded into the stores.
#ifdef NON_MATCHING
unsigned int *func_0021A270(unsigned int *p, const u_long128 *theFog)
{
    I3dPacketCursor16 packet;
    unsigned int y; unsigned int z; unsigned int w;
    unsigned int *base;
    unsigned int regs = 1;
    packet.p = p; base = p;
    p += 2;
    {
        PACKET_ORDER unsigned int *direct;
        unsigned long long *dma;
        unsigned long long *gif;
        register unsigned int count PS2_REG("$13"); unsigned int less; unsigned int loops;
        unsigned long long size;
        unsigned long long word;
        *(PACKET_ORDER unsigned int *)p = 0x01000101; p += 1;
        direct = p;
        p += 1;
        dma = (unsigned long long *)p;
        p += 4;
        gif = (unsigned long long *)p;
        p += 4;
        { unsigned long long color; __builtin_memcpy(&color, theFog + 1, 8); ((PACKET_ORDER unsigned long long *)p)[0] = color; } 
        ((PACKET_ORDER unsigned long long *)p)[1] = 0x3D;
        p += 4;
        count = (unsigned int)p - (unsigned int)gif; less = count - 16; count = less >> 4; loops = count / regs; size = ((unsigned int)p - (unsigned int)dma) >> 4;
        gif[1] = 0xE;
        word = (long long)(int)loops; word |= 1ULL << 60; word |= 0x8000; *(PACKET_ORDER unsigned long long *)gif = word;
        
        dma[0] = ((size - 1) << 32) | 0x11;
        dma[1] = 0;
        if (theFog != 0) {
            PACKET_ORDER unsigned long long *unpack = (unsigned long long *)p;
            p += 4;
            *(u_long128 *)p = theFog[0];
            p += 4;
            unpack[1] = 0x3F8;
            { unsigned long long n = ((unsigned int)p - (unsigned int)unpack) >> 4; unpack[0] = ((n - 1 + 0x3F8) << 32) | 0x190; } 
        }
        *(PACKET_ORDER unsigned int *)p = 0xA; p += 4;
        *(PACKET_ORDER unsigned int *)p = 0;  p += 4;
        { int a = (unsigned int)p - (unsigned int)direct; int b = a - 4; int c = (unsigned int)b >> 4; c <<= 16; c |= 0x60000000; c |= 0x0C008000; *direct = c; }
        y = 0; z = 0; w = 0;
        ((PACKET_ORDER unsigned int *)p)[0] = 0x14000001;
        ((PACKET_ORDER unsigned int *)p)[1] = y;
        ((PACKET_ORDER unsigned int *)p)[2] = z;
        ((PACKET_ORDER unsigned int *)p)[3] = w;
        p += 4;
    }
    {
        unsigned long long tag = ((unsigned int)p - (unsigned int)base - 16) >> 4;
        tag |= 0x60000000;
        *(unsigned long long *)base = tag;
    }
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021A270);
#endif

int func_0021A3E8(I3rRoot *theRoot)
{
    I3rItem *rootItem = &theRoot->m_item;
    I3rItemData *packetData = func_0022B170(rootItem);
    I3rItemData *list = &rootItem->m_data[2];
    I3rQuadwordList *packetList = (I3rQuadwordList *)(__SIZE_TYPE__)packetData->m_unk0;
    u_long128 *packet = packetList->m_entries;
    unsigned int count = I3D_U24(list->m_unk4);

    if (count != 0) {
        I3rItemEntry *item = list->m_entries;
        I3rItemEntry *end = item + count;

        do {
            if (func_0022ABC8((I3rItem *)item)) {
                I3rItemData *groups = (I3rItemData *)func_0022ABC0((I3rItem *)item)->m_entries;
                I3rItemEntry *group = groups->m_entries;
                I3rItemEntry *groupEnd = group + I3D_U24(groups->m_unk4);

                do {
                    I3rItemData *entries = (I3rItemData *)(__SIZE_TYPE__)group->m_unk8;
                    I3rItemEntry *entry = entries->m_entries;
                    I3rItemEntry *entryEnd = entry + I3D_U24(entries->m_unk4);

                    do {
                        packet = func_0021FB50(entry, packet);
                    } while (++entry != entryEnd);
                } while (++group != groupEnd);
            }

            if (func_0022ABE8((I3rItem *)item)) {
                I3rItemData *groups = (I3rItemData *)func_0022ABD8((I3rItem *)item)->m_entries;
                ++groups;
                I3rItemEntry *group = groups->m_entries;
                I3rItemEntry *groupEnd = group + I3D_U24(groups->m_unk4);

                do {
                    I3rItemData *entries = (I3rItemData *)(__SIZE_TYPE__)group->m_unk8;
                    I3rItemEntry *entry = entries->m_entries;
                    I3rItemEntry *entryEnd = entry + I3D_U24(entries->m_unk4);

                    do {
                        packet = func_0021FB50(entry, packet);
                    } while (++entry != entryEnd);
                } while (++group != groupEnd);
            }
        } while (++item != end);
    }
    return 0;
}

// NON_MATCHING: 2/21 differ, 2 edits
#ifdef NON_MATCHING
int func_0021A558(I3rRoot *theRoot)
{
    I3rItemData *itemData = func_0022B170(&theRoot->m_item);
    register I3rQuadwordList *list PS2_REG("$15") = (I3rQuadwordList *)(__SIZE_TYPE__)itemData->m_unk0;
    unsigned int index;
    unsigned int count = list->m_count;
    register u_long128 *entries PS2_REG("$15") = list->m_entries;
    u_long128 *entry = entries;
#ifdef TARGET_PS2
    const u_long128 zero = 0;
#else
    const u_long128 zero = {{0, 0, 0, 0}};
#endif

    index = 0;
    if (__builtin_expect(count != 0, 1)) {
        do {
            *entry++ = zero;
        } while (++index < count);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021A558);
#endif

// NON_MATCHING: 19/83 differ, 8 edits
#ifdef NON_MATCHING
int func_0021A5B0(I3rRoot *theRoot, const struct tag_I3dTexInfo_s *theTex, int theNum)
{
    const I3rItemData *rootData = &theRoot->m_itemData;
    const I3rItemData *groups = (const I3rItemData *)rootData->m_entries;
    unsigned int groupCount;
    unsigned int textureCount = theNum;
    unsigned int groupIndex = 0;
    const I3rItemEntry *group;
    register const I3rItemEntry *entry PS2_REG("$15");
    const I3rItemData *list;
    unsigned int entryCount;
    unsigned int entryIndex;
    I3rRenderItemEntryData *data;
    const char *name;
    register unsigned int assigned PS2_REG("$21");
    unsigned int textureIndex;

    groupCount = I3D_U24(groups->m_unk4);
    if (groupCount == 0) {
        goto done;
    }
nextGroup:
    group = &groups->m_entries[groupIndex];
    list = (const I3rItemData *)(__SIZE_TYPE__)group->m_unk8;
    entryCount = I3D_U24(list->m_unk4);
    entryIndex = 0;
    if (entryCount == 0) {
        goto nextGroupIndex;
    }
nextEntry:
    entry = list->m_entries;
    entry += entryIndex;
    data = entry->m_renderData;
    name = data->m_textureName;
    assigned = -1;
    if (*(const unsigned char *)name != 0) {
        textureIndex = 0;
        if (textureCount != 0) {
            const struct tag_I3dTexInfo_s *texture = theTex;

            do {
                const char *textureName = texture++->pszTexName;
                if (textureName != 0 && __builtin_strcmp(name, textureName) == 0) {
                    goto found;
                }
            } while (++textureIndex < textureCount);
        }
    }
storeIndex:
    ++entryIndex;
    data->m_unk1C = assigned;
    if (__builtin_expect(entryIndex < entryCount, 0)) {
        goto reloadList;
    }
nextGroupIndex:
    if (__builtin_expect(++groupIndex < groupCount, 0)) {
        goto reloadGroups;
    }
done:
    return 0;

reloadGroups:
    groups = (const I3rItemData *)rootData->m_entries;
    goto nextGroup;

reloadList:
    list = (const I3rItemData *)(__SIZE_TYPE__)group->m_unk8;
    goto nextEntry;

found:
    assigned = textureIndex;
    goto storeIndex;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021A5B0);
#endif

int func_0021A700(const I3rRoot *theRoot, I3dMatrix *theOut)
{
    const I3rItemData *lists = theRoot->m_unk18;
    unsigned int index = 0;
    const I3rRootInfo *info = theRoot->m_unk10;
    unsigned int count = I3D_U24(lists[3].m_unk4);
    const I3dMatrix *matrices = (const I3dMatrix *)info->m_unk10;

    if (count != 0) {
        do {
            const I3dMatrix *source = &matrices[index];
            I3dMatrix *destination = &theOut[index];
            u_long128 row0 = *(const u_long128 *)(*source)[0];
            u_long128 row1 = *(const u_long128 *)(*source)[1];
            u_long128 row2 = *(const u_long128 *)(*source)[2];
            u_long128 row3 = *(const u_long128 *)(*source)[3];

            ++index;
            *(u_long128 *)(*destination)[0] = row0;
            *(u_long128 *)(*destination)[1] = row1;
            *(u_long128 *)(*destination)[2] = row2;
            *(u_long128 *)(*destination)[3] = row3;
        } while (index < count);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021A760);

// NON_MATCHING: 4/10 differ, 4 edits
#ifdef NON_MATCHING
extern const float D_003024B0[];
int func_0021A828(I3rRoot *theRoot, I3dVector theCenter, float *theRadius)
{
    const I3rRootInfo *info = theRoot->m_unk10;
    I3rClipSphere *center = (I3rClipSphere *)theCenter;
    register float value PS2_REG("$f0");
    register const float *pointW PS2_REG("$15");

    value = info->m_clipSphere.m_vector[3];
    *theRadius = value;
    center->m_quadword = info->m_clipSphere.m_quadword;
    pointW = D_003024B0;
    value = *pointW;
    center->m_vector[3] = value;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021A828);
#endif

int func_0021A858(I3rRoot *theRoot, int theIndex, float theAmount)
{
    const I3rItemData *list = theRoot->m_unk18;
    register I3rAnimationEntry *entry PS2_REG("$15");
    register float *value PS2_REG("$15");

    entry = (I3rAnimationEntry *)list->m_entries + theIndex;
    value = entry->m_unk0;
    if (value != 0) {
        *value += theAmount;
    }
    return 0;
}

// NON_MATCHING: 7/21 differ, 7 edits
#ifdef NON_MATCHING
int func_0021A888(I3rRoot *theRoot, float theAmount)
{
    register I3rItem *item PS2_REG("$4") = &theRoot->m_item;
    register I3rItemData *list PS2_REG("$14") = item->m_data;
    unsigned int field = list->m_unk4;
    unsigned int count = I3D_U24(field);
    register unsigned int index PS2_REG("$13") = 0;

    if (count != 0) {
        do {
            register I3rAnimationEntry *entry PS2_REG("$15") = (I3rAnimationEntry *)list->m_entries + index;
            register float *value PS2_REG("$15") = entry->m_unk0;

            ++index;

            if (value != 0) {
                *value += theAmount;
            }
            list = item->m_data;
        } while (__builtin_expect(index < count, 1));
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021A888);
#endif

int func_0021A8E0(I3rRoot *theRoot)
{
    const I3rItem *item;
    register I3rItemData *list PS2_REG("$14");
    int count;
    register int index PS2_REG("$11");

    item = &theRoot->m_item;
    list = item->m_data;
    count = I3D_U24(list->m_unk4);
    index = 0;

    if (count != 0) {
        goto process;
        do {
            register I3rAnimationEntry *entry PS2_REG("$15");
            register I3rAnimationState *animation PS2_REG("$13");
            register unsigned int active PS2_REG("$14");

            list = item->m_data;
        process:
            entry = (I3rAnimationEntry *)list->m_entries + index;
            animation = (I3rAnimationState *)entry->m_unk0;
            ++index;
            active = animation->m_unkC;
            if (active != 0) {
                ++animation->m_unk8;
            }
        } while (index < count);
    }
    return 0;
}

// NON_MATCHING: 18/53 differ, 25 edits
#ifdef NON_MATCHING
int func_0021A938(I3rRoot *theRoot, I3rStqMapEntity *theEntity)
{
    register I3rItemData *rootData PS2_REG("$4") = &theRoot->m_itemData;
    register I3rItemData *list PS2_REG("$14");
    register int active PS2_REG("$3");
    register unsigned int id PS2_REG("$7") = theEntity->m_unk41;
    register int count PS2_REG("$25");
    register int i PS2_REG("$24");
    register int j PS2_REG("$6");
    register int k PS2_REG("$11");
    register int itemCount PS2_REG("$2");
    register int mapCount PS2_REG("$10");
    register I3rItemEntry *group PS2_REG("$8");
    register I3rItemEntry *item PS2_REG("$9");

    list = (I3rItemData *)rootData->m_entries;
    count = I3D_U24(list->m_unk4);
    i = 0;
    if (count != 0) {
        do {
            list = (I3rItemData *)rootData->m_entries;
            group = &list->m_entries[i];
            list = (I3rItemData *)(__SIZE_TYPE__)group->m_unk8;
            itemCount = I3D_U24(list->m_unk4);
            j = 0;
            if (itemCount != 0) {
                goto readItem;
                do {
                    list = (I3rItemData *)(__SIZE_TYPE__)group->m_unk8;
                readItem:
                    k = 0;
                    item = &list->m_entries[j];
                    list = (I3rItemData *)(__SIZE_TYPE__)item->m_unk8;
                    mapCount = I3D_U24(list[3].m_unk4);
                    active = 1;
                    if (mapCount != 0) {
                        goto visitMaps;
                    }
                nextItem:
                    ++j;
                } while (j < itemCount);
            }
            ++i;
        } while (i < count);
    }
    return 0;

visitMaps:
    do {
        register I3rItemEntry *entries PS2_REG("$14") = list[3].m_entries;
        I3rItemEntry *entry = &entries[k++];
        I3rStqMapEntity *map = (I3rStqMapEntity *)(__SIZE_TYPE__)entry->m_unk0;
        if (map->m_unk41 == id) {
            I3rAnimationState *state;
            entry->m_unk0 = (int)(__SIZE_TYPE__)theEntity;
            state = (I3rAnimationState *)(__SIZE_TYPE__)group->m_unk0;
            state->m_unkC = active;
        }
        if (k >= mapCount) {
            goto nextItem;
        }
        list = (I3rItemData *)(__SIZE_TYPE__)item->m_unk8;
    } while (1);
}

void *func_0021AA10(I3rItem *theTexture)
{
    I3rItem *item;

    if (!func_0022A988(theTexture)) {
        return 0;
    }
    item = (I3rItem *)func_0022A978(theTexture);
    if (!func_0022A898(item)) {
        return 0;
    }
    return (void *)(__SIZE_TYPE__)func_0022A890(item)->m_unk0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021A938);
#endif

void *func_0021AA70(I3rItem *theTexture)
{
    I3rItem *item;

    if (!func_0022A988(theTexture)) {
        return 0;
    }
    item = (I3rItem *)func_0022A978(theTexture);
    if (!func_0022A8B8(item)) {
        return 0;
    }
    return (void *)(__SIZE_TYPE__)func_0022A8A8(item)->m_unk0;
}

void *func_0021AAD0(I3rItem *theTexture)
{
    I3rItem *item;

    if (!func_0022A988(theTexture)) {
        return 0;
    }
    item = (I3rItem *)func_0022A978(theTexture);
    if (!func_0022A8D8(item)) {
        return 0;
    }
    return (void *)(__SIZE_TYPE__)func_0022A8C8(item)->m_unk0;
}

int func_0021AB30(I3rItem *theTexture, float *theRect)
{
    I3rItem *item;

    if (!func_0022A988(theTexture)) {
        return 1;
    }
    item = (I3rItem *)func_0022A978(theTexture);
    if (!func_0022A898(item)) {
        return 1;
    }
    func_0022A890(item)->m_unk0 = (unsigned long)theRect;
    return 0;
}

int func_0021ABA0(I3rItem *theTexture, void *theData)
{
    I3rItem *item;

    if (!func_0022A988(theTexture)) {
        return 1;
    }
    item = (I3rItem *)func_0022A978(theTexture);
    if (!func_0022A8B8(item)) {
        return 1;
    }
    func_0022A8A8(item)->m_unk0 = (__SIZE_TYPE__)theData;
    return 0;
}

int func_0021AC10(I3rItem *theTexture, void *theData)
{
    I3rItem *item;

    if (!func_0022A988(theTexture)) {
        return 1;
    }
    item = (I3rItem *)func_0022A978(theTexture);
    if (!func_0022A8D8(item)) {
        return 1;
    }
    func_0022A8C8(item)->m_unk0 = (__SIZE_TYPE__)theData;
    return 0;
}

void func_0021AC80(I3dRenderData *theData)
{
    func_00236960((float *)&theData->m_unk00);
    theData->m_unk10 = 0;
    theData->m_unk14 = 0;
    theData->m_unk18 = 0;
    theData->m_unk1C = 0;
    theData->m_unk20 = 0;
    theData->m_unk24 = 0;
    theData->m_unk28 = 0;
    theData->m_unk2C = 0;
    theData->m_unk30 = 0;
    theData->m_unk34 = 0;
}

int func_0021ACD0(I3dRenderData *theData, unsigned int theCount, const I3dVector (*theSource)[2])
{
    theData->m_unk10 = theCount;
    if (theCount != 0) {
        I3dVector (*buffer)[2] = (I3dVector (*)[2])func_0021F280(theData->m_unk38, theCount * 2);
        unsigned int index;

        for (index = 0; index < theCount; ++index) {
            I3dVector *target = buffer[index];
            const I3dVector *source = theSource[index];

            func_002375D8(target[0], source[0]);
            *(u_long128 *)target[1] = *(const u_long128 *)source[1];
        }
        theData->m_unk14 = buffer;
    } else {
        theData->m_unk14 = 0;
    }
    return 0;
}

int func_0021AD88(I3dRenderData *theData, unsigned int theCount, const I3dVector (*theSource)[3])
{
    theData->m_unk28 = theCount;
    if (theCount != 0) {
        I3dVector (*buffer)[3] = (I3dVector (*)[3])func_0021F280(theData->m_unk38, theCount * 3);
        unsigned int index;

        for (index = 0; index < theCount; ++index) {
            I3dVector *target = buffer[index];
            const I3dVector *source = theSource[index];

            func_002375D8(target[0], source[0]);
            *(u_long128 *)target[1] = *(const u_long128 *)source[1];
            *(u_long128 *)target[2] = *(const u_long128 *)source[2];
        }
        theData->m_unk2C = buffer;
    } else {
        theData->m_unk2C = 0;
    }
    return 0;
}

int func_0021AE58(I3dRenderData *theData, unsigned int theCount, const void *theSource)
{
    theData->m_unk30 = theCount;
    if (theCount != 0) {
        void *buffer = func_0021F280(theData->m_unk38, theCount * 3);
        __builtin_memcpy(buffer, theSource, theCount * (3 * sizeof(u_long128)));
        theData->m_unk34 = buffer;
    } else {
        theData->m_unk34 = 0;
    }
    return 0;
}

int func_0021AED8(I3dRenderData *theData, unsigned int theCount, const void *theSource)
{
    theData->m_unk18 = theCount;
    if (theCount != 0) {
        void *buffer = func_0021F280(theData->m_unk38, theCount * 2);
        __builtin_memcpy(buffer, theSource, theCount * 2 * sizeof(u_long128));
        theData->m_unk1C = buffer;
    } else {
        theData->m_unk1C = 0;
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_0030241C);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003024B0);

// NON_MATCHING: 5/108 differ, 8 edits
#ifdef NON_MATCHING
int func_0021AF50(I3dRenderData *theData, unsigned int theCount, const void *theSource)
{
    register const I3dSpotLight *source PS2_REG("$20") = (const I3dSpotLight *)theSource;
    register I3dSpotLight *lights PS2_REG("$21");
    register unsigned int i PS2_REG("$18");

    theData->m_unk20 = theCount;
    if (theCount != 0) {
        i = 0;
        lights = (I3dSpotLight *)func_0021F280(theData->m_unk38, theCount * 4);
        if (i < theCount) {
            const float maxAngle = 1.569796324f;
            const float coneScale = 0.95f;
            const float unit = 1.0f;
            do {
                register const I3dSpotLight *in PS2_REG("$16") = &source[i];
                register I3dSpotLight *out PS2_REG("$17") = &lights[i];
                register float outerAngle PS2_REG("$f21");
                register float innerAngle PS2_REG("$f12");
                float minAngle;
                float innerCos;
                float outerCos;
                float cutoff;

                register u_long128 first PS2_REG("$14") = in->m_unk00;

                out->m_unk00 = first;
                func_002375D8(out->m_direction, in->m_direction);
                {
                    register u_long128 color PS2_REG("$15") = in->m_unk20;
                    out->m_unk20 = color;
                }
                outerAngle = in->m_unk34;
                innerAngle = in->m_unk30;
                if (maxAngle < outerAngle) {
                    outerAngle = maxAngle;
                }
                minAngle = 0.001f;
                if (outerAngle < minAngle) {
                    outerAngle = minAngle;
                }
                if (innerAngle > maxAngle) {
                    innerAngle = maxAngle;
                }
                if (innerAngle < minAngle) {
                    innerAngle = minAngle;
                }
                cutoff = outerAngle * coneScale;
                if (cutoff < innerAngle) {
                    innerAngle = cutoff;
                }

                ++i;
                innerCos = __builtin_cosf(innerAngle);
                outerCos = __builtin_cosf(outerAngle);
                out->m_unk30 = outerCos;
                out->m_unk38 = outerCos * outerCos;
                out->m_unk34 = unit / (innerCos - outerCos);
                out->m_unk3C = unit / __builtin_sinf(outerAngle);
            } while (i < theCount);
        }
        theData->m_unk24 = lights;
    } else {
        theData->m_unk24 = 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021AF50);
#endif

int func_0021B100(void *theOut, const void *theIn)
{
    *(u_long128 *)theOut = *(const u_long128 *)theIn;
    return 0;
}

// Clears what a draw call keeps of its data.
void func_0021B110(I3dRenderData *theData)
{
    volatile I3dRenderData *data = theData;

#ifdef TARGET_PS2
    data->m_unk00 = i3dZeroQuadword;
#else
    theData->m_unk00 = u_long128();
#endif
    data->m_unk38 = 0;
    data->m_unk10 = 0;
    data->m_unk14 = 0;
    data->m_unk18 = 0;
    data->m_unk1C = 0;
    data->m_unk20 = 0;
    data->m_unk24 = 0;
    data->m_unk28 = 0;
    data->m_unk2C = 0;
    data->m_unk30 = 0;
    data->m_unk34 = 0;
}

I3dRenderData *func_0021B148(I3dDraw *theDraw, const I3dRenderData *theLights)
{
    I3dRenderData *data = (I3dRenderData *)func_0021F280(theDraw, 4);

    func_0021B110(data);
    data->m_unk38 = theDraw;
    func_0021B100(data, theLights);
    if (theLights->m_unk14 != 0) {
        func_0021ACD0(data, theLights->m_unk10, (const I3dVector (*)[2])theLights->m_unk14);
    }
    if (theLights->m_unk1C != 0) {
        func_0021AED8(data, theLights->m_unk18, theLights->m_unk1C);
    }
    if (theLights->m_unk24 != 0) {
        func_0021AF50(data, theLights->m_unk20, theLights->m_unk24);
    }
    if (theLights->m_unk2C != 0) {
        func_0021AD88(data, theLights->m_unk28, (const I3dVector (*)[3])theLights->m_unk2C);
    }
    if (theLights->m_unk34 != 0) {
        func_0021AE58(data, theLights->m_unk30, theLights->m_unk34);
    }
    return data;
}

void func_0021B220(I3dRenderNode *theNode, I3dRenderNode *theAnchor)
{
    I3dRenderNode *next = theAnchor->m_next;

    next->m_prev = theNode;
    theNode->m_next = next;
    theNode->m_prev = theAnchor;
    theAnchor->m_next = theNode;
}

void func_0021B238(I3dRenderNode *theNode, I3dRenderNode *theAnchor)
{
    I3dRenderNode *next = theNode->m_next;
    I3dRenderNode *prev = theNode->m_prev;
    I3dRenderNode *anchorNext;

    next->m_prev = prev;
    prev->m_next = next;

    anchorNext = theAnchor->m_next;
    anchorNext->m_prev = theNode;
    theNode->m_next = anchorNext;
    theNode->m_prev = theAnchor;
    theAnchor->m_next = theNode;
}

unsigned long long *func_0021B260(I3dRenderNode *theNode, unsigned int theIndex)
{
    unsigned long long **slots;

    ++theNode->m_unk14[theIndex];
    __builtin_memcpy(&slots, &theNode->m_unk10, sizeof(slots));
    return slots[theIndex];
}

int func_0021B288(I3dRenderNode *theNode)
{
    register unsigned int i PS2_REG("$16") = 0;
    register I3dRenderNode *node PS2_REG("$17") = theNode;
    register unsigned int count PS2_REG("$18") = theNode->m_unk28;

    for (; i < count; ++i) {
        if (node->m_unk14[i] != 0) {
            func_00224D88(node->m_unk10[i]);
        }
    }
    return 0;
}

void func_0021B300(I3dRenderNodeParams *theParams)
{
    theParams->m_unk00 = 0.0f;
    theParams->m_unk04 = 0;
    theParams->m_unk08 = 0;
    theParams->m_unk0C = 0;
    theParams->m_unk10 = 0;
    theParams->m_unk14 = 0;
}

// NON_MATCHING: 2/92 differ, 2 edits: the copy of the draw into $a0 comes one store early
#ifdef NON_MATCHING
int func_0021B320(I3dRenderNode *theNode, I3dRenderStage *theStage,
                  const I3dRenderNodeParams *theParams, unsigned int theKey)
{
    volatile I3dRenderStage *stage = theStage;
    volatile I3dRenderNode *node = theNode;
    const volatile I3dRenderNodeParams *params = theParams;
    I3dDraw *draw = stage->m_draw;
    I3dPacketState *state;
    unsigned int count;
    unsigned int keyCount;
    float depth;
    unsigned int copy0C;
    unsigned int copy10;
    unsigned int copy14;
    unsigned int mode;
    unsigned int arg2;
    unsigned int arg3;

    node->m_unk0 = theKey;
    node->m_next = theNode;
    node->m_prev = theNode;
    __builtin_memcpy(&mode, &theParams->m_unk0C, sizeof(mode));
    __builtin_memcpy(&arg2, &theParams->m_unk10, sizeof(arg2));
    __builtin_memcpy(&arg3, &theParams->m_unk14, sizeof(arg3));
    state = func_0021F850(draw, mode, arg2, arg3);
    node->m_unk0C = state;
    node->m_unk18 = theStage;
    node->m_unk10 = 0;
    node->m_unk1C = 0;
    node->m_unk24 = 0;
    keyCount = params->m_unk08;
    depth = params->m_unk00;
    node->m_unk28 = keyCount;
    copy0C = params->m_unk0C;
    copy10 = params->m_unk10;
    copy14 = params->m_unk14;
    node->m_unk20 = depth;
    node->m_unk2C = copy0C;
    node->m_unk30 = copy10;
    node->m_unk34 = copy14;

    count = params->m_unk08;
    if (count != 0) {
        unsigned int index = 0;
        unsigned int *keys = (unsigned int *)func_0021F280(draw, (count * sizeof(*keys) + 15) >> 4);
        unsigned long long **slots
            = (unsigned long long **)func_0021F280(draw, (params->m_unk08 * sizeof(*slots) + 15) >> 4);
        unsigned int *offsets;

        node->m_unk10 = slots;
        offsets = (unsigned int *)func_0021F280(draw, (params->m_unk08 * sizeof(*offsets) + 15) >> 4);
        node->m_unk14 = offsets;
        node->m_unk24 = keys;

        if (params->m_unk08 != 0) {
            do {
                unsigned int current = index++;
                unsigned long long *packet;

                keys[current] = theParams->m_unk04[current];
                packet = (unsigned long long *)func_0021F280(draw, 6);
                ((unsigned long long *volatile *)node->m_unk10)[current] = packet;
                ((volatile unsigned int *)node->m_unk14)[current] = 0;
            } while (index < params->m_unk08);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021B320);
#endif

unsigned long long *func_0021B490(unsigned long long *thePacket, unsigned long long theCount,
                                  unsigned int theTag, unsigned int theAddress,
                                  unsigned int theVif0, unsigned long long theVif1)
{
    unsigned long long tag = theTag << 24;
    register unsigned long long address PS2_REG("$7") = (unsigned long long)(int)theAddress << 32;
    unsigned long long vif0 = theVif0;
    unsigned long long count = theCount & 0xFFFFULL;
    register unsigned long long vif1 PS2_REG("$9") = theVif1 << 32;

    address |= tag;
    address |= count;
    vif1 |= vif0;
    thePacket[0] = address;
    thePacket[1] = vif1;
    return thePacket + 2;
}

unsigned long long *func_0021B4D0(unsigned long long *thePacket, unsigned long long theCount,
                                  unsigned int theTag, const unsigned long long *theNextPacket)
{
    unsigned long long count = theCount & 0xFFFFULL;

    return func_0021B490(thePacket, count, theTag & 0xFF,
                         (unsigned int)(__SIZE_TYPE__)theNextPacket, 0x11000000, count | 0x50000000);
}

unsigned long long *func_0021B4F8(unsigned long long *thePacket, const unsigned long long *theNextPacket)
{
    return func_0021B4D0(thePacket, 6, 0x30, theNextPacket);
}

unsigned long long *func_0021B518(unsigned long long *thePacket, I3dRenderNode *theNode,
                                  unsigned int theIndex)
{
    return func_0021B4F8(thePacket, func_0021B260(theNode, theIndex));
}

// One GS register, with its value.
unsigned long long *func_0021B550(unsigned long long *thePacket, unsigned long long theRegister,
                                  unsigned long long theValue)
{
    thePacket[2] = 0x1000000000008001ULL;
    thePacket[3] = 0xE;
    thePacket[4] = theValue;
    thePacket[5] = theRegister;
    thePacket = func_0021B4D0(thePacket, 2, 0x10, 0);
    return thePacket + 4;
}

// The DMA tag that calls the stage's view, when it has one.
unsigned long long *func_0021B5A0(unsigned long long *thePacket, const I3dRenderStage *theStage)
{
    const I3dViewState *view = theStage->m_unk834;
    I3dGsWord *packet = (I3dGsWord *)thePacket;

    if (view != 0) {
        packet[0].m_value = ((unsigned long long)view->m_unk3F8 << 32) | 0x50000000ULL;
        packet[1].m_value = 0;
        return thePacket + 2;
    }
    return thePacket;
}

unsigned long long *func_0021B5D0(unsigned long long *thePacket, const I3dRenderStage *theStage)
{
    const I3dFogState *fog = theStage->m_unk830;
    unsigned long long *next = thePacket + 2;

    if (fog != 0) {
        unsigned int address;

        __builtin_memcpy(&address, &fog->m_unk18, sizeof(address));
        thePacket[1] = 0;
        thePacket[0] = ((unsigned long long)address << 32) | 0x50000000ULL;
    } else {
        next = thePacket;
    }
    return next;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302554);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003026B0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003026C0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003026D0);

unsigned long long *func_0021B600(unsigned long long *thePacket, unsigned int theMode)
{
    unsigned long long value = 0;

    if (theMode != 0) {
        switch (theMode) {
        case 1:
            value = 0x40;
            break;
        case 2:
            value = 0;
            break;
        case 16:
            value = 0x44;
            break;
        case 17:
            value = 0x48;
            break;
        case 18:
            value = 0x42;
            break;
        case 32:
            value = 0x54;
            break;
        case 33:
            value = 0x58;
            break;
        case 34:
            value = 0x52;
            break;
        case 35:
        default:
            break;
        }
        return func_0021B550(thePacket, 0x42, value);
    }
    return thePacket;
}

unsigned long long *func_0021B698(unsigned long long *thePacket)
{
    unsigned long long *next = func_0021B600(thePacket, 0x10);

    return func_0021B550(next, 0x47, 0x5000DULL);
}

unsigned long long *func_0021B6C8(unsigned long long *thePacket)
{
    unsigned long long *packet;
    register unsigned long long tag PS2_REG("$15");
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");
    register unsigned long long vertex PS2_REG("$15");

    packet = func_0021B550(thePacket, 0x47, 0x32001ULL);
    packet = func_0021B4D0(packet, 3, 0x10, 0);
    tag = 0x4400000000008001ULL;
    packet[3] = 0;
    packet[0] = tag;
    registers = 0xF550;
    packet[1] = registers;
    primitive = 6;
    packet[2] = primitive;
    vertex = 0xFFFFFFFFULL;
    packet[4] = vertex;
    return func_0021B550(packet + 6, 0x47, 0x50000ULL);
}

void func_0021B740(int theOut[4], const I3dVector theIn)
{
    I3dVector vertex ALIGNED(16);

    func_00237438(vertex, theIn, D_002DB340);
    func_002373D8(vertex, vertex, D_002DB330);
    func_00237610(theOut, vertex);
}

void func_0021B790(int theOut[4], const I3dVector theIn, const I3dVector theScale)
{
    I3dVector scaled ALIGNED(16);

    func_00237450(scaled, theIn, theScale);
    func_00237600(theOut, scaled);
}

unsigned long long *func_0021B7C8(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theColor)
{
    thePacket[2] = 0x3023400000008001ULL;
    thePacket[3] = 0x551;
    func_0021B790((int *)&thePacket[4], theColor, D_003026C0);
    func_0021B740((int *)&thePacket[6], theVertex0);
    func_0021B740((int *)&thePacket[8], theVertex1);
    return func_0021B4D0(thePacket, 4, 0x10, 0) + 8;
}

extern const unsigned long long D_00302850;
// A sprite with its texture, in one color (the tag at D_00302850 says so).
unsigned long long *func_0021B860(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theUv0,
                                  const I3dVector theUv1, const I3dVector theColor)
{
    unsigned long long *start = thePacket;
    volatile unsigned long long *head = thePacket;

    head[3] = 0x53531;
    head[2] = D_00302850;
    thePacket += 4;
    func_0021B790((int *)thePacket, theColor, D_003026B0);
    func_00237610((int *)(start + 6), theUv0);
    func_0021B740((int *)(start + 8), theVertex0);
    func_00237610((int *)(start + 10), theUv1);
    func_0021B740((int *)(start + 12), theVertex1);
    return func_0021B4D0(start, 6, 0x10, 0) + 12;
}

unsigned long long *func_0021B928(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theVertex2,
                                  const I3dVector theColor)
{
    register unsigned long long registers PS2_REG("$15") = 0x5551;
    register const unsigned long long *tagAddress PS2_REG("$14");
    register unsigned long long tag PS2_REG("$15");

    thePacket[3] = registers;
    tagAddress = &D_00302858;
    tag = *tagAddress;
    thePacket[2] = tag;
    func_0021B790((int *)&thePacket[4], theColor, D_003026C0);
    func_0021B740((int *)&thePacket[6], theVertex0);
    func_0021B740((int *)&thePacket[8], theVertex1);
    func_0021B740((int *)&thePacket[10], theVertex2);
    return func_0021B4D0(thePacket, 5, 0x10, 0) + 10;
}

unsigned long long *func_0021B9D0(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theVertex2,
                                  const I3dVector theUv0, const I3dVector theUv1,
                                  const I3dVector theUv2, const I3dVector theColor)
{
    register unsigned long long registers PS2_REG("$15") = 0x5353531;
    register const unsigned long long *tagAddress PS2_REG("$14");
    register unsigned long long tag PS2_REG("$15");

    thePacket[3] = registers;
    tagAddress = &D_00302860;
    tag = *tagAddress;
    thePacket[2] = tag;
    func_0021B790((int *)&thePacket[4], theColor, D_003026B0);
    func_00237610((int *)&thePacket[6], theUv0);
    func_0021B740((int *)&thePacket[8], theVertex0);
    func_00237610((int *)&thePacket[10], theUv1);
    func_0021B740((int *)&thePacket[12], theVertex1);
    func_00237610((int *)&thePacket[14], theUv2);
    func_0021B740((int *)&thePacket[16], theVertex2);
    return func_0021B4D0(thePacket, 8, 0x10, 0) + 16;
}

extern const unsigned long long D_00302868;
// A shaded triangle.
unsigned long long *func_0021BAC8(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theVertex2,
                                  const I3dVector theColor0, const I3dVector theColor1,
                                  const I3dVector theColor2)
{
    volatile unsigned long long *packet = thePacket;

    packet[3] = 0x515151;
    packet[2] = D_00302868;
    func_0021B790((int *)(thePacket + 4), theColor0, D_003026C0);
    func_0021B740((int *)(thePacket + 6), theVertex0);
    func_0021B790((int *)(thePacket + 8), theColor1, D_003026C0);
    func_0021B740((int *)(thePacket + 10), theVertex1);
    func_0021B790((int *)(thePacket + 12), theColor2, D_003026C0);
    func_0021B740((int *)(thePacket + 14), theVertex2);
    return func_0021B4D0(thePacket, 7, 0x10, 0) + 14;
}

// NON_MATCHING: 2/73 differ, 2 edits
#ifdef NON_MATCHING
extern const unsigned long long D_00302870;
extern const unsigned long long D_00302878;
unsigned long long *func_0021BBB8(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theVertex2,
                                  const I3dVector theUv0, const I3dVector theUv1, const I3dVector theUv2,
                                  const I3dVector theColor0, const I3dVector theColor1, const I3dVector theColor2)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    const float *scale = D_003026B0;
    register const float *uv1 PS2_REG("$19") = theUv1;
    register const unsigned long long *tagAddress PS2_REG("$15");
    register unsigned long long tag PS2_REG("$14");

    tagAddress = &D_00302870;
    tag = *tagAddress;
    packet[2] = tag;
    tagAddress = &D_00302878;
    tag = *tagAddress;
    packet[3] = tag;
    packet += 4;
    func_00237610((int *)packet, theUv0);
    func_0021B790((int *)&thePacket[6], theColor0, scale);
    func_0021B740((int *)&thePacket[8], theVertex0);
    func_00237610((int *)&thePacket[10], uv1);
    func_0021B790((int *)&thePacket[12], theColor1, scale);
    func_0021B740((int *)&thePacket[14], theVertex1);
    func_00237610((int *)&thePacket[16], theUv2);
    func_0021B790((int *)&thePacket[18], theColor2, scale);
    func_0021B740((int *)&thePacket[20], theVertex2);
    return func_0021B4D0(thePacket, 10, 0x10, 0) + 20;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021BBB8);
#endif

unsigned long long *func_0021BCE0(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theColor)
{
    thePacket[2] = 0x3020C00000008001ULL;
    thePacket[3] = 0x551;
    func_0021B790((int *)&thePacket[4], theColor, D_003026C0);
    func_0021B740((int *)&thePacket[6], theVertex0);
    func_0021B740((int *)&thePacket[8], theVertex1);
    return func_0021B4D0(thePacket, 4, 0x10, 0) + 8;
}

extern const unsigned long long D_00302880;
// A line with its texture, in one color.
unsigned long long *func_0021BD78(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theUv0,
                                  const I3dVector theUv1, const I3dVector theColor)
{
    unsigned long long *start = thePacket;
    volatile unsigned long long *head = thePacket;

    head[3] = 0x53531;
    head[2] = D_00302880;
    thePacket += 4;
    func_0021B790((int *)thePacket, theColor, D_003026B0);
    func_00237610((int *)(start + 6), theUv0);
    func_0021B740((int *)(start + 8), theVertex0);
    func_00237610((int *)(start + 10), theUv1);
    func_0021B740((int *)(start + 12), theVertex1);
    return func_0021B4D0(start, 6, 0x10, 0) + 12;
}

unsigned long long *func_0021BE40(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theColor0,
                                  const I3dVector theColor1)
{
    register unsigned long long tag PS2_REG("$15") = 0x5151;

    thePacket[3] = tag;
    tag = D_00302888;
    thePacket[2] = tag;
    func_0021B790((int *)&thePacket[4], theColor0, D_003026C0);
    func_0021B740((int *)&thePacket[6], theVertex0);
    func_0021B790((int *)&thePacket[8], theColor1, D_003026C0);
    func_0021B740((int *)&thePacket[10], theVertex1);
    return func_0021B4D0(thePacket, 5, 0x10, 0) + 10;
}

extern const unsigned long long D_00302890;
// A line with its texture, shaded.
unsigned long long *func_0021BEF8(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theUv0,
                                  const I3dVector theUv1, const I3dVector theColor0,
                                  const I3dVector theColor1)
{
    register unsigned long long *start PS2_REG("$16") = thePacket;

    thePacket[3] = 0x513513;
    thePacket[2] = *(const volatile unsigned long long *)&D_00302890;
    thePacket += 4;
    func_00237610((int *)thePacket, theUv0);
    func_0021B790((int *)(start + 6), theColor0, D_003026B0);
    func_0021B740((int *)(start + 8), theVertex0);
    func_00237610((int *)(start + 10), theUv1);
    func_0021B790((int *)(start + 12), theColor1, D_003026B0);
    func_0021B740((int *)(start + 14), theVertex1);
    return func_0021B4D0(start, 7, 0x10, 0) + 14;
}

unsigned long long *func_0021BFE8(unsigned long long *thePacket, const I3dVector theVertex,
                                  const I3dVector theColor)
{
    thePacket[2] = 0x2020400000008001ULL;
    thePacket[3] = 0x51;
    func_0021B790((int *)&thePacket[4], theColor, D_003026C0);
    func_0021B740((int *)&thePacket[6], theVertex);
    return func_0021B4D0(thePacket, 3, 0x10, 0) + 6;
}

unsigned long long *func_0021C068(unsigned long long *thePacket, const I3dVector theVertex,
                                  const I3dVector theTexture, const I3dVector theColor)
{
    thePacket[2] = 0x30A8400000008001ULL;
    thePacket[3] = 0x513;
    func_002372D0((float *)&thePacket[4], theTexture);
    func_0021B790((int *)&thePacket[6], theColor, D_003026B0);
    func_0021B740((int *)&thePacket[8], theVertex);
    return func_0021B4D0(thePacket, 4, 0x10, 0) + 8;
}

void func_0021C100(const float *theVector)
{
    func_002372D0(D_002DB330, theVector);
}

void func_0021C120(const float *theVector)
{
    func_002372D0(D_002DB340, theVector);
}

// A sprite (a rectangle) in one color.
unsigned long long *func_0021C140(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theColor)
{
    thePacket[2] = 0x4400000000008001ULL;
    thePacket[3] = 0x5510;
    thePacket[4] = 0x46;
    thePacket[5] = theColor;
    thePacket[6] = theVertex0;
    thePacket[7] = theVertex1;
    thePacket = func_0021B4D0(thePacket, 3, 0x10, 0);
    return thePacket + 6;
}

// A sprite with its texture, in one color.
unsigned long long *func_0021C1A0(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theUv0,
                                  unsigned long long theUv1, unsigned long long theColor)
{
    unsigned long long *gif = thePacket + 2;
    *gif++ = 0x6400000000008001ULL;
    *gif++ = 0x535310;
    *gif++ = 0x156;
    *gif++ = theColor;
    *gif++ = theUv0;
    *gif++ = theVertex0;
    *gif++ = theUv1;
    *gif = theVertex1;
    thePacket = func_0021B4D0(thePacket, 4, 0x10, 0);
    return thePacket + 8;
}

unsigned long long *func_0021C208(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theSt0,
                                  unsigned long long theSt1, unsigned long long theColor)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long tag PS2_REG("$15") = 0x6400000000008001ULL;
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");

    packet[9] = theVertex1;
    packet[5] = theColor;
    packet[8] = theSt1;
    packet[2] = tag;
    registers = 0x525210;
    packet[3] = registers;
    primitive = 0x56;
    packet[4] = primitive;
    packet[6] = theSt0;
    packet[7] = theVertex0;
    return func_0021B4D0(thePacket, 4, 0x10, 0) + 8;
}

// A triangle in one color.
unsigned long long *func_0021C270(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theVertex2,
                                  unsigned long long theColor)
{
    unsigned long long *gif = thePacket + 2;

    *gif++ = 0x6400000000008001ULL;
    *gif++ = 0xF55510;
    *gif++ = 0x43;
    *gif++ = theColor;
    *gif++ = theVertex0;
    *gif++ = theVertex1;
    *gif = theVertex2;
    thePacket = func_0021B4D0(thePacket, 4, 0x10, 0);
    return thePacket + 8;
}

unsigned long long *func_0021C2D8(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theVertex2,
                                  unsigned long long theUv0, unsigned long long theUv1,
                                  unsigned long long theUv2, unsigned long long theColor)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long tag PS2_REG("$15") = 0x8400000000008001ULL;
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");

    packet[11] = theVertex2;
    packet[2] = tag;
    registers = 0x53535310;
    packet[3] = registers;
    primitive = 0x153;
    packet[4] = primitive;
    packet[5] = theColor;
    packet[6] = theUv0;
    packet[7] = theVertex0;
    packet[8] = theUv1;
    packet[9] = theVertex1;
    packet[10] = theUv2;
    return func_0021B4D0(thePacket, 5, 0x10, 0) + 10;
}

unsigned long long *func_0021C348(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theVertex2,
                                  unsigned long long theUv0, unsigned long long theUv1,
                                  unsigned long long theUv2, unsigned long long theColor)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long tag PS2_REG("$15") = 0x8400000000008001ULL;
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");

    packet[11] = theVertex2;
    packet[2] = tag;
    registers = 0x52525210;
    packet[3] = registers;
    primitive = 0x53;
    packet[4] = primitive;
    packet[5] = theColor;
    packet[6] = theUv0;
    packet[7] = theVertex0;
    packet[8] = theUv1;
    packet[9] = theVertex1;
    packet[10] = theUv2;
    return func_0021B4D0(thePacket, 5, 0x10, 0) + 10;
}

unsigned long long *func_0021C3B8(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theVertex2,
                                  unsigned long long theColor0, unsigned long long theColor1,
                                  unsigned long long theColor2)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long tag PS2_REG("$15") = 0x8400000000008001ULL;
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");

    packet[11] = theVertex2;
    packet[6] = theColor0;
    packet[8] = theColor1;
    packet[2] = tag;
    packet[7] = theVertex0;
    packet[10] = theColor2;
    registers = 0x515151F0;
    packet[3] = registers;
    packet[9] = theVertex1;
    primitive = 0x4B;
    packet[4] = primitive;
    return func_0021B4D0(thePacket, 5, 0x10, 0) + 10;
}

extern const unsigned long long D_00302898;
// A shaded triangle with its texture in texels.
unsigned long long *func_0021C428(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theVertex2,
                                  unsigned long long theColor0, unsigned long long theColor1,
                                  unsigned long long theColor2, unsigned long long theUv0,
                                  unsigned long long theUv1, unsigned long long theUv2)
{
    volatile unsigned long long *head = thePacket;

    head[2] = 0xA400000000008001ULL;
    thePacket[3] = D_00302898;
    head[4] = 0x15B;
    thePacket[5] = theColor0;
    thePacket[6] = theUv0;
    thePacket[7] = theVertex0;
    thePacket[8] = theColor1;
    thePacket[9] = theUv1;
    thePacket[10] = theVertex1;
    thePacket[11] = theColor2;
    thePacket[12] = theUv2;
    thePacket[13] = theVertex2;
    thePacket = func_0021B4D0(thePacket, 6, 0x10, 0);
    return thePacket + 12;
}

extern const unsigned long long D_003028A0;
// A shaded triangle with its texture in S, T, Q.
unsigned long long *func_0021C4B0(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theVertex2,
                                  unsigned long long theSt0, unsigned long long theSt1,
                                  unsigned long long theSt2, unsigned long long theColor0,
                                  unsigned long long theColor1, unsigned long long theColor2)
{
    volatile unsigned long long *head = thePacket;

    head[2] = 0xA400000000008001ULL;
    thePacket[3] = D_003028A0;
    head[4] = 0x5B;
    thePacket[5] = theSt0;
    thePacket[6] = theColor0;
    thePacket[7] = theVertex0;
    thePacket[8] = theSt1;
    thePacket[9] = theColor1;
    thePacket[10] = theVertex1;
    thePacket[11] = theSt2;
    thePacket[12] = theColor2;
    thePacket[13] = theVertex2;
    thePacket = func_0021B4D0(thePacket, 6, 0x10, 0);
    return thePacket + 12;
}

unsigned long long *func_0021C538(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theColor)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long vertex0 PS2_REG("$13") = theVertex0;
    register unsigned long long color PS2_REG("$14") = theColor;

    packet[7] = theVertex1;
    packet[2] = 0x4400000000008001ULL;
    packet[3] = 0x5510;
    packet[4] = 0x41;
    packet[5] = color;
    packet[6] = vertex0;
    return func_0021B4D0(packet, 3, 0x10, 0) + 6;
}

unsigned long long *func_0021C598(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theUv0,
                                  unsigned long long theUv1, unsigned long long theColor)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long tag PS2_REG("$15") = 0x6400000000008001ULL;
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");

    packet[9] = theVertex1;
    packet[5] = theColor;
    packet[8] = theUv1;
    packet[2] = tag;
    registers = 0x535310;
    packet[3] = registers;
    primitive = 0x151;
    packet[4] = primitive;
    packet[6] = theUv0;
    packet[7] = theVertex0;
    return func_0021B4D0(thePacket, 4, 0x10, 0) + 8;
}

unsigned long long *func_0021C600(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theSt0,
                                  unsigned long long theSt1, unsigned long long theColor)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long tag PS2_REG("$15") = 0x6400000000008001ULL;
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");

    packet[9] = theVertex1;
    packet[5] = theColor;
    packet[8] = theSt1;
    packet[2] = tag;
    registers = 0x525210;
    packet[3] = registers;
    primitive = 0x51;
    packet[4] = primitive;
    packet[6] = theSt0;
    packet[7] = theVertex0;
    return func_0021B4D0(thePacket, 4, 0x10, 0) + 8;
}

unsigned long long *func_0021C668(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theColor0,
                                  unsigned long long theColor1)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long vertex0 PS2_REG("$13") = theVertex0;
    register unsigned long long color0 PS2_REG("$14") = theColor0;

    packet[9] = theVertex1;
    packet[8] = theColor1;
    packet[2] = 0x6400000000008001ULL;
    packet[3] = 0x5151F0;
    packet[4] = 0x49;
    packet[6] = color0;
    packet[7] = vertex0;
    return func_0021B4D0(packet, 4, 0x10, 0) + 8;
}

unsigned long long *func_0021C6D0(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theUv0,
                                  unsigned long long theUv1, unsigned long long theColor0,
                                  unsigned long long theColor1)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long tag PS2_REG("$15") = 0x8400000000008001ULL;
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");

    packet[10] = theVertex1;
    packet[6] = theColor0;
    packet[8] = theUv1;
    packet[2] = tag;
    registers = 0xF5135130ULL;
    packet[3] = registers;
    primitive = 0x159;
    packet[4] = primitive;
    packet[5] = theUv0;
    packet[7] = theVertex0;
    packet[9] = theColor1;
    return func_0021B4D0(thePacket, 5, 0x10, 0) + 10;
}

unsigned long long *func_0021C740(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theSt0,
                                  unsigned long long theSt1, unsigned long long theColor0,
                                  unsigned long long theColor1)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long tag PS2_REG("$15") = 0x8400000000008001ULL;
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");

    packet[10] = theVertex1;
    packet[6] = theColor0;
    packet[8] = theSt1;
    packet[2] = tag;
    registers = 0xF5125120ULL;
    packet[3] = registers;
    primitive = 0x59;
    packet[4] = primitive;
    packet[5] = theSt0;
    packet[7] = theVertex0;
    packet[9] = theColor1;
    return func_0021B4D0(thePacket, 5, 0x10, 0) + 10;
}

unsigned long long *func_0021C7B0(unsigned long long *thePacket,
                                  unsigned long long theVertex, unsigned long long theColor)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    unsigned long long tagValue;
    register unsigned long long tag PS2_REG("$15") = (tagValue = 0x4400000000008001ULL);
    register unsigned long long color PS2_REG("$14");
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");

    packet[6] = theVertex;
    packet[2] = tag;
    registers = 0xF510;
    color = theColor;
    unsigned long long registersValue;
    packet[3] = (registersValue = registers);
    packet[5] = color;
    primitive = 0x40;
    unsigned long long primitiveValue;
    packet[4] = (primitiveValue = primitive);
    return func_0021B4D0(thePacket, 3, 0x10, 0) + 6;
}

unsigned long long *func_0021C808(unsigned long long *thePacket, unsigned long long theVertex,
                                  unsigned long long theUv, unsigned long long theColor)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long uv PS2_REG("$14") = theUv;
    register unsigned long long color PS2_REG("$13") = theColor;

    packet[7] = theVertex;
    packet[2] = 0x4400000000008001ULL;
    packet[3] = 0x5130;
    packet[4] = 0x150;
    packet[5] = uv;
    packet[6] = color;
    return func_0021B4D0(packet, 3, 0x10, 0) + 6;
}

unsigned long long *func_0021C868(unsigned long long *thePacket, unsigned long long theVertex,
                                  unsigned long long theSt, unsigned long long theColor)
{
    register unsigned long long *packet PS2_REG("$4") = thePacket;
    register unsigned long long st PS2_REG("$14") = theSt;
    register unsigned long long color PS2_REG("$13") = theColor;

    packet[7] = theVertex;
    packet[2] = 0x4400000000008001ULL;
    packet[3] = 0x5120;
    packet[4] = 0x50;
    packet[5] = st;
    packet[6] = color;
    return func_0021B4D0(packet, 3, 0x10, 0) + 6;
}

// The RGBAQ register: a byte per channel, and Q's bits in the high word.
unsigned long long func_0021C8C8(int theRed, int theGreen, int theBlue, int theAlpha, float theQ)
{
    register unsigned long long green PS2_REG("$5") = theGreen;
    register unsigned long long blue PS2_REG("$6") = theBlue;
    register unsigned long long alpha PS2_REG("$7");
    register unsigned long long packed PS2_REG("$2");
    unsigned long long result;
    unsigned long long high;
    int bits;

    __builtin_memcpy(&bits, &theQ, sizeof(bits));
    green <<= 8;
    packed = bits;
    blue <<= 16;
    packed <<= 32;
    blue |= green;
    result = theRed | packed;
    result |= blue;
    alpha = theAlpha;
    alpha <<= 24;
    high = alpha;
    return result | high;
}

unsigned long long func_0021C900(float low, float high)
{
    union {
        float value;
        int bits;
    } lowWord;
    union {
        float value;
        int bits;
    } highWord;
    register int lowBits PS2_REG("$15");
    register int highBits PS2_REG("$14");
    unsigned long long packedLow;
    register unsigned long long packedHigh PS2_REG("$15");

    lowWord.value = low;
    highWord.value = high;
    lowBits = lowWord.bits;
    highBits = highWord.bits;
    packedLow = lowBits;
    packedHigh = highBits;
    return (packedLow & 0xFFFFFFFFULL) | (packedHigh << 32);
}

unsigned long long func_0021C928(unsigned long long low, int high)
{
    register unsigned long long lowBits PS2_REG("$4") = low;
    register unsigned long long packed PS2_REG("$5") = (unsigned long long)high;

    packed <<= 16;
    packed = lowBits | packed;
    return packed;
}

unsigned long long func_0021C940(unsigned long long low, int middle, unsigned long long high)
{
    register unsigned long long lowBits PS2_REG("$4") = low;
    register unsigned long long packed PS2_REG("$5") = (unsigned long long)middle;
    unsigned long long highBits = high << 32;

    packed <<= 16;
    packed = lowBits | packed;
    packed |= highBits;
    return packed;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302850);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302858);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302860);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302868);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302870);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302878);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302880);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302888);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302890);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302898);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003028A0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003028B0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302970);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003029F0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003029F8);

// NON_MATCHING: 328/391 differ, 7 relocs differ, 267 edits
#ifdef NON_MATCHING
extern void func_002372E0(I3dVector theOut, const I3dVector theIn);
extern void func_00236990(I3dMatrix theOut, const I3dMatrix theIn);
extern const unsigned long long D_003029F0;
extern const unsigned long long D_003029F8;
extern const unsigned short D_003026D0[120];
extern const u_long128 D_00302970[][4];
void *func_0021C960(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                    const I3dVector *theTexCoords, const I3dVector *theColor,
                    const I3dVector *theNormals, const I3dVector *thePositions,
                    const unsigned char *theFlags)
{
    unsigned int *w;
    unsigned long long *q = (unsigned long long *)thePacket;
    u_long128 *cursor;
    unsigned int normalAddr = 0;

    {
        register unsigned long long tag PS2_REG("$15") = 1;
        tag <<= 60;
        tag |= 0x01000101;
        q[1] = tag;
    }
    q[0] = 0x1000000BULL;
    cursor = (u_long128 *)thePacket + 1;
    w = (unsigned int *)cursor;
    w[0] = 0;
    w[3] = 0x6C098000;
    w[4] = 0x190;
    w[1] = 0;
    w[5] = 0x3F7;
    w[2] = 0;
    w[6] = 0x3F4;

    ((unsigned long long *)cursor)[4] = (theTexCoords != 0) ? D_003029F0 : D_003029F8;
    ((unsigned long long *)cursor)[5] = 0x512A;
    func_002372E0((float *)(cursor + 3), (theTexCoords != 0) ? D_003026B0 : D_003026C0);

    w[0x5C / 4] = 0;
    w[0x50 / 4] = 0x190;
    w[0x54 / 4] = 0x3D6;
    w[0x58 / 4] = 0x3D2;
    ((float *)cursor)[0x4C / 4] = 1.0f;
    ((float *)cursor)[0x48 / 4] = 1.0f;
    ((float *)cursor)[0x44 / 4] = 1.0f;
    ((float *)cursor)[0x40 / 4] = 1.0f;
    func_00236990((I3dVector *)(cursor + 6), *theMatrix);

    w[0xA4 / 4] = 0;
    w[0xAC / 4] = 0;
    w[0xA0 / 4] = 0x60018009;
    w[0xA8 / 4] = 0x14000001;
    cursor += 0xB;

    if (theNormals == 0) {
#ifdef TARGET_PS2
        u_long128 zero = 0;
#else
        u_long128 zero = {{0, 0, 0, 0}};
#endif
        ((unsigned long long *)cursor)[0] = 0x10000004ULL;
        {
            register unsigned long long tag PS2_REG("$14") = 3;
            tag <<= 60;
            tag |= 0x01005000;
            ((unsigned long long *)cursor)[1] = tag;
        }
        cursor += 1;
        if (theColor == 0) {
            ((float *)cursor)[3] = 1.0f;
            ((float *)cursor)[2] = 1.0f;
            ((float *)cursor)[1] = 1.0f;
            ((float *)cursor)[0] = 1.0f;
        } else {
            *cursor = *(const u_long128 *)theColor;
        }
        w = (unsigned int *)cursor;
        w[0x24 / 4] = 0;
        w[0x10 / 4] = 0x20000000;
        w[0x28 / 4] = 0;
        cursor[3] = zero;
        w[0x14 / 4] = 0x55555555;
        w[0x18 / 4] = 0x7C50003C;
        w[0x1C / 4] = 0x7C500121;
        w[0x20 / 4] = 0x01000101;
        w[0x2C / 4] = 0x30000000;
        cursor += 4;
    }

    do {
        int batchCount = ((unsigned int)theCount >= 0x51U) ? 0x50 : theCount;
        int i;
        u_long128 *dmaTagPtr;
        unsigned int texAddr;
        int offset;

        ((unsigned long long *)cursor)[0] = (int)(0x10000000 | ((batchCount + 4) & 0xFFFF));
        ((unsigned long long *)cursor)[1] = ((unsigned long long)((batchCount << 16) | 0x6C0001DC) << 32) | 0x10000000;
        cursor += 1;
        for (i = 0; i < batchCount; i++) {
            cursor[i] = *(const u_long128 *)&thePositions[i];
        }
        cursor += batchCount;

        w = (unsigned int *)cursor;
        w[0xC / 4] = 0x6C028000;
        w[0x10 / 4] = 0x190;
        w[0] = 0;
        w[0x14 / 4] = 0x3F4;
        w[0x18 / 4] = 0x3F3;
        w[0x30 / 4] = 0x60028002;
        w[0x3C / 4] = 0x14000001;
        w[0x24 / 4] = 0x8000;
        w[0x34 / 4] = 0x15;
        w[1] = 0;
        w[2] = 0;
        w[0x20 / 4] = 0;
        w[0x28 / 4] = 0;
        w[0x2C / 4] = batchCount;
        w[0x38 / 4] = 0;
        cursor += 4;

        dmaTagPtr = cursor;
        cursor += 1;

        if (theTexCoords != 0) {
            i = batchCount - 1;
            do {
                cursor[i] = *(const u_long128 *)&theTexCoords[i];
                i--;
            } while (i >= 0);
            texAddr = ((unsigned int)(__SIZE_TYPE__)cursor << 4) >> 4;
            cursor += batchCount;
        } else {
            texAddr = 0;
        }

        if (theNormals != 0) {
            i = batchCount - 1;
            do {
                cursor[i] = *(const u_long128 *)&theNormals[i];
                i--;
            } while (i >= 0);
            normalAddr = ((unsigned int)(__SIZE_TYPE__)cursor << 4) >> 4;
            cursor += batchCount;
        }

        ((unsigned long long *)dmaTagPtr)[1] = 0;
        ((unsigned long long *)dmaTagPtr)[0] = ((unsigned long long)(int)(((unsigned int)(__SIZE_TYPE__)cursor << 4) >> 4) << 32) | 0x20000000;

        offset = 0;
        do {
            int slice = batchCount - offset;
            int step = 0;

            if (slice >= 0x15) {
                slice = 0x14;
                step = 2;
            }
            if (theTexCoords != 0) {
                ((unsigned long long *)cursor)[0] = ((unsigned long long)(int)(texAddr + offset * 16) << 32) | (int)(0x30000000 | (slice & 0xFFFF));
                ((unsigned long long *)cursor)[1] = (unsigned long long)((slice << 16) | 0x6C008028) << 32;
                cursor += 1;
            }
            if (theNormals != 0) {
                ((unsigned long long *)cursor)[1] = (unsigned long long)((slice << 16) | 0x6C00803C) << 32;
                ((unsigned long long *)cursor)[0] = ((unsigned long long)(int)(normalAddr + offset * 16) << 32) | (int)(0x30000000 | (slice & 0xFFFF));
                cursor += 1;
            }
            if (theFlags == 0) {
                int n = (slice + 7) / 8;
                ((unsigned long long *)cursor)[1] = (unsigned long long)((n << 19) | 0x66008050) << 32;
                ((unsigned long long *)cursor)[0] = ((unsigned long long)(int)((const u_long128 (*)[3])D_003026D0)[offset / 18] << 32) | (int)(0x30000000 | (n & 0xFFFF));
                cursor += 1;
            } else {
                int groups = (slice + 3) / 4;
                int vertex = offset;
                int group = 0;

                ((unsigned long long *)cursor)[0] = (int)(0x10000000 | (groups & 0xFFFF));
                ((unsigned long long *)cursor)[1] = (unsigned long long)((groups << 18) | 0x65008050) << 32;
                cursor += 1;
                if (groups > 0) {
                    do {
                        unsigned int *out = (unsigned int *)(group * 16 + (__SIZE_TYPE__)cursor);
                        int remaining = 3;

                        do {
                            unsigned int index = vertex + 0x8000U;

                            --remaining;
                            if (theFlags[vertex] == 0) {
                                index = vertex;
                            }
                            *out++ = index;
                            ++vertex;
                        } while (remaining >= 0);
                        ++group;
                    } while (group < groups);
                }
                cursor += groups;
            }
            ((unsigned long long *)cursor)[1] = (unsigned long long)0x0320D009 << 15;
            ((unsigned long long *)cursor)[0] = ((unsigned long long)(int)(theTexCoords != 0 ? D_00302970[1] : D_00302970[0]) << 32) | 0x30000004;
            offset += slice - step;
            ((unsigned long long *)cursor)[2] = 0x10000000ULL;
            ((unsigned long long *)cursor)[3] = ((unsigned long long)0x14000001ULL << 32) | (unsigned int)slice;
            cursor += 2;
        } while (offset != batchCount);

        batchCount -= 2;
        theCount -= batchCount;
        if ((unsigned int)theCount >= 3U) {
            if (theTexCoords != 0) {
                theTexCoords += batchCount;
            }
            if (theNormals != 0) {
                theNormals += batchCount;
            }
            if (theFlags != 0) {
                theFlags += batchCount;
            }
            thePositions += batchCount;
        }
    } while ((unsigned int)theCount >= 3U);

    return cursor;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021C960);
#endif

extern const u_long128 D_003028B0[2][6];
// The DMA tag that sends one of the two setups at D_003028B0.
void func_0021CFB0(unsigned long long thePacket[2], unsigned char theMode)
{
    register const u_long128 *setup PS2_REG("$15") = D_003028B0[0];
    const u_long128 *alternate = setup + 6;
    unsigned long long commands;

    if (theMode != 0) {
        setup = alternate;
    }
    commands = 0xFFFFFF3F20000000ULL;
    thePacket[1] = commands;
    thePacket[0] = ((unsigned long long)(__PTRDIFF_TYPE__)setup << 32) | 0x30000006;
}

// NON_MATCHING: 157/194 differ, 5 relocs differ, 135 edits
#ifdef NON_MATCHING
extern void func_0021CFB0(unsigned long long *, unsigned char);
extern void func_002372F0(I3dMatrix, const I3dMatrix);
extern void func_0021D310(unsigned int [][4], const unsigned char *, unsigned int);
extern const unsigned short D_003026D0[];
extern const u_long128 D_00302970[2][4];
void *func_0021CFE8(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                    unsigned char theMode, const u_long128 *theColors,
                    const u_long128 *theNormals, const u_long128 *thePositions,
                    const unsigned char *theFlags)
{
    unsigned long long *q = (unsigned long long *)thePacket;
    u_long128 *qw = (u_long128 *)thePacket;
    unsigned long long count64;
    int vifCount;
    unsigned long long *ptr1B0;
    unsigned long long *ptr300;
    unsigned long long *ptr450;
    unsigned long long *ptr4B0;

    func_0021CFB0(q, theMode);
    count64 = (unsigned int)theCount;
    q[2] = 0x10000004ULL;
    q[3] = ((unsigned long long)0x36024003 << 33) | count64;
    if (theMatrix != 0) {
        func_002372F0((I3dVector *)(qw + 2), *theMatrix);
    }

    ptr1B0 = (unsigned long long *)(qw + 0x1B);
    vifCount = theCount << 16;
    q[0x0C] = ((unsigned long long)(__PTRDIFF_TYPE__)ptr1B0 << 32) | 0x20000000ULL |
              ((unsigned long long)(theCount + 1) & 0xFFFF);
    q[0x0D] = (unsigned long long)(vifCount | 0x6C0001DC) << 32;
    if (thePositions != 0) {
        int i = theCount - 1;

        do {
            qw[7 + i] = thePositions[i];
            --i;
        } while (i >= 0);
    }

    ptr300 = (unsigned long long *)(qw + 0x30);
    if (theMode != 0) {
        q[0x36] = ((unsigned long long)(__PTRDIFF_TYPE__)ptr300 << 32) | 0x20000000ULL |
                  (count64 & 0xFFFF);
        ptr1B0[1] = ((unsigned long long)(vifCount | 0x6C008028) << 32) | 0x14000001ULL;
        if (theColors != 0) {
            int i = theCount - 1;

            do {
                qw[0x1C + i] = theColors[i];
                --i;
            } while (i >= 0);
        }
    } else {
        q[0x36] = ((unsigned long long)(__PTRDIFF_TYPE__)ptr300 << 32) | 0x20000000ULL;
        ptr1B0[1] = 0x14000001ULL;
    }

    ptr450 = (unsigned long long *)(qw + 0x45);
    q[0x60] = ((unsigned long long)(__PTRDIFF_TYPE__)ptr450 << 32) | 0x20000000ULL |
              (count64 & 0xFFFF);
    ptr300[1] = (unsigned long long)(vifCount | 0x6C00803C) << 32;
    if (theNormals != 0) {
        int i = theCount - 1;

        do {
            qw[0x31 + i] = theNormals[i];
            --i;
        } while (i >= 0);
    }

    if (theFlags == 0) {
        unsigned int n = ((unsigned int)theCount + 7) >> 3;

        q[0x8A] = ((unsigned long long)(__PTRDIFF_TYPE__)D_003026D0 << 32) | 0x30000000ULL |
                  ((unsigned long long)n & 0xFFFF);
        ptr4B0 = (unsigned long long *)(qw + 0x4B);
        ptr450[1] = (unsigned long long)(((int)n << 19) | 0x66008050) << 32;
        q[0x8D] = 0;
        q[0x8C] = ((unsigned long long)(__PTRDIFF_TYPE__)ptr4B0 << 32) | 0x20000000ULL;
    } else {
        unsigned int n = ((unsigned int)theCount + 3) >> 2;

        ptr4B0 = (unsigned long long *)(qw + 0x4B);
        q[0x8A] = ((unsigned long long)(__PTRDIFF_TYPE__)ptr4B0 << 32) | 0x20000000ULL |
                  ((unsigned long long)n & 0xFFFF);
        ptr450[1] = (unsigned long long)(((int)n << 18) | 0x65008050) << 32;
        func_0021D310((unsigned int (*)[4])(qw + 0x46), theFlags, theCount);
    }

    q[0x96] = ((unsigned long long)(__PTRDIFF_TYPE__)(theMode != 0 ? D_00302970[1] : D_00302970[0]) << 32) |
              0x30000004ULL;
    ptr4B0[1] = (unsigned long long)0x0320D009 << 15;
    q[0x98] = 0x60000000ULL;
    q[0x99] = (0x14000001ULL << 32) | count64;
    return thePacket;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021CFE8);
#endif

void func_0021D310(unsigned int theOut[][4], const unsigned char *theFlags, unsigned int theCount)
{
    int groups = (theCount + 3) >> 2;
    register unsigned int (*base)[4] PS2_REG("$2") = theOut;
    int vertex = 0;
    int group = 0;

    if (groups != 0) {
        do {
            unsigned int *out = (unsigned int *)(group * sizeof(*base) + (__SIZE_TYPE__)base);
            int remaining = 3;

            do {
                unsigned int index = vertex + 0x8000U;

                --remaining;
                if (theFlags[vertex] == 0) {
                    index = vertex;
                }
                *out++ = index;
                ++vertex;
            } while (remaining >= 0);
            ++group;
        } while (group < groups);
    }
}

// NON_MATCHING: 75/137 differ, 84 edits
#ifdef NON_MATCHING
void *func_0021D378(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                    const u_long128 *theColors, const u_long128 *theNormals,
                    const u_long128 *thePositions, const unsigned char *theFlags)
{
    extern const unsigned short D_003026D0[];
    extern const u_long128 D_00302970[2][4];
    register const I3dMatrix *mat PS2_REG("$16") = theMatrix;
    register const u_long128 *pos PS2_REG("$17") = thePositions;
    unsigned long long *q = (unsigned long long *)thePacket;
    u_long128 *qw = (u_long128 *)thePacket;
    register unsigned long long count64 PS2_REG("$9");
    register int vifCount PS2_REG("$12");
    unsigned long long *ptr30;
    unsigned long long *ptr40;
    unsigned long long *ptr50;
    unsigned short count16;
    register unsigned int refTag PS2_REG("$11");
    register unsigned long long matTag PS2_REG("$16");
    register unsigned long long posTag PS2_REG("$17");

    func_0021CFB0(q, theColors != 0);
    count64 = (unsigned int)theCount;
    count16 = theCount;
    vifCount = theCount << 16;
    refTag = 0x30000000;
    matTag = ((unsigned long long)(__PTRDIFF_TYPE__)mat << 32) | refTag;
    matTag |= 4;
    q[2] = matTag;
    q[3] = ((unsigned long long)0x36024003 << 33) | count64;
    posTag = ((unsigned long long)(__PTRDIFF_TYPE__)pos << 32) | refTag;
    posTag |= (unsigned long long)count16;
    q[4] = posTag;
    q[5] = (unsigned long long)(vifCount | 0x6C0001DC) << 32;

    ptr30 = (unsigned long long *)(qw + 3);
    if (theColors != 0) {
        q[6] = ((unsigned long long)(__PTRDIFF_TYPE__)theColors << 32) | refTag |
               (unsigned long long)count16;
        ptr40 = (unsigned long long *)(qw + 4);
        ptr30[1] = ((unsigned long long)(vifCount | 0x6C008028) << 32) | 0x14000001ULL;
    } else {
        ptr40 = (unsigned long long *)(qw + 4);
        q[6] = ((unsigned long long)(__PTRDIFF_TYPE__)ptr40 << 32) | 0x20000000ULL;
        ptr30[1] = 0x14000001ULL;
    }

    q[8] = ((unsigned long long)(__PTRDIFF_TYPE__)theNormals << 32) | 0x30000000ULL |
           count16;
    ptr50 = (unsigned long long *)(qw + 5);
    ptr40[1] = (unsigned long long)(vifCount | 0x6C00803C) << 32;

    if (theFlags == 0) {
        int n = ((unsigned int)theCount + 7) >> 3;

        q[0x0A] = ((unsigned long long)(__PTRDIFF_TYPE__)D_003026D0 << 32) | 0x30000000ULL |
                  (unsigned short)n;
        ptr50[1] = (unsigned long long)((n << 19) | 0x66008050) << 32;
    } else {
        int n = ((unsigned int)theCount + 3) >> 2;

        q[0x0A] = ((unsigned long long)(__PTRDIFF_TYPE__)theFlags << 32) | 0x30000000ULL |
                  (unsigned short)n;
        ptr50[1] = (unsigned long long)((n << 18) | 0x65008050) << 32;
    }

    {
        register unsigned long long tag60 PS2_REG("$15") =
            ((unsigned long long)(__PTRDIFF_TYPE__)(theColors != 0 ? D_00302970[1] : D_00302970[0]) << 32) |
            0x30000004ULL;
        register unsigned long long tag68 PS2_REG("$13");
        q[0x0C] = tag60;
        tag68 = (unsigned long long)0x0320D009 << 15;
        q[0x0D] = tag68;
        q[0x0E] = 0x60000000ULL;
        q[0x0F] = (0x14000001ULL << 32) | count64;
    }
    return thePacket;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021D378);
#endif

void *func_0021DB18(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                   const I3dVector *theTexCoords, const I3dVector *theNormals,
                   const I3dVector *thePositions, const unsigned char *theFlags)
{
    return func_0021C960(thePacket, theMatrix, theCount, theTexCoords,
                         0, theNormals, thePositions, theFlags);
}

void *func_0021DB40(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                   const I3dVector *theTexCoords, const I3dVector *theColor,
                   const I3dVector *thePositions, const unsigned char *theFlags)
{
    return func_0021C960(thePacket, theMatrix, theCount, theTexCoords,
                         theColor, 0, thePositions, theFlags);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021DB60);

// NON_MATCHING: 15/95 differ, 1 reloc differs, 17 edits
#ifdef NON_MATCHING
extern unsigned int func_0021DB60(const I3dVector, const I3dVector);
extern void func_00236A98(I3dVector, const I3dVector, const I3dVector, float);
int func_0021DB90(I3dVector *theFirst, I3dVector *theSecond, int theInterpolateFirst,
                  int theInterpolateSecond)
{
    register I3dVector *first PS2_REG("$19") = theFirst;
    register I3dVector *second PS2_REG("$18") = theSecond;
    register int interpolateFirst PS2_REG("$23") = theInterpolateFirst;
    register int interpolateSecond PS2_REG("$22") = theInterpolateSecond;
    register int plane PS2_REG("$20") = 5;
    register unsigned int firstBit PS2_REG("$30") = 0x40U;

    do {
        float scale = 1.0f;
        register int axis PS2_REG("$21");
        unsigned int mask;
        unsigned int flags;
        register unsigned int secondOutside PS2_REG("$14");
        register I3dVector *out PS2_REG("$17");
        unsigned int firstMask;
        register unsigned int firstOutside PS2_REG("$15");

        if (!(plane & 1)) {
            scale = -1.0f;
        }
        axis = plane / 2;
        out = second;
        mask = 1U << plane;
        flags = func_0021DB60(first[0], second[0]);
        firstMask = firstBit << plane;
        secondOutside = flags & mask;
        firstOutside = flags & firstMask;
        if (!secondOutside) {
            out = 0;
        }
        if (firstOutside) {
            if (secondOutside) {
                return 0;
            }
            out = first;
        }
        if (out != 0) {
            register float firstW PS2_REG("$f3") = first[0][3] * scale;
            register float secondW PS2_REG("$f2") = second[0][3] * scale;
            register __SIZE_TYPE__ offset PS2_REG("$15") = axis * sizeof(float);
            const float *firstAxis = (const float *)(offset + (__SIZE_TYPE__)first[0]);
            const float *secondAxis = (const float *)(offset + (__SIZE_TYPE__)second[0]);
            register float firstDistance PS2_REG("$f1") = *firstAxis + firstW;
            register float secondDistance PS2_REG("$f0") = *secondAxis + secondW;
            float weight = __builtin_fabsf(firstDistance / (secondDistance - firstDistance));

            func_00236A98(out[0], second[0], first[0], weight);
            if (interpolateFirst) {
                func_00236A98(out[1], second[1], first[1], weight);
            }
            if (interpolateSecond) {
                func_00236A98(out[2], second[2], first[2], weight);
            }
        }
    } while (--plane >= 0);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021DB90);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021DD10);

// NON_MATCHING: 9/147 differ, 11 edits
#ifdef NON_MATCHING
extern unsigned long long func_0021C8C8(int theRed, int theGreen, int theBlue, int theAlpha, float theQ);
extern I3dMatrix *func_00226370(I3dViewState *theView);
extern I3dMatrix *func_00226380(I3dViewState *theView);
extern I3dMatrix *func_00226390(I3dViewState *theView);
extern void func_00236A08(I3dVector theOut, const I3dMatrix theMatrix, const I3dVector theIn);
extern int func_0021DB90(I3dVector *theFirst, I3dVector *theSecond, int theInterpolateFirst, int theInterpolateSecond);
extern void func_00236FD0(int theOut[4], const I3dMatrix theMatrix, const I3dVector theVertex, int theMode);
unsigned long long *func_0021E1D8(unsigned long long *thePacket, I3dRenderStage *theStage,
                                  const I3dMatrix *theMatrix, int theCount,
                                  const I3dVector theColor, const I3dVector *thePoints,
                                  const unsigned char *theFlags)
{
    I3dMatrix matrix ALIGNED(16);
    I3dVector p0[3] ALIGNED(16);
    I3dVector p1[3] ALIGNED(16);
    int screen0[4];
    int screen1[4];
    const I3dVector *points;
    unsigned long long colorTag;
    I3dViewState *view;
    I3dMatrix *mat0;
    I3dMatrix *mat1;
    I3dMatrix *mat2;
    I3dMatrix *src;
    int limit;
    int i;

    points = thePoints;
    colorTag = func_0021C8C8((int)(theColor[0] * 255.0f), (int)(theColor[1] * 255.0f),
                             (int)(theColor[2] * 255.0f), (int)(theColor[3] * 128.0f), 1.0f);
    view = func_00223290(theStage);
    mat0 = func_00226370(view);
    mat1 = func_00226380(view);
    mat2 = func_00226390(view);
    if (theMatrix != 0) {
        func_00236D30(matrix, *mat0, (I3dVector *)theMatrix);
        func_00236D30(matrix, *mat1, matrix);
    } else {
        func_00236D30(matrix, *mat1, *mat0);
    }
    limit = theCount - 1;
    i = 0;
    if (limit > 0) {
        const I3dVector *point = points;

        do {
            register const I3dVector *next PS2_REG("$6");
            const unsigned char *flag;

            func_00236A08(p0[0], matrix, *point);
            next = point + 1;
            point = next;
            func_00236A08(p1[0], matrix, *next);
            flag = theFlags + i;
            ++i;
            if (theFlags == 0 || flag[1] == 0) {
                if (!(p0[0][3] < 0.0f) || !(p1[0][3] < 0.0f)) {
                    if (func_0021DB90(p0, p1, 0, 0) != 0) {
                        unsigned long long v0;
                        unsigned long long v1;
                        int y0, z0, y1, z1;

                        func_00236FD0(screen0, *mat2, p0[0], 0);
                        func_00236FD0(screen1, *mat2, p1[0], 0);
                        y0 = screen0[1];
                        z0 = screen0[2];
                        v0 = func_0021C940(screen0[0], y0, z0);
                        y1 = screen1[1];
                        z1 = screen1[2];
                        v1 = func_0021C940(screen1[0], y1, z1);
                        thePacket = func_0021C538(thePacket, v0, v1, colorTag);
                    }
                }
            }
        } while (i < limit);
    }
    return thePacket;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021E1D8);
#endif

unsigned long long *func_0021E428(unsigned long long *thePacket, const I3dMatrix theMatrix)
{
    unsigned long long *payload = func_0021B490(thePacket, 3, 0x10, 0, 0x10000000, 0x6C0303EE);

    func_002372F0((float (*)[4])payload, theMatrix);
    return payload + 6;
}

unsigned long long *func_0021E488(unsigned long long *thePacket, const I3dVector theVector)
{
    unsigned long long *payload = func_0021B490(thePacket, 1, 0x10, 0, 0x10000000, 0x6C0103F1);

    func_002372D0((float *)payload, theVector);
    return payload + 2;
}

unsigned long long *func_0021E4E8(unsigned long long *thePacket, I3dRenderStage *theStage)
{
    const I3dMatrix *matrix = (const I3dMatrix *)func_002263A0(func_00223290(theStage));

    return func_0021E428(thePacket, *matrix);
}

unsigned long long *func_0021E520(unsigned long long *thePacket, I3dRenderStage *theStage,
                                  float theScaleX, float theScaleY)
{
    I3dMatrix matrix ALIGNED(16);
    const I3dMatrix *viewMatrix = (const I3dMatrix *)func_002263A0(func_00223290(theStage));

    func_002372F0(matrix, *viewMatrix);
    func_00237360(matrix[0], matrix[0], theScaleX);
    func_00237360(matrix[1], matrix[1], theScaleY);
    return func_0021E428(thePacket, (const I3dVector *)matrix);
}

extern unsigned long long func_00223288(I3dRenderStage *);
extern const unsigned long long D_00302A20;
// The head of a model's packet: the stage's matrices and fog, then the VU's
// GIF tag (its primitive says whether there are texture and fog) and scale.
unsigned long long *func_0021E5A0(unsigned long long *thePacket, I3dRenderStage *theStage,
                                 int theMode)
{
    unsigned long long textured = (unsigned char)theMode;
    unsigned long long fog = func_00223288(theStage) != 0;

    thePacket = func_0021B5A0(thePacket, theStage);
    if (fog) {
        thePacket = func_0021B5D0(thePacket, theStage);
    }
    thePacket = func_0021B490(thePacket, 2, 0x10, 0, 0x01000101, 0x6C0203F4);
    thePacket[0] = (((textured << 4) | (fog << 5) | 0x4D) << 47) | D_00302A20;
    thePacket[1] = 0x512A;
    *(u_long128 *)(thePacket + 2) = *(const u_long128 *)(textured ? &D_003026B0 : &D_003026C0);
    return thePacket + 4;
}

unsigned long long *func_0021E688(unsigned long long *thePacket)
{
    return thePacket;
}

// Two quadwords for the VU at 0x001, and the call of its program at 0x008.
unsigned long long *func_0021E690(unsigned long long *thePacket,
                                  const u_long128 *theFirst, const u_long128 *theSecond)
{
    unsigned long long vif = 0x6C028001ULL;
    unsigned long long dma = 0x10000003ULL;
    I3dVifQuadword *data;

    vif = (vif << 32) | 0x01000101ULL;
    thePacket[1] = vif;
    thePacket[0] = dma;
    thePacket += 2;
    data = (I3dVifQuadword *)thePacket;
    data[0].m_quadword = ((const I3dVifQuadword *)theSecond)->m_quadword;
    data[1].m_quadword = ((const I3dVifQuadword *)theFirst)->m_quadword;
    data[2].m_words[0] = 0x60018000;
    data[2].m_words[1] = 0x712;
    data[2].m_words[2] = 0x14000008;
    data[2].m_words[3] = 0;
    return thePacket + 6;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302A20);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302A30);

unsigned long long *func_0021E6F8(unsigned long long *thePacket, I3dRenderStage *theStage,
                                  const I3dMatrix theMatrix, const I3dVector theCenter, float theRadius)
{
    I3dVector points[10] ALIGNED(16);
    int axis;
    const I3dVector *color;

    func_00236980(points[0], theCenter);
    axis = 0;
    color = D_00302A30;
    points[0][3] = 1.0f;

    do {
        int i = 1;

        do {
            float angle = (float)(i - 1) * 0.7853982f;

            switch (axis) {
            case 0:
                points[i][0] = theCenter[0] + __builtin_cosf(angle) * theRadius;
                points[i][1] = theCenter[1];
                points[i][2] = theCenter[2] + __builtin_sinf(angle) * theRadius;
                break;
            case 1:
                points[i][0] = theCenter[0] + __builtin_sinf(angle) * theRadius;
                points[i][1] = theCenter[1] + __builtin_cosf(angle) * theRadius;
                points[i][2] = theCenter[2];
                break;
            case 2:
                points[i][0] = theCenter[0];
                points[i][1] = theCenter[1] + __builtin_sinf(angle) * theRadius;
                points[i][2] = theCenter[2] + __builtin_cosf(angle) * theRadius;
                break;
            }
            points[i][3] = 1.0f;
            ++i;
        } while (i < 10);

        thePacket = func_0021E1D8(thePacket, theStage, (const I3dMatrix *)theMatrix, 10, *color,
                                  (const I3dVector *)points, 0);
        ++color;
        ++axis;
    } while (axis < 3);

    return thePacket;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302A68);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302AA8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302AB8);

unsigned long long *func_0021E8F8(unsigned long long *thePacket, I3dRenderStage *theStage, const I3dMatrix theMatrix, const I3dVector theCenter, const I3dVector theHalfExtents, const I3dVector theColor)
{
    I3dVector points[24] ALIGNED(16);
    int i = 0;
    I3dVector *point = points;
    float halfX = theHalfExtents[0];
    float centerX = theCenter[0];
    float halfY = theHalfExtents[1];
    float halfZ = theHalfExtents[2];
    float centerY = theCenter[1];
    float centerZ = theCenter[2];

    do {
        point[16][3] = 1.0f;

        float x = halfX * D_00302AB8[i & 1];
        float y = halfY * D_00302AB8[i & 2];
        float z = halfZ * D_00302AB8[i & 4];

        point[16][0] = x + centerX;
        point[16][1] = y + centerY;
        point[16][2] = z + centerZ;
        ++point;
    } while (++i < 8);

    {
        register I3dVector *corners PS2_REG("$10") = points + 16;
        const int *index = D_00302A68;
        register I3dVector *vertex PS2_REG("$13") = points;
        register int remaining PS2_REG("$11") = 15;

        do {
            register int cornerIndex PS2_REG("$14") = *index++;

            --remaining;
            register const u_long128 *source PS2_REG("$14") = (const u_long128 *)corners + cornerIndex;
            *(u_long128 *)vertex = *source;
            ++vertex;
        } while (remaining >= 0);
    }

    return func_0021E1D8(thePacket, theStage, (const I3dMatrix *)theMatrix, 16, theColor, (const I3dVector *)points, D_00302AA8);
}

extern void func_00236990(I3dMatrix, const I3dMatrix);
unsigned long long *func_0021E9F8(unsigned long long *thePacket, I3dRenderStage *theStage,
                                  const I3dMatrix theLocalMatrix, const I3dMatrix theWorldMatrix,
                                  const I3dVector theColor)
{
    I3dVector points[24] ALIGNED(16);
    I3dMatrix matrix ALIGNED(16);
    register int i PS2_REG("$12") = 0;
    register I3dVector *point PS2_REG("$11") = points;
    float one = 1.0f;

    do {
        int xIndex = i & 1;
        point[16][3] = one;

        float x = D_00302AB8[xIndex];
        float y = D_00302AB8[i & 2];
        float z = D_00302AB8[i & 4];

        point[16][0] = x;
        point[16][1] = y;
        point[16][2] = z;
        ++point;
    } while (++i < 8);

    {
        register I3dVector *corners PS2_REG("$10") = points + 16;
        const int *index = D_00302A68;
        register I3dVector *vertex PS2_REG("$13") = points;
        register int remaining PS2_REG("$12") = 15;

        do {
            register int cornerIndex PS2_REG("$14") = *index++;

            --remaining;
            register const u_long128 *source PS2_REG("$14") = (const u_long128 *)corners + cornerIndex;
            *(u_long128 *)vertex = *source;
            ++vertex;
        } while (remaining >= 0);
    }
    if (theLocalMatrix) {
        func_00236D30(matrix, (I3dVector *)theWorldMatrix, (I3dVector *)theLocalMatrix);
    } else {
        func_00236990(matrix, theWorldMatrix);
    }
    return func_0021E1D8(thePacket, theStage, (const I3dMatrix *)matrix,
                         16, theColor, (const I3dVector *)points, D_00302AA8);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021EB28);

I3dDmaEndTag *func_0021ECF8(I3dDmaEndTag *thePacket, void *theContext)
{
    register I3dDmaEndTag *packet PS2_REG("$4") = thePacket;

    (*packet)[1] = 0;
    (*packet)[0] = 0x70000000ULL;
    return ++packet;
}

int func_0021ED10(I3dDraw *theDraw, int theX, unsigned int theY)
{
    unsigned int rows = (theY >> 4) + 1;
    unsigned int remaining = theY - rows;

    theDraw->m_unk108 = remaining;
    theDraw->m_unk104 = theX;
    theDraw->m_unk110 = rows * 8;
    theDraw->m_unk10C = (theX + remaining) * 8;
    func_00228940(&theDraw->m_unk00, theX);
    func_00228958(&theDraw->m_unk00, theDraw->m_unk108);
    func_00228940(&theDraw->m_unk70, theDraw->m_unk10C);
    func_00228958(&theDraw->m_unk70, theDraw->m_unk110);
    return 0;
}

// NON_MATCHING: 2/166 differ: the frame's 'addiu sp' and 'sw' go one place before 'lui 0x1000'; the first packet's end needs a scheduling barrier (the one-pass loop) that raises them.
#ifdef NON_MATCHING
extern unsigned long long D_00302B70;
unsigned long long *func_0021ED90(I3dDraw *theDraw, unsigned long long *thePacket)
{
    I3dPacketCursor16 packet;
    I3dTextureCache *cache0 = &theDraw->m_unk00;
    I3dTextureCache *cache1;
    I3dTextureCacheNode *last0 = &cache0->m_sentinel;
    I3dTextureCacheNode *last1;
    //K
    {
        unsigned long long *dma = thePacket;
        unsigned long long tag;

        thePacket += 1;
        PUT_PACKET(unsigned int, thePacket, 0x11000000);
        PUT_PACKET(unsigned int, thePacket, 0);
        tag = ((unsigned int)thePacket - (unsigned int)dma - 16) >> 4;
        tag |= 0x10000000;
        *dma = tag;
        for (;;) {
            packet.p = thePacket;
            break;
        }
    }
    {
        I3dTextureCacheNode *node;
        for (node = (I3dTextureCacheNode *)((I3dPointerWord *)&cache0->m_sentinel.m_links[5].m_next)->m_pointer; node != last0; node = node->m_links[5].m_next) {
            unsigned int to = node->m_unk34; unsigned int from = node->m_unk3C;
            I3dTextureResource *r = node->m_unk40->m_unk00; packet.p = func_00219D40(r, (unsigned long long *)packet.p, from << 5, to << 5);
        }
    }
    {
        I3dTextureCacheNode *node;
        for (node = cache0->m_sentinel.m_links[4].m_next; node != last0; node = node->m_links[4].m_next) {
            int to = node->m_unk34; const struct I3dPicture *r = (const struct I3dPicture *)node->m_unk40->m_unk00; packet.p = func_00219C88(r, (unsigned long long *)packet.p, to << 5);
        }
    }
    cache1 = &theDraw->m_unk70;
    last1 = &cache1->m_sentinel;
    {
        I3dTextureCacheNode *node;
        for (node = cache1->m_sentinel.m_links[5].m_next; node != last1; node = node->m_links[5].m_next) {
            int to = node->m_unk34; int from = node->m_unk3C; I3dClut *r = (I3dClut *)node->m_unk40->m_unk00; packet.p = func_00219D68(r, packet.p, from << 2, to << 2);
        }
    }
    {
        I3dTextureCacheNode *node;
        for (node = cache1->m_sentinel.m_links[4].m_next; node != last1; node = node->m_links[4].m_next) {
            packet.p = func_00219D10((I3dClut *)node->m_unk40->m_unk00, packet.p, node->m_unk34 << 2);
        }
    }
    {
        unsigned long long *p = (unsigned long long *)packet.p;
        const unsigned long long one = 1ULL << 60;
        unsigned int regs = 1;
        {
            PACKET_ORDER unsigned long long *dma = p;
            PACKET_ORDER unsigned int *direct;
            unsigned long long *gif;
            unsigned int count; register unsigned int less PS2_REG("$13"); unsigned int loops;
            unsigned long long tag;
            unsigned long long word;
            p += 1;
            PUT_PACKET(unsigned int, p, 0);
            direct = (unsigned int *)p;
            p = (unsigned long long *)((unsigned int *)p + 1);
            gif = p;
            p += 2;
            ((PACKET_ORDER unsigned long long *)p)[1] = 0x3F;
            ((PACKET_ORDER unsigned long long *)p)[0] = 0;
            p += 2;
            count = (unsigned int)p - (unsigned int)gif; less = count - 16; count = less >> 4; loops = count / regs;
            { const unsigned long long regsWord = 0xE; __builtin_memcpy(&gif[1], &regsWord, 8); }
            word = (long long)(int)loops; word |= one; word |= 0x8000; ((PACKET_ORDER unsigned long long *)gif)[0] = word;
            { int a = (unsigned int)p - (unsigned int)direct; int b = a - 4; b >>= 4; b |= 0x50000000; *direct = b; }
            tag = ((unsigned int)p - (unsigned int)dma - 16) >> 4; tag |= 0x10000000; *dma = tag;
        }
        {
            PACKET_ORDER unsigned long long *dma = p;
            PACKET_ORDER unsigned int *direct;
            unsigned long long *gif;
            register unsigned int count PS2_REG("$14"); unsigned int less; unsigned int loops;
            unsigned long long tag;
            unsigned long long word;
            p += 1;
            PUT_PACKET(unsigned int, p, 0);
            direct = (unsigned int *)p;
            p = (unsigned long long *)((unsigned int *)p + 1);
            gif = p;
            p += 2;
            ((PACKET_ORDER unsigned long long *)p)[0] = D_00302B70;
            ((PACKET_ORDER unsigned long long *)p)[1] = 6;
            p += 2;
            count = (unsigned int)p - (unsigned int)gif; less = count - 16; count = less >> 4; loops = count / regs;
            { const unsigned long long regsWord = 0xE; __builtin_memcpy(&gif[1], &regsWord, 8); }
            word = (long long)(int)loops; word |= one; word |= 0x8000; ((PACKET_ORDER unsigned long long *)gif)[0] = word;
            { int a = (unsigned int)p - (unsigned int)direct; int b = a - 4; b >>= 4; b |= 0x50000000; *direct = b; }
            tag = ((unsigned int)p - (unsigned int)dma - 16) >> 4; tag |= 0x10000000; *dma = tag;
        }
        return p;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021ED90);
#endif

int func_0021F028(I3dDraw *theDraw)
{
    void *tag = func_0021F1F8(theDraw);
    sceDmaChan *channel = sceDmaGetChan(SCE_DMA_VIF1);

    channel->chcr.TTE = 1;
    sceDmaSync(channel, 0, 0);
    if (tag != 0) {
        sceDmaSend(channel, tag);
    }
    return 0;
}

unsigned long long *func_0021F098(unsigned long long *thePacket)
{
    register const unsigned char *start PS2_REG("$14") = D_002949F0;
    /* This text symbol marks the end of the VU program. */
    const unsigned char *end = (const unsigned char *)__tf9type_info + 15;
    unsigned long long *next = thePacket + 2;
    unsigned int count = (unsigned int)((__SIZE_TYPE__)end - (__SIZE_TYPE__)start) >> 4;
    register unsigned long long tag PS2_REG("$14") = (unsigned long long)(__PTRDIFF_TYPE__)start << 32;

    tag |= (unsigned long long)count;
    tag |= 0x30000000ULL;
    thePacket[1] = 0;
    thePacket[0] = tag;
    return next;
}

extern const u_long128 D_00302B80;
extern const u_long128 D_00302B90;
extern const unsigned char D_002912B0[];
extern const unsigned char D_002947FF[];
// Writes the start of a packet: a DMA "ref" to the VU1 programs (D_002912B0 to
// D_002947FF), then the VIF's column (STCOL) and row (STROW) registers.
unsigned long long *func_0021F0D8(unsigned long long *thePacket)
{
    I3dPacketCursor16 packet;
    unsigned long long *dma;

    {
        PACKET_ORDER unsigned long long *words = thePacket;
        register unsigned int programs PS2_REG("$14") = (unsigned int)(__SIZE_TYPE__)D_002912B0;
        unsigned int type = 0x30000000;
        unsigned int count = ((unsigned int)(__SIZE_TYPE__)D_002947FF - programs) >> 4;
        unsigned long long tag = (unsigned long long)(int)programs << 32;

        words[1] = 0;
        tag |= count;
        tag |= type;
        words[0] = tag;
    }
    thePacket += 2;
    dma = thePacket;
    thePacket += 1;
    PUT_PACKET(unsigned int, thePacket, 0);
    PUT_PACKET(unsigned int, thePacket, 0x31000000);
    PUT_PACKET(u_long128, thePacket, *(const PACKET_ORDER u_long128 *)&D_00302B80);
    PUT_PACKET(unsigned int, thePacket, 0);
    PUT_PACKET(unsigned int, thePacket, 0);
    PUT_PACKET(unsigned int, thePacket, 0);
    PUT_PACKET(unsigned int, thePacket, 0x30000000);
    PUT_PACKET(u_long128, thePacket, *(const PACKET_ORDER u_long128 *)&D_00302B90);
    {
        unsigned long long tag = ((unsigned int)(__SIZE_TYPE__)thePacket - (unsigned int)(__SIZE_TYPE__)dma - 16) >> 4;

        tag |= 0x10000000;
        *dma = tag;
    }
    packet.p = thePacket;
    return (unsigned long long *)packet.p;
}

int func_0021F1A8(int theType)
{
    int size = -1;

    if ((unsigned int)theType < sizeof(D_00302BA0) / sizeof(D_00302BA0[0])) {
        size = D_00302BA0[theType];
    }
    return size;
}

int func_0021F1D0(I3dDraw *theDraw, I3dDrawEndCallback callback, void *context)
{
    theDraw->m_unk12120 = callback;
    theDraw->m_unk12124 = context;
    return 0;
}

int func_0021F1E8(I3dDraw *theDraw, struct tag_I3dTexInfo_s *theInfo, int theNum)
{
    theDraw->m_unkFC = theInfo;
    theDraw->m_unk100 = theNum;
    return 0;
}

void *func_0021F1F8(I3dDraw *theDraw)
{
    return theDraw->m_dmaTag;
}

// Bytes used past the start of the draw's buffer, never negative.
int func_0021F200(const I3dDraw *theDraw)
{
    unsigned int end = (unsigned int)(__SIZE_TYPE__)theDraw->m_unkF8;
    unsigned int start;
    int used;

    end = (end << 4) >> 4;
    start = theDraw->m_unkF4;
    start = (start << 4) >> 4;
    used = end - start;
    if (used < 0) {
        used = 0;
    }
    return used;
}

int func_0021F228(const I3dDraw *theDraw, unsigned int theAddress)
{
    register unsigned int end PS2_REG("$15") = (unsigned int)(__SIZE_TYPE__)theDraw->m_unkF8;
    int remaining = (int)((theAddress << 4) >> 4);

    end <<= 4;
    end >>= 4;
    remaining = (int)end - remaining;
    if (remaining < 0) {
        remaining = 0;
    }
    return remaining;
}

// Bytes left before the start address, zero once the buffer has reached it.
int func_0021F250(const I3dDraw *theDraw)
{
    unsigned int end = (unsigned int)(__SIZE_TYPE__)theDraw->m_unkF8;
    unsigned int start;
    int used;

    end = (end << 4) >> 4;
    start = theDraw->m_unkF4;
    start = (start << 4) >> 4;
    used = end - start;
    return used < 0 ? -used : 0;
}

void *func_0021F280(I3dDraw *theDraw, unsigned int theCount)
{
    unsigned char *end = theDraw->m_unkF8 - theCount * 16;

    end = (unsigned char *)((__SIZE_TYPE__)end & ~(__SIZE_TYPE__)15);
    theDraw->m_unkF8 = end;
    return end;
}

unsigned int func_0021F2A0(I3dDraw *theDraw, unsigned int theCount)
{
    unsigned int start = theDraw->m_unkF4;

    theDraw->m_unkF4 = (start + theCount * 16 + 15) & ~15U;
    return start;
}

unsigned int func_0021F2C0(I3dDraw *theDraw)
{
    unsigned int start = func_0021F320(theDraw);
    unsigned int aligned = (start + 0x7FU) & ~0x7FU;

    return (aligned << 4) >> 4;
}

int func_0021F2F0(I3dDraw *theDraw, unsigned int theAddress)
{
    unsigned int aligned = (theAddress + 0x7FU) & ~0x7FU;

    return func_0021F328(theDraw, ((aligned << 4) >> 4) | I3D_UNCACHED);
}

unsigned int func_0021F320(I3dDraw *theDraw)
{
    return theDraw->m_unkF4;
}

int func_0021F328(I3dDraw *theDraw, unsigned int theAddress)
{
    theDraw->m_unkF4 = theAddress;
    return 0;
}

int func_0021F338(I3dTextureCache *theCaches)
{
    func_00228970(theCaches);
    ++theCaches;
    func_00228970(theCaches);
    return 0;
}

extern unsigned long long *func_0021ED90(I3dDraw *, unsigned long long *);
extern void func_00224B28(unsigned long long [12], struct I3dPicture *, I3dClut *, unsigned int);
int func_0021F370(I3dDraw *theDraw, const I3dRenderNode *theNode)
{
    I3dPacketCursor *cursor = &((I3dPacketContext *)theDraw)->m_unk12150;
    unsigned int addr = func_0021F320(theDraw);
    unsigned long long *packet = cursor->m_unk04;
    register int physical PS2_REG("$15") = (addr << 4) >> 4;
    I3dRenderNode *node;

    packet[1] = 0;
    packet[0] = ((unsigned long long)physical << 32) | 0x20000000;
    addr = (unsigned int)(__SIZE_TYPE__)func_0021ED90(theDraw, (unsigned long long *)(__SIZE_TYPE__)addr);
    cursor->m_unk04 = (unsigned long long *)(__SIZE_TYPE__)addr;
    addr += 0x10;
    func_0021F328(theDraw, addr);

    node = theDraw->m_unk1211C;
    while (node != 0) {
        unsigned int *indices = node->m_unk24;
        unsigned int count = node->m_unk28;
        unsigned int i = 0;

        if (count != 0) {
            do {
                if (node->m_unk14[i] != 0) {
                    unsigned int index = indices[i];
                    unsigned long long *pkt = node->m_unk10[i];

                    if (index < theDraw->m_unk100) {
                        struct tag_I3dTexInfo_s *info = &theDraw->m_unkFC[index];

                        func_00224B28(pkt, (struct I3dPicture *)info->pPicture,
                                      (I3dClut *)info->pUnk08, info->nUnk0C);
                    } else {
                        func_00224D88(pkt);
                    }
                }
                ++i;
            } while (i < count);
        }
        node = node->m_unk1C;
    }

    theDraw->m_unk1211C = 0;
    {
        I3dPacketState *list;

        __builtin_memcpy(&list, &theNode->m_unk0C, sizeof(list));
        func_002246C8((I3dPacketContext *)theDraw, list);
    }
    return 0;
}

// NON_MATCHING: 1/113 differ: the game has a nop before the test of the loop
#ifdef NON_MATCHING
extern int func_00228618(I3dTextureCache *);
extern int func_00228820(I3dTextureCache *);
extern int func_0021F9C8(I3dDraw *theDraw, I3dRenderNode *theNode);
extern int func_00223D48(I3dPacketState *theDestination, I3dPacketState *theSource);
extern I3dPacketList *func_00224368(I3dPacketList *, int, int, unsigned int);
// Draws the nodes of a stage in order. Nodes that follow each other with the
// same depth and order are joined into one, until the textures do not fit.
int func_0021F4D8(I3dRenderStage *theStage, int theUnk)
{
    I3dDraw *draw = theStage->m_draw;
    I3dPacketCommand *const none = 0;
    I3dPacketCommand *list;

    __builtin_memcpy(&theStage->m_tail->m_next, &none, 4);
    if (theStage->m_unk10 != 0) {
        I3dTextureCache *cache = &draw->m_unk70;

        list = (I3dPacketCommand *)func_00224368((I3dPacketList *)theStage->m_unk04, 1, 0, theStage->m_unk10);
        do {
            I3dRenderNode *first = (I3dRenderNode *)(__SIZE_TYPE__)list->m_unk08;

            if (first == 0) {
                func_00228970(&draw->m_unk00);
                func_00228970(cache);
                list = list->m_next;
            } else {
                float depth = first->m_unk20;
                unsigned int order = first->m_unk2C;
                I3dRenderNode *node = first;

                func_00228618(&draw->m_unk00);
                func_00228618(cache);
                do {
                    if (node->m_unk0C->m_unk28 != 0 && func_0021F9C8(draw, node) == 0xF) {
if (first == node) { draw->m_unk1212C = 1; func_0021B288(first); } else { func_00228820(&draw->m_unk00); func_00228820(cache); func_0021F370(draw, first); first = node; func_00228618(&draw->m_unk00); func_00228618(cache); continue; }
                    }
                    if (first != node) {
                        func_00223D48(first->m_unk0C, node->m_unk0C);
                    }
                    list = list->m_next;
                    if (list == 0) {
                        break;
                    }
                    node = (I3dRenderNode *)(__SIZE_TYPE__)list->m_unk08;
                    if (node == 0) {
                        break;
                    }
                } while (depth == node->m_unk20 && order == node->m_unk2C);
                func_00228820(&draw->m_unk00);
                func_00228820(cache);
                func_0021F370(draw, first);
            }
        } while (list != 0);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021F4D8);
#endif

int func_0021F6A0(I3dDraw *theDraw)
{
    register unsigned int index PS2_REG("$13") = theDraw->m_unkE8;
    register unsigned int size PS2_REG("$14") = theDraw->m_unkF0;
    unsigned int nextIndex = index + 1;
    register unsigned int count PS2_REG("$12") = theDraw->m_unkE4;
    unsigned int product = size * index;
    register unsigned int frame PS2_REG("$15") = theDraw->m_unk114;
    register int hasNext PS2_REG("$9") = nextIndex < count;
    register unsigned int offset PS2_REG("$13");
    register unsigned int nextProduct PS2_REG("$14");
    register unsigned char *buffer PS2_REG("$11");
    register unsigned int start PS2_REG("$13");
    register unsigned int aligned PS2_REG("$15");

    theDraw->m_unk114 = frame + 1;
    offset = product / count;
    nextProduct = size * nextIndex;
    buffer = (unsigned char *)theDraw->m_unkEC;
    start = (unsigned int)(__SIZE_TYPE__)(buffer + offset);
    aligned = start + 0x7FU;
    theDraw->m_unkF4 = start;
    theDraw->m_unkF8 = buffer + nextProduct / count;
    theDraw->m_unkE8 = nextIndex;
    aligned &= ~0x7FU;
    theDraw->m_unkF4 = ((aligned << 4) >> 4) | I3D_UNCACHED;
    if (!hasNext) {
        theDraw->m_unkE8 = 0;
    }
    theDraw->m_dmaTag = 0;
    theDraw->m_unkE0 = func_0021F850(theDraw, 1, 1, 0);
    return 0;
}

int func_0021F760(I3dDraw *theDraw)
{
    theDraw->m_unk12130 = 0;
    theDraw->m_unk12134 = 0;
    theDraw->m_unk12138 = 0;
    theDraw->m_unk1213C = 0;
    func_00237CC8();
    theDraw->m_unk1212C = 0;
    func_00224798(theDraw);
    func_00237CC8();
    return theDraw->m_unk1212C != 0 ? 9 : 0;
}

int func_0021F7C8(I3dDraw *theDraw, float value)
{
    theDraw->m_unk12128 = value;
    return 0;
}

I3dRenderStage *func_0021F7E0(I3dDraw *theDraw, float theDepth)
{
    union {
        float value;
        int bits;
    } depth;
    I3dRenderStage *stage;
    register int bits PS2_REG("$18");
    register unsigned int signBit PS2_REG("$15");
    unsigned int mask;

    depth.value = theDepth;
    bits = depth.bits;
    stage = (I3dRenderStage *)func_0021F280(theDraw, 0xE6);
    func_00223878(stage, theDraw);
    signBit = 0x80000000U;
    mask = (bits >> 31) | signBit;
    func_00224878(theDraw->m_unkE0, bits ^ mask, stage->m_unk81C);
    return stage;
}

// Splat's D_00302AD0 starts with func_0021E9F8's 1.0f literal and its
// alignment padding; the rest is this read-only table.
extern const unsigned int D_00302AD0_table[38] ALIGNED(8) = {
    0x20, 0x130, 0x130, 0x1E, 0x38, 0x38, 0x6, 0x18, 0x8, 0x20,
    0x20, 0x20, 0x20, 0x40, 0x40, 0x40, 0x40, 0x20, 0x4D0, 0x3B0,
    0x80, 0xA0, 0x8, 0x44, 0x18, 0x20, 0x12168, 0x12168, 0x10, 0x18,
    0x60, 0x400, 0x400, 0x18, 0x20, 0x38, 0x0, 0x0
};

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302B70);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302B80);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302B90);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302BA0);

I3dPacketState *func_0021F850(I3dDraw *theDraw, int theMode, int theArg2, int theArg3)
{
    I3dPacketState *state = (I3dPacketState *)func_0021F280(theDraw, 3);

    func_002243A0(state, theDraw, theMode, theArg2, theArg3);
    return state;
}

int func_0021F8C8(I3dTextureCache *theCaches)
{
    func_00228AE0(theCaches);
    ++theCaches;
    func_00228AE0(theCaches);
    return 0;
}

extern int func_002289F8(I3dTextureCache *, I3dTextureCacheNode *, unsigned int, I3dTextureCacheNode **);
int func_0021F900(I3dDraw *theDraw, void *theBuffer, int theSize, int theCount)
{
    __builtin_memset(theDraw, 0, sizeof(*theDraw));
    func_002289F8(&theDraw->m_unk00, theDraw->m_unk11C, 0x200, theDraw->m_unk891C);
    func_002289F8(&theDraw->m_unk70, theDraw->m_unk911C, 0x200, theDraw->m_unk1191C);
    register float depth PS2_REG("$f0") = 0.35f;
    register I3dDrawEndCallback callback PS2_REG("$15") = func_0021ECF8;
    theDraw->m_unkE4 = theCount;
    theDraw->m_unkEC = theBuffer;
    theDraw->m_unkF0 = theSize;
    theDraw->m_unk12128 = depth;
    theDraw->m_unk1211C = 0;
    theDraw->m_unk12120 = callback;
    return 0;
}

// Splat's D_00302C30 starts with func_0021F900's 0.35f literal and its
// alignment padding; the rest is this read-only table.
extern const unsigned int D_00302C30_table[2] ALIGNED(8) = { 0x20, 0x130 };

int func_0021F9C8(I3dDraw *theDraw, I3dRenderNode *theNode)
{
    struct {
        I3dTextureResource *pictures[0x200];
        I3dTextureResource *cluts[0x200];
    } pending;
    unsigned int pictureCount = 0;
    unsigned int index = 0;
    register int hasTextures PS2_REG("$18") = 0;
    register unsigned int clutCount PS2_REG("$19") = 0;
    unsigned int count = theNode->m_unk28;
    const unsigned int *textureIndices = theNode->m_unk24;
    register int result PS2_REG("$14");

    if (count != 0) {
        const unsigned int *uses = theNode->m_unk14;
        I3dTextureResource **cluts = pending.cluts;
        I3dTextureResource **pictures = pending.pictures;

        do {
            if (uses[index] != 0) {
                unsigned int textureIndex = textureIndices[index];

                if (textureIndex < theDraw->m_unk100) {
                    struct tag_I3dTexInfo_s *texture = &theDraw->m_unkFC[textureIndex];
                    struct I3dPicture *picture = (struct I3dPicture *)texture->pPicture;
                    I3dClut *clut = (I3dClut *)texture->pUnk08;

                    if (picture != 0) {
                        hasTextures = 1;
                        if (picture->m_unk14 == 0) {
                            if (pictureCount >= 0x200) {
                                result = 0xF;
                                goto done;
                            }
                            *pictures++ = &picture->m_resource;
                            ++pictureCount;
                        }
                    }
                    if (clut != 0) {
                        if (clut->m_unk14 == 0) {
                            if (clutCount++ >= 0x200) {
                                goto full;
                            }
                            *cluts++ = &clut->m_resource;
                        }
                        hasTextures = 1;
                    }
                }
            }
        } while (++index < count);
    }

    if (pictureCount != 0) {
        int status = func_00228650(&theDraw->m_unk00, pending.pictures, pictureCount);

        result = 0xF;
        if (status == 0xF) {
            goto done;
        }
    }
    if (clutCount != 0) {
        int status = func_00228650(&theDraw->m_unk70, pending.cluts, clutCount);

        result = 0xF;
        if (status == 0xF) {
            goto done;
        }
    }
    if (hasTextures) {
        theNode->m_unk1C = theDraw->m_unk1211C;
        theDraw->m_unk1211C = theNode;
    }
    result = 0;
done:
    return result;

full:
    result = 0xF;
    goto done;
}

void func_0021FB30(I3dRenderNodeParams *theParams)
{
    theParams->m_unk00 = 0.0f;
    theParams->m_unk04 = 0;
    theParams->m_unk08 = 0;
    theParams->m_unk0C = 0;
    theParams->m_unk10 = 0;
    theParams->m_unk14 = 0;
}

// NON_MATCHING: 50/198 differ, 3 relocs differ, 56 edits
#ifdef NON_MATCHING
extern void func_00225460(I3dDmaBuffer *theBuffer, const I3dDmaBufferRef *theRef);
extern int func_00226060(const I3dDmaBuffer *theBuffer, unsigned int theDestination, unsigned char theFlag);
extern unsigned long long *func_002261B8(const I3dDmaBuffer *theBuffer, unsigned long long *thePacket, unsigned int theDestination, unsigned char theFlag);
extern const unsigned int D_00302C40[][12];
extern I3dVifQuadword D_00303030;
typedef struct I3rDmaSubEntryInfo {
    unsigned int m_unk00;
    unsigned char m_unk04;
    unsigned char m_unk05;
} I3rDmaSubEntryInfo;
typedef struct I3rDmaGroupHeader {
    unsigned int *m_unk00;
    unsigned int m_unk04;
} I3rDmaGroupHeader;
u_long128 *func_0021FB50(const I3rItemEntry *theItem, u_long128 *thePacket)
{
    I3dDmaBuffer buf0;
    I3dDmaBuffer buf1;
    I3dDmaBuffer buf2;
    register I3dDmaBuffer *buf2Ptr PS2_REG("$21") = &buf2;
    register unsigned long long *packet PS2_REG("$18") = (unsigned long long *)thePacket;
    I3rItemData *outerList = theItem->m_itemData;
    I3rItemEntry *outerEntry = outerList->m_entries;
    I3rItemEntry *outerEnd = outerEntry + I3D_U24(outerList->m_unk4);

    do {
        register I3rDmaGroupHeader *header PS2_REG("$17") = (I3rDmaGroupHeader *)outerEntry->m_unk0;
        register const I3dDmaBufferRef *ref0 PS2_REG("$16") = (const I3dDmaBufferRef *)outerEntry->m_itemData[4].m_entries;
        I3rItemData *data2;
        unsigned int aligned;
        register unsigned long long vifDirect PS2_REG("$22");
        register unsigned int *midOffsets PS2_REG("$23");
        I3rItemData *midData;
        register I3rItemEntry *midEntry PS2_REG("$20");
        I3rItemEntry *midEnd;

        func_00225460(&buf0, ref0);
        if (ref0->m_unk04 >= 0) {
            func_00226060(&buf0, 0x1DC, 0);
        }

        data2 = &outerEntry->m_itemData[2];
        if (I3D_U24(data2->m_unk4) != 0) {
            register const I3dDmaBufferRef *ref1 PS2_REG("$16") = (const I3dDmaBufferRef *)data2->m_entries;
            func_00225460(&buf1, ref1);
            if (ref1->m_unk04 >= 0) {
                func_00226060(&buf1, 0x22C, 0);
            }
        } else {
            buf1.m_unk00 = 0;
        }

        aligned = ((unsigned int)(__SIZE_TYPE__)packet + 0xFU) & ~0xFU;
        header->m_unk04 = (aligned << 4) >> 4;
        vifDirect = 0x30000000ULL;
        packet = func_002261B8(&buf1,
                               func_002261B8(&buf0, (unsigned long long *)(__SIZE_TYPE__)aligned, 0x1DC, 0),
                               0x22C, 0);
        packet[1] = 0;
        packet[0] = 0x60000000ULL;
        packet += 2;

        midOffsets = header->m_unk00;
        midData = outerEntry->m_itemData;
        midEntry = midData->m_entries;
        midEnd = midEntry + I3D_U24(midData->m_unk4);

        do {
            unsigned int aligned2 = ((unsigned int)(__SIZE_TYPE__)packet + 0xFU) & ~0xFU;
            unsigned long long *out = (unsigned long long *)(__SIZE_TYPE__)aligned2;
            I3rItemData *subData;
            register I3rItemEntry *subEntry PS2_REG("$18");
            register I3rItemEntry *subEnd PS2_REG("$19");

            *midOffsets = (aligned2 << 4) >> 4;
            subData = midEntry->m_itemData;
            subEntry = subData->m_entries;
            subEnd = subEntry + I3D_U24(subData->m_unk4);

            do {
                I3rItemData *subList0 = &subEntry->m_itemData[0];
                I3rItemData *subList1;
                register const I3rDmaSubEntryInfo *info PS2_REG("$16");
                u_long64 q0;
                u_long64 q1;

                if (I3D_U24(subList0->m_unk4) != 0) {
                    register const I3dDmaBufferRef *subRef0 PS2_REG("$16") = (const I3dDmaBufferRef *)subList0->m_entries;
                    func_00225460(&buf0, subRef0);
                    if (subRef0->m_unk04 >= 0) {
                        func_00226060(&buf0, 0x17, 1);
                    }
                } else {
                    buf0.m_unk00 = 0;
                }

                subList1 = &subEntry->m_itemData[1];
                if (I3D_U24(subList1->m_unk4) != 0) {
                    register const I3dDmaBufferRef *subRef1 PS2_REG("$16") = (const I3dDmaBufferRef *)subList1->m_entries;
                    func_00225460(buf2Ptr, subRef1);
                    if (subRef1->m_unk04 >= 0) {
                        func_00226060(buf2Ptr, 0x2B, 1);
                    }
                } else {
                    buf2.m_unk00 = 0;
                }

                info = (const I3rDmaSubEntryInfo *)subEntry->m_unk0;
                q1 = ((u_long64)((info->m_unk04 << 18) | 0x65008003) << 32) | 0x01000101;
                q0 = ((u_long64)info->m_unk00 << 32) | vifDirect | info->m_unk04;
                ++subEntry;
                out[0] = q0;
                out[1] = q1;
                out = func_002261B8(buf2Ptr, func_002261B8(&buf0, out + 2, 0x17, 1), 0x2B, 1);
                out[1] = D_00303030.m_dwords[0];
                out[0] = ((unsigned long long)(unsigned int)(__SIZE_TYPE__)&D_00302C40[info->m_unk05] << 32) |
                         vifDirect | 3;
                out += 2;
            } while (subEntry != subEnd);

            out[1] = 0;
            out[0] = 0x60000000ULL;
            packet = out + 2;
            ++midEntry;
            ++midOffsets;
        } while (midEntry != midEnd);

        ++outerEntry;
    } while (outerEntry != outerEnd);

    return (u_long128 *)packet;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021FB50);
#endif

extern int func_002268B0(I3dViewState *, I3dMatrix);
extern int func_00220098(I3dRenderStage *, const I3rItem *, int, I3dRenderItemContext *);
extern int func_00220290(I3dRenderStage *, const I3rItem *, int, I3dRenderItemContext *);
extern void func_00220670(I3rItem *, const I3rBlendControl *, I3dRenderItemContext *);
// Draws the parts of a model: culls it by its bounds when it has no matrices of
// its own, then for each visible part sets its matrix and draws its buffers.
int func_0021FE68(I3dRenderStage *theStage, I3rRoot *theRoot, const I3dMatrix *theMatrices,
                  I3dMatrix theWorldMatrix, const I3rBlendControl *theBlendControl)
{
    I3dRenderItemContext context;
    register I3dRenderStage *stage PS2_REG("$22") = theStage;
    register const I3dMatrix *matrices PS2_REG("$23") = theMatrices;
    I3rItem *item = &theRoot->m_item;
    const I3rRootInfo *info = theRoot->m_unk10;
    I3dViewState *view = stage->m_unk834;
    int mode = 2;
    int rendered;
    const I3rItemData *list;
    unsigned int count;

    if (matrices == 0) {
        I3dMatrix matrix;
        I3dVector unused[5];  // only its room in the frame is left

        (void)unused;
        func_00236D30(matrix, theWorldMatrix, (I3dVector *)(__SIZE_TYPE__)item->m_data[4].m_unk0);
        mode = func_002268B0(view, matrix);
        if (mode == 0) {
            return 0xD;
        }
    }

    rendered = 0;
    if (matrices == 0) {
        matrices = info->m_unk14;
    }
    context.m_worldMatrix.m_pointer = (void *)theWorldMatrix;
    list = &item->m_data[3];
    context.m_unkAC = theBlendControl;
    context.m_unk98 = (I3dMatrix *)matrices;
    context.m_unk9C = item;

    count = I3D_U24(list->m_unk4);
    if (count != 0) {
        const I3rItemEntry *entry = list->m_entries;
        const I3rItemEntry *end = entry + count;
        register int index PS2_REG("$20") = 0;

        do {
            const I3rRenderItemAdjustment *adj =
                (const I3rRenderItemAdjustment *)entry->m_itemData->m_unk0;

            if (adj == 0 || adj->m_unk25 != 0) {
                const I3rItemData *subList;
                unsigned int subCount;

                context.m_unkA8 = adj;
                subList = entry->m_itemData + 1;
                subCount = I3D_U24(subList->m_unk4);
                if (subCount != 0) {
                    const I3rDmaBufferItem *subEntry = (const I3rDmaBufferItem *)subList->m_entries;
                    const I3rDmaBufferItem *subEnd = subEntry + subCount;
                    register int offset PS2_REG("$6");  // of the part's matrix

                    offset = index << 6;
                    func_00236D30(context.m_unk00, theWorldMatrix,
                                  (I3dVector *)((const char *)matrices + offset));
                    do {
                        const I3dDmaBufferDesc *desc = subEntry->m_item.m_dmaBuffer;

                        if (desc->m_unk08 != 0) {
                            const I3rItemEntry *entries = (const I3rItemEntry *)
                                ((I3dPointerWord *)&item->m_data[2].m_entries)->m_pointer;
                            const I3rItemEntry *entry2 = entries + (short)desc->m_unk04;

                            context.m_unkA0 = (unsigned int)(__SIZE_TYPE__)desc;
                            func_00220670((I3rItem *)subEntry, theBlendControl, &context);
                            if (entry2->m_itemData[1].m_unk0 != 0) {
                                if (func_00220098(stage, (const I3rItem *)&entry2->m_itemData[1],
                                                  mode, &context) != 0) {
                                    rendered = 1;
                                }
                            }
                            if (entry2->m_itemData[0].m_unk0 != 0) {
                                if (func_00220290(stage, (const I3rItem *)&entry2->m_itemData[0],
                                                  mode, &context) != 0) {
                                    rendered = 1;
                                }
                            }
                        }
                    } while (++subEntry != subEnd);
                }
            }
            ++index;
        } while (++entry != end);
    }

    sceDmaSync((sceDmaChan *)0x1000D000, 0, 0);
    if (rendered != 0) {
        return 0;
    }
    return 0xD;
}

extern int func_002268B0(I3dViewState *, I3dMatrix);
extern void func_00236CE8(I3dMatrix, const I3dMatrix);
extern void func_00220838(I3dRenderStage *, const I3rItemEntry *, const I3rItemEntry *,
                          I3dMatrix, int, int, I3dRenderItemContext *);
// Sets the matrices of a model (world, normal, and their product for the VU)
// and draws each group of its list; 0 when the camera does not see it.
int func_00220098(I3dRenderStage *theStage, const I3rItem *theItem, int theMode,
                  I3dRenderItemContext *theContext)
{
    I3dMatrix localMatrix;
    I3dMatrix normalMatrix;
    int mode = theMode;
    I3dVector *unkMatrix = 0;
    I3dDraw *draw;
    u_long128 info;
    unsigned int aligned;
    unsigned int *words;
    const I3rItemData *list;
    const I3rItemEntry *entry;
    const I3rItemEntry *end;

    if (mode == 2) {
        unkMatrix = (I3dVector *)(__SIZE_TYPE__)theItem->m_data->m_unk0;
        func_00236D30(localMatrix, theContext->m_unk00, unkMatrix);
        mode = func_002268B0(theStage->m_unk834, localMatrix);
        if (mode == 0) {
            return 0;
        }
    }

    info = *(const u_long128 *)theItem->m_info;
    __builtin_memcpy(&theContext->m_unk80, &info, sizeof(info));
    aligned = (func_0021F320(((volatile I3dRenderStage *)theStage)->m_draw) + 0xFU) & ~0xFU;
    theContext->m_unk90 = (aligned << 4) >> 4;
    words = (unsigned int *)func_0021B490((unsigned long long *)(__SIZE_TYPE__)aligned, 0x11, 0x60, 0,
                                          0x01000101, 0x6C108000);
    words[0] = 0x190;
    words[1] = 0x3E1;
    words[2] = 0x3D2;
    func_00236B38(normalMatrix[0], theContext->m_unk00[0]);
    func_00236B38(normalMatrix[1], theContext->m_unk00[1]);
    func_00236B38(normalMatrix[2], theContext->m_unk00[2]);
    func_00236990((I3dVector *)(words + 4), (const I3dVector *)theContext->m_unk00);
    func_00236BD8((I3dVector *)(words + 20), (const I3dVector *)theContext->m_unk00);
    {
        u_long128 *dst = (u_long128 *)(words + 36);
        u_long128 row0 = *(u_long128 *)normalMatrix[0];
        u_long128 row1 = *(u_long128 *)normalMatrix[1];
        u_long128 row2 = *(u_long128 *)normalMatrix[2];

        dst[0] = row0;
        dst[1] = row1;
        dst[2] = row2;
    }
    func_00236CE8((I3dVector *)(words + 48), (const I3dVector *)normalMatrix);
    words[64] = 0x14000008;
    words[65] = 0;
    words[66] = 0;
    words[67] = 0;
    words += 68;
    __builtin_memcpy(&draw, &theStage->m_draw, sizeof(draw));
    func_0021F328(draw, (unsigned int)(__SIZE_TYPE__)words);

    list = theItem->m_data + 1;
    entry = list->m_entries;
    end = entry + I3D_U24(list->m_unk4);
    do {
        const I3rItemData *sub = entry->m_itemData;
        const I3rItemEntry *subBegin = sub->m_entries;

        func_00220838(theStage, subBegin, subBegin + I3D_U24(sub->m_unk4), unkMatrix, mode,
                      *(const unsigned char *)entry->m_renderData, theContext);
        ++entry;
    } while (entry != end);

    return mode;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00220290);

extern float func_00225108(const I3dAnimatedValue *, float);
extern unsigned int func_0022AA48(I3rItem *);
extern I3rItemEntry *func_0022AA78(I3rItem *);
extern I3rItemEntry *func_0022AA88(I3rItem *);
extern float func_00225108(const I3dAnimatedValue *theValue, float theTime);
void func_00220670(I3rItem *theItem, const I3rBlendControl *theControl,
                   I3dRenderItemContext *theContext)
{
    float times[5];

    if (func_0022AA48(theItem) != 0) {
        const I3dAnimatedValue *begin;
        const I3dAnimatedValue *end;
        unsigned int mask = 0;
        const float *time;
        unsigned int channel;

        begin = (const I3dAnimatedValue *)func_0022AA78(theItem);
        end = (const I3dAnimatedValue *)func_0022AA88(theItem);
        if (theControl != 0) {
            __builtin_memcpy(&mask, &theControl->m_mask, sizeof(mask));
            times[0] = theControl->m_times[0];
            times[1] = theControl->m_times[1];
            times[2] = theControl->m_times[2];
            times[3] = theControl->m_times[3];
            times[4] = theControl->m_times[4];
        }
        time = times;
        for (channel = 0; channel < 5; ++channel, ++time) {
            int count = 0;
            int index = 0;

            if (mask & (1 << channel)) {
                const I3dAnimatedValue *value = begin;
                float t = *time;

                do {
                    float w = func_00225108(value++, t);
                    if (w != 0.0f) {
                        I3dBlendState *blend = &theContext->m_unkF0;
                        blend->m_channels[channel].m_weights[count].m_weight = w;
                        blend->m_channels[channel].m_weights[count++].m_index = index;
                    }
                    ++index;
                } while (value != end);
            } else {
                const I3dAnimatedValue *value = begin;

                do {
                    float w = *(const float *)value++->m_unk00;
                    if (w != 0.0f) {
                        I3dBlendState *blend = &theContext->m_unkF0;
                        blend->m_channels[channel].m_weights[count].m_weight = w;
                        blend->m_channels[channel].m_weights[count++].m_index = index;
                    }
                    ++index;
                } while (value != end);
            }
            __builtin_memcpy(&theContext->m_unkF0.m_channels[channel].m_count, &count, sizeof(count));
        }
    }
}

extern I3dRenderCacheEntry *func_00228F50(I3dRenderStage *, const I3rItemEntry *, const I3rRenderItemAdjustment *);
extern void func_002210F0(const I3rItemEntry *, I3dPacketState *, const I3rItemEntry *, unsigned int, unsigned int *, unsigned int, unsigned int, unsigned int, int, int, unsigned char, I3dRenderStage *, I3dRenderItemContext *);

// NON_MATCHING: 23/200 differ, 22 edits
#ifdef NON_MATCHING
extern I3rItemData *func_0022A860(I3rItem *);
extern void func_00221AB0(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, const I3rRenderItemBounds *, I3dRenderStage *, I3dRenderItemContext *);
extern void func_00221D18(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, I3dRenderStage *, I3dRenderItemContext *);
extern void func_00221F50(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, const I3rRenderItemBounds *, I3dRenderStage *, I3dRenderItemContext *);
void func_00220838(I3dRenderStage *theStage, const I3rItemEntry *theItem,
                   const I3rItemEntry *theEnd, I3dMatrix theMatrix,
                   int theMode, int theFlags,
                   I3dRenderItemContext *theContext)
{
    I3dMatrix localMatrix ALIGNED(16);
    register unsigned char useContext PS2_REG("$14") = 0;
    unsigned char contextEnabled;
    I3dRenderStage *stage = theStage;
    register const I3rItemEntry *first PS2_REG("$4") = theItem;
    register I3dRenderItemContext *context PS2_REG("$21") = theContext;
    register const I3rItemEntry *item PS2_REG("$20");
    register int mode PS2_REG("$18");

    if (theFlags & 3) {
        if (context->m_unkAC != 0) {
            useContext = 1;
        }
    }

    item = first;
    contextEnabled = useContext;
    mode = theMode;
    for (;;) {
        register const I3rRenderItemBounds *bounds PS2_REG("$19") = (const I3rRenderItemBounds *)theMatrix;
        const I3rRenderItemLink *link;
        const I3rItemEntry *entry;
        I3dRenderCacheEntry *cached;
        I3dPacketState *packetState;
        unsigned int linkValue;
        unsigned int listCount;
        unsigned int size;
        unsigned int count;
        int address;
        unsigned int *indices;

        if (mode == 2) {
            const I3rRenderItemBounds *itemBounds = func_0022A860((I3rItem *)item)->m_bounds;
            if (bounds != itemBounds) {
                bounds = itemBounds;
                func_00236D30(localMatrix, context->m_unk00, (I3dVector *)bounds);
                mode = func_002268B0(stage->m_unk834, localMatrix);
                if (mode == 0) {
                    ++item;
                    if (item == theEnd) {
                        return;
                    }
                    mode = theMode;
                    continue;
                }
            }
        }

        link = item->m_renderLink;
        entry = &context->m_unk9C->m_data->m_entries[link->m_unk0C];
        cached = func_00228F50(stage, entry, context->m_unkA8);
        packetState = cached->m_unk10;
        listCount = entry->m_itemData->m_unk4;
        linkValue = link->m_unk08;
        count = I3D_U24(listCount);
        address = context->m_unk90;
        size = (unsigned int)cached->m_unk20;
        indices = cached->m_unk1C;

        if (!contextEnabled) {
            if (cached->m_unk14 == 0) {
                if (mode == 1) {
                    const unsigned long long zero = 0;
                    const I3rItemEntry *subEnd;
                    const I3dVector *ctxVec = (const I3dVector *)&context->m_unk80;
                    I3rItemEntry *subEntry = func_0022A7D0((I3rItem *)item);
                    unsigned long long *packet;

                    subEnd = func_0022A7E0((I3rItem *)item);
                    packet = func_00223B88(packetState, 0, 0, size);
                    {
                        register unsigned long long addressTag PS2_REG("$15") = (unsigned long long)address << 32;

                        packet[1] = zero;
                        addressTag |= 0x50000000ULL;
                        packet[0] = addressTag;
                        packet += 2;
                    }
                    do {
                        const I3rRenderItemLink *subLink = subEntry->m_renderLink;
                        unsigned long long linkTag = (unsigned long long)subLink->m_unk04 << 32;

                        subEntry++;
                        __builtin_memcpy(&packet[1], &zero, sizeof(zero));
                        linkTag |= 0x50000000ULL;
                        packet[0] = linkTag;
                        packet += 2;
                        packet = func_00220FB0(packet, *ctxVec, 0, subLink->m_unk09);
                        packet = func_00221080(packet, (const signed char *)(__SIZE_TYPE__)linkValue,
                                               indices, (const unsigned int *)(__SIZE_TYPE__)subLink->m_unk00,
                                               count);
                    } while (subEntry != subEnd);
                    func_00223BE0(packetState, packet);
                } else {
                    func_00221AB0((I3rItem *)item, packetState, size, address, indices,
                                  (const signed char *)(__SIZE_TYPE__)linkValue, count, bounds, stage, context);
                }
            } else if (mode == 1) {
                func_00221D18((I3rItem *)item, packetState, size, address, indices,
                              (const signed char *)(__SIZE_TYPE__)linkValue, count, stage, context);
            } else {
                func_00221F50((I3rItem *)item, packetState, size, address, indices,
                              (const signed char *)(__SIZE_TYPE__)linkValue, count, bounds, stage, context);
            }
        } else {
            func_002210F0(item, packetState, (const I3rItemEntry *)(__SIZE_TYPE__)size, address,
                          indices, linkValue, count, (unsigned int)(__SIZE_TYPE__)bounds, mode,
                          theFlags, cached->m_unk14 != 0, stage, context);
        }

        ++item;
        if (item == theEnd) {
            break;
        }
        mode = theMode;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00220838);
#endif

extern void func_002221E8(const I3rItemEntry *, I3dPacketState *, const I3rItemEntry *, unsigned int, unsigned int *, unsigned int, unsigned int, unsigned char, I3dDraw *, I3dRenderItemContext *);
extern void func_00222560(const I3rItemEntry *, I3dPacketState *, const I3rItemEntry *, unsigned int, unsigned int *, unsigned int, unsigned int, unsigned char, I3dRenderStage *, I3dRenderItemContext *);
void func_00220B58(I3dRenderStage *theStage, const I3rItemEntry *theItem,
                   const I3rItemEntry *theEnd, int theMode, int theFlags,
                   I3dRenderItemContext *theContext)
{
    register unsigned char useContext PS2_REG("$14") = 0;
    unsigned char contextEnabled;
    I3dRenderStage *stage = theStage;
    register const I3rItemEntry *first PS2_REG("$4") = theItem;
    register const I3rItemEntry *limit PS2_REG("$22") = theEnd;
    register I3dRenderItemContext *context PS2_REG("$19") = theContext;
    register const I3rItemEntry *item PS2_REG("$18");

    if (theFlags & 3) {
        if (context->m_unkAC != 0) {
            useContext = 1;
        }
    }

    contextEnabled = useContext;
    item = first;
    do {
        register const I3rRenderItemLink *link PS2_REG("$17") = item->m_renderLink;
        register const I3rItemEntry *entry PS2_REG("$16") = &context->m_unk9C->m_data->m_entries[link->m_unk0C];
        I3dRenderCacheEntry *cached = func_00228F50(stage, entry, context->m_unkA8);
        register unsigned int listCount PS2_REG("$15") = entry->m_itemData->m_unk4;
        register unsigned int linkValue PS2_REG("$17") = link->m_unk08;
        register I3dPacketState *packet PS2_REG("$14") = cached->m_unk10;
        register const I3rItemEntry *end PS2_REG("$12") = cached->m_unk20;
        register unsigned int count PS2_REG("$16") = I3D_U24(listCount);
        register unsigned int *indices PS2_REG("$3") = cached->m_unk1C;
        register unsigned int address PS2_REG("$13") = context->m_unk90;

        if (!contextEnabled) {
            if (cached->m_unk14 == 0) {
                unsigned char modeTwo = theMode == 2;
                func_002221E8(item, packet, end, address, indices, linkValue, count,
                              modeTwo, stage->m_draw, context);
            } else {
                func_00222560(item, packet, end, address, indices, linkValue, count,
                              theMode == 2, stage, context);
            }
        } else {
            func_002210F0(item, packet, end, address, indices, linkValue, count, 0,
                          theMode, theFlags, cached->m_unk14 != 0, stage, context);
        }
        ++item;
    } while (item != limit);
}

void func_00220CF8(I3dRenderStage *theStage, const I3rItemEntry *theItem,
                   const I3rItemEntry *theEnd, int theMode, int theFlags,
                   I3dRenderItemContext *theContext)
{
    register unsigned char useContext PS2_REG("$14") = 0;
    unsigned char contextEnabled;
    I3dRenderStage *stage = theStage;
    register const I3rItemEntry *first PS2_REG("$4") = theItem;
    const I3rItemEntry *limit = theEnd;
    register I3dRenderItemContext *context PS2_REG("$20") = theContext;
    register const I3rItemEntry *item PS2_REG("$18");

    if (theFlags & 3) {
        if (context->m_unkAC != 0) {
            useContext = 1;
        }
    }

    contextEnabled = useContext;
    item = first;
    do {
        register const I3rRenderItemLink *link PS2_REG("$17") = item->m_renderLink;
        register const I3rItemEntry *entry PS2_REG("$16") = &context->m_unk9C->m_data->m_entries[link->m_unk0C];
        I3dRenderCacheEntry *cached = func_00228F50(stage, entry, context->m_unkA8);
        register unsigned int linkValue PS2_REG("$23") = link->m_unk08;
        I3dPacketState *packetState = cached->m_unk10;
        register unsigned int address PS2_REG("$19") = context->m_unk90;
        register unsigned int listCount PS2_REG("$15") = entry->m_itemData->m_unk4;
        register unsigned int size PS2_REG("$16") = (unsigned int)cached->m_unk20;
        unsigned int count = I3D_U24(listCount);
        register unsigned int *indices PS2_REG("$21") = cached->m_unk1C;

        if (!contextEnabled) {
            if (cached->m_unk14 == 0) {
                if (theMode == 1) {
                    const unsigned long long zero = 0;
                    const I3rItemEntry *subEnd;
                    const I3dVector *ctxVec = (const I3dVector *)&context->m_unk80;
                    I3rItemEntry *subEntry = func_0022A7D0((I3rItem *)item);
                    unsigned long long *packet;

                    subEnd = func_0022A7E0((I3rItem *)item);
                    packet = func_00223B88(packetState, 0, 0, size);
                    {
                        register unsigned long long addressTag PS2_REG("$15") = (unsigned long long)address << 32;

                        packet[1] = zero;
                        addressTag |= 0x50000000ULL;
                        packet[0] = addressTag;
                        packet += 2;
                    }
                    do {
                        const I3rRenderItemLink *subLink = subEntry->m_renderLink;
                        unsigned long long linkTag = (unsigned long long)subLink->m_unk04 << 32;

                        subEntry++;
                        __builtin_memcpy(&packet[1], &zero, sizeof(zero));
                        linkTag |= 0x50000000ULL;
                        packet[0] = linkTag;
                        packet += 2;
                        packet = func_00220FB0(packet, *ctxVec, 0, subLink->m_unk09);
                        packet = func_00221080(packet, (const signed char *)(__SIZE_TYPE__)linkValue,
                                               indices, (const unsigned int *)(__SIZE_TYPE__)subLink->m_unk00,
                                               count);
                    } while (subEntry != subEnd);
                    func_00223BE0(packetState, packet);
                } else {
                    func_00222850((I3rItem *)item, packetState, size, address, indices,
                                  (const signed char *)(__SIZE_TYPE__)linkValue, count, stage, context);
                }
            } else if (theMode == 1) {
                func_00222AA0((I3rItem *)item, packetState, size, address, indices,
                              (const signed char *)(__SIZE_TYPE__)linkValue, count, stage, context);
            } else {
                func_00222CE0((I3rItem *)item, packetState, size, address, indices,
                              (const signed char *)(__SIZE_TYPE__)linkValue, count, stage, context);
            }
        } else {
            func_002210F0(item, packetState, (const I3rItemEntry *)(__SIZE_TYPE__)size, address,
                          indices, linkValue, count, 0, theMode, theFlags,
                          cached->m_unk14 != 0, stage, context);
        }
        ++item;
    } while (item != limit);
}

// Adds the packet with the words a draw needs in VU1 memory, theValue among
// them, and the VIF codes that follow.
unsigned long long *func_00220FB0(unsigned long long *thePacket, const I3dVector theValue,
                                  unsigned char theFlag, unsigned int theMode)
{
    unsigned int *words = (unsigned int *)func_0021B490(thePacket, 4, 0x10, 0,
                                                        0x01000101, 0x6C038000);

    words[0] = 0x190;
    words[1] = 0x3F4;
    words[2] = 0x3F2;
    func_00236980((float *)&words[4], theValue);
    words[11] = theMode;
    words[8] = 0;
    words[9] = theFlag ? 0x8000 : 0;
    words[10] = 0;
    words[14] = 0;
    words[12] = 0x60028003;
    words[15] = 0x14000001;
    words[13] = 0x15;
    words += 16;
    return (unsigned long long *)words;
}

unsigned long long *func_00221080(unsigned long long *thePacket, const signed char *theIndices,
                                  const unsigned int *theAddresses, const unsigned int *theIndexedAddresses,
                                  unsigned int theCount)
{
    unsigned int i;
    const unsigned long long zero = 0;
    unsigned long long *packet = thePacket;

    for (i = 0; i < theCount; ++i, ++theAddresses) {
        int index = theIndices[i];

        if (index != -1) {
            register unsigned long long tag PS2_REG("$15") = *theAddresses;
            register const unsigned int *indexedAddress PS2_REG("$14") =
                (const unsigned int *)((__SIZE_TYPE__)index * sizeof(*theIndexedAddresses) +
                                      (__SIZE_TYPE__)theIndexedAddresses);

            unsigned long long dmaTag;

            tag <<= 32;
            __builtin_memcpy(&packet[1], &zero, sizeof(zero));
            tag |= 0x50000000ULL;
            dmaTag = tag;
            __builtin_memcpy(&packet[0], &dmaTag, sizeof(dmaTag));
            packet += 2;
            tag = *indexedAddress;
            tag <<= 32;
            __builtin_memcpy(&packet[1], &zero, sizeof(zero));
            tag |= 0x50000000ULL;
            dmaTag = tag;
            __builtin_memcpy(&packet[0], &dmaTag, sizeof(dmaTag));
            packet += 2;
        }
    }
    return packet;
}

// NON_MATCHING: 523/623 differ, 21 relocs differ, 413 edits
#ifdef NON_MATCHING
extern void func_00225460(I3dDmaBuffer *theBuf, const I3dDmaBufferRef *theRef);
extern I3dVector *func_00225498(I3dDmaBuffer *theBuf, I3dVector *theOut, const I3rDmaBufferItem *theItems, unsigned int theCount, const I3dAnimationWeight *theWeights, unsigned int theWeightCount, unsigned int theFlags, float theTime);
extern unsigned int func_00225670(I3dDmaBuffer *theBuf1, I3dDmaBuffer *theBuf2, unsigned long long *theOut, const I3rItemEntry *theStart, const I3rItemEntry *theEnd, I3dMatrix *theMat, unsigned int theArg6, unsigned int theArg7);
extern void func_00225FD8(I3dDmaBuffer *theBuf, I3dVector theOut);
extern unsigned long long *func_002261B8(const I3dDmaBuffer *theBuf, unsigned long long *thePacket, unsigned int theDest, unsigned char theFlag);
extern int func_002268B0(I3dViewState *theView, I3dMatrix theMat);
extern float func_00226C18(const I3dViewState *theView, const I3dVector thePos);
extern void func_00236A08(I3dVector theOut, const I3dMatrix theMat, const I3dVector theIn);
extern unsigned long long *func_00223A68(I3dPacketState *theState, unsigned int theKey);
extern int func_00223AA8(I3dPacketState *theState, unsigned char *thePacketEnd);
extern const unsigned int D_00302C40[][12];
extern I3dVifQuadword D_003030C8;

void func_002210F0(const I3rItemEntry *theItem, I3dPacketState *thePacket,
                   const I3rItemEntry *theEnd, unsigned int theAddress,
                   unsigned int *theIndices, unsigned int theLinkValue,
                   unsigned int theCount, unsigned int theBounds,
                   int theMode, int theFlags, unsigned char theFlag,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    struct {
        unsigned int m_unk00;
        unsigned int m_unk04;
        unsigned int m_unk08;
        union {
            float value;
            int bits;
        } m_unk0C;
        int m_unk10;
    } entries[16];
    I3dDmaBuffer buf1;
    I3dDmaBuffer buf2;
    I3rItemEntry *entry;
    I3rItemEntry *end;
    const I3rBlendControl *blendControl;
    unsigned int blendMask;
    unsigned int flagMask;
    I3dViewState *view;
    I3dMatrix *ctxMat40;
    I3dMatrix *ctxMat98;
    I3dDraw *draw;
    unsigned int valA0;
    unsigned int valA4;
    const I3dVector *ctxVec;

    blendMask = 0;
    entry = func_0022A7D0((I3rItem *)theItem);
    end = func_0022A7E0((I3rItem *)theItem);
    blendControl = (const I3rBlendControl *)theContext->m_unkAC;
    if (blendControl != 0) {
        blendMask = blendControl->m_mask;
    }
    if (!theFlag) {
        unsigned long long *packet = func_00223B88(thePacket, 0, 0, (unsigned int)(__SIZE_TYPE__)theEnd);
        register unsigned long long addressTag PS2_REG("$15") = (unsigned long long)(int)theAddress << 32;

        packet[1] = 0;
        addressTag |= 0x50000000ULL;
        packet[0] = addressTag;
        func_00223BE0(thePacket, packet + 2);
    }

    valA0 = *(const unsigned int *)(__SIZE_TYPE__)theContext->m_unkA0;
    ctxMat40 = &theContext->m_unk40;
    valA4 = 0;
    flagMask = theFlags & 0xC;
    view = theStage->m_unk834;
    ctxMat98 = theContext->m_unk98;
    draw = theStage->m_draw;
    if (flagMask == 4) {
        valA4 = *(const unsigned int *)(__SIZE_TYPE__)theContext->m_unkA4;
    }
    ctxVec = (const I3dVector *)&theContext->m_unk80;

    do {
        register unsigned int outAddr PS2_REG("$20") = func_0021F320(draw);
        typeof(entries[0]) *q = entries;
        int remaining = end - entry;
        I3rItemEntry *batchEnd = entry + ((unsigned int)remaining < 17U ? remaining : 16);

        do {
            int mode = theMode;

            if (mode == 2 && !(blendMask & 1)) {
                switch (flagMask) {
                case 0:
                    {
                        const I3rRenderItemBounds *bounds = entry->m_itemData[3].m_bounds;
                        if ((const I3rRenderItemBounds *)(__SIZE_TYPE__)theBounds != bounds) {
                            I3dMatrix localMatrix ALIGNED(16);
                            func_00236D30(localMatrix, (I3dVector *)theContext->m_unk00, (I3dVector *)bounds);
                            mode = func_002268B0(view, localMatrix);
                        }
                    }
                    break;
                case 4:
                    break;
                case 12:
                    {
                        I3dMatrix localMatrix ALIGNED(16);
                        func_00236D30(localMatrix, (I3dVector *)ctxMat40, (I3dVector *)entry->m_itemData[3].m_bounds);
                        mode = func_002268B0(view, localMatrix);
                    }
                    break;
                }
            }

            if (mode == 0) {
                ++entry;
                if (entry == end) {
                    break;
                }
                continue;
            }

            q->m_unk10 = (mode == 2);
            if ((blendMask & 7) || flagMask == 4) {
                I3rItemData *data2;
                unsigned int count2;
                unsigned long long *alignedOut;
                unsigned long long *packet;

                if (blendMask & 1) {
                    I3rItemData *data4 = &entry->m_itemData[4];
                    outAddr = (unsigned int)(__SIZE_TYPE__)func_00225498(
                        &buf1, (I3dVector *)(__SIZE_TYPE__)outAddr,
                        (const I3rDmaBufferItem *)data4->m_entries,
                        I3D_U24(data4->m_unk4),
                        theContext->m_unkF0.m_channels[0].m_weights,
                        theContext->m_unkF0.m_channels[0].m_count,
                        theFlags, blendControl->m_times[0]);
                } else {
                    func_00225460(&buf1, (const I3dDmaBufferRef *)entry->m_itemData[4].m_entries);
                }

                data2 = &entry->m_itemData[2];
                count2 = I3D_U24(data2->m_unk4);
                if (count2 != 0) {
                    if (blendMask & 2) {
                        outAddr = (unsigned int)(__SIZE_TYPE__)func_00225498(
                            &buf2, (I3dVector *)(__SIZE_TYPE__)outAddr,
                            (const I3rDmaBufferItem *)data2->m_entries,
                            count2,
                            theContext->m_unkF0.m_channels[1].m_weights,
                            theContext->m_unkF0.m_channels[1].m_count,
                            theFlags, blendControl->m_times[1]);
                    } else {
                        func_00225460(&buf2, (const I3dDmaBufferRef *)data2->m_entries);
                    }
                } else {
                    buf2.m_unk00 = 0;
                }

                if (flagMask == 4) {
                    I3rItemData *data5 = &entry->m_itemData[5];
                    const I3rItemEntry *start5 = data5->m_entries;
                    outAddr = func_00225670(
                        &buf1, &buf2, (unsigned long long *)(__SIZE_TYPE__)outAddr,
                        start5, start5 + I3D_U24(data5->m_unk4),
                        ctxMat98, valA4, valA0);
                }

                alignedOut = (unsigned long long *)(__SIZE_TYPE__)((outAddr + 0xFU) & ~0xFU);
                q->m_unk00 = ((unsigned int)(__SIZE_TYPE__)alignedOut << 4) >> 4;
                packet = func_002261B8(&buf2, func_002261B8(&buf1, alignedOut, 0x1DC, 0), 0x22C, 0);
                packet[1] = 0;
                packet[0] = 0x60000000ULL;
                outAddr = (unsigned int)(__SIZE_TYPE__)(packet + 2);
            } else {
                q->m_unk00 = entry->m_renderLink->m_unk04;
            }

            if (theFlag) {
                I3dVector pos ALIGNED(16);
                I3dVector localVec ALIGNED(16);

                switch (flagMask) {
                case 0:
                    func_00236A08(pos, theContext->m_unk00, entry->m_itemData[3].m_bounds->m_unk30);
                    break;
                case 12:
                    func_00236A08(pos, *ctxMat40, entry->m_itemData[3].m_bounds->m_unk30);
                    break;
                case 4:
                    func_00225FD8(&buf1, localVec);
                    func_00236A08(pos, (const float (*)[4])theContext->m_unk94, localVec);
                    break;
                }
                q->m_unk0C.value = func_00226C18(view, pos);
            }

            q->m_unk08 = entry->m_renderLink->m_unk09;
            if (blendMask & 0x18) {
                I3dDmaBuffer subBuf1[80];
                I3dDmaBuffer subBuf2[80];
                unsigned int subBlendMask3 = blendMask & 0x8;
                unsigned int subAddrBase = (((outAddr + 0x7FU) & ~0x7FU) << 4) >> 4;
                unsigned int *subAddresses = (unsigned int *)(__SIZE_TYPE__)subAddrBase;
                unsigned int subBlendMask4 = blendMask & 0x10;
                I3rItemData *subData = entry->m_itemData;
                unsigned int subCount = I3D_U24(subData->m_unk4);
                I3rItemEntry *subEntry = subData->m_entries;
                I3rItemEntry *subEnd = subEntry + subCount;
                u_long64 vifDirect = 0x30000000ULL;

                q->m_unk04 = subAddrBase;
                outAddr = (((((unsigned int)(__SIZE_TYPE__)(subAddresses + subCount) + 0x7FU) & ~0x7FU) << 4) >> 4) | I3D_UNCACHED;

                do {
                    I3dDmaBuffer *b1 = subBuf1;
                    I3dDmaBuffer *b2 = subBuf2;
                    I3rItemData *innerData = subEntry->m_itemData;
                    I3rItemEntry *innerEntry = innerData->m_entries;
                    I3rItemEntry *innerEnd = innerEntry + I3D_U24(innerData->m_unk4);
                    unsigned long long *out;

                    do {
                        I3rItemData *list0 = &innerEntry->m_itemData[0];
                        unsigned int count0 = I3D_U24(list0->m_unk4);
                        I3rItemData *list1;
                        unsigned int count1;

                        if (count0 != 0) {
                            if (subBlendMask3 != 0) {
                                outAddr = (unsigned int)(__SIZE_TYPE__)func_00225498(
                                    b1, (I3dVector *)(__SIZE_TYPE__)outAddr,
                                    (const I3rDmaBufferItem *)list0->m_entries,
                                    count0,
                                    theContext->m_unkF0.m_channels[3].m_weights,
                                    theContext->m_unkF0.m_channels[3].m_count,
                                    theFlags, blendControl->m_times[3]);
                            } else {
                                func_00225460(b1, (const I3dDmaBufferRef *)list0->m_entries);
                            }
                        } else {
                            b1->m_unk00 = 0;
                        }

                        list1 = &innerEntry->m_itemData[1];
                        count1 = I3D_U24(list1->m_unk4);
                        if (count1 != 0) {
                            if (subBlendMask4 != 0) {
                                outAddr = (unsigned int)(__SIZE_TYPE__)func_00225498(
                                    b2, (I3dVector *)(__SIZE_TYPE__)outAddr,
                                    (const I3rDmaBufferItem *)list1->m_entries,
                                    count1,
                                    theContext->m_unkF0.m_channels[4].m_weights,
                                    theContext->m_unkF0.m_channels[4].m_count,
                                    theFlags, blendControl->m_times[4]);
                            } else {
                                func_00225460(b2, (const I3dDmaBufferRef *)list1->m_entries);
                            }
                        } else {
                            b2->m_unk00 = 0;
                        }

                        ++innerEntry;
                        ++b1;
                        ++b2;
                    } while (innerEntry != innerEnd);

                    out = (unsigned long long *)(__SIZE_TYPE__)((outAddr + 0xFU) & ~0xFU);
                    *subAddresses = ((unsigned int)(__SIZE_TYPE__)out << 4) >> 4;
                    b1 = subBuf1;
                    b2 = subBuf2;
                    innerData = subEntry->m_itemData;
                    innerEntry = innerData->m_entries;
                    innerEnd = innerEntry + I3D_U24(innerData->m_unk4);
                    do {
                        struct SubEntryInfo {
                            unsigned int m_unk00;
                            unsigned char m_unk04;
                            unsigned char m_unk05;
                        };
                        const struct SubEntryInfo *info =
                            (const struct SubEntryInfo *)(__SIZE_TYPE__)innerEntry->m_unk0;
                        int qwc = info->m_unk04;
                        u_long64 q0 = ((u_long64)info->m_unk00 << 32) | vifDirect;
                        u_long64 q1 = (u_long64)((qwc << 18) | 0x65008003) << 32;
                        ++innerEntry;
                        q0 |= qwc;
                        q1 |= 0x01000101;
                        out[0] = q0;
                        out[1] = q1;
                        out = func_002261B8(b2, func_002261B8(b1, out + 2, 0x17, 1), 0x2B, 1);
                        ++b1;
                        ++b2;
                        out[1] = D_003030C8.m_dwords[0];
                        out[0] = ((u_long64)(unsigned int)(__SIZE_TYPE__)&D_00302C40[info->m_unk05] << 32) | vifDirect | 3;
                        out += 2;
                    } while (innerEntry != innerEnd);
                    out[1] = 0;
                    out[0] = 0x60000000ULL;
                    outAddr = (unsigned int)(__SIZE_TYPE__)(out + 2);
                    ++subEntry;
                    ++subAddresses;
                } while (subEntry != subEnd);
            } else {
                q->m_unk04 = entry->m_renderLink->m_unk00;
            }

            ++entry;
            ++q;
        } while (entry != batchEnd);

        func_0021F328(draw, outAddr);
        if (theFlag) {
            if (entries != q) {
                typeof(entries[0]) *iter = entries;
                do {
                    int bits = iter->m_unk0C.bits;
                    unsigned int mask = (bits >> 31) | 0x80000000U;
                    unsigned long long *packet = func_00223B88(thePacket, bits ^ mask, 0,
                                                               (unsigned int)(__SIZE_TYPE__)theEnd);
                    unsigned long long linkTag;

                    packet[0] = ((unsigned long long)(int)theAddress << 32) | 0x50000000ULL;
                    packet[1] = 0;
                    packet += 2;
                    linkTag = ((unsigned long long)iter->m_unk00 << 32) | 0x50000000ULL;
                    packet[1] = 0;
                    packet[0] = linkTag;
                    packet += 2;
                    packet = func_00220FB0(packet, *ctxVec, iter->m_unk10 != 0, iter->m_unk08);
                    packet = func_00221080(packet, (const signed char *)(__SIZE_TYPE__)theLinkValue,
                                           theIndices, (const unsigned int *)(__SIZE_TYPE__)iter->m_unk04,
                                           theCount);
                    func_00223BE0(thePacket, packet);
                    ++iter;
                } while (iter != q);
            }
        } else {
            typeof(entries[0]) *iter = entries;
            unsigned long long *packet = func_00223A68(thePacket, 0);

            if (iter != q) {
                do {
                    unsigned long long linkTag = ((unsigned long long)iter->m_unk00 << 32) | 0x50000000ULL;
                    unsigned int mode;
                    unsigned int flag;
                    unsigned int *words;

                    packet[1] = 0;
                    packet[0] = linkTag;
                    flag = iter->m_unk10 != 0;
                    packet += 2;
                    mode = iter->m_unk08;
                    words = (unsigned int *)func_0021B490(packet, 4, 0x10, 0,
                                                        0x01000101, 0x6C038000);
                    words[0] = 0x190;
                    words[1] = 0x3F4;
                    words[2] = 0x3F2;
                    func_00236980((float *)&words[4], *ctxVec);
                    words[11] = mode;
                    words[8] = 0;
                    words[9] = flag ? 0x8000 : 0;
                    words[10] = 0;
                    words[12] = 0x60028003;
                    words[13] = 0x15;
                    words[14] = 0;
                    words[15] = 0x14000001;
                    packet = func_00221080((unsigned long long *)(words + 16),
                                           (const signed char *)(__SIZE_TYPE__)theLinkValue,
                                           theIndices,
                                           (const unsigned int *)(__SIZE_TYPE__)iter->m_unk04,
                                           theCount);
                    ++iter;
                } while (iter != q);
            }
            func_00223AA8(thePacket, (unsigned char *)packet);
        }
    } while (entry != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002210F0);
#endif

// NON_MATCHING: 117/149 differ, 8 relocs differ, 59 edits
#ifdef NON_MATCHING
extern I3rItemEntry *func_0022A7D0(I3rItem *);
extern I3rItemEntry *func_0022A7E0(I3rItem *);
extern unsigned long long *func_00223B88(I3dPacketState *thePacket, unsigned int theKey, unsigned int theUnk, unsigned int theSize);
extern int func_00223BE0(I3dPacketState *, unsigned long long *);
void func_00221AB0(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
                   int theAddress, const unsigned int *theAddresses,
                   const signed char *theIndices, unsigned int theCount,
                   const I3rRenderItemBounds *theBounds,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    I3dMatrix localMatrix ALIGNED(16);
    I3rItemEntry *entry;
    const I3rItemEntry *end;
    const I3dVector *ctxVec;
    unsigned long long *packet;
    I3dViewState *view;
    const unsigned long long zero = 0;

    entry = func_0022A7D0(theItem);
    ctxVec = (const I3dVector *)&theContext->m_unk80;
    end = func_0022A7E0(theItem);
    packet = func_00223B88(thePacket, 0, 0, theSize);
    view = theStage->m_unk834;

    for (;;) {
        const I3rRenderItemBounds *bounds = entry->m_itemData[3].m_bounds;
        int vis;

        if (theBounds == bounds) {
            vis = 2;
        } else {
            func_00236D30(localMatrix, (I3dVector *)theContext->m_unk00, (I3dVector *)bounds->m_unk00);
            vis = func_002268B0(view, localMatrix);
        }
        if (vis == 0) {
            if (++entry == end) {
                break;
            }
            continue;
        }
        {
            unsigned int visFlag;
            const I3rRenderItemLink *link;
            unsigned long long linkTag;
            unsigned char mode;
            unsigned int *words;
            unsigned long long *cur;
            const unsigned int *indexedAddresses;
            unsigned int i;

            if (theAddress != 0) {
                unsigned long long addressTag = (unsigned long long)theAddress << 32;

                theAddress = 0;
                packet[1] = zero;
                packet[0] = addressTag | 0x50000000ULL;
                packet += 2;
            }
            {
                register unsigned int vifQwc PS2_REG("$5") = 4;
                register unsigned int vifStride PS2_REG("$6") = 0x10;

                visFlag = (vis == 2);
                link = entry->m_renderLink;
                linkTag = ((unsigned long long)link->m_unk04 << 32) | 0x50000000ULL;
                packet[1] = zero;
                packet[0] = linkTag;
                mode = link->m_unk09;
                packet += 2;
                visFlag <<= 15;
                words = (unsigned int *)func_0021B490(packet, vifQwc, vifStride, 0, 0x01000101, 0x6C038000);
            }
            words[0] = 0x190;
            words[1] = 0x3F4;
            words[2] = 0x3F2;
            func_00236980((float *)&words[4], *ctxVec);
            {
                register unsigned int gifTag PS2_REG("$14") = 0x60028003;
                register unsigned int mscCall PS2_REG("$13") = 0x14000001;

                words[9] = visFlag;
                words[11] = mode;
                words[8] = 0;
                words[12] = gifTag;
                words[15] = mscCall;
                words[13] = 0x15;
            }
            words[10] = 0;
            words[14] = 0;
            cur = (unsigned long long *)(words + 16);
            i = 0;
            indexedAddresses = (const unsigned int *)(__SIZE_TYPE__)link->m_unk00;
            if (theCount != 0) {
                const unsigned int *addr = theAddresses;

                do {
                    int index = theIndices[i];

                    ++i;
                    if (index != -1) {
                        register unsigned long long tag PS2_REG("$15") = *addr;
                        register const unsigned int *indexedAddress PS2_REG("$14") =
                            (const unsigned int *)((__SIZE_TYPE__)index * sizeof(*indexedAddresses) +
                                                  (__SIZE_TYPE__)indexedAddresses);
                        unsigned long long dmaTag;

                        tag <<= 32;
                        __builtin_memcpy(&cur[1], &zero, sizeof(zero));
                        tag |= 0x50000000ULL;
                        dmaTag = tag;
                        __builtin_memcpy(&cur[0], &dmaTag, sizeof(dmaTag));
                        cur += 2;
                        tag = *indexedAddress;
                        tag <<= 32;
                        __builtin_memcpy(&cur[1], &zero, sizeof(zero));
                        tag |= 0x50000000ULL;
                        dmaTag = tag;
                        __builtin_memcpy(&cur[0], &dmaTag, sizeof(dmaTag));
                        cur += 2;
                    }
                    ++addr;
                } while (i < theCount);
            }
            packet = cur;
        }
        if (++entry == end) {
            break;
        }
    }
    func_00223BE0(thePacket, packet);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00221AB0);
#endif

// NON_MATCHING: 46/141 differ, 4 relocs differ, 29 edits
#ifdef NON_MATCHING
extern I3rItemEntry *func_0022A7D0(I3rItem *);
extern I3rItemEntry *func_0022A7E0(I3rItem *);
extern void func_00236A08(I3dVector, const I3dMatrix, const I3dVector);
extern unsigned long long *func_00223B88(I3dPacketState *, unsigned int, unsigned int, unsigned int);
extern int func_00223BE0(I3dPacketState *, unsigned long long *);
extern float func_00226C18(const I3dViewState *, const I3dVector);
void func_00221D18(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
                   int theAddress, const unsigned int *theAddresses,
                   const signed char *theIndices, unsigned int theCount,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    I3rItemEntry *entry;
    const I3rItemEntry *end;
    const I3dVector *ctxVec;
    unsigned long long addressTag;
    unsigned long long contextTag;
    I3dViewState *view;
    const unsigned long long zero = 0;

    addressTag = (unsigned long long)theAddress << 32;
    entry = func_0022A7D0(theItem);
    ctxVec = (const I3dVector *)&theContext->m_unk80;
    end = func_0022A7E0(theItem);
    contextTag = addressTag | 0x50000000ULL;
    view = theStage->m_unk834;

    do {
        I3dVector pos;
        union {
            float value;
            int bits;
        } key;
        register int bits PS2_REG("$15");
        register unsigned int sortKey PS2_REG("$5");
        register unsigned int mask PS2_REG("$14");
        unsigned long long *packet;
        const I3rRenderItemLink *link;
        unsigned long long linkTag;
        unsigned char mode;
        unsigned int *words;
        const unsigned int *indexedAddresses;
        unsigned int i;

        func_00236A08(pos, theContext->m_unk00, entry->m_itemData[3].m_bounds->m_unk30);
        key.value = func_00226C18(view, pos);
        bits = key.bits;
        sortKey = bits;
        mask = (bits >> 31) | 0x80000000U;
        packet = func_00223B88(thePacket, sortKey ^ mask, 0, theSize);
        packet[0] = contextTag;
        packet[1] = zero;
        packet += 2;
        link = entry->m_renderLink;
        linkTag = ((unsigned long long)link->m_unk04 << 32) | 0x50000000ULL;
        packet[1] = zero;
        packet[0] = linkTag;
        packet += 2;
        mode = link->m_unk09;
        words = (unsigned int *)func_0021B490(packet, 4, 0x10, 0, 0x01000101, 0x6C038000);
        words[0] = 0x190;
        words[1] = 0x3F4;
        words[2] = 0x3F2;
        func_00236980((float *)&words[4], *ctxVec);
        words[11] = mode;
        words[8] = 0;
        words[9] = 0;
        words[10] = 0;
        i = 0;
        words[14] = 0;
        words[12] = 0x60028003;
        words[15] = 0x14000001;
        words[13] = 0x15;
        packet = (unsigned long long *)(words + 16);
        indexedAddresses = (const unsigned int *)(__SIZE_TYPE__)link->m_unk00;
        if (theCount != 0) {
            const unsigned int *addr = theAddresses;

            do {
                int index = theIndices[i];

                ++i;
                if (index != -1) {
                    register unsigned long long tag PS2_REG("$15") = *addr;
                    register const unsigned int *indexedAddress PS2_REG("$14") =
                        (const unsigned int *)((__SIZE_TYPE__)index * sizeof(*indexedAddresses) +
                                              (__SIZE_TYPE__)indexedAddresses);
                    unsigned long long dmaTag;

                    tag <<= 32;
                    __builtin_memcpy(&packet[1], &zero, sizeof(zero));
                    tag |= 0x50000000ULL;
                    dmaTag = tag;
                    __builtin_memcpy(&packet[0], &dmaTag, sizeof(dmaTag));
                    packet += 2;
                    tag = *indexedAddress;
                    tag <<= 32;
                    __builtin_memcpy(&packet[1], &zero, sizeof(zero));
                    tag |= 0x50000000ULL;
                    dmaTag = tag;
                    __builtin_memcpy(&packet[0], &dmaTag, sizeof(dmaTag));
                    packet += 2;
                }
                ++addr;
            } while (i < theCount);
        }
        func_00223BE0(thePacket, packet);
    } while (++entry != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00221D18);
#endif

// NON_MATCHING: 130/164 differ, 10 relocs differ, 87 edits
#ifdef NON_MATCHING
extern float func_00226C18(const I3dViewState *view, const I3dVector pos);
void func_00221F50(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
                   int theAddress, const unsigned int *theAddresses,
                   const signed char *theIndices, unsigned int theCount,
                   const I3rRenderItemBounds *theBounds,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    I3dMatrix localMatrix ALIGNED(16);
    I3dVector pos ALIGNED(16);
    I3rItemEntry *entry;
    const I3rItemEntry *end;
    const I3dVector *ctxVec;
    I3dViewState *view;
    unsigned long long contextTag;

    entry = func_0022A7D0(theItem);
    end = func_0022A7E0(theItem);
    ctxVec = (const I3dVector *)&theContext->m_unk80;
    view = theStage->m_unk834;
    contextTag = ((unsigned long long)theAddress << 32) | 0x50000000ULL;

    do {
        const I3rRenderItemBounds *bounds = entry->m_itemData[3].m_bounds;
        int vis = 2;
        const float *posPtr;

        if (theBounds != bounds) {
            func_00236D30(localMatrix, (I3dVector *)theContext->m_unk00, (I3dVector *)bounds->m_unk00);
            vis = func_002268B0(view, localMatrix);
            if (vis == 0) {
                continue;
            }
            posPtr = localMatrix[3];
        } else {
            func_00236A08(pos, theContext->m_unk00, bounds->m_unk30);
            posPtr = pos;
        }

        {
            union {
                float value;
                int bits;
            } key;
            register int bits PS2_REG("$15");
            register unsigned int sortKey PS2_REG("$5");
            register unsigned int mask PS2_REG("$14");
            unsigned int visFlag;
            unsigned long long *packet;
            const I3rRenderItemLink *link;
            unsigned long long linkTag;
            unsigned char mode;
            unsigned int *words;
            const unsigned int *indexedAddresses;
            unsigned int i;

            key.value = func_00226C18(view, posPtr);
            bits = key.bits;
            sortKey = bits;
            mask = (bits >> 31) | 0x80000000U;
            visFlag = (vis == 2);
            visFlag <<= 15;
            packet = func_00223B88(thePacket, sortKey ^ mask, 0, theSize);
            packet[0] = contextTag;
            packet[1] = 0;
            packet += 2;
            link = entry->m_renderLink;
            linkTag = ((unsigned long long)link->m_unk04 << 32) | 0x50000000ULL;
            packet[1] = 0;
            packet[0] = linkTag;
            packet += 2;
            mode = link->m_unk09;
            words = (unsigned int *)func_0021B490(packet, 4, 0x10, 0, 0x01000101, 0x6C038000);
            words[0] = 0x190;
            words[1] = 0x3F4;
            words[2] = 0x3F2;
            func_00236980((float *)&words[4], *ctxVec);
            {
                register unsigned int gifTag PS2_REG("$14") = 0x60028003;
                register unsigned int mscCall PS2_REG("$13") = 0x14000001;

                words[9] = visFlag;
                words[11] = mode;
                words[8] = 0;
                words[12] = gifTag;
                words[15] = mscCall;
                words[13] = 0x15;
            }
            words[10] = 0;
            words[14] = 0;
            packet = (unsigned long long *)(words + 16);
            i = 0;
            indexedAddresses = (const unsigned int *)(__SIZE_TYPE__)link->m_unk00;
            if (theCount != 0) {
                const unsigned int *addr = theAddresses;

                do {
                    int index = theIndices[i];

                    ++i;
                    if (index != -1) {
                        register unsigned long long tag PS2_REG("$15") = *addr;
                        register const unsigned int *indexedAddress PS2_REG("$14") =
                            (const unsigned int *)((__SIZE_TYPE__)index * sizeof(*indexedAddresses) +
                                                  (__SIZE_TYPE__)indexedAddresses);

                        tag <<= 32;
                        packet[1] = 0;
                        tag |= 0x50000000ULL;
                        packet[0] = tag;
                        packet += 2;
                        tag = *indexedAddress;
                        tag <<= 32;
                        packet[1] = 0;
                        tag |= 0x50000000ULL;
                        packet[0] = tag;
                        packet += 2;
                    }
                    ++addr;
                } while (i < theCount);
            }
            func_00223BE0(thePacket, packet);
        }
    } while (++entry != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00221F50);
#endif

// NON_MATCHING: 2/221 differ: the load of theCount and the store of words[13] are swapped
#ifdef NON_MATCHING
extern void func_00225460(I3dDmaBuffer *, const I3dDmaBufferRef *);
extern unsigned int func_00225670(I3dDmaBuffer *, I3dDmaBuffer *, unsigned long long *, const I3rItemEntry *, const I3rItemEntry *, I3dMatrix *, unsigned int, unsigned int);
extern unsigned int func_00225AF0(I3dDmaBuffer *, I3dDmaBuffer *, unsigned long long *, const I3rItemEntry *, const I3rItemEntry *, void *, void *);
extern unsigned long long *func_002261B8(const I3dDmaBuffer *, unsigned long long *, unsigned int, unsigned char);
extern unsigned long long *func_00223A68(I3dPacketState *, unsigned int);
extern int func_00223AA8(I3dPacketState *, unsigned char *);
void func_002221E8(const I3rItemEntry *theItem, I3dPacketState *thePacket,
                   const I3rItemEntry *theEnd, unsigned int theAddress,
                   unsigned int *theIndices, unsigned int theLinkValue,
                   unsigned int theCount, unsigned char theFlag,
                   I3dDraw *theDraw, I3dRenderItemContext *theContext)
{
    struct { unsigned int m_unk00; unsigned int m_unk04; unsigned int m_unk08; int m_unk0C; int m_unk10; } entries[16];
    I3dDmaBuffer buf1;
    I3dDmaBuffer buf2;
    I3rItemEntry *entry;
    I3rItemEntry *end;
    I3dMatrix *ctxMat;
    unsigned int valA4;
    unsigned int valA0;
    int hasBlend;
    long long address;
    const I3dVector *ctxVec;
    const unsigned long long zero = 0;

    address = (int)theAddress;
    entry = func_0022A7D0((I3rItem *)theItem);
    end = func_0022A7E0((I3rItem *)theItem);
    
    {
        unsigned long long *packet = func_00223B88(thePacket, 0, 0, (unsigned int)theEnd);
        unsigned long long tag = (address << 32) | 0x50000000ULL;

        __builtin_memcpy(&packet[0], &tag, 8);
        __builtin_memcpy(&packet[1], &zero, 8);
        packet += 2; func_00223BE0(thePacket, packet);
    }
    valA4 = ((I3dGsWord *)(__SIZE_TYPE__)((I3dGsWord *)&theContext->m_unkA4)->m_word[0])->m_word[0]; valA0 = ((I3dGsWord *)(__SIZE_TYPE__)((I3dGsWord *)&theContext->m_unkA0)->m_word[0])->m_word[0]; hasBlend = ((I3dGsWord *)&theContext->m_unk250)->m_word[0] != 0; ctxMat = (I3dMatrix *)((I3dPointerWord *)&theContext->m_unk98)->m_pointer;

    do {
        typeof(entries[0]) *q = entries;
        unsigned int out = func_0021F320(theDraw);
        int remaining = end - entry;
        I3rItemEntry *batchEnd = entry + ((unsigned int)remaining < 17U ? remaining : 16);
        unsigned long long *ret;

        do {
            I3rItemData *data;
            const I3rItemEntry *start;
            const I3rRenderItemLink *link;
            

            func_00225460(&buf1, (const I3dDmaBufferRef *)entry->m_itemData[4].m_entries);
            func_00225460(&buf2, (const I3dDmaBufferRef *)entry->m_itemData[2].m_entries);
            if (hasBlend != 0) {
                data = &entry->m_itemData[5];
                
                out = func_00225AF0(&buf1, &buf2, (unsigned long long *)out, data->m_entries, data->m_entries + I3D_U24(data->m_unk4),
                                     theContext->m_unk248, theContext->m_unk24C);
            } else {
                data = &entry->m_itemData[5];
                
                out = func_00225670(&buf1, &buf2, (unsigned long long *)out, data->m_entries, data->m_entries + I3D_U24(data->m_unk4),
                                     ctxMat, valA4, valA0);
            }
            out = (out + 0xF) & ~0xF;
            q->m_unk00 = (out << 4) >> 4;
            ret = func_002261B8(&buf2, func_002261B8(&buf1, (unsigned long long *)out, 0x1DC, 0), 0x22C, 0);
            __builtin_memcpy(&ret[1], &zero, sizeof(zero));
            ret[0] = 0x60000000ULL;
            ret += 2; out = (unsigned int)ret;
            link = entry->m_renderLink;
            ++entry;
            q->m_unk08 = link->m_unk09;
            q->m_unk04 = link->m_unk00;
            q->m_unk10 = theFlag;
            ++q;
        } while (entry != batchEnd);
        ctxVec = (const I3dVector *)&theContext->m_unk80;

        func_0021F328(theDraw, (unsigned int)ret);
        {
            typeof(entries[0]) *iter = entries;
            unsigned long long *packet = func_00223A68(thePacket, 0);
            

            for (; iter != q; ++iter) {
                unsigned long long linkTag;
                unsigned int visFlag; unsigned int mode; unsigned int *words; unsigned int command;
                unsigned long long *cur;

                linkTag = ((unsigned long long)iter->m_unk00 << 32) | 0x50000000ULL;
                __builtin_memcpy(&packet[1], &zero, 8);
                __builtin_memcpy(&packet[0], &linkTag, 8);
                
                packet += 2;
                visFlag = iter->m_unk10 != 0; mode = iter->m_unk08;
                words = (unsigned int *)func_0021B490(packet, 4, 0x10, 0, 0x01000101, 0x6C038000);
                command = 0x190; __builtin_memcpy(&words[0], &command, 4);
                command = 0x3F4; __builtin_memcpy(&words[1], &command, 4);
                command = 0x3F2; __builtin_memcpy(&words[2], &command, 4);
                func_00236980((float *)&words[4], *ctxVec);
{ 
{ command = mode; __builtin_memcpy(&words[11], &command, 4); }
{ command = 0; __builtin_memcpy(&words[8], &command, 4); }
{ command = visFlag ? 0x8000 : 0; __builtin_memcpy(&words[9], &command, 4); }
{ command = 0; __builtin_memcpy(&words[10], &command, 4); }
{ command = 0x60028003; __builtin_memcpy(&words[12], &command, 4); }
words[13] = 0x15;
{ command = 0; __builtin_memcpy(&words[14], &command, 4); }
{ command = 0x14000001; __builtin_memcpy(&words[15], &command, 4); }

cur = (unsigned long long *)(words + 16); packet = cur;


packet = func_00221080(packet, (const signed char *)theLinkValue, theIndices, (const unsigned int *)iter->m_unk04, theCount); }
                
            } 
            func_00223AA8(thePacket, (unsigned char *)packet);
        }
    } while (entry != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002221E8);
#endif

// NON_MATCHING: 7/187 differ: the loads of the last two parameters come one place later
#ifdef NON_MATCHING
extern void func_00225460(I3dDmaBuffer *theBuffer, const I3dDmaBufferRef *theRef);
extern void func_00225FD8(I3dDmaBuffer *, I3dVector);
extern float func_00226C18(const I3dViewState *theViewState, const I3dVector thePos);
extern unsigned long long *func_002261B8(const I3dDmaBuffer *theBuffer, unsigned long long *thePacket, unsigned int theDestination, unsigned char theFlag);
void func_00222560(const I3rItemEntry *theItem, I3dPacketState *thePacket,
                   const I3rItemEntry *theEnd, unsigned int theAddress,
                   unsigned int *theIndices, unsigned int theLinkValue,
                   unsigned int theCount, unsigned char theFlag,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    struct { unsigned int m_unk00; unsigned int m_unk04; unsigned int m_unk08; float m_unk0C; int m_unk10; } entries[16];
    I3dDmaBuffer buf1;
    I3dDmaBuffer buf2;
    I3dVector localVec;
    I3dRenderItemContext *context;
    register I3dRenderItemContext *held PS2_REG("$13");
    I3rItemEntry *entry;
    I3rItemEntry *end;
    I3dMatrix *ctxMat;
    unsigned int valA4;
    unsigned int valA0;
    I3dDraw *draw;
    I3dViewState *view;
    unsigned long long address;
    const I3dVector *ctxVec;
    const unsigned long long zero = 0;

    held = theContext; theContext = 0; context = held; held = 0;
    address = (unsigned long long)(int)theAddress << 32;
    entry = func_0022A7D0((I3rItem *)theItem);
    end = func_0022A7E0((I3rItem *)theItem);
    valA4 = ((I3dGsWord *)(__SIZE_TYPE__)((I3dGsWord *)&context->m_unkA4)->m_word[0])->m_word[0]; valA0 = ((I3dGsWord *)(__SIZE_TYPE__)((I3dGsWord *)&context->m_unkA0)->m_word[0])->m_word[0]; ctxMat = (I3dMatrix *)((I3dPointerWord *)&context->m_unk98)->m_pointer; draw = (I3dDraw *)((I3dPointerWord *)&theStage->m_draw)->m_pointer; view = (I3dViewState *)((I3dPointerWord *)&theStage->m_unk834)->m_pointer;
    do {
        typeof(entries[0]) *q = entries;
        unsigned int out = (unsigned int)func_0021F320(draw);
        int remaining = end - entry;
        I3rItemEntry *batchEnd = entry + ((unsigned int)remaining < 17U ? remaining : 16);
        unsigned long long *ret;
        

        do {
            I3rItemData *data;
            const I3rItemEntry *start;
            const I3rRenderItemLink *link;
            

            func_00225460(&buf1, (const I3dDmaBufferRef *)entry->m_itemData[4].m_entries);
            func_00225460(&buf2, (const I3dDmaBufferRef *)entry->m_itemData[2].m_entries);
            data = &entry->m_itemData[5];
            start = data->m_entries;
            out = (unsigned int)func_00225670(&buf1, &buf2, (unsigned long long *)out, start,
                                 start + I3D_U24(data->m_unk4), ctxMat, valA4, valA0);
            func_00225FD8(&buf1, localVec);
            func_00236A08(localVec, (const float (*)[4])context->m_unk94, localVec);
            q->m_unk0C = func_00226C18(view, localVec);
            out = (unsigned int)(((unsigned int)out + 0xF) & ~0xF);
            q->m_unk00 = ((unsigned int)out << 4) >> 4;
            ret = func_002261B8(&buf2, func_002261B8(&buf1, (unsigned long long *)out, 0x1DC, 0), 0x22C, 0);
            __builtin_memcpy(&ret[1], &zero, sizeof(zero));
            { unsigned long long tag = 0x60000000ULL; __builtin_memcpy(&ret[0], &tag, 8); }
            ret += 2; out = (__typeof__(out))ret;
            link = entry->m_renderLink;
            ++entry;
            q->m_unk08 = link->m_unk09;
            q->m_unk04 = link->m_unk00;
            q->m_unk10 = theFlag;
            ++q;
        } while (entry != batchEnd);
ctxVec = (const I3dVector *)&context->m_unk80;

        func_0021F328(draw, (unsigned int)ret);
        {
            typeof(entries[0]) *iter;

            for (iter = entries; iter != q; ++iter) {
                float depth = iter->m_unk0C; int bits = *(int *)&depth;
                unsigned long long *packet;
                unsigned long long *cur;
                unsigned long long linkTag;
                unsigned long long addressTag;

                addressTag = (address | 0x50000000ULL);
                packet = func_00223B88(thePacket, bits ^ ((bits >> 31) | 0x80000000U), 0, (unsigned int)theEnd);
                __builtin_memcpy(&packet[0], &addressTag, 8);
                __builtin_memcpy(&packet[1], &zero, 8);
                cur = packet + 2; packet = cur;
                linkTag = ((unsigned long long)iter->m_unk00 << 32) | 0x50000000ULL;
                __builtin_memcpy(&packet[1], &zero, 8);
                __builtin_memcpy(&packet[0], &linkTag, 8);
                packet = func_00220FB0(packet + 2, *ctxVec, iter->m_unk10 != 0, iter->m_unk08);
                packet = func_00221080(packet, (const signed char *)theLinkValue,
                                       theIndices, (const unsigned int *)iter->m_unk04,
                                       theCount);
                func_00223BE0(thePacket, packet);
                
            } 
        }
    } while (entry != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00222560);
#endif

void func_00222850(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
                   int theAddress, const unsigned int *theAddresses,
                   const signed char *theIndices, unsigned int theCount,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    I3dMatrix localMatrix ALIGNED(16);
    I3rItemEntry *entry;
    const I3rItemEntry *end;
    const I3dVector *ctxVec;
    const I3dVector *ctxMat;
    unsigned long long *packet;
    I3dViewState *view;
    const unsigned long long zero = 0;

    ctxVec = (const I3dVector *)&theContext->m_unk80;
    entry = func_0022A7D0(theItem);
    ctxMat = (const I3dVector *)&theContext->m_unk40;
    end = func_0022A7E0(theItem);
    packet = func_00223B88(thePacket, 0, 0, theSize);
    view = theStage->m_unk834;

    do {
        int vis;

        func_00236D30(localMatrix, (I3dVector *)ctxMat, (I3dVector *)entry->m_itemData[3].m_bounds->m_unk00);
        vis = func_002268B0(view, localMatrix);
        if (vis != 0) {
            unsigned int visFlag;
            const I3rRenderItemLink *link;
            unsigned long long linkTag;
            unsigned char mode;
            unsigned int *words;
            unsigned int command;
            unsigned long long *cur;
            const unsigned int *indexedAddresses;
            unsigned int i;

            if (theAddress != 0) {
                unsigned long long addressTag = (unsigned long long)theAddress << 32;

                theAddress = 0;
                packet[1] = zero;
                packet[0] = addressTag | 0x50000000ULL;
                packet += 2;
            }
            visFlag = (vis == 2);
            link = entry->m_renderLink;
            linkTag = ((unsigned long long)link->m_unk04 << 32) | 0x50000000ULL;
            __builtin_memcpy(&packet[1], &zero, sizeof(zero));
            packet[0] = linkTag;
            mode = link->m_unk09;
            packet += 2;
            visFlag <<= 15;
            words = (unsigned int *)func_0021B490(packet, 4, 0x10, 0, 0x01000101, 0x6C038000);
            command = 0x190;
            __builtin_memcpy(&words[0], &command, sizeof(command));
            command = 0x3F4;
            __builtin_memcpy(&words[1], &command, sizeof(command));
            command = 0x3F2;
            __builtin_memcpy(&words[2], &command, sizeof(command));
            func_00236980((float *)&words[4], *ctxVec);
            {
                register unsigned int gifTag PS2_REG("$14") = 0x60028003;
                register unsigned int mscCall PS2_REG("$13") = 0x14000001;

                words[9] = visFlag;
                words[11] = mode;
                words[8] = 0;
                words[12] = gifTag;
                words[15] = mscCall;
                words[13] = 0x15;
            }
            words[10] = 0;
            words[14] = 0;
            cur = (unsigned long long *)(words + 16);
            i = 0;
            indexedAddresses = (const unsigned int *)(__SIZE_TYPE__)link->m_unk00;
            if (theCount != 0) {
                const unsigned int *addr = theAddresses;

                do {
                    int index = theIndices[i];

                    ++i;
                    if (index != -1) {
                        register unsigned long long tag PS2_REG("$15") = *addr;
                        register const unsigned int *indexedAddress PS2_REG("$14") =
                            (const unsigned int *)((__SIZE_TYPE__)index * sizeof(*indexedAddresses) +
                                                  (__SIZE_TYPE__)indexedAddresses);
                        unsigned long long dmaTag;

                        tag <<= 32;
                        __builtin_memcpy(&cur[1], &zero, sizeof(zero));
                        tag |= 0x50000000ULL;
                        dmaTag = tag;
                        __builtin_memcpy(&cur[0], &dmaTag, sizeof(dmaTag));
                        cur += 2;
                        tag = *indexedAddress;
                        tag <<= 32;
                        __builtin_memcpy(&cur[1], &zero, sizeof(zero));
                        tag |= 0x50000000ULL;
                        dmaTag = tag;
                        __builtin_memcpy(&cur[0], &dmaTag, sizeof(dmaTag));
                        cur += 2;
                    }
                    ++addr;
                } while (i < theCount);
            }
            packet = cur;
        }
    } while (++entry != end);
    func_00223BE0(thePacket, packet);
}

extern float func_00226C18(const I3dViewState *theView, const I3dVector thePos);
// The visible parts of a model with its own depth each: one packet per part in
// the sorted list, which calls the textures (theAddress), the part's data and
// the chosen vertex buffers with DMA tags.
void func_00222AA0(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
                   int theAddress, const unsigned int *theAddresses,
                   const signed char *theIndices, unsigned int theCount,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    I3rItemEntry *entry;
    const I3rItemEntry *end;
    const I3dVector *ctxVec;
    const I3dVector *ctxMat;
    register I3rItem *item PS2_REG("$16");
    long long address;
    I3dViewState *view;
    const unsigned long long zero = 0;

    address = theAddress;
    item = theItem;
    theItem = 0;
    {
        I3rItem *first = item;

        entry = func_0022A7D0(first);
        theItem = first;
    }
    ctxVec = (const I3dVector *)&theContext->m_unk80;
    ctxMat = (const I3dVector *)&theContext->m_unk40;
    end = func_0022A7E0(theItem);
    __builtin_memcpy(&view, &theStage->m_unk834, sizeof(view));

    do {
        I3dVector pos;
        float depth;
        int bits;
        unsigned long long *packet;
        const I3rRenderItemLink *link;
        unsigned long long linkTag;
        unsigned long long addressTag;
        unsigned char mode;
        unsigned int *words;
        unsigned long long *cur;
        unsigned int command;
        const unsigned int *indexedAddresses;
        unsigned int i;

        func_00236A08(pos, ctxMat, entry->m_itemData[3].m_bounds->m_unk30);
        depth = func_00226C18(view, pos);
        bits = *(int *)&depth;
        addressTag = (address << 32) | 0x50000000LL;
        packet = func_00223B88(thePacket, bits ^ ((bits >> 31) | 0x80000000U), 0, theSize);
        __builtin_memcpy(&packet[0], &addressTag, sizeof(addressTag));
        __builtin_memcpy(&packet[1], &zero, sizeof(zero));
        packet += 2;
        link = entry->m_renderLink;
        linkTag = ((unsigned long long)link->m_unk04 << 32) | 0x50000000ULL;
        __builtin_memcpy(&packet[1], &zero, sizeof(zero));
        packet[0] = linkTag;
        mode = link->m_unk09;
        packet += 2;
        words = (unsigned int *)func_0021B490(packet, 4, 0x10, 0, 0x01000101, 0x6C038000);
        command = 0x190;
        __builtin_memcpy(&words[0], &command, sizeof(command));
        command = 0x3F4;
        __builtin_memcpy(&words[1], &command, sizeof(command));
        command = 0x3F2;
        __builtin_memcpy(&words[2], &command, sizeof(command));
        func_00236980((float *)&words[4], *ctxVec);
        words[11] = mode;
        words[8] = 0;
        words[9] = 0;
        words[10] = 0;
        words[14] = 0;
        words[12] = 0x60028003;
        words[15] = 0x14000001;
        words[13] = 0x15;
        cur = (unsigned long long *)(words + 16);
        i = 0;
        indexedAddresses = (const unsigned int *)(__SIZE_TYPE__)link->m_unk00;
        if (theCount != 0) {
            const unsigned int *addr = theAddresses;

            do {
                int index = theIndices[i];

                ++i;
                if (index != -1) {
                    register unsigned long long tag PS2_REG("$15") = *addr;
                    register const unsigned int *indexedAddress PS2_REG("$14") =
                        (const unsigned int *)((__SIZE_TYPE__)index * sizeof(*indexedAddresses) +
                                              (__SIZE_TYPE__)indexedAddresses);
                    unsigned long long dmaTag;

                    tag <<= 32;
                    __builtin_memcpy(&cur[1], &zero, sizeof(zero));
                    tag |= 0x50000000ULL;
                    dmaTag = tag;
                    __builtin_memcpy(&cur[0], &dmaTag, sizeof(dmaTag));
                    cur += 2;
                    tag = *indexedAddress;
                    tag <<= 32;
                    __builtin_memcpy(&cur[1], &zero, sizeof(zero));
                    tag |= 0x50000000ULL;
                    dmaTag = tag;
                    __builtin_memcpy(&cur[0], &dmaTag, sizeof(dmaTag));
                    cur += 2;
                }
                ++addr;
            } while (i < theCount);
        }
        packet = cur;
        func_00223BE0(thePacket, packet);
    } while (++entry != end);
}

void func_00222CE0(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
                   int theAddress, const unsigned int *theAddresses,
                   const signed char *theIndices, unsigned int theCount,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    I3dMatrix localMatrix ALIGNED(16);
    I3rItemEntry *entry;
    const I3rItemEntry *end;
    const I3dVector *ctxVec;
    const I3dVector *ctxMat;
    register I3rItem *item PS2_REG("$16");
    long long address;
    I3dViewState *view;
    const unsigned long long zero = 0;

    address = theAddress;
    item = theItem;
    theItem = 0;
    {
        I3rItem *first = item;

        entry = func_0022A7D0(first);
        theItem = first;
    }
    ctxVec = (const I3dVector *)&theContext->m_unk80;
    ctxMat = (const I3dVector *)&theContext->m_unk40;
    end = func_0022A7E0(theItem);
    __builtin_memcpy(&view, &theStage->m_unk834, sizeof(view));

    while (1) {
        int vis;
        unsigned int visFlag;
        float depth;
        int bits;
        unsigned long long *packet;
        const I3rRenderItemLink *link;
        unsigned long long linkTag;
        unsigned long long addressTag;
        unsigned char mode;
        unsigned int *words;
        unsigned long long *cur;
        unsigned int command;
        const unsigned int *indexedAddresses;
        unsigned int i;

        func_00236D30(localMatrix, (I3dVector *)ctxMat, (I3dVector *)entry->m_itemData[3].m_bounds->m_unk00);
        vis = func_002268B0(view, localMatrix);
        if (vis == 0) {
            if (++entry == end) {
                return;
            }
            continue;
        }
        depth = func_00226C18(view, localMatrix[3]);
        bits = *(int *)&depth;
        visFlag = (vis == 2);
        visFlag <<= 15;
        addressTag = (address << 32) | 0x50000000LL;
        packet = func_00223B88(thePacket, bits ^ ((bits >> 31) | 0x80000000U), 0, theSize);
        __builtin_memcpy(&packet[0], &addressTag, sizeof(addressTag));
        __builtin_memcpy(&packet[1], &zero, sizeof(zero));
        packet += 2;
        link = entry->m_renderLink;
        linkTag = ((unsigned long long)link->m_unk04 << 32) | 0x50000000ULL;
        __builtin_memcpy(&packet[1], &zero, sizeof(zero));
        packet[0] = linkTag;
        mode = link->m_unk09;
        packet += 2;
        words = (unsigned int *)func_0021B490(packet, 4, 0x10, 0, 0x01000101, 0x6C038000);
        command = 0x190;
        __builtin_memcpy(&words[0], &command, sizeof(command));
        command = 0x3F4;
        __builtin_memcpy(&words[1], &command, sizeof(command));
        command = 0x3F2;
        __builtin_memcpy(&words[2], &command, sizeof(command));
        func_00236980((float *)&words[4], *ctxVec);
        {
            register unsigned int gifTag PS2_REG("$14") = 0x60028003;
            register unsigned int mscCall PS2_REG("$13") = 0x14000001;

            words[9] = visFlag;
            words[11] = mode;
            words[8] = 0;
            words[12] = gifTag;
            words[15] = mscCall;
            words[13] = 0x15;
        }
        words[10] = 0;
        words[14] = 0;
        cur = (unsigned long long *)(words + 16);
        i = 0;
        indexedAddresses = (const unsigned int *)(__SIZE_TYPE__)link->m_unk00;
        if (theCount != 0) {
            const unsigned int *addr = theAddresses;

            do {
                int index = theIndices[i];

                ++i;
                if (index != -1) {
                    register unsigned long long tag PS2_REG("$15") = *addr;
                    register const unsigned int *indexedAddress PS2_REG("$14") =
                        (const unsigned int *)((__SIZE_TYPE__)index * sizeof(*indexedAddresses) +
                                              (__SIZE_TYPE__)indexedAddresses);
                    unsigned long long dmaTag;

                    tag <<= 32;
                    __builtin_memcpy(&cur[1], &zero, sizeof(zero));
                    tag |= 0x50000000ULL;
                    dmaTag = tag;
                    __builtin_memcpy(&cur[0], &dmaTag, sizeof(dmaTag));
                    cur += 2;
                    tag = *indexedAddress;
                    tag <<= 32;
                    __builtin_memcpy(&cur[1], &zero, sizeof(zero));
                    tag |= 0x50000000ULL;
                    dmaTag = tag;
                    __builtin_memcpy(&cur[0], &dmaTag, sizeof(dmaTag));
                    cur += 2;
                }
                ++addr;
            } while (i < theCount);
        }
        packet = cur;
        func_00223BE0(thePacket, packet);
        if (++entry == end) {
            return;
        }
    }
}

unsigned long long *func_00222F50(unsigned long long *thePacket, const I3dRenderStage *theStage)
{
    unsigned long long *next = func_0021B5A0(thePacket, theStage);
    next = func_0021B5D0(next, theStage);
    return func_0021B600(next, 2);
}

int func_00222F88(I3dRenderStage *theStage, const I3dVector theStart,
                  const I3dVector theEnd, const I3dVector theColor)
{
    unsigned long long *packet;
    I3dVector points[2] ALIGNED(16);

    func_00223228(theStage, func_00223270(theStage));
    packet = (unsigned long long *)(__SIZE_TYPE__)func_00223340(theStage, 0);
    packet = func_00222F50(packet, theStage);
    func_00236980(points[0], theStart);
    func_00236980(points[1], theEnd);
    packet = func_0021E1D8(packet, theStage, func_00237168(), 2, theColor,
                            (const I3dVector *)points, 0);
    func_00223360(theStage, packet);
    return 0;
}

int func_00223050(I3dRenderStage *theStage, const I3dMatrix theMatrix,
                  const I3dVector theVector, float theRadius)
{
    unsigned long long *packet;

    func_00223228(theStage, func_00223270(theStage));
    packet = (unsigned long long *)(__SIZE_TYPE__)func_00223340(theStage, 0);
    packet = func_00222F50(packet, theStage);
    packet = func_0021E6F8(packet, theStage, theMatrix, theVector, theRadius);
    func_00223360(theStage, packet);
    return 0;
}

int func_002230E8(I3dRenderStage *theStage, const I3dMatrix theMatrix,
                  const I3dVector theCenter, const I3dVector theHalfExtents, const I3dVector theColor)
{
    unsigned long long *packet;

    func_00223228(theStage, func_00223270(theStage));
    packet = (unsigned long long *)(__SIZE_TYPE__)func_00223340(theStage, 0);
    packet = func_00222F50(packet, theStage);
    packet = func_0021E8F8(packet, theStage, theMatrix, theCenter, theHalfExtents, theColor);
    func_00223360(theStage, packet);
    return 0;
}

int func_00223190(I3dRenderStage *theStage, const I3dMatrix theLocalMatrix,
                  const I3dMatrix theWorldMatrix, const I3dVector theColor)
{
    unsigned long long *packet;

    func_00223228(theStage, func_00223270(theStage));
    packet = (unsigned long long *)(__SIZE_TYPE__)func_00223340(theStage, 0);
    packet = func_00222F50(packet, theStage);
    packet = func_0021E9F8(packet, theStage, theLocalMatrix, theWorldMatrix, theColor);
    func_00223360(theStage, packet);
    return 0;
}

int func_00223228(I3dRenderStage *theStage, I3dRenderNode *theNode)
{
    theStage->m_unk828 = theNode;
    __builtin_memcpy(&theStage->m_unk818, &theNode->m_unk0C, sizeof(theStage->m_unk818));
    return 0;
}

int func_00223240(I3dRenderStage *theStage, I3dLightState *theLight)
{
    theStage->m_unk82C = theLight;
    return 0;
}

int func_00223250(I3dRenderStage *theStage, I3dFogState *theFog)
{
    theStage->m_unk830 = theFog;
    return 0;
}

int func_00223260(I3dRenderStage *theStage, I3dViewState *theView)
{
    theStage->m_unk834 = theView;
    return 0;
}

I3dRenderNode *func_00223270(I3dRenderStage *theStage)
{
    return theStage->m_unk824;
}

I3dRenderNode *func_00223278(I3dRenderStage *theStage)
{
    return theStage->m_unk828;
}

I3dLightState *func_00223280(I3dRenderStage *theStage)
{
    return theStage->m_unk82C;
}

// The stage's fog as a number, 0 for none: its caller compares 64 bits.
unsigned long long func_00223288(I3dRenderStage *theStage)
{
    return (__PTRDIFF_TYPE__)theStage->m_unk830;
}

I3dViewState *func_00223290(I3dRenderStage *theStage)
{
    return theStage->m_unk834;
}

unsigned int func_00223298(I3dRenderStage *theStage, float theDepth)
{
    union {
        float value;
        int bits;
    } key;
    register int bits PS2_REG("$14");
    register unsigned int sortKey PS2_REG("$5");
    unsigned int mask;

    key.value = theDepth;
    bits = key.bits;
    sortKey = bits;
    mask = (bits >> 31) | 0x80000000U;
    return func_00223C10(theStage->m_unk818, sortKey ^ mask, 0);
}

unsigned int func_002232D0(I3dRenderStage *theStage, unsigned int theSortKey)
{
    return func_00223C10(theStage->m_unk818, theSortKey, 0);
}

int func_002232F0(I3dRenderStage *theStage, void *thePacketEnd)
{
    return func_00223C78(theStage->m_unk818, thePacketEnd);
}

unsigned int func_00223308(I3dRenderStage *theStage, float theDepth)
{
    union {
        float value;
        int bits;
    } key;
    register int bits PS2_REG("$14");
    register unsigned int sortKey PS2_REG("$5");
    unsigned int mask;

    key.value = theDepth;
    bits = key.bits;
    sortKey = bits;
    mask = (bits >> 31) | 0x80000000U;
    return func_00223CC0(theStage->m_unk818, sortKey ^ mask, 0);
}

unsigned int func_00223340(I3dRenderStage *theStage, unsigned int theSortKey)
{
    return func_00223CC0(theStage->m_unk818, theSortKey, 0);
}

int func_00223360(I3dRenderStage *theStage, void *thePacketEnd)
{
    return func_00223D18(theStage->m_unk818, thePacketEnd);
}

unsigned int func_00223378(I3dRenderStage *theStage)
{
    return func_00223C10(theStage->m_unk81C, 0, 0);
}

int func_00223398(I3dRenderStage *theStage, void *thePacketEnd)
{
    return func_00223C78(theStage->m_unk81C, thePacketEnd);
}

unsigned int func_002233B0(I3dRenderStage *theStage)
{
    return func_00223CC0(theStage->m_unk81C, 0, 0);
}

int func_002233D0(I3dRenderStage *theStage, void *thePacketEnd)
{
    return func_00223D18(theStage->m_unk81C, thePacketEnd);
}

unsigned int func_002233E8(I3dRenderStage *theStage)
{
    return func_00223C10(theStage->m_unk81C, 2, 0);
}

int func_00223408(I3dRenderStage *theStage, void *thePacketEnd)
{
    return func_00223C78(theStage->m_unk81C, thePacketEnd);
}

unsigned int func_00223420(I3dRenderStage *theStage)
{
    return func_00223CC0(theStage->m_unk81C, 2, 0);
}

int func_00223440(I3dRenderStage *theStage, void *thePacketEnd)
{
    return func_00223D18(theStage->m_unk81C, thePacketEnd);
}

int func_00223458(I3dRenderStage *theStage, int theIndex, unsigned long long theValue)
{
    theStage->m_unk838[theIndex].m_unk0 = theValue;
    return 0;
}

int func_00223470(I3dRenderStage *theStage, int theIndex, unsigned long long theValue)
{
    theStage->m_unk838[theIndex].m_unk8 = theValue;
    return 0;
}

unsigned long long func_00223488(const I3dRenderStage *theStage, int theIndex)
{
    return theStage->m_unk838[theIndex].m_unk0;
}

unsigned long long func_00223498(const I3dRenderStage *theStage, int theIndex)
{
    return theStage->m_unk838[theIndex].m_unk8;
}

I3dRenderNode *func_002234A8(I3dRenderStage *theStage, const I3rItem *theItem,
                              const I3rRenderItemAdjustment *theAdjustment)
{
    I3dRenderNodeParams params;
    unsigned int indices[16] ALIGNED(16);
    unsigned int count = 0;
    const I3rItemData *list = theItem->m_data;
    unsigned int size = I3D_U24(list->m_unk4);
    const I3rRenderItemInfo *info = theItem->m_info;

    if (size != 0) {
        const I3rItemEntry *entry = list->m_entries;
        const I3rItemEntry *end = entry + size;
        do {
            const I3rRenderItemEntryData *data = entry->m_renderData;
            unsigned int index = data->m_unk1C;
            ++entry;
            if (index != (unsigned int)-1) {
                indices[count++] = index;
            }
        } while (entry != end);
    }

    float base = info->m_unk00;
    const unsigned int *indexList = indices;
    __builtin_memcpy(&params.m_unk04, &indexList, sizeof(indexList));
    __builtin_memcpy(&params.m_unk08, &count, sizeof(count));
    params.m_unk00 = base;
    params.m_unk0C = info->m_unk0A;
    params.m_unk10 = info->m_unk0B;
    params.m_unk14 = info->m_unk04;
    if (theAdjustment != 0) {
        params.m_unk00 = base + theAdjustment->m_unk20;
    }
    return func_00223558(theStage, &params);
}

static __inline__ int sameKeys(const I3dRenderNode *theNode, const float *theDepth,
                                const unsigned int *theKeys, unsigned int theCount,
                                unsigned int theArg0C, unsigned int theArg10, unsigned int theArg14)
{
    const unsigned int *keys;
    unsigned int i;

    if (theNode->m_unk20 != *theDepth || theNode->m_unk28 != theCount || theNode->m_unk2C != theArg0C
        || theNode->m_unk30 != theArg10 || theNode->m_unk34 != theArg14) {
        return 0;
    }
    keys = theNode->m_unk24;
    for (i = 0; i < theCount; i++) {
        if (keys[i] != theKeys[i]) {
            return 0;
        }
    }
    return 1;
}

// Finds the stage's node for theParams (a hash table, most recent first) or
// makes one, and queues it with its depth as the sort key.
I3dRenderNode *func_00223558(I3dRenderStage *theStage, const I3dRenderNodeParams *theParams)
{
    unsigned int count = theParams->m_unk08;
    unsigned int depth = *(const unsigned int *)&theParams->m_unk00;
    unsigned int arg10 = theParams->m_unk10;
    unsigned int arg0C = theParams->m_unk0C;
    unsigned int arg14 = theParams->m_unk14;
    const unsigned int *keys = theParams->m_unk04;
    unsigned int hash = depth + arg0C + (arg10 + count) + arg14;
    unsigned int index;
    unsigned int i;
    I3dRenderNode *first;
    I3dRenderNode *node;
    I3dRenderNode *result;
    volatile I3dRenderStage *stage = theStage;
    volatile I3dPacketCommand *command;
    int key;

    for (i = 0; i < count; i++) {
        hash += keys[i];
    }
    hash += hash >> 16;
    hash += hash >> 8;
    index = hash & 0xFF;
    first = theStage->m_nodes[index];
    if (first) {
        node = first;
        do {
            if (hash == node->m_unk0
                && (unsigned char)sameKeys(node, &theParams->m_unk00, keys, count, arg0C, arg10, arg14)) {
                if (node != first) {
                    func_0021B238(node, first);
                    theStage->m_nodes[index] = node;
                }
                result = node;
                return result;
            }
            node = node->m_next;
        } while (node != first);
    }

    node = (I3dRenderNode *)func_0021F280(theStage->m_draw, 4);
    func_0021B320(node, theStage, theParams, hash);
    if (first) {
        func_0021B220(node, first);
    }
    theStage->m_nodes[index] = node;

    command = (I3dPacketCommand *)func_0021F280(theStage->m_draw, 1);
    result = node;
    key = *(const int *)&theParams->m_unk00;
    /* the list is volatile, as in appendCommand() */
    stage->m_tail->m_next = (I3dPacketCommand *)command;
    command->m_unk08 = (unsigned int)(__SIZE_TYPE__)node;
    stage->m_tail = (I3dPacketCommand *)command;
    command->m_sortKey = key ^ ((key >> 31) | 0x80000000);
    theStage->m_unk10++;
    return result;
}

// A new stage inside theStage, drawn at theDepth.
I3dRenderStage *func_00223768(I3dRenderStage *theStage, float theDepth)
{
    union {
        float f;
        int i;
    } key;
    I3dRenderStage *stage;
    register int bits PS2_REG("$18");
    register unsigned int signBit PS2_REG("$15");
    unsigned int mask;

    key.f = theDepth;
    if (theStage->m_unk820 == 0) {
        theStage->m_unk820 = func_0021F850(theStage->m_draw, 1, 1, 0);
        func_00224878(theStage->m_unk81C, 3, theStage->m_unk820);
    }
    stage = (I3dRenderStage *)func_0021F280(theStage->m_draw, 0xE6);
    func_00223878(stage, theStage->m_draw);
    bits = key.i;
    signBit = 0x80000000U;
    mask = (bits >> 31) | signBit;
    func_00224878(theStage->m_unk820, bits ^ mask, stage->m_unk81C);
    return stage;
}

// NON_MATCHING: 13/28 differ, 12 edits
#ifdef NON_MATCHING
int func_00223808(I3dRenderStage *theStage, float theDepth)
{
    union {
        float value;
        int bits;
    } depth;
    register I3dRenderStage *stage PS2_REG("$16") = theStage;
    register int bits PS2_REG("$17");
    I3dPacketCommand *command;
    I3dPacketCommand *currentTail;
    const unsigned int zero = 0;
    register I3dPacketCommand *tail PS2_REG("$11");
    register unsigned int mask PS2_REG("$14");
    unsigned int sortKey;
    unsigned int count;

    depth.value = theDepth;
    bits = depth.bits;
    command = (I3dPacketCommand *)func_0021F280(stage->m_draw, 1);
    mask = bits >> 31;
    mask |= 0x80000000U;
    __builtin_memcpy(&currentTail, &stage->m_tail, sizeof(currentTail));
    tail = currentTail;
    __builtin_memcpy(&command->m_unk08, &zero, sizeof(zero));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    sortKey = bits ^ mask;
    __builtin_memcpy(&command->m_sortKey, &sortKey, sizeof(sortKey));
    __builtin_memcpy(&stage->m_tail, &command, sizeof(command));
    __builtin_memcpy(&count, &stage->m_unk10, sizeof(count));
    stage->m_unk10 = count + 1;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00223808);
#endif

int func_00223878(I3dRenderStage *theStage, I3dDraw *theDraw)
{
    I3dRenderNodeParams params;
    I3dPacketState *packets = func_0021F850(theDraw, 1, 1, 0);
    I3dRenderNode *node;
    unsigned int index;

    func_002239B8((I3dPacketState *)theStage);
    theStage->m_unk10 = 0;
    for (index = 0; index < 256; ++index) {
        theStage->m_nodes[index] = 0;
    }
    for (index = 0; index < 256; ++index) {
        theStage->m_unk414[index] = 0;
    }
    theStage->m_draw = theDraw;
    theStage->m_unk81C = packets;
    theStage->m_unk820 = 0;
    theStage->m_unk828 = 0;
    theStage->m_unk82C = 0;
    theStage->m_unk830 = 0;
    theStage->m_unk834 = 0;
    for (index = 0; index < 0x62; ++index) {
        theStage->m_unk838[index].m_unk0 = 0;
        theStage->m_unk838[index].m_unk8 = 0;
    }

    func_00224AD8(packets, 1, func_0021F4D8, theStage, 0);
    func_0021B300(&params);
    params.m_unk00 = 0.0f;
    params.m_unk04 = 0;
    params.m_unk08 = 0;
    params.m_unk0C = 0;
    params.m_unk10 = 0;
    params.m_unk14 = 0;
    node = func_00223558(theStage, &params);
    __builtin_memcpy(&theStage->m_unk824, &node, sizeof(node));
    theStage->m_unk828 = theStage->m_unk824;
    __builtin_memcpy(&theStage->m_unk818, &theStage->m_unk828->m_unk0C, sizeof(theStage->m_unk818));
    return 0;
}

void func_002239B8(I3dPacketState *theState)
{
    theState->m_unk00 = 0;
    theState->m_unk04 = 0;
    theState->m_unk08 = 0;
    theState->m_tail = (I3dPacketCommand *)theState;
}

/* Makes a command the last of the state's list and counts it. The game stores
   the tail before it loads the count in all twelve functions that queue a
   command, which this compiler only does for volatile accesses. */
static __inline__ void appendCommand(volatile I3dPacketState *theState, I3dPacketCommand *theCommand)
{
    theState->m_tail = theCommand;
    ++theState->m_unk24;
}

// NON_MATCHING: 4/20 differ, 4 edits
#ifdef NON_MATCHING
unsigned long long *func_002239D0(I3dPacketState *theState, unsigned int theSortKey)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_unk10;
    register unsigned char *end PS2_REG("$14") = draw->m_unkF8;
    unsigned char *newEnd;
    I3dPacketEntry *entry;
    I3dPacketCommand *command;
    register I3dPacketCommand *tail PS2_REG("$13");
    register unsigned int address PS2_REG("$2");
    unsigned int mask;
    register unsigned int aligned PS2_REG("$2");
    unsigned int start;

    end -= sizeof(*entry);
    newEnd = end;
    entry = (I3dPacketEntry *)end;
    command = (I3dPacketCommand *)entry;
    __builtin_memcpy(&draw->m_unkF8, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_unk20, &entry, sizeof(entry));
    tail = theState->m_tail;
    address = draw->m_unkF4;
    mask = ~0x7FU;
    address += 0x7F;
    entry->m_sortKey = theSortKey;
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    __builtin_memcpy(&theState->m_tail, &command, sizeof(command));
    aligned = address & mask;
    aligned <<= 4;
    start = aligned >> 4;
    __builtin_memcpy(&entry->m_unk08, &start, sizeof(start));
    ++theState->m_unk24;
    return (unsigned long long *)(__SIZE_TYPE__)start;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002239D0);
#endif

int func_00223A20(I3dPacketState *theState, unsigned char *thePacketEnd)
{
    I3dPacketEntry *entry = theState->m_unk20;
    unsigned int end = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    unsigned int aligned = (end + 0x8F) & ~0x7Fu;
    register unsigned int segment PS2_REG("$14") = I3D_UNCACHED;
    unsigned int address = ((aligned << 4) >> 4) | segment;
    register I3dDraw *buffer PS2_REG("$14");

    theState->m_unk28 += end - entry->m_unk08;
    __builtin_memcpy(&entry->m_unk0C, &end, sizeof(end));
    buffer = theState->m_unk10;
    buffer->m_unkF4 = address;
    return 0;
}

unsigned long long *func_00223A68(I3dPacketState *theState, unsigned int theSortKey)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_unk10;
    register unsigned char *end PS2_REG("$14") = draw->m_unkF8;
    unsigned char *newEnd;
    I3dPacketEntry *entry;
    I3dPacketCommand *command;
    register I3dPacketCommand *tail PS2_REG("$12");
    unsigned int start;

    end -= sizeof(*entry);
    newEnd = end;
    entry = (I3dPacketEntry *)end;
    command = (I3dPacketCommand *)entry;
    __builtin_memcpy(&draw->m_unkF8, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_unk20, &entry, sizeof(entry));
    tail = theState->m_tail;
    start = draw->m_unkF4;
    __builtin_memcpy(&entry->m_sortKey, &theSortKey, sizeof(theSortKey));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    __builtin_memcpy(&entry->m_unk08, &start, sizeof(start));
    appendCommand(theState, command);
    return (unsigned long long *)(__SIZE_TYPE__)start;
}

int func_00223AA8(I3dPacketState *theState, unsigned char *thePacketEnd)
{
    volatile I3dPacketState *state = theState;
    volatile I3dPacketEntry *entry = state->m_unk20;
    I3dDraw *draw;
    unsigned int used = state->m_unk28;

    used += (unsigned int)(__SIZE_TYPE__)thePacketEnd - entry->m_unk08;
    state->m_unk28 = used;
    entry->m_unk0C = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    draw = state->m_unk10;
    thePacketEnd += 0x10;
    draw->m_unkF4 = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    return 0;
}

unsigned int func_00223AD8(I3dPacketState *theState, unsigned int theSortKey,
                                  unsigned int theSlot, unsigned int theTag)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_unk10;
    register unsigned char *end PS2_REG("$14") = draw->m_unkF8;
    unsigned char *newEnd;
    I3dPacketDmaPair *entry;
    I3dPacketEntry *lastEntry;
    I3dPacketCommand *command;
    register int (*callback)(I3dPacketContext *, I3dPacketCommand *) PS2_REG("$15");
    const void *dmaAddress;
    const unsigned int empty = 0;
    I3dPacketCommand *tail;
    unsigned int mask;
    register unsigned int address PS2_REG("$2");

    end -= sizeof(*entry);
    newEnd = end;
    entry = (I3dPacketDmaPair *)end;
    lastEntry = (I3dPacketEntry *)entry;
    __builtin_memcpy(&draw->m_unkF8, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_unk20, &lastEntry, sizeof(lastEntry));
    address = draw->m_unkF4;
    address += 0x7F;
    __builtin_memcpy(&entry->m_unk10, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&entry->m_unk14, &theTag, sizeof(theTag));
    callback = func_002244F0;
    mask = ~0x7FU;
    command = &entry->m_command;
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    address &= mask;
    command->m_callback = callback;
    address <<= 4;
    address >>= 4;
    dmaAddress = (const void *)(__SIZE_TYPE__)address;
    __builtin_memcpy(&entry->m_unk18, &dmaAddress, sizeof(dmaAddress));
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    tail = theState->m_tail;
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
    return address;
}

int func_00223B40(I3dPacketState *theState, unsigned char *thePacketEnd)
{
    I3dPacketExtendedEntry *entry = (I3dPacketExtendedEntry *)theState->m_unk20;
    unsigned int end = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    unsigned int aligned = (end + 0x8F) & ~0x7Fu;
    register unsigned int segment PS2_REG("$14") = I3D_UNCACHED;
    unsigned int address = ((aligned << 4) >> 4) | segment;
    register I3dDraw *buffer PS2_REG("$14");

    theState->m_unk28 += end - entry->m_unk18;
    __builtin_memcpy(&entry->m_unk1C, &end, sizeof(end));
    buffer = theState->m_unk10;
    buffer->m_unkF4 = address;
    return 0;
}

unsigned long long *func_00223B88(I3dPacketState *theState, unsigned int theSortKey,
                                  unsigned int theSlot, unsigned int theTag)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_unk10;
    register unsigned char *end PS2_REG("$14") = draw->m_unkF8;
    unsigned char *newEnd;
    I3dPacketDmaPair *entry;
    I3dPacketEntry *lastEntry;
    I3dPacketCommand *command;
    register int (*callback)(I3dPacketContext *, I3dPacketCommand *) PS2_REG("$15");
    const unsigned int empty = 0;
    const void *dmaAddress;
    register I3dPacketCommand *tail PS2_REG("$15");
    register unsigned long long *start PS2_REG("$13");

    end -= sizeof(*entry);
    newEnd = end;
    entry = (I3dPacketDmaPair *)end;
    lastEntry = (I3dPacketEntry *)entry;
    __builtin_memcpy(&draw->m_unkF8, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_unk20, &lastEntry, sizeof(lastEntry));
    start = (unsigned long long *)(__SIZE_TYPE__)draw->m_unkF4;
    dmaAddress = start;
    callback = func_002244F0;
    __builtin_memcpy(&entry->m_unk10, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&entry->m_unk14, &theTag, sizeof(theTag));
    __builtin_memcpy(&entry->m_unk18, &dmaAddress, sizeof(dmaAddress));
    entry->m_command.m_callback = callback;
    command = &entry->m_command;
    tail = theState->m_tail;
    command->m_sortKey = theSortKey;
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
    return start;
}

int func_00223BE0(I3dPacketState *theState, unsigned long long *thePacketEnd)
{
    volatile I3dPacketState *state = theState;
    volatile I3dPacketDmaPair *entry = (I3dPacketDmaPair *)state->m_unk20;
    I3dDraw *draw;
    unsigned int used = state->m_unk28;

    used += (unsigned int)(__SIZE_TYPE__)thePacketEnd - (unsigned int)(__SIZE_TYPE__)entry->m_unk18;
    state->m_unk28 = used;
    entry->m_unk1C = thePacketEnd;
    draw = state->m_unk10;
    thePacketEnd += 2;
    draw->m_unkF4 = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    return 0;
}

unsigned int func_00223C10(I3dPacketState *theState, unsigned int theSortKey, unsigned int theSlot)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_unk10;
    register unsigned int mask PS2_REG("$14") = ~0x7FU;
    register unsigned char *end PS2_REG("$13") = draw->m_unkF8;
    unsigned char *newEnd;
    I3dPacketDmaCall *entry;
    I3dPacketEntry *lastEntry;
    I3dPacketCommand *command;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    const void *dmaAddress;
    const unsigned int empty = 0;
    register I3dPacketCommand *tail PS2_REG("$15");
    unsigned int address;

    end -= sizeof(*entry);
    newEnd = end;
    entry = (I3dPacketDmaCall *)end;
    lastEntry = (I3dPacketEntry *)entry;
    __builtin_memcpy(&draw->m_unkF8, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_unk20, &lastEntry, sizeof(lastEntry));
    address = draw->m_unkF4 + 0x7F;
    __builtin_memcpy(&entry->m_unk10, &theSlot, sizeof(theSlot));
    address &= mask;
    command = &entry->m_command;
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    address <<= 4;
    callback = func_00224620;
    address >>= 4;
    command->m_callback = callback;
    dmaAddress = (const void *)(__SIZE_TYPE__)address;
    __builtin_memcpy(&entry->m_unk14, &dmaAddress, sizeof(dmaAddress));
    tail = theState->m_tail;
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
    return address;
}

int func_00223C78(I3dPacketState *theState, void *thePacketEnd)
{
    register I3dPacketDmaCall *entry PS2_REG("$13") = (I3dPacketDmaCall *)theState->m_unk20;
    unsigned long long *packetEnd = (unsigned long long *)thePacketEnd;
    unsigned int end = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    register unsigned int aligned PS2_REG("$15") = end + 0x8F;
    register unsigned int mask PS2_REG("$14") = ~0x7FU;
    register int result PS2_REG("$2") = 0;
    register unsigned int start PS2_REG("$12");
    register I3dDraw *draw PS2_REG("$11");
    register unsigned int segment PS2_REG("$14");
    register unsigned int used PS2_REG("$13");

    __builtin_memcpy(&entry->m_unk18, &packetEnd, sizeof(packetEnd));
    aligned &= mask;
    start = (unsigned int)(__SIZE_TYPE__)entry->m_unk14;
    draw = theState->m_unk10;
    segment = I3D_UNCACHED;
    used = theState->m_unk28;
    used += end - start;
    theState->m_unk28 = used;
    draw->m_unkF4 = ((aligned << 4) >> 4) | segment;
    return result;
}

unsigned int func_00223CC0(I3dPacketState *theState, unsigned int theSortKey, unsigned int theSlot)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_unk10;
    register unsigned char *end PS2_REG("$14") = draw->m_unkF8;
    unsigned char *newEnd;
    I3dPacketDmaCall *entry;
    I3dPacketEntry *lastEntry;
    I3dPacketCommand *command;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    const unsigned int empty = 0;
    const void *dmaAddress;
    register I3dPacketCommand *tail PS2_REG("$15");
    register unsigned int start PS2_REG("$13");
    register unsigned int result PS2_REG("$2");

    end -= sizeof(*entry);
    newEnd = end;
    entry = (I3dPacketDmaCall *)end;
    lastEntry = (I3dPacketEntry *)entry;
    __builtin_memcpy(&draw->m_unkF8, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_unk20, &lastEntry, sizeof(lastEntry));
    start = draw->m_unkF4;
    dmaAddress = (const void *)(__SIZE_TYPE__)start;
    callback = func_00224620;
    __builtin_memcpy(&entry->m_unk10, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&entry->m_unk14, &dmaAddress, sizeof(dmaAddress));
    __builtin_memcpy(&entry->m_command.m_callback, &callback, sizeof(callback));
    result = start;
    command = &entry->m_command;
    tail = theState->m_tail;
    command->m_sortKey = theSortKey;
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
    return result;
}

int func_00223D18(I3dPacketState *theState, void *thePacketEnd)
{
    register I3dPacketDmaCall *entry PS2_REG("$13") = (I3dPacketDmaCall *)theState->m_unk20;
    unsigned long long *packetEnd = (unsigned long long *)thePacketEnd;
    register unsigned int start PS2_REG("$15");
    unsigned int length;
    register unsigned int used PS2_REG("$14");
    register I3dDraw *draw PS2_REG("$13");

    __builtin_memcpy(&entry->m_unk18, &packetEnd, sizeof(packetEnd));
    start = (unsigned int)(__SIZE_TYPE__)entry->m_unk14;
    used = theState->m_unk28;
    length = (unsigned int)(__SIZE_TYPE__)thePacketEnd - start;
    draw = theState->m_unk10;
    used += length;
    thePacketEnd = (unsigned long long *)thePacketEnd + 2;
    theState->m_unk28 = used;
    draw->m_unkF4 = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    return 0;
}

int func_00223D48(I3dPacketState *theDestination, I3dPacketState *theSource)
{
    register unsigned int sourceCount PS2_REG("$15") = theSource->m_unk24;

    if (sourceCount != 0) {
        I3dPacketCommand *sourceHead;
        register I3dPacketCommand *first PS2_REG("$15") = (sourceHead = theSource->m_unk04);
        I3dPacketCommand *sourceTail;
        register I3dPacketCommand *last PS2_REG("$14") = (sourceTail = theSource->m_tail);
        register I3dPacketCommand *tail PS2_REG("$13") = theDestination->m_tail;
        I3dPacketCommand *head = first;
        I3dPacketCommand *newTail = last;
        register unsigned int count PS2_REG("$15");
        register unsigned int addedCount PS2_REG("$13");
        register unsigned int used PS2_REG("$14");
        register unsigned int addedBytes PS2_REG("$12");

        __builtin_memcpy(&tail->m_next, &head, sizeof(head));
        __builtin_memcpy(&theDestination->m_tail, &newTail, sizeof(newTail));
        count = theDestination->m_unk24;
        addedCount = theSource->m_unk24;
        used = theDestination->m_unk28;
        addedBytes = theSource->m_unk28;
        count += addedCount;
        theDestination->m_unk24 = count;
        used += addedBytes;
        theSource->m_unk04 = 0;
        theDestination->m_unk28 = used;
        theSource->m_tail = (I3dPacketCommand *)theSource;
        theSource->m_unk24 = 0;
        theSource->m_unk28 = 0;
    }
    return 0;
}

void func_00223DA0(I3dPacketBucket *theBuckets, I3dPacketCommand *theCommand, unsigned int theShift)
{
    while (theCommand != 0) {
        I3dPacketBucket *bucket = &theBuckets[(theCommand->m_sortKey >> theShift) & 0xFF];
        I3dPacketCommand *tail = bucket->m_tail;

        bucket->m_tail = theCommand;
        tail->m_next = theCommand;
        theCommand = theCommand->m_next;
    }
}

void func_00223DE0(I3dPacketBucket *theBuckets, I3dPacketCommand *theCommand, unsigned int theShift)
{
    while (theCommand != 0) {
        I3dPacketBucket *bucket = &theBuckets[(~theCommand->m_sortKey >> theShift) & 0xFF];
        I3dPacketCommand *tail = bucket->m_tail;

        bucket->m_tail = theCommand;
        tail->m_next = theCommand;
        theCommand = theCommand->m_next;
    }
}

I3dPacketList *func_00223E20(I3dPacketList *theList, int theMode)
{
    int i;
    I3dPacketCommand *head = 0;
    I3dPacketCommand *tail;
    I3dPacketBucket *dst;
    I3dPacketBucket *end;
    I3dPacketBucket *b;

    for (i = 0; i < 4; i++) {
        I3dPacketBucket *src;
        I3dPacketBucket *p;

        dst = (I3dPacketBucket *)(0x70000000 + ((i & 1) << 13));
        end = dst + 256;
        src = (I3dPacketBucket *)(0x70000000 + ((~i & 1) << 13));
        for (p = dst; p < end; p++) {
            p->m_head = 0;
            p->m_tail = (I3dPacketCommand *)p;
        }
        switch (theMode) {
        case 1:
            if (i == 0) {
                func_00223DA0(dst, (I3dPacketCommand *)theList, 0);
            } else {
                I3dPacketBucket *s;

                for (s = src; s < src + 256; s++) {
                    if (s->m_head != 0) {
                        s->m_tail->m_next = 0;
                        func_00223DA0(dst, s->m_head, i * 8);
                    }
                }
            }
            break;
        case 2:
            if (i == 0) {
                func_00223DE0(dst, (I3dPacketCommand *)theList, 0);
            } else {
                I3dPacketBucket *s;

                for (s = src; s < src + 256; s++) {
                    if (s->m_head != 0) {
                        s->m_tail->m_next = 0;
                        func_00223DE0(dst, s->m_head, i * 8);
                    }
                }
            }
            break;
        }
    }

    tail = 0;
    for (b = dst; b < dst + 256; b++) {
        if (b->m_head != 0) {
            tail = b->m_tail;
            head = b->m_head;
            break;
        }
    }
    for (; b < end; b++) {
        if (b->m_head != 0) {
            tail->m_next = b->m_head;
            tail = b->m_tail;
        }
    }
    tail->m_next = 0;
    return (I3dPacketList *)head;
}

// NON_MATCHING: 152/159 differ, 37 edits
#ifdef NON_MATCHING
I3dPacketList *func_00224050(I3dPacketList *theList, int theMode)
{
    typedef struct I3dPacketSortEntry {
        unsigned int m_sortKey;
        I3dPacketCommand *m_command;
    } I3dPacketSortEntry;

    I3dPacketCommand *cmd;
    I3dPacketSortEntry *entries;
    I3dPacketSortEntry *low;
    I3dPacketSortEntry *high;
    I3dPacketSortEntry *p;
    I3dPacketSortEntry *prev;
    I3dPacketSortEntry *lastSwap;
    I3dPacketSortEntry tmp;
    I3dPacketList *result;
    int count;
    int i;

    cmd = (I3dPacketCommand *)theList;
    if (cmd->m_next == 0) {
        return theList;
    }

    entries = (I3dPacketSortEntry *)0x70000000;
    count = 0;
    while (cmd != 0) {
        entries[count].m_sortKey = cmd->m_sortKey;
        entries[count].m_command = cmd;
        count++;
        cmd = cmd->m_next;
    }

    low = entries;
    high = &entries[count - 1];

    switch (theMode) {
        case 1:
            do {
                p = low;
                lastSwap = 0;
                if (low < high) {
                    do {
                        if (p[0].m_sortKey > p[1].m_sortKey) {
                            tmp = p[0];
                            p[0] = p[1];
                            p[1] = tmp;
                            lastSwap = p;
                        }
                        p++;
                    } while (p < high);
                }
                high = lastSwap;
                if (high == 0) {
                    break;
                }
                p = high;
                lastSwap = 0;
                if (low < high) {
                    do {
                        prev = p - 1;
                        if (p[0].m_sortKey < p[-1].m_sortKey) {
                            tmp = *p;
                            *p = *prev;
                            *prev = tmp;
                            lastSwap = p;
                        }
                        p = prev;
                    } while (low < p);
                }
                low = lastSwap;
            } while (low != 0);
            break;

        case 2:
            do {
                p = low;
                lastSwap = 0;
                if (low < high) {
                    do {
                        if (p[0].m_sortKey < p[1].m_sortKey) {
                            tmp = p[0];
                            p[0] = p[1];
                            p[1] = tmp;
                            lastSwap = p;
                        }
                        p++;
                    } while (p < high);
                }
                high = lastSwap;
                if (high == 0) {
                    break;
                }
                p = high;
                lastSwap = 0;
                if (low < high) {
                    do {
                        prev = p - 1;
                        if (p[0].m_sortKey > p[-1].m_sortKey) {
                            tmp = *p;
                            *p = *prev;
                            *prev = tmp;
                            lastSwap = p;
                        }
                        p = prev;
                    } while (low < p);
                }
                low = lastSwap;
            } while (low != 0);
            break;
    }

    result = (I3dPacketList *)entries[0].m_command;
    for (i = 0; i <= count - 2; i++) {
        entries[i].m_command->m_next = entries[i + 1].m_command;
    }
    entries[count - 1].m_command->m_next = 0;

    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00224050);
#endif

I3dPacketList *func_002242E8(I3dPacketList *theList, int theMode, int theUnk, unsigned int theCount)
{
    return func_00224368(theList, theMode, theUnk, theCount);
}

int func_00224300(I3dPacketState *theState)
{
    if (theState->m_unk24 != 0) {
        I3dPacketCommand *const next = 0;
        I3dPacketList *list;

        __builtin_memcpy(&theState->m_tail->m_next, &next, sizeof(next));
        list = D_003031F0[theState->m_unk14]((I3dPacketList *)theState->m_unk04,
                                            theState->m_unk18, theState->m_unk1C,
                                            theState->m_unk24);
        theState->m_unk04 = (I3dPacketCommand *)list;
    }
    return 0;
}

I3dPacketList *func_00224368(I3dPacketList *theList, int theMode, int theUnk, unsigned int theCount)
{
    I3dPacketList *result;

    if (theCount < 32) {
        result = func_00224050(theList, theMode);
    } else {
        result = func_00223E20(theList, theMode);
    }
    return result;
}

int func_002243A0(I3dPacketState *theState, I3dDraw *theDraw, int theMode,
                  int theArg2, int theArg3)
{
    func_002239B8(theState);
    theState->m_unk10 = theDraw;
    theState->m_unk14 = theMode;
    theState->m_unk18 = theArg2;
    theState->m_unk1C = theArg3;
    theState->m_unk20 = 0;
    theState->m_unk24 = 0;
    theState->m_unk28 = 0;
    return 0;
}

int func_00224418(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketCall *call = (I3dPacketCall *)theCommand;

    func_002246C8(theContext, call->m_unk10);
    return 0;
}

int func_00224438(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    return 1;
}

int func_00224440(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketCursor *cursor = &theContext->m_unk12150;
    I3dPacketDmaPair *call = (I3dPacketDmaPair *)theCommand;
    unsigned int slot = call->m_unk10;
    unsigned int tag = call->m_unk14;

    if (tag != cursor->m_unk08[slot]) {
        /* one variable for the free space, before and after the tag */
        unsigned long long *packet;
        unsigned long long *next;
        unsigned long long *previous;
        register int physical PS2_REG("$15");
        register unsigned long long flag PS2_REG("$14");

        cursor->m_unk08[slot] = tag;
        packet = (unsigned long long *)(__SIZE_TYPE__)func_0021F320((I3dDraw *)theContext);
        physical = (int)((unsigned int)(__SIZE_TYPE__)packet << 4);
        previous = cursor->m_unk04;
        physical = (int)((unsigned int)physical >> 4);
        previous[1] = 0;
        flag = 0x20000000;
        previous[0] = ((unsigned long long)physical << 32) | flag;
        packet[0] = ((unsigned long long)(int)tag << 32) | 0x50000000;
        packet[1] = 0;
        next = packet + 2;
        packet = next;
        packet += 2;
        func_0021F328((I3dDraw *)theContext, (unsigned int)(__SIZE_TYPE__)packet);
        cursor->m_unk04 = next;
    }
    return 0;
}

// NON_MATCHING: 10/65 differ, 3 edits (the address conversion of the else branch)
#ifdef NON_MATCHING
int func_002244F0(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketCursor *cursor = &theContext->m_unk12150;
    I3dPacketDmaPair *call = (I3dPacketDmaPair *)theCommand;
    unsigned int slot = call->m_unk10;
    unsigned int tag = call->m_unk14;
    unsigned long long *previous = cursor->m_unk04;
    unsigned int address;

    if (tag != cursor->m_unk08[slot]) {
        unsigned long long *packet;
        register unsigned long long *next PS2_REG("$12");
        register int physical PS2_REG("$15");
        register int target PS2_REG("$14");
        register unsigned long long flag PS2_REG("$11");
        register unsigned long long link PS2_REG("$15");

        cursor->m_unk08[slot] = tag;
        packet = (unsigned long long *)(__SIZE_TYPE__)func_0021F320((I3dDraw *)theContext);
        physical = ((unsigned int)(__SIZE_TYPE__)packet << 4) >> 4;
        previous[1] = 0;
        flag = 0x20000000;
        previous[0] = ((unsigned long long)physical << 32) | flag;
        packet[0] = ((unsigned long long)(int)tag << 32) | 0x50000000;
        packet[1] = 0;
        next = packet;
        next += 2;
        __builtin_memcpy(&address, &call->m_unk18, sizeof(address));
        target = (address << 4) >> 4;
        next[1] = 0;
        link = (unsigned long long)target << 32;
        link |= flag;
        next[0] = link;
        __builtin_memcpy(&previous, &call->m_unk1C, sizeof(previous));
        func_0021F328((I3dDraw *)theContext, (unsigned int)(__SIZE_TYPE__)(next + 2));
    } else {
        register int target PS2_REG("$14") = (int)(__SIZE_TYPE__)call->m_unk18;
        register int shifted PS2_REG("$15");
        register int physical PS2_REG("$14");

        previous[1] = 0;
        shifted = (int)((unsigned int)target << 4);
        physical = (int)((unsigned int)shifted >> 4);
        previous[0] = ((unsigned long long)physical << 32) | 0x20000000;
        previous = call->m_unk1C;
    }
    cursor->m_unk04 = previous;
    return 0;
}

int D_002245F8(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketDmaPair *call = (I3dPacketDmaPair *)theCommand;
    theContext->m_unk12150.m_unk08[call->m_unk10] = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002244F0);
#endif

int func_00224620(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketCursor *cursor = &theContext->m_unk12150;
    volatile I3dPacketDmaCall *call = (I3dPacketDmaCall *)theCommand;
    volatile unsigned long long *tag;
    register int physical PS2_REG("$14");
    register unsigned long long value PS2_REG("$15");
    register unsigned long long *end PS2_REG("$13");
    /* the cursor moved by the slot's words: its first slot is the call's */
    I3dPacketCursor *slot = (I3dPacketCursor *)(call->m_unk10 * sizeof(cursor->m_unk08[0]) + (__SIZE_TYPE__)cursor);

    tag = cursor->m_unk04;
    *(volatile unsigned int *)slot->m_unk08 = 0;
    physical = ((unsigned int)(__SIZE_TYPE__)call->m_unk14 << 4) >> 4;
    tag[1] = 0;
    value = (unsigned long long)physical << 32;
    value |= 0x20000000;
    tag[0] = value;
    end = call->m_unk18;
    cursor->m_unk04 = end;
    return 0;
}

int func_00224670(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketPrint *print = (I3dPacketPrint *)theCommand;

    func_00237C68(print->m_format);
    return 0;
}

int func_00224698(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketCallback *callback = (I3dPacketCallback *)theCommand;

    return callback->m_unk10(callback->m_unk14, callback->m_unk18) != 0;
}

int func_002246C8(I3dPacketContext *theContext, I3dPacketState *theState)
{
    I3dPacketCursor *cursor = &theContext->m_unk12150;
    register int single PS2_REG("$14") = 1;
    I3dPacketCommand *command;
    int done;

    if (theState->m_unk18 == single) {
        func_002248C0(theState, (unsigned int)-1);
    } else {
        func_002248C0(theState, 0);
    }
    func_00224300(theState);
    command = theState->m_unk04;

    do {
        unsigned int address = command->m_unk08;
        unsigned long long *packet = cursor->m_unk04;

        if (address != 0) {
            do {
                const I3dPacketEntry *entry = (const I3dPacketEntry *)command;
                register int physical PS2_REG("$15") = (address << 4) >> 4;

                packet[1] = 0;
                packet[0] = ((unsigned long long)physical << 32) | 0x20000000;
                packet = (unsigned long long *)(__SIZE_TYPE__)entry->m_unk0C;
                command = command->m_next;
                address = command->m_unk08;
            } while (address != 0);
        }
        __builtin_memcpy(&cursor->m_unk04, &packet, sizeof(packet));
        done = command->m_callback(theContext, command);
        command = command->m_next;
    } while (done == 0);
    return 0;
}

// NON_MATCHING: 39/55 differ, 4 relocs differ, 14 edits
#ifdef NON_MATCHING
int func_00224798(I3dDraw *theDraw)
{
    I3dPacketContext *context = (I3dPacketContext *)theDraw;
    I3dPacketCursor *cursor = &context->m_unk12150;
    unsigned int address = func_0021F320(theDraw);
    unsigned long long *packet;
    I3dDmaEndTag *end;
    register unsigned long long *previous PS2_REG("$13");
    register int physical PS2_REG("$15");
    I3dDmaEndTag *next;
    unsigned long long tag;
    unsigned int count;
    unsigned int *slot;

    theDraw->m_dmaTag = (void *)(__SIZE_TYPE__)((address << 4) >> 4);
    packet = func_0021B698((unsigned long long *)(__SIZE_TYPE__)address);
    cursor->m_unk04 = packet;
    end = (I3dDmaEndTag *)(packet + 2);
    func_0021F328(theDraw, (unsigned int)(__SIZE_TYPE__)end);

    count = 0;
    slot = cursor->m_unk08;
    do {
        *slot++ = 0;
    } while (++count < 4);

    func_002246C8(context, theDraw->m_unkE0);
    address = func_0021F320(theDraw);
    previous = cursor->m_unk04;
    physical = (address << 4) >> 4;
    tag = ((unsigned long long)physical << 32) | 0x20000000;
    previous[1] = 0;
    __builtin_memcpy(previous, &tag, sizeof(tag));
    next = theDraw->m_unk12120((I3dDmaEndTag *)(__SIZE_TYPE__)address, theDraw->m_unk12124);
    func_0021F328(theDraw, (unsigned int)(__SIZE_TYPE__)next);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00224798);
#endif

void func_00224878(I3dPacketState *theState, unsigned int theSortKey, I3dPacketState *thePacket)
{
    I3dDraw *buffer = theState->m_unk10;
    I3dPacketCall *call = (I3dPacketCall *)buffer->m_unkF8;
    unsigned char *cursor;
    I3dPacketCommand *command;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *) = func_00224418;
    const unsigned int emptyPacket = 0;
    register I3dPacketCommand *tail PS2_REG("$15");

    --call;
    cursor = (unsigned char *)call;
    command = &call->m_command;
    __builtin_memcpy(&buffer->m_unkF8, &cursor, sizeof(cursor));
    __builtin_memcpy(&call->m_unk10, &thePacket, sizeof(thePacket));
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_unk08, &emptyPacket, sizeof(emptyPacket));
    tail = theState->m_tail;
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

void func_002248C0(I3dPacketState *theState, unsigned int theSortKey)
{
    register I3dDraw *draw PS2_REG("$13") = theState->m_unk10;
    register int (*handler)(I3dPacketContext *, I3dPacketCommand *) PS2_REG("$15") = func_00224438;
    register unsigned char *end PS2_REG("$14") = draw->m_unkF8;
    unsigned char *newEnd;
    I3dPacketCommand *command;
    register I3dPacketCommand *tail PS2_REG("$15");
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    const unsigned int zero = 0;

    end -= sizeof(*command);
    newEnd = end;
    command = (I3dPacketCommand *)end;
    __builtin_memcpy(&draw->m_unkF8, &newEnd, sizeof(newEnd));
    callback = handler;
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    tail = theState->m_tail;
    __builtin_memcpy(&command->m_unk08, &zero, sizeof(zero));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

extern int func_00224440(I3dPacketContext *, I3dPacketCommand *);
void func_00224900(I3dPacketState *theState, unsigned int theSortKey,
                   unsigned int theSlot, const void *theDmaAddress)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_unk10;
    register unsigned char *end PS2_REG("$14") = draw->m_unkF8;
    I3dPacketDmaCall *call;
    I3dPacketCommand *command;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    register I3dPacketCommand *tail PS2_REG("$15");
    const unsigned int zero = 0;

    end -= sizeof(*call);
    draw->m_unkF8 = end;
    call = (I3dPacketDmaCall *)end;
    callback = func_00224440;
    __builtin_memcpy(&call->m_unk10, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&call->m_unk14, &theDmaAddress, sizeof(theDmaAddress));
    __builtin_memcpy(&call->m_command.m_callback, &callback, sizeof(callback));
    command = &call->m_command;
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    tail = theState->m_tail;
    __builtin_memcpy(&command->m_unk08, &zero, sizeof(zero));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

void func_00224948(I3dPacketState *theState, unsigned int theSortKey,
                   unsigned int theSlot, unsigned int theTag,
                   const void *theDmaAddress, unsigned long long *thePacketEnd)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_unk10;
    register unsigned char *end PS2_REG("$14") = draw->m_unkF8;
    I3dPacketDmaPair *call;
    I3dPacketCommand *command;
    register I3dPacketCommand *tail PS2_REG("$15");
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    const unsigned int zero = 0;

    end -= sizeof(*call);
    draw->m_unkF8 = end;
    call = (I3dPacketDmaPair *)end;
    command = &call->m_command;
    callback = func_002244F0;
    __builtin_memcpy(&call->m_unk10, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&call->m_unk14, &theTag, sizeof(theTag));
    __builtin_memcpy(&call->m_unk18, &theDmaAddress, sizeof(theDmaAddress));
    __builtin_memcpy(&call->m_unk1C, &thePacketEnd, sizeof(thePacketEnd));
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    tail = theState->m_tail;
    __builtin_memcpy(&command->m_unk08, &zero, sizeof(zero));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

extern int D_002245F8(I3dPacketContext *, I3dPacketCommand *);
void func_00224998(I3dPacketState *theState, unsigned int theSortKey, unsigned int theSlot)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_unk10;
    register unsigned char *end PS2_REG("$14") = draw->m_unkF8;
    I3dPacketDmaPair *entry;
    I3dPacketCommand *command;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    register I3dPacketCommand *tail PS2_REG("$15");
    const unsigned int empty = 0;

    end -= sizeof(*entry);
    draw->m_unkF8 = end;
    entry = (I3dPacketDmaPair *)end;
    command = &entry->m_command;
    callback = D_002245F8;
    __builtin_memcpy(&entry->m_unk10, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    tail = theState->m_tail;
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

void func_002249E0(I3dPacketState *theState, unsigned int theSortKey,
                   unsigned int theSlot, const void *theDmaAddress,
                   unsigned long long *thePacketEnd)
{
    register I3dDraw *buffer PS2_REG("$15") = theState->m_unk10;
    register unsigned char *end PS2_REG("$14") = buffer->m_unkF8;
    I3dPacketDmaCall *call;
    I3dPacketCommand *command;
    const unsigned int empty = 0;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    register I3dPacketCommand *tail PS2_REG("$15");

    end -= sizeof(*call);
    buffer->m_unkF8 = end;
    call = (I3dPacketDmaCall *)end;
    callback = func_00224620;
    __builtin_memcpy(&call->m_unk10, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&call->m_unk14, &theDmaAddress, sizeof(theDmaAddress));
    __builtin_memcpy(&call->m_unk18, &thePacketEnd, sizeof(thePacketEnd));
    __builtin_memcpy(&call->m_command.m_callback, &callback, sizeof(callback));
    command = &call->m_command;
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    tail = theState->m_tail;
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

// NON_MATCHING: 19/41 differ, 1 reloc differs, 19 edits
#ifdef NON_MATCHING
void func_00224A30(I3dPacketState *theState, unsigned int theSortKey, const char *theFormat)
{
    register I3dPacketState *state PS2_REG("$17") = theState;
    __SIZE_TYPE__ length;
    I3dDraw *buffer;
    char *format;

    I3dPacketPrint *print;

    const unsigned int empty = 0;
    I3dPacketCommand *command;
    register I3dPacketCommand *tail PS2_REG("$15");
    unsigned int count;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);

    length = __builtin_strlen(theFormat);
    __builtin_memcpy(&buffer, &state->m_unk10, sizeof(buffer));
    __builtin_strcpy((format = (char *)buffer->m_unkF8 - ((length + 16) & ~(__SIZE_TYPE__)15),
                      print = (I3dPacketPrint *)format - 1,
                      buffer->m_unkF8 = (unsigned char *)print, format), theFormat);
    command = &print->m_command;
    callback = func_00224670;
    print->m_format = format;
    __builtin_memcpy(&((I3dPacketPrint *)format - 1)->m_command.m_sortKey, &theSortKey, sizeof(theSortKey));
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    tail = state->m_tail;
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    state->m_tail = tail->m_next;
    __builtin_memcpy(&count, &state->m_unk24, sizeof(count));
    count += 1;
    __builtin_memcpy(&state->m_unk24, &count, sizeof(count));
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00224A30);
#endif

void func_00224AD8(I3dPacketState *theState, unsigned int theSortKey,
                   int (*theCallback)(I3dRenderStage *, int), I3dRenderStage *theStage, int theArg)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_unk10;
    register unsigned char *end PS2_REG("$14") = draw->m_unkF8;
    I3dPacketCallback *entry;
    I3dPacketCommand *command;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    register I3dPacketCommand *tail PS2_REG("$15");
    const unsigned int empty = 0;

    end -= sizeof(*entry);
    draw->m_unkF8 = end;
    entry = (I3dPacketCallback *)end;
    command = &entry->m_command;
    callback = func_00224698;
    __builtin_memcpy(&entry->m_unk10, &theCallback, sizeof(theCallback));
    __builtin_memcpy(&entry->m_unk14, &theStage, sizeof(theStage));
    __builtin_memcpy(&entry->m_unk18, &theArg, sizeof(theArg));
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    tail = theState->m_tail;
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

void func_00224B28(unsigned long long thePacket[12], struct I3dPicture *thePicture,
                   I3dClut *theClut, unsigned int theIndex)
{
    I3dGsWord *packet = (I3dGsWord *)thePacket;
    int cbp = 0;
    unsigned long long csa = 0;
    int tbp = 0;
    unsigned long long tbpBits;
    unsigned long long miptbp;

    packet[0].m_value = 0x1000000000008005ULL;
    packet[1].m_value = 0xE;
    packet[3].m_value = 6;
    packet[5].m_value = 0x14;
    packet[7].m_value = 0x16;
    packet[9].m_value = 0x34;
    packet[11].m_value = 0x36;

    if (thePicture == 0) {
        packet[2].m_value = 0;
        packet[4].m_value = 0;
        packet[6].m_value = 0;
        packet[8].m_value = 0;
        packet[10].m_value = 0;
    } else {
        packet[2].m_value = thePicture->m_tex0;
        packet[4].m_value = thePicture->m_tex1;
        packet[6].m_value = thePicture->m_unk28;
        packet[8].m_value = thePicture->m_unk30;
        packet[10].m_value = thePicture->m_unk38;
        if (thePicture->m_unk14 == 0) {
            I3dTextureCacheNode *node = thePicture->m_resource.m_cacheNode;

            if (node != 0) {
                tbp = node->m_unk34 << 5;
            }
        }
    }

    if (theClut != 0) {
        unsigned long long tex2;
        int psm;
        int cpsm;
        int psmBpp;
        int cpsmBpp;

        packet[2].m_value |= theClut->m_unk18;
        packet[6].m_value |= theClut->m_unk20;
        if (theClut->m_unk14 == 0) {
            I3dTextureCacheNode *node = theClut->m_resource.m_cacheNode;

            if (node != 0) {
                cbp = node->m_unk34 * 4;
            }
        }
        tex2 = packet[6].m_value;
        psm = (int)((tex2 >> 20) & 0x3F);
        cpsm = (int)((tex2 >> 51) & 0xF);
        psmBpp = func_00218DB8(psm);
        cpsmBpp = func_00218DB8(cpsm);
        if (cpsmBpp == 32 && psmBpp == 8) {
            cbp += theIndex * 4;
        } else if (cpsmBpp == 32 && psmBpp == 4) {
            csa = (int)theIndex;
            csa &= 0xF;
            cbp += (theIndex >> 4) * 4;
        } else if (cpsmBpp == 16 && psmBpp == 8) {
            cbp += theIndex * 2;
        } else if (cpsmBpp == 16 && psmBpp == 4) {
            csa = (int)theIndex;
            csa &= 0xF;
            cbp += (theIndex >> 4) * 2;
        }
    }

    tbpBits = tbp;
    miptbp = tbpBits | (tbpBits << 20) | (tbpBits << 40);
    tbpBits |= (unsigned long long)cbp << 37;
    packet[2].m_value += tbpBits;
    packet[6].m_value += csa << 56;
    packet[8].m_value += miptbp;
    packet[10].m_value += miptbp;
}

void func_00224D88(unsigned long long thePacket[12])
{
    register unsigned long long word15 PS2_REG("$15");
    register unsigned long long word14 PS2_REG("$14");

    word15 = 0x36;
    thePacket[2] = 0;
    thePacket[11] = word15;
    word14 = 0x1000000000008005ULL;
    thePacket[4] = 0;
    thePacket[6] = 0;
    word15 = 0xE;
    thePacket[0] = word14;
    thePacket[1] = word15;
    word14 = 6;
    thePacket[8] = 0;
    word15 = 0x14;
    thePacket[3] = word14;
    thePacket[5] = word15;
    word14 = 0x16;
    thePacket[10] = 0;
    word15 = 0x34;
    thePacket[7] = word14;
    thePacket[9] = word15;
}

int func_00224DE0(const struct Tm2Header *theFile)
{
    int type;
    unsigned char version;

    if ((unsigned char)theFile->FileID[0] == 'T' ||
        (unsigned char)theFile->FileID[1] == 'I' ||
        (unsigned char)theFile->FileID[2] == 'M' ||
        (unsigned char)theFile->FileID[3] == '2') {
        type = 1;
    } else if ((unsigned char)theFile->FileID[0] == 'C' ||
               (unsigned char)theFile->FileID[1] == 'L' ||
               (unsigned char)theFile->FileID[2] == 'T') {
        type = 2;
    } else {
        return 0;
    }

    version = theFile->FormatVersion;
    if (version != 3 && version != 0x82 &&
        (version != 4 || theFile->FormatID >= 2)) {
        type = 0;
    }
    return type;
}

struct Tm2Picture *func_00224E70(struct Tm2Header *theFile, unsigned int theIndex)
{
    struct Tm2Picture *picture = 0;

    if (theIndex < theFile->Pictures) {
        unsigned char *file = (unsigned char *)theFile;
        unsigned int index;

        picture = (struct Tm2Picture *)(theFile->FormatID == 0 ? file + 0x10 : file + 0x80);
        for (index = 0; index < theIndex; ++index) {
            picture = (struct Tm2Picture *)((unsigned char *)picture + picture->TotalSize);
        }
    }
    return picture;
}

int func_00224EC0(const struct Tm2Picture *thePicture)
{
    return thePicture->MipMapTextures == 0;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302C40);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303030);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003030C8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003031F0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_0030336C);

int func_00224ED0(const struct Tm2Picture *thePicture, unsigned int theLevel,
                  int *theWidth, int *theHeight)
{
    int width = (int)thePicture->ImageWidth >> theLevel;
    int height = (int)thePicture->ImageHeight >> theLevel;
    unsigned int bytes;
    int padded;
    int mask;

    if (theWidth) {
        *theWidth = width;
    }
    if (theHeight) {
        *theHeight = height;
    }

    bytes = (unsigned int)width * height;
    switch (thePicture->ImageType) {
    case 0:
    case 5:
        break;
    case 1:
        bytes *= 2;
        break;
    case 2:
        bytes *= 3;
        break;
    case 3:
        bytes *= 4;
        break;
    case 4:
        bytes = (int)bytes / 2;
        break;
    default:
        break;
    }
    /* a level takes whole quadwords */
    padded = bytes + 0xF;
    mask = -0x10;
    bytes = padded & mask;
    return bytes;
}

unsigned char *func_00224F58(struct Tm2Picture *thePicture, int theLevel)
{
    register int levels PS2_REG("$13") = thePicture->MipMapTextures;
    register unsigned char *result PS2_REG("$2") = 0;

    if (theLevel < levels) {
        register unsigned int headerSize PS2_REG("$15") = thePicture->HeaderSize;
        unsigned char *image = (unsigned char *)thePicture + headerSize;

        result = image;
        if (levels != 1 && theLevel > 0) {
            const struct Tm2MipMapHeader *mipmaps = (const struct Tm2MipMapHeader *)(thePicture + 1);
            register const unsigned int *sizes PS2_REG("$4") = mipmaps->ImageSizes;

            do {
                register unsigned int length PS2_REG("$15") = *sizes;

                --theLevel;
                image += length;
                ++sizes;
            } while (theLevel != 0);
            result = image;
        }
    }
    return result;
}

int func_00224FB0(const struct Tm2Picture *thePicture)
{
    unsigned char imageType = thePicture->ImageType;

    if (imageType == 4) {
        return (thePicture->ClutColors + 15) >> 4;
    }
    if (imageType == 5) {
        return (thePicture->ClutColors + 255) >> 8;
    }
    return 0;
}

unsigned char *func_00224FF0(struct Tm2Picture *thePicture)
{
    unsigned char *clut = 0;

    if (thePicture->ClutColors != 0) {
        clut = (unsigned char *)thePicture + thePicture->HeaderSize + thePicture->ImageSize;
    }
    return clut;
}

// The index of the last time not after theTime (-1: before the first), by
// halves.
int func_00225018(const float *theTimes, int theCount, float theTime)
{
    int high = theCount - 1;
    int low = 0;
    int done;
    register int result PS2_REG("$2");

    for (;;) {
        int middle = low + ((high - low) >> 1);
        float difference = theTime - theTimes[middle];

        if (difference < 0.0f) {
            high = middle - 1;
            done = high < low;
            result = high;
        } else if (difference > 0.0f) {
            low = middle + 1;
            result = middle;
            done = high < low;
        } else {
            result = middle;
            break;
        }
        if (done) {
            return result;
        }
    }
    return result;
}

// A curve's value at theTime: a line for each stretch, with one value for
// before the first and another for after the last.
float func_00225080(const I3dScalarCurve *theCurve, float theTime)
{
    unsigned short count = theCurve->m_count;
    const float *times = theCurve->m_unk10;
    const float *segment;
    int index;
    int last;

    if (count == 0 || (index = func_00225018(times, count, theTime)) < 0) {
        return theCurve->m_unk04;
    }
    last = count - 1;
    if (index >= last) {
        return theCurve->m_unk00;
    }
    segment = theCurve->m_unk0C[index];
    return segment[0] * theTime + segment[1];
}

float func_00225108(const I3dAnimatedValue *theValue, float theTime)
{
    const I3dScalarCurve *curve = (const I3dScalarCurve *)theValue->m_unk08->m_unk00;

    if (curve != 0) {
        return func_00225080(curve, theTime);
    }
    return *(const float *)theValue->m_unk00;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00225148);

void func_002251F0(const I3dAnimatedValue *theValue, I3dVector theOut, float theTime)
{
    const I3dVectorCurve *curve = (const I3dVectorCurve *)theValue->m_unk08->m_unk00;

    if (curve == 0) {
        func_00236980(theOut, (const float *)theValue->m_unk00);
        return;
    }
    func_00225148(curve, theOut, theTime);
}

void func_00225230(const I3rItem *theItem, I3dVector *theOut, float theTime)
{
    const I3rItemData *list = theItem->m_data;
    const I3rItemEntry *entry = list->m_entries;
    const I3rItemEntry *end = entry + I3D_U24(list->m_unk4);

    do {
        const I3dVectorCurve *curve = (const I3dVectorCurve *)(__SIZE_TYPE__)entry->m_unk0;
        float *out = *theOut;

        ++entry;
        ++theOut;
        func_00225148(curve, out, theTime);
    } while (entry != end);
}

void func_002252A8(const I3rItem *theItem, I3dVector *theOut, float theTime, float theWeight)
{
    const I3rItemData *list = theItem->m_data;
    const I3rItemEntry *entry = list->m_entries;
    const I3rItemEntry *end = entry + I3D_U24(list->m_unk4);
    I3dVector sample ALIGNED(16);

    do {
        const I3dVectorCurve *curve = (const I3dVectorCurve *)(__SIZE_TYPE__)entry->m_unk0;
        float x, y, z, w;

        ++entry;
        func_00225148(curve, sample, theTime);
        x = sample[0] * theWeight;
        y = sample[1] * theWeight;
        z = sample[2] * theWeight;
        w = sample[3] * theWeight;
        (*theOut)[0] += x;
        (*theOut)[1] += y;
        (*theOut)[2] += z;
        (*theOut)[3] += w;
        ++theOut;
    } while (entry != end);
}

// NON_MATCHING: 1/25 differ, 1 edits (the loop goes back to its first test)
#ifdef NON_MATCHING
void func_00225378(u_long128 *theOut, unsigned int theCount)
{
    register u_long128 *groupsEnd PS2_REG("$15") = theOut + (theCount & ~3U);
    register u_long128 *end PS2_REG("$5") = theOut + theCount;
#ifndef TARGET_PS2
    const u_long128 i3dZeroQuadword = {{0, 0, 0, 0}};
#endif

    do {
#ifdef TARGET_PS2
        volatile u_long128 *group = theOut;
#else
        u_long128 *group = theOut;
#endif

        if (theOut == groupsEnd) {
            break;
        }
        group[0] = i3dZeroQuadword;
        group[1] = i3dZeroQuadword;
        group[2] = i3dZeroQuadword;
        group[3] = i3dZeroQuadword;
        theOut += 4;
    } while (theOut != groupsEnd);

    if (theOut == end) {
        return;
    }
    ++theOut;
    theOut[-1] = i3dZeroQuadword;
    if (theOut == end) {
        return;
    }
    ++theOut;
    theOut[-1] = i3dZeroQuadword;
    if (theOut == end) {
        return;
    }
    *theOut = i3dZeroQuadword;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00225378);
#endif

void func_002253E0(I3dVector *theOut, const I3dVector *theIn, unsigned int theCount,
                   float theWeight)
{
    const I3dVector *end = theIn + theCount;
    const I3dVector *cursor = theIn;

    if (cursor < end) {
        do {
            float x = (*theOut)[0];
            float y = (*theOut)[1];
            float z = (*theOut)[2];
            float w = (*theOut)[3];

            ++cursor;
            (*theOut)[0] = x + (*theIn)[0] * theWeight;
            (*theOut)[1] = y + (*theIn)[1] * theWeight;
            (*theOut)[2] = z + (*theIn)[2] * theWeight;
            (*theOut)[3] = w + (*theIn)[3] * theWeight;
            ++theOut;
        } while (cursor < end);
    }
}

void func_00225460(I3dDmaBuffer *theBuffer, const I3dDmaBufferRef *theRef)
{
    const I3dDmaBufferDesc *desc = theRef->m_unk00;
    unsigned int value;

    if (desc == 0) {
        theBuffer->m_unk00 = 0;
        return;
    }

    value = desc->m_unk00;
    __builtin_memcpy(&theBuffer->m_unk00, &value, sizeof(value));
    value = desc->m_unk04;
    __builtin_memcpy(&theBuffer->m_unk04, &value, sizeof(value));
    theBuffer->m_unk08 = desc->m_unk06;
    theBuffer->m_unk0C = desc->m_unk08;
    theBuffer->m_unk10 = 0;
}

// NON_MATCHING: 83/103 differ, 3 relocs differ, 40 edits
#ifdef NON_MATCHING
extern void func_00225378(u_long128 *, unsigned int);
I3dVector *func_00225498(I3dDmaBuffer *theBuffer, I3dVector *theOut,
                        const I3rDmaBufferItem *theItems, unsigned int theItemCount,
                        const I3dAnimationWeight *theWeights, unsigned int theWeightCount,
                        unsigned int theFlags, float theTime)
{
    register I3dDmaBuffer *buffer PS2_REG("$18") = theBuffer;
    register const I3rDmaBufferItem *items PS2_REG("$19") = theItems;
    register I3dVector *next PS2_REG("$21") = theOut;
    register unsigned int weightCount PS2_REG("$23") = theWeightCount;
    register const I3dDmaBufferDesc *desc PS2_REG("$13");

    if (theFlags & 2) {
        goto blend;
    }

    desc = theItems->m_item.m_dmaBuffer;
    if ((theFlags & 1) && I3D_U24(theItems->m_item.m_data->m_unk4) != 0) {
        goto sample;
    }

    {
        unsigned int address = desc->m_unk00;
        __builtin_memcpy(&buffer->m_unk00, &address, sizeof(address));
        buffer->m_unk04 = desc->m_unk04;
        buffer->m_unk08 = desc->m_unk06;
        buffer->m_unk0C = desc->m_unk08;
        buffer->m_unk10 = 0;
    }

done:
    func_00237CC8();
    return next;

sample:
    {
        register unsigned int count PS2_REG("$16") = desc->m_unk06;
        register I3dVector *out PS2_REG("$17") = theOut;
        next = theOut + count;
        func_00225230(&theItems->m_item, out, theTime);
        buffer->m_unk00 = (unsigned int)(__SIZE_TYPE__)out;
        buffer->m_unk10 = 1;
        buffer->m_unk04 = count;
        buffer->m_unk08 = count;
        buffer->m_unk0C = 0;
        goto done;
    }

blend:
    {
        I3dVector *out = theOut;
        register const I3dAnimationWeight *weight PS2_REG("$17") = theWeights;
        const I3dAnimationWeight *end;
        register unsigned int count PS2_REG("$16") = theItems->m_item.m_dmaBuffer->m_unk06;
        register unsigned int animated PS2_REG("$22") = theFlags & 1;

        buffer->m_unk0C = 0;
        buffer->m_unk00 = (unsigned int)(__SIZE_TYPE__)out;
        next = theOut + count;
        buffer->m_unk10 = 1;
        buffer->m_unk04 = count;
        buffer->m_unk08 = count;
        func_00225378((u_long128 *)out, count);

        end = weight + weightCount;
        do {
            float amount = weight->m_weight;
            const I3rItem *item = &items[weight->m_index].m_item;
            if (!animated) {
                const I3dVector *vectors = (const I3dVector *)(__SIZE_TYPE__)item->m_dmaBuffer->m_unk00;
                func_002253E0(out, vectors, count, amount);
            } else {
                func_002252A8(item, out, theTime, amount);
            }
            ++weight;
        } while (weight < end);
        goto done;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00225498);
#endif

unsigned int func_00225638(I3dDmaBuffer *theBuffer, unsigned int theAddress)
{
    unsigned int end = theAddress;

    if (theBuffer->m_unk10 == 0) {
        register unsigned int count PS2_REG("$15") = theBuffer->m_unk08;
        register unsigned int initialized PS2_REG("$13") = 1;

        theBuffer->m_unk10 = initialized;
        theBuffer->m_unk00 = theAddress;
        theBuffer->m_unk0C = 0;
        theBuffer->m_unk04 = count;
        end = theAddress + count * 16;
    }
    return end;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00225670);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00225AF0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00225EC8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003033C8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303420);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00225FD8);

// NON_MATCHING: 60/84 differ, 1 reloc differs, 29 edits
#ifdef NON_MATCHING
typedef union I3dVifCode {
    unsigned int m_word;
    struct {
        unsigned short m_immediate;
        unsigned char m_count;
        unsigned char m_command;
    } m_fields;
} I3dVifCode;

int func_00226060(const I3dDmaBuffer *theBuffer, unsigned int theDestination, unsigned char theFlag)
{
    register I3dVifCode *start PS2_REG("$13") = (I3dVifCode *)(__SIZE_TYPE__)theBuffer->m_unk00;
    register I3dVifCode *cursor PS2_REG("$11");
    register I3dVifCode *end PS2_REG("$4");
    register unsigned int writePayload PS2_REG("$9");
    register unsigned int firstUnpack PS2_REG("$8");
    register int more PS2_REG("$10");
    register unsigned int word PS2_REG("$12");
    register unsigned int command PS2_REG("$13");
    register unsigned int maskedCommand PS2_REG("$14");
    register unsigned int quadwords PS2_REG("$15");
    register unsigned int patched PS2_REG("$15");
    register unsigned int payloadBytes PS2_REG("$15");
    register unsigned int mask PS2_REG("$15");

    if (start == 0 || theBuffer->m_unk0C == 0 || theBuffer->m_unk0C != 1) {
        goto done;
    }
    quadwords = theBuffer->m_unk04;
    cursor = start;
    writePayload = 1;
    end = start + quadwords * 4;
    more = start < end;
    firstUnpack = 1;
    if (more == 0) {
        goto done;
    }
    do {
        word = cursor->m_word;
        command = word >> 24;
        maskedCommand = command & 0x60;
        if (__builtin_expect(maskedCommand != 0x60, 0)) {
            goto otherCommand;
        }

        if (firstUnpack == 0) {
            goto laterUnpack;
        }
        firstUnpack = 0;
        mask = 0xFFFF4000U;
        patched = (word & mask) | theDestination;

    writeUnpack:
        cursor->m_word = patched;
        if (theFlag != 0) {
            patched = cursor->m_word;
            patched |= 0x8000;
            cursor->m_word = patched;
        }

        if (writePayload != 0) {
            goto unpackPayload;
        }
        ++cursor;

    advance:
        more = cursor < end;
    next:
        ;
    } while (more);

done:
    return 0;

unpackPayload:
    {
        register unsigned int format PS2_REG("$14") = cursor->m_fields.m_command;
        register unsigned int count PS2_REG("$12");

        format &= 0xF;
        count = cursor->m_fields.m_count;

        switch (format) {
        case 12:
            payloadBytes = count * 16;
            break;
        case 4:
            payloadBytes = count * 8;
            break;
        case 0:
        case 5:
            payloadBytes = count * 4;
            break;
        case 8:
            payloadBytes = count * 12;
            break;
        default:
            goto next;
        }
        cursor = (I3dVifCode *)((unsigned char *)cursor + payloadBytes);
        ++cursor;
        goto advance;
    }

laterUnpack:
    mask = 0xFFFF7FFFU;
    patched = (word & mask) + theDestination;
    goto writeUnpack;

otherCommand:
    if (command == 1) {
        ++cursor;
        writePayload = word & 0xFF;
        goto advance;
    }
    if (word == 0x20000000) {
        cursor += 2;
        goto advance;
    }
    if (word == 0x30000000) {
        cursor += 5;
        goto advance;
    }
    cursor = word == 0 ? cursor + 1 : cursor;
    goto advance;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00226060);
#endif

// NON_MATCHING: 45/47 differ, 38 edits
#ifdef NON_MATCHING
unsigned long long *func_002261B8(const I3dDmaBuffer *theBuffer, unsigned long long *thePacket,
                                  unsigned int theDestination, unsigned char theFlag)
{
    unsigned int address = theBuffer->m_unk00;

    if (address != 0) {
        switch (theBuffer->m_unk0C) {
        case 1:
            thePacket[0] = ((unsigned long long)(int)((address << 4) >> 4) << 32)
                           | 0x30000000 | (unsigned short)theBuffer->m_unk04;
            thePacket[1] = 0x01000101;
            return thePacket + 2;
        case 0: {
            unsigned int count = (unsigned short)theBuffer->m_unk04;
            unsigned int format = theFlag ? 0x6C008000 : 0x6C000000;
            unsigned int unpack = theDestination | (theBuffer->m_unk04 << 16) | format;

            thePacket[0] = ((unsigned long long)(int)((address << 4) >> 4) << 32)
                           | 0x30000000 | count;
            thePacket[1] = ((unsigned long long)(int)unpack << 32) | 0x01000101;
            return thePacket + 2;
        }
        }
    }
    return thePacket;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002261B8);
#endif

void func_00226278(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theTopLeft,
                   const I3dVector theBottomLeft, const I3dVector theTopRight,
                   const I3dVector theBottomRight)
{
    I3dVector normals[4] ALIGNED(16);
    I3dMatrix matrix ALIGNED(16);
    register const float *topRight PS2_REG("$17") = theTopRight;
    register const float *bottomRight PS2_REG("$16") = theBottomRight;
    I3dVector *normal;
    int remaining = 3;
    unsigned int column = 0;

    func_00236AF0(normals[0], theTopLeft, topRight);
    func_00236AF0(normals[1], topRight, bottomRight);
    func_00236AF0(normals[2], bottomRight, theBottomLeft);
    normal = normals;
    func_00236AF0(normals[3], theBottomLeft, theTopLeft);

    do {
        float z;

        func_00236B38(*normal, *normal);
        --remaining;
        matrix[0][column] = (*normal)[0];
        matrix[1][column] = (*normal)[1];
        z = (*normal)[2];
        matrix[3][column] = 0.0f;
        ++normal;
        matrix[2][column] = z;
        ++column;
    } while (remaining >= 0);

    func_00236D30(theOut, matrix, theIn);
}

I3dMatrix *func_00226370(I3dViewState *theView)
{
    return &theView->m_unkE0;
}

I3dMatrix *func_00226380(I3dViewState *theView)
{
    return &theView->m_unk220;
}

I3dMatrix *func_00226390(I3dViewState *theView)
{
    return &theView->m_unk2A0;
}

I3dMatrix *func_002263A0(I3dViewState *theView)
{
    return &theView->m_unk3A0;
}

float func_002263B0(float theStart, float theEnd, float theWeight)
{
    return theStart + (theEnd - theStart) * theWeight;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303520);

void func_002263C0(float *theFirst, float *theSecond, float theFirstPoint,
                   float theStart, float theEnd, float theSecondPoint,
                   float theStartValue, float theEndValue)
{
    float theScale = 1.0f / (theEnd - theStart);

    *theFirst = ((theFirstPoint - theStart) * theEndValue
                 + (theEnd - theFirstPoint) * theStartValue) * theScale;
    *theSecond = ((theSecondPoint - theStart) * theEndValue
                  + (theEnd - theSecondPoint) * theStartValue) * theScale;
}

void func_00226410(I3dViewBounds *theBounds)
{
    float minX = theBounds->m_minX;
    float maxX = theBounds->m_maxX;
    float minY;
    float maxY;

    if (maxX < minX + 0.5f) {
        float center = (minX + maxX) * 0.5f;
        theBounds->m_minX = center - 0.25f;
        theBounds->m_maxX = center + 0.25f;
    }

    minY = theBounds->m_minY;
    maxY = theBounds->m_maxY;
    if (maxY < minY + 0.5f) {
        float center = (minY + maxY) * 0.5f;
        theBounds->m_minY = center - 0.25f;
        theBounds->m_maxY = center + 0.25f;
    }
}

void func_00226498(I3dViewBounds *theBounds)
{
    float minSpan = theBounds->m_unk00 * 0.0001f;
    float minX = theBounds->m_minX;
    float maxX = theBounds->m_maxX;
    float minY;
    float maxY;

    if (maxX < minX + minSpan) {
        float center = (minX + maxX) * 0.5f;
        float halfSpan = minSpan * 0.5f;
        theBounds->m_minX = center - halfSpan;
        theBounds->m_maxX = center + halfSpan;
    }

    minY = theBounds->m_minY;
    maxY = theBounds->m_maxY;
    if (maxY < minY + minSpan) {
        float center = (minY + maxY) * 0.5f;
        float halfSpan = minSpan * 0.5f;
        theBounds->m_minY = center - halfSpan;
        theBounds->m_maxY = center + halfSpan;
    }
}

void func_00226530(I3dViewBounds *theBounds) {
    (void)theBounds;
}

void func_00226538(const I3dVector theSourceMax, const I3dVector theSourceMin,
                   const I3dVector theTargetMax, const I3dVector theTargetMin, I3dMatrix theMatrix)
{
    float targetMinX = theTargetMin[0];
    float sourceMaxX = theSourceMax[0];
    float sourceMinX = theSourceMin[0];
    float targetMaxX = theTargetMax[0];
    float offsetX = sourceMaxX * targetMinX - sourceMinX * targetMaxX;
    float sourceMaxY = theSourceMax[1];
    float sourceMinY = theSourceMin[1];
    float spanX = sourceMaxX - sourceMinX;
    float targetSpanX = targetMaxX - targetMinX;
    float spanY = sourceMaxY - sourceMinY;
    float targetMinY = theTargetMin[1];
    float one = 1.0f;
    float targetMaxY = theTargetMax[1];
    float offsetY = sourceMaxY * targetMinY - sourceMinY * targetMaxY;
    float invX = one / spanX;
    register float sourceMaxZ PS2_REG("$f12") = theSourceMax[2];
    float sourceMinZ = theSourceMin[2];
    float targetMinZ = theTargetMin[2];
    float targetMaxZ = theTargetMax[2];
    float spanZ = sourceMaxZ - sourceMinZ;
    float invY = one / spanY;
    float targetSpanZ = targetMaxZ - targetMinZ;
    float offsetZ = sourceMaxZ * targetMinZ - sourceMinZ * targetMaxZ;
    float targetSpanY = targetMaxY - targetMinY;
    float scaleX = targetSpanX * invX;
    float translateX = offsetX * invX;
    float invZ = one / spanZ;
    float scaleY = targetSpanY * invY;
    float translateY = offsetY * invY;
    float scaleZ = targetSpanZ * invZ;
    float translateZ = offsetZ * invZ;

    theMatrix[3][3] = one;
    theMatrix[0][1] = 0.0f;
    theMatrix[0][2] = 0.0f;
    theMatrix[0][3] = 0.0f;
    theMatrix[1][0] = 0.0f;
    theMatrix[1][2] = 0.0f;
    theMatrix[1][3] = 0.0f;
    theMatrix[2][0] = 0.0f;
    theMatrix[2][1] = 0.0f;
    theMatrix[2][3] = 0.0f;
    theMatrix[3][0] = translateX;
    theMatrix[0][0] = scaleX;
    theMatrix[3][1] = translateY;
    theMatrix[1][1] = scaleY;
    theMatrix[3][2] = translateZ;
    theMatrix[2][2] = scaleZ;
}

// NON_MATCHING: 46/111 differ, 1 reloc differs, 44 edits
#ifdef NON_MATCHING
void func_00226628(const I3dVector theSourceMax, const I3dVector theSourceMin,
                   const I3dVector theClippedMax, const I3dVector theClippedMin,
                   const I3dVector theTargetMax, const I3dVector theTargetMin,
                   I3dMatrix theFull, I3dMatrix theClipped)
{
    if (theFull != 0) {
        float targetMinX = theClippedMin[0];
        float sourceMaxX = theSourceMax[0];
        float sourceMinX = theSourceMin[0];
        float targetMaxX = theClippedMax[0];
        float offsetX = sourceMaxX * targetMinX - sourceMinX * targetMaxX;
        float spanX = sourceMaxX - sourceMinX;
        float sourceMinY = theSourceMin[1];
        float sourceMaxZ = theSourceMax[2];
        float targetMinY = theClippedMin[1];
        float sourceMaxY = theSourceMax[1];
        float targetSpanX = targetMaxX - targetMinX;
        float spanY = sourceMaxY - sourceMinY;
        float one = 1.0f;
        float sourceMinZ = theSourceMin[2];
        float targetMaxY = theClippedMax[1];
        float targetMaxZ = theClippedMax[2];
        float invX = one / spanX;
        float targetMinZ = theClippedMin[2];
        float offsetY = sourceMaxY * targetMinY - sourceMinY * targetMaxY;
        float spanZ = sourceMaxZ - sourceMinZ;
        float invY = one / spanY;
        float scaleX = sourceMaxZ * targetSpanX * invX;
        float targetSpanY = targetMaxY - targetMinY;
        float depthSpan = targetMinZ - targetMaxZ;
        float offsetZ = targetMaxZ * sourceMaxZ - targetMinZ * sourceMinZ;
        float scaleY = sourceMaxZ * targetSpanY * invY;
        float translateZ = sourceMaxZ * sourceMinZ * depthSpan;
        float invZ = one / spanZ;
        float translateX = offsetX * invX;
        float scaleZ = offsetZ * invZ;
        float translateY = offsetY * invY;
        float finalTranslateZ = translateZ * invZ;

        theFull[2][3] = one;
        theFull[0][1] = 0.0f;
        theFull[0][2] = 0.0f;
        theFull[0][3] = 0.0f;
        theFull[1][0] = 0.0f;
        theFull[1][2] = 0.0f;
        theFull[1][3] = 0.0f;
        theFull[3][0] = 0.0f;
        theFull[3][1] = 0.0f;
        theFull[3][3] = 0.0f;
        theFull[2][0] = translateX;
        theFull[0][0] = scaleX;
        theFull[2][1] = translateY;
        theFull[1][1] = scaleY;
        theFull[2][2] = scaleZ;
        theFull[3][2] = finalTranslateZ;
    }
    if (theClipped != 0) {
        I3dVector max ALIGNED(16);
        I3dVector min ALIGNED(16);
        float inset;

        func_00236980(max, theTargetMax);
        func_00236980(min, theTargetMin);
        inset = (max[2] - min[2]) * (1.0f / 4096.0f);
        max[2] -= inset;
        min[2] += inset;
        func_00226538(theClippedMax, theClippedMin, max, min, theClipped);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00226628);
#endif

void func_002267E8(const I3dVector theSourceMax, const I3dVector theSourceMin,
                   const I3dVector theClippedMax, const I3dVector theClippedMin,
                   const I3dVector theTargetMax, const I3dVector theTargetMin,
                   I3dMatrix theFull, I3dMatrix theClipped)
{
    if (theFull != 0) {
        func_00226538(theSourceMax, theSourceMin, theClippedMax, theClippedMin, theFull);
    }
    if (theClipped != 0) {
        I3dVector max ALIGNED(16);
        I3dVector min ALIGNED(16);
        float inset;

        func_00236980(max, theTargetMax);
        func_00236980(min, theTargetMin);
        inset = (max[2] - min[2]) * (1.0f / 4096.0f);
        max[2] -= inset;
        min[2] += inset;
        func_00226538(theClippedMax, theClippedMin, max, min, theClipped);
    }
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002268B0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00226920);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00226AD8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00226C18);

// NON_MATCHING: 25/479 differ, 23 edits
#ifdef NON_MATCHING
extern void func_00226628(const I3dVector, const I3dVector, const I3dVector,
                          const I3dVector, const I3dVector, const I3dVector,
                          I3dMatrix, I3dMatrix);
extern void func_00226278(I3dMatrix, I3dMatrix, const I3dVector,
                          const I3dVector, const I3dVector, const I3dVector);
extern void func_00228C38(I3dVector [2], const I3dMatrix);
extern void func_00236A68(I3dVector, const I3dVector);
I3dViewState *func_00226C58(I3dDraw *theDraw, const I3dViewParams *theParams, const I3dMatrix *theMatrix)
{
    I3dViewState *view = (I3dViewState *)func_0021F280(theDraw, 0x40);
    I3dViewBounds origScreen;
    I3dViewBounds screenBounds;
    I3dViewBounds viewBounds;
    I3dMatrix work1 ALIGNED(16);
    I3dMatrix work2 ALIGNED(16);
    I3dMatrix zMat ALIGNED(16);
    float left;
    float right;
    float top;
    float bottom;

    func_00236990(view->m_unkE0, *theMatrix);
    screenBounds = theParams->m_screen;
    screenBounds.m_unk00 *= 0.0625f;
    screenBounds.m_unk04 *= 0.0625f;

    __builtin_memcpy(&viewBounds, theParams, 0x18);

    origScreen = screenBounds;
    func_00226410(&screenBounds);
    func_00226498(&viewBounds);

    func_002263C0(&left, &right, 64.0f,
                  screenBounds.m_minX + screenBounds.m_unk18,
                  screenBounds.m_maxX + screenBounds.m_unk18,
                  4031.9375f, viewBounds.m_minX, viewBounds.m_maxX);
    func_002263C0(&top, &bottom, 64.0f,
                  screenBounds.m_minY + screenBounds.m_unk1C,
                  screenBounds.m_maxY + screenBounds.m_unk1C,
                  4031.9375f, viewBounds.m_minY, viewBounds.m_maxY);

    {
        float spanX = screenBounds.m_maxX - screenBounds.m_minX;
        float spanY = screenBounds.m_maxY - screenBounds.m_minY;

        work1[2][2] = -1.0f;
        work1[3][2] = 1.0f;
        work1[0][0] = left;
        work1[1][0] = right;
        work1[0][1] = top;
        work1[1][1] = bottom;
        work1[0][2] = viewBounds.m_unk00;
        work1[1][2] = viewBounds.m_unk04;
        work2[0][0] = 64.0f;
        work2[1][0] = 4031.9375f;
        work2[0][1] = 64.0f;
        work2[1][1] = 4031.9375f;
        work2[0][2] = screenBounds.m_unk00;
        work2[1][2] = screenBounds.m_unk04;
        work1[3][0] = spanX / (spanX + 2.0f);
        work1[3][1] = spanY / (spanY + 2.0f);
        work1[2][0] = -work1[3][0];
        work1[2][1] = -work1[3][1];
        func_00226628(work1[0], work1[1], work1[2], work1[3],
                      work2[0], work2[1], view->m_unk160, view->m_unk1E0);
        func_00236D30(view->m_unk1A0, view->m_unk160, (I3dVector *)*theMatrix);

        {
            float offX = screenBounds.m_unk18;
            float offY = screenBounds.m_unk1C;

            work1[0][0] = viewBounds.m_minX;
            work1[1][0] = viewBounds.m_maxX;
            work1[0][1] = viewBounds.m_minY;
            work1[1][1] = viewBounds.m_maxY;
            work1[0][2] = viewBounds.m_unk00;
            work1[1][2] = viewBounds.m_unk04;
            work2[0][0] = screenBounds.m_minX + offX;
            work2[1][0] = screenBounds.m_maxX + offX;
            work2[0][1] = screenBounds.m_minY + offY;
            work2[1][1] = screenBounds.m_maxY + offY;
            work2[0][2] = screenBounds.m_unk00;
            work2[1][2] = screenBounds.m_unk04;
            func_00226628(work1[0], work1[1], work1[2], work1[3],
                          work2[0], work2[1], view->m_unk220, view->m_unk2A0);
            func_00236D30(view->m_unk260, view->m_unk220, (I3dVector *)*theMatrix);
        }

        {
            float weight = theDraw->m_unk12128;
            float offX;
            float offY;

            work1[0][0] = func_002263B0(viewBounds.m_minX, left, weight);
            work1[1][0] = func_002263B0(viewBounds.m_maxX, right, weight);
            work1[0][1] = func_002263B0(viewBounds.m_minY, top, weight);
            work1[1][1] = func_002263B0(viewBounds.m_maxY, bottom, weight);
            offX = screenBounds.m_unk18;
            work1[0][2] = viewBounds.m_unk00;
            work1[1][2] = viewBounds.m_unk04;
            work2[0][0] = func_002263B0(screenBounds.m_minX + offX, 64.0f, weight);
            work2[1][0] = func_002263B0(screenBounds.m_maxX + offX, 4031.9375f, weight);
            offY = screenBounds.m_unk1C;
            work2[0][1] = func_002263B0(screenBounds.m_minY + offY, 64.0f, weight);
            work2[1][1] = func_002263B0(screenBounds.m_maxY + offY, 4031.9375f, weight);
            work2[0][2] = screenBounds.m_unk00;
            work2[1][2] = screenBounds.m_unk04;
            func_00226628(work1[0], work1[1], work1[2], work1[3],
                          work2[0], work2[1], view->m_unk120, view->m_unkA0);
            func_00228C38((I3dVector *)view->m_unk80, view->m_unkA0);
            func_00236D30(view->m_unk40, view->m_unk120, (I3dVector *)*theMatrix);
            func_00236D30(view->m_unk00, view->m_unkA0, view->m_unk40);
        }
    }

    work1[0][0] = viewBounds.m_minX;
    work1[0][1] = viewBounds.m_minY;
    work1[0][2] = viewBounds.m_unk00;
    work1[1][0] = viewBounds.m_minX;
    work1[1][1] = viewBounds.m_maxY;
    work1[1][2] = viewBounds.m_unk00;
    work1[2][0] = viewBounds.m_maxX;
    work1[2][1] = viewBounds.m_minY;
    work1[2][2] = viewBounds.m_unk00;
    work1[3][0] = viewBounds.m_maxX;
    work1[3][1] = viewBounds.m_maxY;
    work1[3][2] = viewBounds.m_unk00;
    func_00226278(view->m_unk2E0, (I3dVector *)*theMatrix,
                  work1[0], work1[1], work1[2], work1[3]);

    work2[0][0] = left;
    work2[0][1] = top;
    work2[0][2] = viewBounds.m_unk00;
    work2[1][0] = left;
    work2[1][1] = bottom;
    work2[1][2] = viewBounds.m_unk00;
    work2[2][0] = right;
    work2[2][1] = top;
    work2[2][2] = viewBounds.m_unk00;
    work2[3][0] = right;
    work2[3][1] = bottom;
    work2[3][2] = viewBounds.m_unk00;
    func_00226278(view->m_unk320, (I3dVector *)*theMatrix,
                  work2[0], work2[1], work2[2], work2[3]);

    {
        float zFar = viewBounds.m_unk04;
        float zNear = viewBounds.m_unk00;
        float zSpan;

        func_00236960(zMat[0]);
        func_00236960(zMat[1]);
        zSpan = zFar - zNear;
        zMat[3][3] = 1.0f;
        zMat[2][0] = 1.0f;
        zMat[2][1] = -1.0f;
        zMat[2][2] = 1.0f / zSpan;
        zMat[3][1] = zFar;
        zMat[2][3] = 0.0f;
        zNear = -zNear;
        zMat[3][0] = zNear;
        zMat[3][2] = zNear / zSpan;
        func_00236D30(view->m_unk360, zMat, (I3dVector *)*theMatrix);
    }

    {
        register long long x1 PS2_REG("$13") = (int)origScreen.m_maxX;
        unsigned long long y1 = (unsigned long long)(int)origScreen.m_maxY << 48;
        unsigned long long x0 = (int)origScreen.m_minX;
        unsigned long long y0 = (unsigned long long)(int)origScreen.m_minY << 32;
        unsigned long long x0y1;
        unsigned long long y0x1;

        x1 <<= 16;
        x0y1 = x0 | y1;
        y0x1 = y0 | (unsigned long long)x1;
        view->m_unk3F0 = x0y1 | y0x1;
    }

    func_00236BD8(view->m_unk3A0, *theMatrix);
    func_00236B38((float *)&view->m_unk3E0, view->m_unk3A0[2]);
    func_00236A68((float *)&view->m_unk3E0, (const float *)&view->m_unk3E0);

    {
        unsigned int addr = func_0021F320(theDraw);
        I3dVifQuadword *qw;

        view->m_unk3F8 = (addr << 4) >> 4;
        qw = (I3dVifQuadword *)func_0021B490(
            func_0021B490((unsigned long long *)(__SIZE_TYPE__)addr, 0xA, 0x30,
                          (unsigned int)(__SIZE_TYPE__)view, 0x01000101, 0x6C0A8006),
            7, 0x60, 0, 0, 0x6C068000);
        qw[0].m_words[0] = 0x11;
        qw[0].m_words[1] = 2;
        qw[1].m_dwords[0] = 0x1000000000008001ULL;
        qw[1].m_dwords[1] = 0xE;
        qw[2].m_dwords[0] = view->m_unk3F0;
        qw[2].m_dwords[1] = 0x40;
        qw[3].m_words[1] = 0x3FA;
        qw[3].m_words[2] = 0x3F9;
        qw[3].m_words[0] = 0x190;
        func_00236980((float *)&qw[4], (const float *)&view->m_unk3E0);
        qw[5].m_words[0] = 0x190;
        qw[5].m_words[1] = 0x3EC;
        qw[5].m_words[2] = 0x3E2;
        qw[6].m_words[0] = 0x60028010;
        qw[6].m_words[1] = 0xA;
        qw[6].m_words[2] = 0;
        qw[6].m_words[3] = 0x14000001;
        qw += 7;
        func_0021F328(theDraw, (unsigned int)(__SIZE_TYPE__)qw);
    }

    return view;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00226C58);
#endif

// NON_MATCHING: 63/431 differ, 64 edits
#ifdef NON_MATCHING
extern void func_00228C38(I3dVector [2], const I3dMatrix);
extern void func_00236A68(I3dVector, const I3dVector);
I3dViewState *func_002273D8(I3dDraw *theDraw, const I3dViewParams *theParams, const I3dMatrix *theMatrix)
{
    I3dViewState *view = (I3dViewState *)func_0021F280(theDraw, 0x40);
    I3dViewBounds origScreen;
    I3dViewBounds screenBounds;
    I3dViewBounds viewBounds;
    union {
        I3dMatrix m;
        struct {
            I3dVector srcMax;
            I3dVector srcMin;
            I3dVector clipMax;
            I3dVector clipMin;
        } v;
    } work ALIGNED(16);
    I3dVector dstMax ALIGNED(16);
    I3dVector dstMin ALIGNED(16);
    float left;
    float right;
    float top;
    float bottom;

    func_00236990(view->m_unkE0, *theMatrix);
    screenBounds = theParams->m_screen;
    screenBounds.m_unk00 *= 0.0625f;
    screenBounds.m_unk04 *= 0.0625f;

    __builtin_memcpy(&viewBounds, theParams, 0x18);

    origScreen = screenBounds;
    func_00226410(&screenBounds);
    func_00226530(&viewBounds);

    func_002263C0(&left, &right, 64.0f,
                  screenBounds.m_minX + screenBounds.m_unk18,
                  screenBounds.m_maxX + screenBounds.m_unk18,
                  4031.9375f, viewBounds.m_minX, viewBounds.m_maxX);
    func_002263C0(&top, &bottom, 64.0f,
                  screenBounds.m_minY + screenBounds.m_unk1C,
                  screenBounds.m_maxY + screenBounds.m_unk1C,
                  4031.9375f, viewBounds.m_minY, viewBounds.m_maxY);

    {
        float spanX = screenBounds.m_maxX - screenBounds.m_minX;
        float spanY = screenBounds.m_maxY - screenBounds.m_minY;
        float clipX = spanX / (spanX + 2.0f);
        float clipY = spanY / (spanY + 2.0f);

        work.v.clipMax[2] = -1.0f;
        work.v.clipMin[2] = 1.0f;
        work.v.srcMax[0] = left;
        work.v.srcMax[1] = top;
        work.v.srcMax[2] = viewBounds.m_unk00;
        work.v.srcMin[0] = right;
        work.v.srcMin[1] = bottom;
        work.v.srcMin[2] = viewBounds.m_unk04;
        dstMax[0] = 64.0f;
        dstMin[0] = 4031.9375f;
        dstMax[1] = 64.0f;
        dstMin[1] = 4031.9375f;
        dstMax[2] = screenBounds.m_unk00;
        dstMin[2] = screenBounds.m_unk04;
        work.v.clipMin[0] = clipX;
        work.v.clipMin[1] = clipY;
        work.v.clipMax[0] = -clipX;
        work.v.clipMax[1] = -clipY;
        func_002267E8(work.v.srcMax, work.v.srcMin, work.v.clipMax, work.v.clipMin,
                      dstMax, dstMin, view->m_unk160, view->m_unk1E0);
        func_00236D30(view->m_unk1A0, view->m_unk160, (I3dVector *)*theMatrix);

        {
            float offX = screenBounds.m_unk18;
            float offY = screenBounds.m_unk1C;
            float dst0x = screenBounds.m_minX + offX;
            float dst1x = screenBounds.m_maxX + offX;
            float dst0y = screenBounds.m_minY + offY;
            float dst1y = screenBounds.m_maxY + offY;

            dstMax[0] = dst0x;
            dstMin[0] = dst1x;
            work.v.srcMax[0] = viewBounds.m_minX;
            work.v.srcMin[0] = viewBounds.m_maxX;
            work.v.srcMax[1] = viewBounds.m_minY;
            work.v.srcMin[1] = viewBounds.m_maxY;
            work.v.srcMax[2] = viewBounds.m_unk00;
            work.v.srcMin[2] = viewBounds.m_unk04;
            dstMax[1] = dst0y;
            dstMin[1] = dst1y;
            dstMin[2] = screenBounds.m_unk04;
            dstMax[2] = screenBounds.m_unk00;
            func_002267E8(work.v.srcMax, work.v.srcMin, work.v.clipMax, work.v.clipMin,
                          dstMax, dstMin, view->m_unk220, view->m_unk2A0);
            func_00236D30(view->m_unk260, view->m_unk220, (I3dVector *)*theMatrix);
        }

        {
            float weight = theDraw->m_unk12128;
            float offX;
            float offY;

            work.v.srcMax[0] = func_002263B0(viewBounds.m_minX, left, weight);
            work.v.srcMin[0] = func_002263B0(viewBounds.m_maxX, right, weight);
            work.v.srcMax[1] = func_002263B0(viewBounds.m_minY, top, weight);
            work.v.srcMin[1] = func_002263B0(viewBounds.m_maxY, bottom, weight);
            offX = screenBounds.m_unk18;
            work.v.srcMax[2] = viewBounds.m_unk00;
            work.v.srcMin[2] = viewBounds.m_unk04;
            dstMax[0] = func_002263B0(screenBounds.m_minX + offX, 64.0f, weight);
            dstMin[0] = func_002263B0(screenBounds.m_maxX + offX, 4031.9375f, weight);
            offY = screenBounds.m_unk1C;
            dstMax[1] = func_002263B0(screenBounds.m_minY + offY, 64.0f, weight);
            dstMin[1] = func_002263B0(screenBounds.m_maxY + offY, 4031.9375f, weight);
            dstMax[2] = screenBounds.m_unk00;
            dstMin[2] = screenBounds.m_unk04;
            func_002267E8(work.v.srcMax, work.v.srcMin, work.v.clipMax, work.v.clipMin,
                          dstMax, dstMin, view->m_unk120, view->m_unkA0);
            func_00228C38((I3dVector *)view->m_unk80, view->m_unkA0);
            func_00236D30(view->m_unk40, view->m_unk120, (I3dVector *)*theMatrix);
            func_00236D30(view->m_unk00, view->m_unkA0, view->m_unk40);
        }
    }

    {
        float zFar = viewBounds.m_unk04;
        float zNear = viewBounds.m_unk00;
        float zSpan;

        func_00236960(work.m[0]);
        func_00236960(work.m[1]);
        zSpan = zFar - zNear;
        work.m[3][3] = 1.0f;
        work.m[2][0] = 1.0f;
        work.m[2][1] = -1.0f;
        work.m[2][2] = 1.0f / zSpan;
        work.m[3][1] = zFar;
        work.m[2][3] = 0.0f;
        zNear = -zNear;
        work.m[3][0] = zNear;
        work.m[3][2] = zNear / zSpan;
        func_00236D30(view->m_unk360, work.m, (I3dVector *)*theMatrix);
    }

    {
        register long long x1 PS2_REG("$13") = (int)origScreen.m_maxX;
        unsigned long long y1 = (unsigned long long)(int)origScreen.m_maxY << 48;
        unsigned long long y0 = (unsigned long long)(int)origScreen.m_minY << 32;
        unsigned long long x0 = (int)origScreen.m_minX;
        unsigned long long y0x1;

        x1 <<= 16;
        y0x1 = y0 | (unsigned long long)x1;
        view->m_unk3F0 = (x0 | y1) | y0x1;
    }

    func_00236BD8(view->m_unk3A0, *theMatrix);
    func_00236B38((float *)&view->m_unk3E0, view->m_unk3A0[2]);
    func_00236A68((float *)&view->m_unk3E0, (const float *)&view->m_unk3E0);

    {
        unsigned int addr = func_0021F320(theDraw);
        I3dVifQuadword *qw;

        view->m_unk3F8 = (addr << 4) >> 4;
        qw = (I3dVifQuadword *)func_0021B490(
            func_0021B490((unsigned long long *)(__SIZE_TYPE__)addr, 0xA, 0x30,
                          (unsigned int)(__SIZE_TYPE__)view, 0x01000101, 0x6C0A8006),
            7, 0x60, 0, 0, 0x6C068000);
        qw[0].m_words[0] = 0x11;
        qw[0].m_words[1] = 2;
        qw[1].m_dwords[0] = 0x1000000000008001ULL;
        qw[1].m_dwords[1] = 0xE;
        qw[2].m_dwords[0] = view->m_unk3F0;
        qw[2].m_dwords[1] = 0x40;
        qw[3].m_words[1] = 0x3FA;
        qw[3].m_words[2] = 0x3F9;
        qw[3].m_words[0] = 0x190;
        func_00236980((float *)&qw[4], (const float *)&view->m_unk3E0);
        qw[5].m_words[0] = 0x190;
        qw[5].m_words[1] = 0x3EC;
        qw[5].m_words[2] = 0x3E2;
        qw[6].m_words[0] = 0x60028010;
        qw[6].m_words[1] = 0xA;
        qw[6].m_words[2] = 0;
        qw[6].m_words[3] = 0x14000001;
        qw += 7;
        func_0021F328(theDraw, (unsigned int)(__SIZE_TYPE__)qw);
    }

    return view;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002273D8);
#endif

void func_00227A98(I3dTextureCacheNode *theNode, int theList)
{
    __SIZE_TYPE__ offset = theList * sizeof(I3dTextureCacheLink);
    I3dTextureCacheLink *nodeLink = (I3dTextureCacheLink *)(offset + (__SIZE_TYPE__)theNode->m_links);
    I3dTextureCacheNode *prev = nodeLink->m_prev;
    I3dTextureCacheLink *prevLink = (I3dTextureCacheLink *)(offset + (__SIZE_TYPE__)prev->m_links);
    I3dTextureCacheLink *nextLink;

    prevLink->m_next = nodeLink->m_next;
    nextLink = (I3dTextureCacheLink *)(offset + (__SIZE_TYPE__)nodeLink->m_next->m_links);
    nodeLink->m_next = theNode;
    nextLink->m_prev = prev;
    nodeLink->m_prev = theNode;
}

void func_00227AC8(I3dTextureCacheNode *theNode, int theList, I3dTextureCacheNode *theAnchor)
{
    __SIZE_TYPE__ offset = theList * sizeof(I3dTextureCacheLink);
    I3dTextureCacheLink *anchorLink = (I3dTextureCacheLink *)(offset + (__SIZE_TYPE__)theAnchor->m_links);
    I3dTextureCacheLink *nodeLink = (I3dTextureCacheLink *)(offset + (__SIZE_TYPE__)theNode->m_links);
    I3dTextureCacheNode *next = anchorLink->m_next;

    nodeLink->m_next = next;
    next->m_links[theList].m_prev = theNode;
    anchorLink->m_next = theNode;
    nodeLink->m_prev = theAnchor;
}

void func_00227AF0(I3dTextureCacheNode *theNode, int theList, I3dTextureCacheNode *theAnchor)
{
    __SIZE_TYPE__ offset = theList * sizeof(I3dTextureCacheLink);
    I3dTextureCacheLink *nodeLink = (I3dTextureCacheLink *)(offset + (__SIZE_TYPE__)theNode->m_links);
    I3dTextureCacheLink *anchorLink = (I3dTextureCacheLink *)(offset + (__SIZE_TYPE__)theAnchor->m_links);
    I3dTextureCacheNode *prev = nodeLink->m_prev;
    I3dTextureCacheLink *prevLink = (I3dTextureCacheLink *)(offset + (__SIZE_TYPE__)prev->m_links);
    I3dTextureCacheLink *nextLink;
    I3dTextureCacheNode *next;

    prevLink->m_next = nodeLink->m_next;
    nextLink = (I3dTextureCacheLink *)(offset + (__SIZE_TYPE__)nodeLink->m_next->m_links);
    nodeLink->m_next = theNode;
    nextLink->m_prev = prev;

    next = anchorLink->m_next;
    nodeLink->m_next = next;
    next->m_links[theList].m_prev = theNode;
    anchorLink->m_next = theNode;
    nodeLink->m_prev = theAnchor;
}

void func_00227B38(I3dTextureCacheNode *theNode, I3dTextureResource *theResource)
{
    theNode->m_unk40 = theResource;
    theNode->m_unk30 = (theNode->m_unk30 & ~1U) | 0x10;
    func_00227C58(theResource, theNode);
}

void func_00227B70(I3dTextureCacheNode *theNode)
{
    I3dTextureResource *resource = theNode->m_unk40;

    theNode->m_unk30 = (theNode->m_unk30 & ~0x10U) | 1;
    if (resource != 0) {
        func_00227C58(resource, 0);
        theNode->m_unk40 = 0;
    }
}

int func_00227BC0(I3dTextureCacheNode *theNode)
{
    unsigned int index = 0;
    I3dTextureCacheLink *link = theNode->m_links;

    do {
        link->m_next = theNode;
        ++index;
        link->m_prev = theNode;
        ++link;
    } while (index < sizeof(theNode->m_links) / sizeof(*link));

    theNode->m_unk30 = 1;
    theNode->m_unk34 = 0;
    theNode->m_unk38 = 0;
    theNode->m_unk3C = 0;
    theNode->m_unk40 = 0;
    return 0;
}

int func_00227C08(I3dTextureCacheNode *theNode)
{
    unsigned int index;

    for (index = 0; index < sizeof(theNode->m_links) / sizeof(theNode->m_links[0]); ++index) {
        func_00227A98(theNode, index);
    }
    return 0;
}

void func_00227C58(I3dTextureResource *theResource, I3dTextureCacheNode *theNode)
{
    theResource->m_cacheNode = theNode;
}

int func_00227C60(I3dTextureResource *theResource)
{
    I3dTextureCacheNode *node = theResource->m_cacheNode;

    if (node != 0) {
        func_00227B70(node);
    }
    return 0;
}

int func_00227C90(I3dTextureResource *theResource)
{
    theResource->m_unk00 = 0;
    theResource->m_unk04 = 0;
    theResource->m_cacheNode = 0;
    theResource->m_unk0C = 0;
    return 0;
}

int func_00227CA8(I3dTextureResource *theResource)
{
    func_00227C60(theResource);
    return 0;
}

I3dTextureCacheNode *func_00227CC8(I3dTextureCache *theCache, int theSize, I3dTextureCacheNode *theAnchor)
{
    unsigned int index = theCache->m_unk60 - 1;
    I3dTextureCacheNode **entries = theCache->m_unk5C;
    I3dTextureCacheNode *node;

    theCache->m_unk60 = index;
    __builtin_memcpy(&node, &entries[index], sizeof(node));
    func_00227BC0(node);
    node->m_unk38 = theSize;
    func_00227AC8(node, 0, theAnchor);
    func_00227AC8(node, 1, theCache->m_sentinel.m_links[1].m_prev);
    return node;
}

int func_00227D58(I3dTextureCache *theCache, I3dTextureCacheNode *theNode)
{
    unsigned int index;
    I3dTextureCacheNode **entries;

    func_00227B70(theNode);
    func_00227C08(theNode);
    index = theCache->m_unk60;
    entries = theCache->m_unk5C;
    __builtin_memcpy(&entries[index], &theNode, sizeof(theNode));
    ++theCache->m_unk60;
    return 0;
}

void func_00227DB8(I3dTextureCache *theCache, I3dTextureCacheNode *theNode)
{
    theNode->m_unk30 |= 0x1000U;
    func_00227AC8(theNode, 3, &theCache->m_sentinel);
}

void func_00227DE8(I3dTextureCache *theCache, I3dTextureCacheNode *theNode)
{
    theNode->m_unk30 |= 0x100U;
    func_00227AC8(theNode, 2, &theCache->m_sentinel);
    theCache->m_unk08 += theNode->m_unk38;
}

int func_00227E40(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *node = theCache->m_sentinel.m_links[3].m_next;
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;

    if (node != sentinel) {
        do {
            I3dTextureCacheNode *next = node->m_links[3].m_next;

            node->m_unk30 &= ~0x1000u;
            func_00227A98(node, 3);
            node = next;
        } while (node != sentinel);
    }
    return 0;
}

int func_00227EA8(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *node = theCache->m_sentinel.m_links[2].m_next;
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;

    if (node != sentinel) {
        do {
            I3dTextureCacheNode *next = node->m_links[2].m_next;

            node->m_unk30 &= ~0x100u;
            func_00227A98(node, 2);
            theCache->m_unk08 -= node->m_unk38;
            node = next;
        } while (node != sentinel);
    }
    return 0;
}

int func_00227F30(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *node = theCache->m_sentinel.m_links[4].m_next;
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;

    if (node != sentinel) {
        do {
            I3dTextureCacheNode *next = node->m_links[4].m_next;

            node->m_unk30 &= ~0x10000u;
            func_00227A98(node, 4);
            node = next;
        } while (node != sentinel);
    }
    return 0;
}

int func_00227F98(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *node = theCache->m_sentinel.m_links[5].m_next;
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;

    if (node != sentinel) {
        do {
            I3dTextureCacheNode *next = node->m_links[5].m_next;

            node->m_unk30 &= ~0x100000u;
            func_00227A98(node, 5);
            node = next;
        } while (node != sentinel);
    }
    return 0;
}

int func_00228000(I3dTextureCache *theCache, I3dTextureCacheNode *theNode,
                  I3dTextureResource *theResource)
{
    register int result PS2_REG("$13") = 0xF;
    unsigned int resourceSize = theResource->m_unk04;
    unsigned int nodeSize = theNode->m_unk38;

    if (nodeSize < resourceSize) {
        goto done;
    }
    if (resourceSize < nodeSize) {
        I3dTextureCacheNode *remainder = func_00227CC8(theCache, nodeSize - resourceSize, theNode);

        result = 1;
        if (remainder == 0) {
            goto done;
        }
        theNode->m_unk38 = resourceSize;
    }
    func_00227B38(theNode, theResource);
    theNode->m_unk30 |= 0x10000;
    func_00227AC8(theNode, 4, &theCache->m_sentinel);
    result = 0;
done:
    return result;
}

I3dTextureCacheNode *func_002280A8(I3dTextureCache *theCache, I3dTextureCacheNode *theAnchor,
                                  I3dTextureCacheNode *theEnd)
{
    I3dTextureCacheNode *node = theAnchor->m_links[0].m_next;

    if (node != theEnd) {
        do {
            unsigned int size = node->m_unk38;
            I3dTextureCacheNode *next = node->m_links[0].m_next;

            theAnchor->m_unk38 += size;
            func_00227D58(theCache, node);
            node = next;
        } while (node != theEnd);
    }
    func_00227B70(theAnchor);
    func_00227AF0(theAnchor, 1, theCache->m_sentinel.m_links[1].m_prev);
    return theAnchor;
}

I3dTextureCacheNode *func_00228138(I3dTextureCache *theCache, I3dTextureCacheNode *theNode)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    unsigned int size = 0;
    I3dTextureCacheNode *node = sentinel->m_links[3].m_next;

    if (node != sentinel) {
        do {
            unsigned int nodeSize = node->m_unk38;
            I3dTextureCacheNode *next = node->m_links[3].m_next;

            size += nodeSize;
            func_00227D58(theCache, node);
            node = next;
        } while (node != sentinel);
    }
    return func_00227CC8(theCache, size, theNode);
}

I3dTextureCacheNode *func_002281C0(I3dTextureCache *theCache, unsigned int theSize,
                                  I3dTextureCacheNode *theAnchor)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    I3dTextureCacheNode *node;
    unsigned int size = 0;
    int enough = 0;

    func_00227E40(theCache);
    node = sentinel->m_links[1].m_prev;
    if (sentinel != node) {
        do {
            int flags = node->m_unk30;
            I3dTextureCacheNode *previous = node->m_links[1].m_prev;
            unsigned char locked = (flags >> 8) & 1;

            if (!locked && (flags & 1)) {
                func_00227DB8(theCache, node);
                size += node->m_unk38;
                if (size >= theSize) {
                    enough = 1;
                    break;
                }
            }
            node = previous;
        } while (sentinel != node);
    }
    if (!enough) {
        node = sentinel->m_links[1].m_prev;
        if (sentinel != node) {
            do {
                int flags = node->m_unk30;
                I3dTextureCacheNode *previous = node->m_links[1].m_prev;
                unsigned char locked = (flags >> 8) & 1;

                if (!locked && !(flags & 1)) {
                    func_00227DB8(theCache, node);
                    size += node->m_unk38;
                    if (size >= theSize) {
                        enough = 1;
                        break;
                    }
                }
                node = previous;
            } while (sentinel != node);
        }
    }
    if (enough) {
        return func_00228138(theCache, theAnchor);
    }
    return 0;
}

int func_00228320(I3dTextureCache *theCache, I3dTextureCacheNode *theNode, unsigned int theSize)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    unsigned int size = 0;
    I3dTextureCacheNode *node = theNode;
    register unsigned char available PS2_REG("$15");

    if (theNode != sentinel) {
        available = ((int)theNode->m_unk30 >> 12) & 1;
        if (available) {
            do {
                size += node->m_unk38;
                if (size >= theSize) {
                    return 1;
                }
                node = node->m_links[0].m_next;
                if (node == sentinel) {
                    break;
                }
                available = ((int)node->m_unk30 >> 12) & 1;
            } while (available);
        }
    }
    theNode = theNode->m_links[0].m_prev;
    if (theNode != sentinel) {
        available = ((int)theNode->m_unk30 >> 12) & 1;
        if (available) {
            do {
                size += theNode->m_unk38;
                if (size >= theSize) {
                    return 1;
                }
                theNode = theNode->m_links[0].m_prev;
                if (theNode == sentinel) {
                    break;
                }
                available = ((int)theNode->m_unk30 >> 12) & 1;
            } while (available);
        }
    }
    return 0;
}

// NON_MATCHING: 58/75 differ, 33 edits
#ifdef NON_MATCHING
void func_002283E8(I3dTextureCache *theCache, I3dTextureCacheNode *theNode, unsigned int theSize,
                  I3dTextureCacheNode **theFirst, I3dTextureCacheNode **theEnd)
{
    I3dTextureCacheNode *sentinel;
    register I3dTextureCacheNode *previous PS2_REG("$14");
    register I3dTextureCacheNode *end PS2_REG("$12");
    register unsigned int flags PS2_REG("$9");
    register unsigned int endFlags PS2_REG("$14");
    register unsigned int total PS2_REG("$10");
    register unsigned int cost PS2_REG("$11");
    register unsigned int best PS2_REG("$4");
    register unsigned int size PS2_REG("$13");
    register unsigned char available PS2_REG("$15");

    *theFirst = 0;
    sentinel = &theCache->m_sentinel;
    *theEnd = 0;
    previous = theNode->m_links[0].m_prev;
    while (previous != sentinel) {
        available = ((int)previous->m_unk30 >> 12) & 1;
        if (!available) {
            break;
        }
        theNode = previous;
        previous = previous->m_links[0].m_prev;
    }

    flags = theNode->m_unk30;
    best = 0x7FFFFFFF;
    end = theNode;
    available = ((int)flags >> 12) & 1;
    cost = 0;
    total = 0;
    if (!available) {
        return;
    }
    do {
        endFlags = end->m_unk30;
        available = ((int)endFlags >> 12) & 1;
        if (!available) {
            goto testSize;
        }
        while (total < theSize) {
            size = end->m_unk38;
            cost = (endFlags & 1) ? cost : cost + size;
            end = end->m_links[0].m_next;
            total += size;
            endFlags = end->m_unk30;
            available = ((int)endFlags >> 12) & 1;
            if (!available) {
                goto testSize;
            }
        }

    record:
        if (cost < best) {
            *theFirst = theNode;
            best = cost;
            *theEnd = end;
            flags = theNode->m_unk30;
        }
        size = theNode->m_unk38;
        cost = (flags & 1) ? cost : cost - size;
        theNode = theNode->m_links[0].m_next;
        total -= size;
        flags = theNode->m_unk30;
        available = ((int)flags >> 12) & 1;
    } while (available);
    return;

testSize:
    if (total >= theSize) {
        goto record;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002283E8);
#endif

I3dTextureCacheNode *func_00228528(I3dTextureCache *theCache, I3dTextureResource *theResource)
{
    unsigned int size = 0;
    register I3dTextureCacheNode *node PS2_REG("$13") = theCache->m_sentinel.m_links[1].m_prev;
    register unsigned int required PS2_REG("$10") = theResource->m_unk04;
    register I3dTextureCacheNode *first PS2_REG("$11") = node;
    I3dTextureCacheNode *anchor = 0;
    I3dTextureCacheNode *sentinel;
    register I3dTextureCacheNode *result PS2_REG("$16");
    I3dTextureCacheNode *allocated;
    register unsigned int nodeSize PS2_REG("$14");

search:
    {
        register unsigned char occupied PS2_REG("$15") = ((int)node->m_unk30 >> 8) & 1;

        if (occupied) {
            goto reset;
        }
    }
    nodeSize = node->m_unk38;
    size += nodeSize;
    anchor = anchor ? anchor : node;
    if (size < required) {
        goto advance;
    }
    result = func_002280A8(theCache, anchor, node->m_links[0].m_next);

allocate:
    allocated = 0;
    if (result != 0) {
        func_00228B50(theCache, result);
        if (func_00228000(theCache, result, theResource) != 0) {
            result = 0;
        }
        allocated = result;
    }
    return allocated;

advance:
    node = node->m_links[0].m_next;
    sentinel = &theCache->m_sentinel;
    if (node == sentinel) {
        node = sentinel->m_links[0].m_next;
        size = 0;
        anchor = 0;
    }
    if (node != first) {
        goto search;
    }
    result = func_002281C0(theCache, required, sentinel);
    goto allocate;

reset:
    size = 0;
    anchor = 0;
    goto advance;
}

int func_00228618(I3dTextureCache *theCache)
{
    func_00227F30(theCache);
    func_00227F98(theCache);
    func_00227EA8(theCache);
    return 0;
}

// NON_MATCHING: 9/115 differ, 9 edits
#ifdef NON_MATCHING
extern void func_00227AF0(I3dTextureCacheNode *, int, I3dTextureCacheNode *);
extern void func_00227DE8(I3dTextureCache *, I3dTextureCacheNode *);
extern int func_00227E40(I3dTextureCache *);
extern I3dTextureCacheNode *func_00228528(I3dTextureCache *, I3dTextureResource *);
int func_00228650(I3dTextureCache *theCache, I3dTextureResource **theResources, unsigned int theCount)
{
    unsigned int size = theCache->m_unk08;
    unsigned int stamp = theCache->m_unk0C;
    unsigned int i = 0;
    unsigned int j;
    unsigned int k;

    ++stamp;
    theCache->m_unk0C = stamp;

    for (; i < theCount; ++i) {
        I3dTextureResource *res = theResources[i];
        I3dTextureCacheNode *node = res->m_cacheNode;
        unsigned char occupied = 0;

        if (node != 0) {
            occupied = ((int)node->m_unk30 >> 8) & 1;
        }
        if (!occupied && res->m_unk0C != stamp) {
            res->m_unk0C = stamp;
            size += res->m_unk04;
        }
    }

    if ((unsigned int)theCache->m_unk04 < size) {
        return 0xF;
    }

    func_00227E40(theCache);

    for (j = 0; j < theCount; ++j) {
        I3dTextureResource *res = theResources[j];
        I3dTextureCacheNode *node = res->m_cacheNode;

        theCache->m_unk64 += res->m_unk04;
        if (node != 0) {
            unsigned char occupied = ((int)node->m_unk30 >> 8) & 1;

            if (!occupied) {
                func_00227DE8(theCache, node);
                func_00227AF0(node, 1, &theCache->m_sentinel);
            }
        }
    }

    for (k = 0; k < theCount; ++k) {
        I3dTextureResource *res = theResources[k];
        I3dTextureCacheNode *node = res->m_cacheNode;

        if (node == 0) {
            node = func_00228528(theCache, res);

            func_00227C58(res, node);
            func_00227DE8(theCache, node);
            func_00227AF0(node, 1, &theCache->m_sentinel);
        }
    }

    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00228650);
#endif

int func_00228820(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    I3dTextureCacheNode *node = sentinel->m_links[0].m_next;
    unsigned int address = theCache->m_unk00;

    if (sentinel != node) {
        do {
            int flags = node->m_unk30;
            unsigned int newAddress = address;
            unsigned int oldAddress = node->m_unk34;
            unsigned int size = node->m_unk38;
            unsigned char used = (flags >> 16) & 1;

            node->m_unk34 = address;
            node->m_unk3C = oldAddress;
            address += size;
            if (used) {
                theCache->m_unk68 += size;
            } else if (!(flags & 1) && newAddress != oldAddress) {
                theCache->m_unk6C += size;
                node->m_unk30 |= 0x100000;
                if (newAddress < oldAddress) {
                    func_00227AC8(node, 5, theCache->m_sentinel.m_links[5].m_prev);
                } else {
                    func_00227AC8(node, 5, sentinel);
                }
            }
            node = node->m_links[0].m_next;
        } while (sentinel != node);
    }
    return 0;
}

I3dTextureCacheNode *func_00228920(I3dTextureCache *theCache)
{
    return func_00227CC8(theCache, theCache->m_unk04, &theCache->m_sentinel);
}

int func_00228940(I3dTextureCache *theCache, int value)
{
    theCache->m_unk00 = value;
    return func_00228970(theCache);
}

int func_00228958(I3dTextureCache *theCache, int value)
{
    theCache->m_unk04 = value;
    return func_00228970(theCache);
}

int func_00228970(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *sentinel;
    I3dTextureCacheNode *node;

    func_00227EA8(theCache);
    sentinel = &theCache->m_sentinel;
    node = sentinel->m_links[0].m_next;
    if (sentinel != node) {
        do {
            I3dTextureCacheNode *next = node->m_links[0].m_next;

            func_00227D58(theCache, node);
            node = next;
        } while (sentinel != node);
    }
    func_00228920(theCache);
    return 0;
}

int func_002289E0(I3dTextureCache *theCache)
{
    theCache->m_unk64 = 0;
    theCache->m_unk68 = 0;
    theCache->m_unk6C = 0;
    return 0;
}

// NON_MATCHING: 7/57 differ, 7 edits
#ifdef NON_MATCHING
int func_002289F8(I3dTextureCache *theCache, I3dTextureCacheNode *theNodes,
                  unsigned int theCount, I3dTextureCacheNode **theEntries)
{
    I3dTextureCacheNode *sentinel;
    unsigned int index;
    unsigned int sentinelFlags;

    theCache->m_unk00 = 0;
    sentinel = &theCache->m_sentinel;
    theCache->m_unk04 = 0;
    theCache->m_unk08 = 0;
    __builtin_memset(&theCache->m_unk0C, 0, sizeof(theCache->m_unk0C));
    index = 0;
    theCache->m_unk10 = theNodes;
    theCache->m_unk14 = theCount;
    func_00227BC0(sentinel);

    sentinelFlags = sentinel->m_unk30 | 0x01000000;
    __builtin_memcpy(&sentinel->m_unk30, &sentinelFlags, sizeof(sentinelFlags));
    __builtin_memcpy(&theCache->m_unk5C, &theEntries, sizeof(theEntries));
    theCache->m_unk60 = theCount;
    theCache->m_unk64 = 0;
    theCache->m_unk68 = 0;
    theCache->m_unk6C = 0;
    if (theCount != 0) {
        unsigned int count = theCache->m_unk60;
        I3dTextureCacheNode *node = theNodes;
        I3dTextureCacheNode **entry = theCache->m_unk5C;

        do {
            ++index;
            func_00227BC0(node);
            *entry = node;
            ++entry;
            ++node;
        } while (index < count);
    }
    func_00228920(theCache);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002289F8);
#endif

int func_00228AE0(I3dTextureCache *theCache)
{
    unsigned int index;

    for (index = 0; index < theCache->m_unk14; ++index) {
        func_00227C08(&theCache->m_unk10[index]);
    }
    func_00227C08(&theCache->m_sentinel);
    return 0;
}

int func_00228B50(I3dTextureCache *theCache, I3dTextureCacheNode *theNode)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    unsigned int size = theNode->m_unk38;
    I3dTextureCacheNode *node = theNode->m_links[0].m_next;

    if (node != sentinel) {
        do {
            I3dTextureCacheNode *next = node->m_links[0].m_next;
            if (!(node->m_unk30 & 1)) {
                break;
            }
            size += node->m_unk38;
            func_00227D58(theCache, node);
            node = next;
        } while (node != sentinel);
    }

    node = theNode->m_links[0].m_prev;
    if (node != sentinel) {
        do {
            I3dTextureCacheNode *prev = node->m_links[0].m_prev;
            if (!(node->m_unk30 & 1)) {
                break;
            }
            size += node->m_unk38;
            func_00227D58(theCache, node);
            node = prev;
        } while (node != sentinel);
    }

    theNode->m_unk38 = size;
    return 0;
}

void func_00228C08(I3dVector theVectors[2])
{
    func_00237180(theVectors[1]);
    func_00237180(theVectors[0]);
}

// NON_MATCHING: 9/16 differ, 6 edits
#ifdef NON_MATCHING
void func_00228C38(I3dVector theOut[2], const I3dMatrix theMatrix)
{
    register I3dVector *out PS2_REG("$4") = theOut;
    register const float (*matrix)[4] PS2_REG("$5") = theMatrix;
    register const float *translation PS2_REG("$14") = matrix[3];
    register float *diagonal PS2_REG("$15") = out[0];
    register const float *inTranslation PS2_REG("$5");
    register float x PS2_REG("$f1");
    register float y PS2_REG("$f2");
    register float z PS2_REG("$f0");

    ++out;
    diagonal[3] = 0.0f;
    y = matrix[1][1];
    z = matrix[2][2];
    x = matrix[0][0];
    diagonal[1] = y;
    inTranslation = translation;
    diagonal[2] = z;
    diagonal[0] = x;
    func_002372D0(out[0], inTranslation);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00228C38);
#endif

int func_00228C78(unsigned int theType)
{
    int result = 0;

    switch (theType) {
    case 0x0F:
        result = 2;
        break;
    case 0x10:
        result = 1;
        break;
    case 0x18:
        result = 3;
        break;
    default:
        break;
    }
    return result;
}

void func_00228CD0(I3dRenderList *theList)
{
    theList->m_unk00 = 0;
    theList->m_unk04 = 0;
    theList->m_unk08 = 0;
    theList->m_unk0C = 0;
    theList->m_unk10 = 0;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303600);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_0030366C);

// NON_MATCHING: 25/137 differ, 18 edits
#ifdef NON_MATCHING
extern unsigned long long *func_002291C8(unsigned long long *, const I3dViewState *,
                                         const I3dFogState *);
extern unsigned long long *func_00229380(unsigned long long *, I3dRenderStage *, const I3rItemEntry *,
                                         const I3dFogState *, const I3dLightState *, int, int);
extern unsigned long long *func_00229678(unsigned long long *, const I3rRenderItemEntryData *,
                                         const I3dViewState *, const I3dLightState *);
extern unsigned long long *func_00229B70(unsigned long long *, const I3rItemEntry *,
                                         const I3dViewState *, unsigned char *);
extern unsigned long long *func_0022A050(unsigned long long *, const I3rItemEntry *, const I3dFogState *,
                                         const I3rRenderItemAdjustment *, int, unsigned char, float);
extern const unsigned long long D_003037C0[2];
void func_00228CE8(I3dRenderBatch *theBatch, I3dRenderStage *theStage,
                   const I3rRenderItemAdjustment *theAdjustment)
{
    unsigned char flag;
    unsigned int i = 0;
    I3dDraw *draw = theStage->m_draw;
    const I3dViewState *view = theBatch->m_view;
    const I3dFogState *fog = theBatch->m_fog;
    I3rItem *item = theBatch->m_item;
    unsigned int texIndex = 0;
    const I3dLightState *light = theBatch->m_light;
    unsigned int startAddr = func_0021F320(draw);
    unsigned long long *packet;
    unsigned int count;

    theBatch->m_startOffset = (startAddr << 4) >> 4;
    packet = func_002291C8((unsigned long long *)(__SIZE_TYPE__)startAddr, view, fog);
    count = I3D_U24(item->m_data->m_unk4);
    if (count != 0) {
        do {
            const I3rItemEntry *entry = &item->m_data->m_entries[i];
            const I3rRenderItemEntryData *renderData = entry->m_renderData;
            int hasTexture = 0;
            int isNotFirst;

            flag = 0;
            theBatch->m_packetOffsets[i] = ((unsigned int)(__SIZE_TYPE__)packet << 4) >> 4;
            if (renderData->m_unk1C >= 0) {
                unsigned long long *texTag;

                hasTexture = 1;
                texTag = func_0021B260(theBatch->m_node, texIndex++);
                packet = func_0021B490(packet, 6, 0x30, (unsigned int)(__SIZE_TYPE__)texTag,
                                       0x01000101, 0x6C068001);
                packet = func_0021B490(packet, 0, 0x10, 0, 0x64018000, 0x11);
                packet = func_0021B490(packet, 1, 0x30, (unsigned int)(__SIZE_TYPE__)D_003037C0,
                                       6, 0x60028007);
            }
            isNotFirst = i != 0;
            ++i;
            packet = func_00229380(packet, theStage, entry, fog, light, hasTexture, isNotFirst);
            packet = func_00229678(packet, renderData, view, light);
            packet = func_00229B70(packet, entry, view, &flag);
            packet = func_0022A050(packet, entry, fog, theAdjustment, hasTexture, flag, 0.0f);
        } while (i < count);
    }
    func_0021F328(draw, (unsigned int)(__SIZE_TYPE__)packet);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00228CE8);
#endif

void func_00228F10(I3dRenderNode *theNode, I3dRenderNode *theAnchor)
{
    I3dRenderNode *next = theAnchor->m_next;

    next->m_prev = theNode;
    theNode->m_next = next;
    theNode->m_prev = theAnchor;
    theAnchor->m_next = theNode;
}

void func_00228F28(I3dRenderNode *theNode, I3dRenderNode *theAnchor)
{
    I3dRenderNode *next = theNode->m_next;
    I3dRenderNode *prev = theNode->m_prev;
    I3dRenderNode *anchorNext;

    next->m_prev = prev;
    prev->m_next = next;

    anchorNext = theAnchor->m_next;
    anchorNext->m_prev = theNode;
    theNode->m_next = anchorNext;
    theNode->m_prev = theAnchor;
    theAnchor->m_next = theNode;
}

// NON_MATCHING: 24/157 differ, 21 edits
#ifdef NON_MATCHING
extern void func_00228CE8(I3dRenderBatch *theBatch, I3dRenderStage *theStage, const I3rRenderItemAdjustment *theAdjustment);
typedef struct I3dRenderBatchKey { const I3dLightState *m_light; const I3dViewState *m_view; const I3dFogState *m_fog; const I3rItemEntry *m_item; unsigned int m_unk10; } I3dRenderBatchKey;
static __inline__ int sameBatch(const I3dRenderBatch *theBatch, const I3dRenderBatchKey *theKey) { if (theBatch->m_item != (const I3rItem *)theKey->m_item || theBatch->m_unk34 != theKey->m_unk10 || theBatch->m_light != theKey->m_light || theBatch->m_fog != theKey->m_fog || theBatch->m_view != theKey->m_view) { return 0; } return 1; }
I3dRenderCacheEntry *func_00228F50(I3dRenderStage *theStage, const I3rItemEntry *theItem,
                                   const I3rRenderItemAdjustment *theAdjustment)
{
    I3dRenderBatch *first = 0;
    unsigned int hash = 0;
    int useCache = 1;
    const I3rRenderItemInfo *info = (const I3rRenderItemInfo *)theItem->m_renderData;
    unsigned int index = 0;
    I3dDraw *draw;
    I3dRenderBatch *batch;
    unsigned int count;

    if (theAdjustment != 0) {
        if (theAdjustment->m_unk24 != 0 || theAdjustment->m_unk20 != 0.0f) {
            useCache = 0;
        }
    }

    if (useCache != 0) {
        I3dRenderBatchKey key;
        register const I3dLightState *light PS2_REG("$14") = theStage->m_unk82C;
        register const I3dViewState *view PS2_REG("$15") = theStage->m_unk834;
        register const I3dFogState *fog PS2_REG("$12") = theStage->m_unk830;
        register unsigned int sum PS2_REG("$13");

        sum = (unsigned int)(__SIZE_TYPE__)light + (unsigned int)(__SIZE_TYPE__)theItem;
        key.m_view = view;
        key.m_light = light;
        key.m_fog = fog;
        {
            register unsigned int fogView PS2_REG("$15") =
                (unsigned int)(__SIZE_TYPE__)fog + (unsigned int)(__SIZE_TYPE__)view;
            register unsigned int sum1 PS2_REG("$13") = sum + fogView;

            key.m_item = theItem;
            sum = sum1;
        }
        {
            register unsigned int unk08 PS2_REG("$14") = info->m_unk08;

            sum += unk08;
            key.m_unk10 = unk08;
        }
        sum += sum >> 16;
        {
            register unsigned int shift8 PS2_REG("$14") = sum >> 8;

            hash = sum + shift8;
        }
        index = hash & 0xFF;
        first = (I3dRenderBatch *)(__SIZE_TYPE__)theStage->m_unk414[index];
        if (first != 0) {
            register unsigned int batchHash PS2_REG("$13") = hash;
            I3dRenderBatch *hitBatch = first;

            do {
                if (batchHash == hitBatch->m_hash && (unsigned char)sameBatch(hitBatch, &key)) {
                    if (hitBatch != first) {
                        func_00228F28((I3dRenderNode *)hitBatch, (I3dRenderNode *)first);
                        theStage->m_unk414[index] = (unsigned int)(__SIZE_TYPE__)hitBatch;
                    }
                    return (I3dRenderCacheEntry *)hitBatch;
                }
                hitBatch = hitBatch->m_next;
            } while (hitBatch != first);
        }
    }

    draw = theStage->m_draw;
    batch = (I3dRenderBatch *)func_0021F280(draw, 4);
    batch->m_hash = hash;
    batch->m_next = batch;
    batch->m_prev = batch;
    batch->m_node = func_002234A8(theStage, (const I3rItem *)theItem, theAdjustment);
    batch->m_packetState = batch->m_node->m_unk0C;
    batch->m_unk14 = info->m_unk0A != 0;
    count = I3D_U24(theItem->m_itemData->m_unk4);
    batch->m_count = count;
    batch->m_packetOffsets = (unsigned int *)func_0021F280(draw, (count * 4 + 0xF) >> 4);
    {
        register struct I3dLightState *light PS2_REG("$13") = theStage->m_unk82C;
        register struct I3dFogState *fog PS2_REG("$14") = theStage->m_unk830;
        register struct I3dViewState *view PS2_REG("$15") = theStage->m_unk834;

        batch->m_view = view;
        batch->m_fog = fog;
        batch->m_light = light;
    }
    batch->m_item = (I3rItem *)theItem;
    batch->m_unk34 = info->m_unk08;
    func_00228CE8(batch, theStage, theAdjustment);
    if (useCache != 0) {
        if (first != 0) {
            func_00228F10((I3dRenderNode *)batch, (I3dRenderNode *)first);
        }
        theStage->m_unk414[index] = (unsigned int)(__SIZE_TYPE__)batch;
    }
    return (I3dRenderCacheEntry *)batch;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00228F50);
#endif

// NON_MATCHING: 104/109 differ, 5 relocs differ, 70 edits
#ifdef NON_MATCHING
unsigned long long *func_002291C8(unsigned long long *thePacket, const I3dViewState *theView,
                                  const I3dFogState *theFog)
{
    unsigned long long *cursor = thePacket;
    int qwc;

    thePacket[2] = 0x0000000200000011ULL;
    thePacket[4] = 0x1000000000008001ULL;
    thePacket[5] = 0xE;
    thePacket[6] = theView->m_unk3F0;
    thePacket[7] = 0x40;
    if (theFog != 0) {
        thePacket[8] = *(const unsigned long long *)&theFog->m_unk10;
        thePacket[9] = 0x3D;
        *(unsigned short *)(thePacket + 4) = 0x8002;
        cursor = thePacket + 2;
        ((unsigned int *)thePacket)[5] += 1;
    }
    cursor += 8;
    if (theFog != 0) {
        ((unsigned int *)cursor)[0] = 0x190;
        ((unsigned int *)cursor)[1] = 0x3FA;
        ((unsigned int *)cursor)[2] = 0x3F8;
        *(u_long128 *)(cursor + 2) = *(const u_long128 *)theFog->m_unk00;
        cursor += 4;
    } else {
        ((unsigned int *)cursor)[0] = 0x190;
        ((unsigned int *)cursor)[1] = 0x3FA;
        ((unsigned int *)cursor)[2] = 0x3F9;
        cursor += 2;
    }
    *(u_long128 *)cursor = theView->m_unk3E0;
    {
        unsigned int *words = (unsigned int *)(cursor + 2);
        ((unsigned int *)cursor)[4] = 0x190;
        words[1] = 0x3EC;
        words[2] = 0x3E2;
    }
    func_00236990((I3dVector *)(cursor + 4), theView->m_unk00);
    func_00236990((I3dVector *)(cursor + 12), theView->m_unk40);
    func_002372D0((float *)(cursor + 20), theView->m_unk80);
    func_002372D0((float *)(cursor + 22), theView->m_unk90);
    cursor += 24;
    qwc = (int)(cursor - thePacket) >> 1;
    ((unsigned int *)cursor)[2] = 0;
    ((unsigned int *)cursor)[0] = (qwc - 1) | 0x60028000;
    ((unsigned int *)cursor)[3] = 0x14000001;
    ((unsigned int *)cursor)[1] = 0xA;
    {
        unsigned int vif1 = ((qwc - 1) << 16) | 0x6C008000;
        func_0021B490(thePacket, qwc & 0xFFFF, 0x60, 0, 0x01000101, vif1);
    }
    cursor += 2;
    return cursor;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002291C8);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00229380);

// NON_MATCHING: 307/318 differ, 3 relocs differ, 52 edits
#ifdef NON_MATCHING
unsigned long long *func_00229678(unsigned long long *thePacket,
                                  const I3rRenderItemEntryData *theRenderData,
                                  const I3dViewState *theView,
                                  const I3dLightState *theLight)
{
    unsigned int mode = theRenderData->m_unk32;
    u_long128 *cursor = (u_long128 *)thePacket;

    if (mode != 0) {
        unsigned int count = theLight->m_unk10;
        if (count != 0) {
            unsigned int i = 0;

            do {
                unsigned int rem = count - i;
                float (*dirs)[4] = (float (*)[4])(cursor + 2);
                u_long128 *cols;

                ((unsigned int *)cursor)[3] = 0x6C088000;
                cols = cursor + 5;
                if (rem >= 5) {
                    rem = 4;
                } else {
#ifdef TARGET_PS2
                    ((u_long128 *)dirs)[0] = i3dZeroQuadword;
                    ((u_long128 *)dirs)[1] = i3dZeroQuadword;
                    ((u_long128 *)dirs)[2] = i3dZeroQuadword;
                    cols[0] = i3dZeroQuadword;
                    cols[1] = i3dZeroQuadword;
                    cols[2] = i3dZeroQuadword;
                    cols[3] = i3dZeroQuadword;
#else
                    __builtin_memset(dirs, 0, sizeof(I3dVector) * 3);
                    __builtin_memset(cols, 0, sizeof(u_long128) * 4);
#endif
                }

                switch (mode) {
                case 1: {
                    u_long128 *colDst = cols;
                    float *dirDst = &dirs[0][0];
                    unsigned int j = 0;

                    ((unsigned int *)cursor)[4] = 0x39;
                    do {
                        const I3rClipSphere *src = theLight->m_unk14[i];
                        ++j;
                        ++i;
                        dirDst[0] = src[0].m_vector[0];
                        dirDst[4] = src[0].m_vector[1];
                        dirDst[8] = src[0].m_vector[2];
                        dirDst += 1;
                        __builtin_memcpy(colDst++, &src[1].m_quadword, sizeof(u_long128));
                    } while (j < rem);
                    break;
                }
                case 2: {
                    u_long128 *colDst = cols;
                    float *dirDst = &dirs[0][0];
                    unsigned int j = 0;
                    const float *viewVec = (const float *)&theView->m_unk3E0;

                    ((unsigned int *)cursor)[4] = 0x66;
                    do {
                        I3dVector tmp;
                        const I3rClipSphere *src = theLight->m_unk14[i];

                        ++j;
                        func_00236A38(tmp, src[0].m_vector, viewVec);
                        ++i;
                        func_00236B38(tmp, tmp);
                        dirDst[0] = tmp[0];
                        dirDst[4] = tmp[1];
                        dirDst[8] = tmp[2];
                        dirDst += 1;
                        __builtin_memcpy(colDst++, &src[1].m_quadword, sizeof(u_long128));
                    } while (j < rem);
                    break;
                }
                }

                {
                    u_long128 *next = cursor + 9;
                    ((unsigned int *)next)[0] = 0x14000008;
                    ((unsigned int *)next)[1] = 0;
                    ((unsigned int *)next)[2] = 0;
                    cursor = next;
                }
            } while (i < count);
        }

        count = theLight->m_unk18;
        if (count != 0) {
            unsigned int i = 0;

            do {
                unsigned int end = i + 4;
                unsigned int qwc;

                if (count < end) {
                    end = count;
                }
                qwc = (end - i) * 3;
                ((unsigned int *)cursor)[3] = (qwc << 16) | 0x6C008000;
                cursor += 1;
                do {
                    const u_long128 *src = theLight->m_unk1C[i];
                    switch (mode) {
                    case 1:
                        ((unsigned int *)cursor)[0] = 0xC8;
                        __builtin_memcpy(cursor + 1, src, 2 * sizeof(u_long128));
                        break;
                    case 2:
                        ((unsigned int *)cursor)[0] = 0x108;
                        __builtin_memcpy(cursor + 1, src, 2 * sizeof(u_long128));
                        break;
                    }
                    ++i;
                    cursor += 3;
                } while (i < end);
                ((unsigned int *)cursor)[1] = 0;
                ((unsigned int *)cursor)[0] = qwc | 0x60018000;
                ((unsigned int *)cursor)[2] = 0x14000001;
            } while (i < count);
        }

        count = theLight->m_unk20;
        if (count != 0) {
            unsigned int i = 0;

            do {
                unsigned int end = i + 4;
                unsigned int qwc;

                if (count < end) {
                    end = count;
                }
                qwc = (end - i) * 5;
                ((unsigned int *)cursor)[3] = (qwc << 16) | 0x6C008000;
                cursor += 1;
                do {
                    const I3dSpotLight *src = &theLight->m_unk24[i];
                    switch (mode) {
                    case 1:
                        ((unsigned int *)cursor)[0] = 0x19A;
                        __builtin_memcpy(cursor + 1, &src->m_unk00, sizeof(u_long128));
                        __builtin_memcpy(cursor + 2, &src->m_unk20, sizeof(u_long128));
                        __builtin_memcpy(cursor + 3, src->m_direction, sizeof(u_long128));
                        __builtin_memcpy(cursor + 4, &src->m_unk30, sizeof(u_long128));
                        break;
                    case 2:
                        ((unsigned int *)cursor)[0] = 0x212;
                        __builtin_memcpy(cursor + 1, &src->m_unk00, sizeof(u_long128));
                        __builtin_memcpy(cursor + 2, &src->m_unk20, sizeof(u_long128));
                        __builtin_memcpy(cursor + 3, src->m_direction, sizeof(u_long128));
                        __builtin_memcpy(cursor + 4, &src->m_unk30, sizeof(u_long128));
                        break;
                    }
                    ++i;
                    cursor += 5;
                } while (i < end);
                ((unsigned int *)cursor)[1] = 0;
                ((unsigned int *)cursor)[0] = qwc | 0x60018000;
                ((unsigned int *)cursor)[2] = 0x14000001;
            } while (i < count);
        }

        count = theLight->m_unk28;
        if (count != 0) {
            unsigned int i = 0;

            do {
                unsigned int end = i + 4;
                unsigned int qwc;

                if (count < end) {
                    end = count;
                }
                qwc = (end - i) * 4;
                ((unsigned int *)cursor)[3] = (qwc << 16) | 0x6C008000;
                cursor += 1;
                do {
                    const u_long128 *src = theLight->m_unk2C[i];
                    ++i;
                    ((unsigned int *)cursor)[0] = 0x2BC;
                    __builtin_memcpy(cursor + 1, &src[0], sizeof(u_long128));
                    __builtin_memcpy(cursor + 2, &src[1], sizeof(u_long128));
                    __builtin_memcpy(cursor + 3, &src[2], sizeof(u_long128));
                    cursor += 4;
                } while (i < end);
                ((unsigned int *)cursor)[1] = 0;
                ((unsigned int *)cursor)[0] = qwc | 0x60018000;
                ((unsigned int *)cursor)[2] = 0x14000001;
            } while (i < count);
        }

        count = theLight->m_unk30;
        if (count != 0) {
            unsigned int i = 0;

            do {
                unsigned int end = i + 4;
                unsigned int qwc;

                if (count < end) {
                    end = count;
                }
                qwc = (end - i) * 4;
                ((unsigned int *)cursor)[3] = (qwc << 16) | 0x6C008000;
                cursor += 1;
                do {
                    const u_long128 *src = theLight->m_unk34[i];
                    ++i;
                    ((unsigned int *)cursor)[0] = 0x2E4;
                    __builtin_memcpy(cursor + 1, &src[0], sizeof(u_long128));
                    __builtin_memcpy(cursor + 2, &src[1], sizeof(u_long128));
                    __builtin_memcpy(cursor + 3, &src[2], sizeof(u_long128));
                    cursor += 4;
                } while (i < end);
                ((unsigned int *)cursor)[1] = 0;
                ((unsigned int *)cursor)[0] = qwc | 0x60018000;
                ((unsigned int *)cursor)[2] = 0x14000001;
            } while (i < count);
        }

        ((unsigned int *)cursor)[3] = 0;
        func_0021B490(thePacket, (unsigned short)(cursor - (u_long128 *)thePacket), 0x10, 0, 0x01000101,
                      ((const int *)thePacket)[3]);
        cursor += 1;
    }

    return (unsigned long long *)cursor;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00229678);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00229B70);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003037D0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003037E0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003037F0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303800);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003038D0);

// NON_MATCHING: 105/255 differ, 6 relocs differ, 74 edits
#ifdef NON_MATCHING
extern void func_00236A80(I3dVector, const I3dVector, const I3dVector);
unsigned long long *func_0022A050(unsigned long long *thePacket, const I3rItemEntry *theEntry,
                                  const I3dFogState *theFog,
                                  const I3rRenderItemAdjustment *theAdjustment,
                                  int theHasTexture, unsigned char theFlag, float theTime)
{
    const I3rRenderItemInfo *info = (const I3rRenderItemInfo *)theEntry->m_renderData;
    unsigned int mode = info->m_unk30;
    unsigned long long *cursor = thePacket + 2;
    I3rItemData *itemData;
    I3rItemData *secondData;
    I3dVector vec0;
    I3dVector vec1;
    int qwc;
    int count;
    long long vif1;
    unsigned int tagFlags;

    switch (mode) {
    case 0:
        break;
    case 1:
        cursor[0] = 0xBF80000000000168ULL;
        goto advance;
    case 2:
        cursor[0] = 0x3F80000000000168ULL;
        goto advance;
    case 3:
        ((unsigned int *)cursor)[0] = 0x690;
    advance:
        cursor += 2;
        break;
    }

    itemData = theEntry->m_itemData;
    if (itemData[0].m_unk0 != 0) {
        func_002251F0((const I3dAnimatedValue *)itemData[0].m_entries + 1, vec0, theTime);
        func_002251F0((const I3dAnimatedValue *)itemData[0].m_entries, vec1, theTime);
        if (theAdjustment != 0 && theAdjustment->m_unk24 != 0) {
            func_00236A80(vec0, vec0, theAdjustment->m_unk10);
            func_00236A80(vec1, vec1, theAdjustment->m_unk10);
            func_00236A38(vec1, vec1, theAdjustment->m_unk00);
        }
        ((unsigned int *)cursor)[0] = 0xB6;
        *(u_long128 *)(cursor + 2) = *(u_long128 *)vec0;
        *(u_long128 *)(cursor + 4) = *(u_long128 *)vec1;
        cursor += 6;
    } else if (theAdjustment != 0 && theAdjustment->m_unk24 != 0) {
        ((unsigned int *)cursor)[0] = 0xB6;
        *(u_long128 *)(cursor + 2) = *(const u_long128 *)theAdjustment->m_unk10;
        *(u_long128 *)(cursor + 4) = *(const u_long128 *)theAdjustment->m_unk00;
        cursor += 6;
    }

    secondData = &theEntry->m_itemData[1];
    if (secondData->m_unk0 != 0) {
        I3dVector vec2;
        I3dMatrix rot;
        I3dMatrix scale;
        I3dMatrix trans;
        I3dMatrix outMat;
        float angle;
        float s;
        float c;
        float ty;
        float tx;

        func_002251F0((const I3dAnimatedValue *)secondData->m_entries + 2, vec0, theTime);
        func_002251F0((const I3dAnimatedValue *)secondData->m_entries + 1, vec1, theTime);
        func_002251F0((const I3dAnimatedValue *)secondData->m_entries, vec2, theTime);

        angle = vec0[2];
        s = __builtin_sinf(angle);
        c = __builtin_cosf(angle);

        rot[0][0] = c;
        rot[0][1] = s;
        rot[0][2] = 0.0f;
        rot[0][3] = 0.0f;
        rot[1][0] = -s;
        rot[1][1] = c;
        rot[1][2] = 0.0f;
        rot[1][3] = 0.0f;
#ifdef TARGET_PS2
        *(u_long128 *)rot[2] = 0;
#else
        __builtin_memset(rot[2], 0, sizeof(I3dVector));
#endif
        rot[2][2] = 1.0f;
        rot[3][1] = 0.5f;
        rot[3][0] = 0.5f;
        rot[3][2] = 0.0f;
        rot[3][3] = 1.0f;

        tx = (vec2[0] - 0.5f) / vec1[0];
        ty = (vec2[1] - 0.5f) / vec1[1];

        __builtin_memset(scale, 0, sizeof(scale));
        scale[0][0] = vec1[0];
        scale[1][1] = vec1[1];
        scale[2][2] = vec1[2];
        scale[3][3] = 1.0f;

        __builtin_memset(trans, 0, sizeof(trans));
        trans[3][0] = tx;
        trans[3][1] = ty;
        trans[0][0] = 1.0f;
        trans[1][1] = 1.0f;
        trans[2][2] = 1.0f;
        trans[3][3] = 1.0f;

        func_00236D30(outMat, rot, scale);
        func_00236D30(outMat, outMat, trans);

        {
            u_long128 row0 = *(u_long128 *)outMat[0];
            u_long128 *dst = (u_long128 *)(cursor + 2);
            u_long128 row2;
            u_long128 row3;
            u_long128 row1;

            ((unsigned int *)cursor)[0] = 0x389;
            *(u_long128 *)(cursor + 2) = row0;
            row2 = *(u_long128 *)outMat[2];
            cursor += 10;
            row3 = *(u_long128 *)outMat[3];
            row1 = *(u_long128 *)outMat[1];
            dst[3] = row3;
            dst[1] = row1;
            dst[2] = row2;
        }
    }

    qwc = (int)((const unsigned char *)cursor - (const unsigned char *)thePacket) >> 4;
    count = qwc - 1;
    if (count != 0) {
        vif1 = (count << 16) | 0x6C0001CA;
    } else {
        vif1 = 0;
    }
    func_0021B490(thePacket, qwc & 0xFFFFULL, 0x60, 0, 0x01000101, vif1);

    tagFlags = (mode == 3) ? 0x40224000 : 0x40264000;
    if (theHasTexture != 0) {
        tagFlags |= 0x80000;
    }
    if (theFog != 0) {
        tagFlags |= 0x100000;
    }

    ((unsigned int *)cursor)[0] = (count + 0x1CA) | 0x60030000;
    ((unsigned int *)cursor)[1] = (theFlag != 0) ? 0x3DE : 0x3DC;
    ((unsigned int *)cursor)[2] = tagFlags;
    ((unsigned int *)cursor)[3] = 0;
    cursor += 2;
    return cursor;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022A050);
#endif

// NON_MATCHING: 73/122 differ, 3 relocs differ, 23 edits
#ifdef NON_MATCHING
extern int func_00228C78(unsigned int);
extern unsigned char D_002DB350[];
unsigned long long *func_0022A448(unsigned long long *thePacket, const I3rRenderItemInfo *theInfo)
{
    int afail = 0;
    int dirty = 0;
    int aref = 0;
    int atst = 1;
    int ate = 0;
    int ztst = 2;
    int datm = 0;
    int date = 0;

    if (theInfo->m_unk33 != 0) {
        ate = 1;
        afail = func_00228C78(theInfo->m_unk33);
        atst = 0;
        dirty = 1;
    } else if (theInfo->m_unk2D != 0) {
        ate = 1;
        atst = D_002DB350[theInfo->m_unk2D];
        aref = (int)(theInfo->m_unk10 * 128.0f);
        if (aref < 0) {
            aref = 0;
        }
        if (aref >= 0x100) {
            aref = 0xFF;
        }
        afail = func_00228C78(theInfo->m_unk2C);
        dirty = 1;
    }

    switch (theInfo->m_unk35) {
    case 0:
        break;
    case 2:
        date = 0;
        dirty = 1;
        break;
    case 9:
        date = 1;
        datm = 1;
        dirty = 1;
        break;
    case 10:
        date = 1;
        datm = 0;
        dirty = 1;
        break;
    }

    switch (theInfo->m_unk2F) {
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        break;
    case 1:
        ztst = 0;
        dirty = 1;
        break;
    case 2:
        ztst = 1;
        dirty = 1;
        break;
    case 19:
        ztst = 3;
        dirty = 1;
        break;
    case 20:
        ztst = 2;
        dirty = 1;
        break;
    }

    if (dirty != 0) {
        long long t0 = ((long long)afail << 12) | ((long long)datm << 15);
        long long t1 = ((long long)ate | ((long long)ztst << 17)) | t0;
        long long t2 = ((long long)atst << 1) | ((long long)aref << 4);
        long long t3 = ((long long)date << 14) | 0x10000LL;

        thePacket[0] = t1 | (t2 | t3);
        thePacket[1] = 0x47;
        thePacket += 2;
    }
    return thePacket;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022A448);
#endif

unsigned long long *func_0022A638(unsigned long long *thePacket, const I3rRenderItemInfo *theInfo)
{
    unsigned int mode = theInfo->m_unk24;
    register unsigned long long alpha PS2_REG("$12") = 0;
    unsigned long long *end = thePacket;

    if (mode != 0) {
        switch (mode) {
        case 1:
            alpha = 0x40;
            break;
        case 2:
            alpha = 0;
            break;
        case 16:
            alpha = 0x44;
            break;
        case 17:
            alpha = 0x48;
            break;
        case 18:
            alpha = 0x42;
            break;
        case 32:
            alpha = 0x54;
            break;
        case 33:
            alpha = 0x58;
            break;
        case 34:
            alpha = 0x52;
            break;
        case 0:
        case 35:
        default:
            break;
        }
        thePacket[0] = alpha;
        thePacket[1] = 0x42;
        end = thePacket + 2;
    }
    return end;
}

void func_0022A6C0(I3rItemPointerList *theList)
{
    register unsigned int count PS2_REG("$10") = theList->m_count;
    unsigned int i;

    for (i = 0; i < count; ++i) {
        register void **entry PS2_REG("$14") = theList->m_unk04;
        entry += i;

        if (*entry != 0) {
            *entry = (void *)((__SIZE_TYPE__)*entry - (__SIZE_TYPE__)theList);
        }
    }
    if (theList->m_unk00 != 0) {
        theList->m_unk00 = (void *)((__SIZE_TYPE__)theList->m_unk00 - (__SIZE_TYPE__)theList);
    }
    if (theList->m_unk04 != 0) {
        theList->m_unk04 = (void **)((__SIZE_TYPE__)theList->m_unk04 - (__SIZE_TYPE__)theList);
    }
    if (theList->m_unk08 != 0) {
        theList->m_unk08 = (void *)((__SIZE_TYPE__)theList->m_unk08 - (__SIZE_TYPE__)theList);
    }
}

// The game's switch table for func_0022A638 is followed by eight zero bytes
// before D_003039D0 (two unused table words; splat includes them in jtbl_00303938).
extern const unsigned int jtbl_00303938_pad[2] ALIGNED(8) = { 0, 0 };

void func_0022A730(I3rItemPointerList *theList)
{
    register unsigned int count PS2_REG("$10");
    unsigned int i;

    if (theList->m_unk00 != 0) {
        theList->m_unk00 = (void *)((__SIZE_TYPE__)theList->m_unk00 + (__SIZE_TYPE__)theList);
    }
    if (theList->m_unk04 != 0) {
        theList->m_unk04 = (void **)((__SIZE_TYPE__)theList->m_unk04 + (__SIZE_TYPE__)theList);
    }

    count = theList->m_count;
    for (i = 0; i < count; ++i) {
        register void **entry PS2_REG("$14") = theList->m_unk04;
        entry += i;

        if (*entry != 0) {
            *entry = (void *)((__SIZE_TYPE__)*entry + (__SIZE_TYPE__)theList);
        }
    }
    if (theList->m_unk08 != 0) {
        theList->m_unk08 = (void *)((__SIZE_TYPE__)theList->m_unk08 + (__SIZE_TYPE__)theList);
    }
}

unsigned int func_0022A7A0(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022A7B8(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022A7D0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022A7E0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

unsigned int func_0022A800(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_unk4); }

I3rItemEntry *func_0022A818(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

I3rItemEntry *func_0022A830(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022A840(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

I3rItemData *func_0022A860(I3rItem *theItem) { return &theItem->m_data[2]; }

int func_0022A870(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

void func_0022A880(void) {
}

void func_0022A888(void) {
}

I3rItemData *func_0022A890(I3rItem *theItem) { return theItem->m_data; }

int func_0022A898(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022A8A8(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022A8B8(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

I3rItemData *func_0022A8C8(I3rItem *theItem) { return &theItem->m_data[2]; }

int func_0022A8D8(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

void func_0022A8E8(void) {
}

void func_0022A8F0(void) {
}

I3rItemData *func_0022A8F8(I3rItem *theItem) { return theItem->m_data; }

int func_0022A900(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void func_0022A910(I3rItemOffsetPair *theData)
{
    if (theData->m_unk14 != 0) {
        theData->m_unk14 -= (__SIZE_TYPE__)theData;
    }
    if (theData->m_unk18 != 0) {
        theData->m_unk18 -= (__SIZE_TYPE__)theData;
    }
}

void func_0022A938(I3rItemOffsetPair *theData)
{
    if (theData->m_unk14 != 0) {
        theData->m_unk14 += (__SIZE_TYPE__)theData;
    }
    if (theData->m_unk18 != 0) {
        theData->m_unk18 += (__SIZE_TYPE__)theData;
    }
}

I3rItemData *func_0022A960(I3rItem *theItem) { return theItem->m_data; }

int func_0022A968(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022A978(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022A988(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

I3rItemData *func_0022A998(I3rItem *theItem) { return &theItem->m_data[2]; }

int func_0022A9A8(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

unsigned int func_0022A9B8(I3rItem *theItem) { return I3D_U24(theItem->m_data[3].m_unk4); }

I3rItemEntry *func_0022A9D0(I3rItem *theItem, int theN) { return &theItem->m_data[3].m_entries[theN]; }

I3rItemEntry *func_0022A9E8(I3rItem *theItem) { return theItem->m_data[3].m_entries; }

I3rItemEntry *func_0022A9F8(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[3];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

void func_0022AA18(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (unsigned long)theData;
    }
}

void func_0022AA30(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (unsigned long)theData;
    }
}

unsigned int func_0022AA48(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022AA60(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022AA78(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022AA88(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022AAA8(void) {
}

void func_0022AAB0(void) {
}

unsigned int func_0022AAB8(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022AAD0(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022AAE8(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022AAF8(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022AB18(I3rItemPointerArray *theArray)
{
    register unsigned int count PS2_REG("$9") = theArray->m_count;
    register unsigned int i PS2_REG("$10") = 0;
    register void **entries PS2_REG("$11");
    register void **offset PS2_REG("$15");

    if (count != 0) {
        entries = theArray->m_entries;
        do {
            register void **entry PS2_REG("$13") = &entries[i];

            ++i;
            if (*entry != 0) {
                void *offset = (void *)((__SIZE_TYPE__)*entry - (__SIZE_TYPE__)theArray);

                __builtin_memcpy(entry, &offset, sizeof(offset));
                entries = theArray->m_entries;
            }
        } while (i < count);
    } else {
        entries = theArray->m_entries;
    }
    offset = (void **)((__SIZE_TYPE__)entries - (__SIZE_TYPE__)theArray);
    if (entries != 0) {
        theArray->m_entries = offset;
    }
}

void func_0022AB70(I3rItemPointerArray *theArray)
{
    register unsigned int count PS2_REG("$10");
    unsigned int i;

    if (theArray->m_entries != 0) {
        theArray->m_entries = (void **)((__SIZE_TYPE__)theArray->m_entries + (__SIZE_TYPE__)theArray);
    }
    count = theArray->m_count;
    for (i = 0; i < count; ++i) {
        register void **entry PS2_REG("$14") = theArray->m_entries;
        entry += i;

        if (*entry != 0) {
            *entry = (void *)((__SIZE_TYPE__)*entry + (__SIZE_TYPE__)theArray);
        }
    }
}

I3rItemData *func_0022ABC0(I3rItem *theItem) { return theItem->m_data; }

int func_0022ABC8(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022ABD8(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022ABE8(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022ABF8(void) {
}

void func_0022AC00(void) {
}

I3rItemData *func_0022AC08(I3rItem *theItem) { return theItem->m_data; }

int func_0022AC10(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

unsigned int func_0022AC20(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_unk4); }

I3rItemEntry *func_0022AC38(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

int func_0022AC50(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[1], theName);
}

int func_0022AC70(I3rItem *theItem, int theN) { return theItem->m_data[1].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022AC88(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[1];
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022ACC8(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[1], theName) != -1;
}

I3rItemEntry *func_0022ACF0(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022AD00(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

void func_0022AD20(I3rRootInfo *theInfo)
{
    register unsigned int count PS2_REG("$9");
    register unsigned int i PS2_REG("$10");
    register const char **names PS2_REG("$11");
    register const char **namesOffset PS2_REG("$15");

    if (theInfo->m_unk10 != 0) {
        theInfo->m_unk10 = (I3dMatrix *)((__SIZE_TYPE__)theInfo->m_unk10 - (__SIZE_TYPE__)theInfo);
    }
    if (theInfo->m_unk14 != 0) {
        theInfo->m_unk14 = (I3dMatrix *)((__SIZE_TYPE__)theInfo->m_unk14 - (__SIZE_TYPE__)theInfo);
    }

    count = theInfo->m_unk2C;
    i = 0;
    if (count != 0) {
        names = theInfo->m_unk18;
        do {
            register const char **name PS2_REG("$13") = &names[i];

            ++i;
            if (*name != 0) {
                const char *offset = (const char *)((__SIZE_TYPE__)*name - (__SIZE_TYPE__)theInfo);
                __builtin_memcpy(name, &offset, sizeof(offset));
                names = theInfo->m_unk18;
            }
        } while (i < count);
    } else {
        const char **emptyNames;
        __builtin_memcpy(&emptyNames, &theInfo->m_unk18, sizeof(emptyNames));
        names = emptyNames;
    }
    namesOffset = (const char **)((__SIZE_TYPE__)names - (__SIZE_TYPE__)theInfo);
    if (names != 0) {
        theInfo->m_unk18 = namesOffset;
    }

    {
        register unsigned int i PS2_REG("$11") = 0;
        register const char **names PS2_REG("$10");

        count = theInfo->m_unk2E;
        if (count != 0) {
            names = theInfo->m_unk20;
            do {
                register const char **name PS2_REG("$13") = &names[i];

                ++i;
                if (*name != 0) {
                    const char *offset = (const char *)((__SIZE_TYPE__)*name - (__SIZE_TYPE__)theInfo);
                    __builtin_memcpy(name, &offset, sizeof(offset));
                    names = theInfo->m_unk20;
                }
            } while (i < count);
        } else {
            const char **emptyNames;
            __builtin_memcpy(&emptyNames, &theInfo->m_unk20, sizeof(emptyNames));
            names = emptyNames;
        }

        if (theInfo->m_unk1C != 0) {
            theInfo->m_unk1C = (const unsigned short *)((__SIZE_TYPE__)theInfo->m_unk1C - (__SIZE_TYPE__)theInfo);
        }
        namesOffset = (const char **)((__SIZE_TYPE__)names - (__SIZE_TYPE__)theInfo);
        if (names != 0) {
            theInfo->m_unk20 = namesOffset;
        }
    }
}

void func_0022ADF8(I3rRootInfo *theInfo)
{
    register unsigned int count PS2_REG("$10");
    register unsigned int i PS2_REG("$11");

    if (theInfo->m_unk10 != 0) {
        theInfo->m_unk10 = (I3dMatrix *)((__SIZE_TYPE__)theInfo->m_unk10 + (__SIZE_TYPE__)theInfo);
    }
    if (theInfo->m_unk14 != 0) {
        theInfo->m_unk14 = (I3dMatrix *)((__SIZE_TYPE__)theInfo->m_unk14 + (__SIZE_TYPE__)theInfo);
    }
    if (theInfo->m_unk18 != 0) {
        theInfo->m_unk18 = (const char **)((__SIZE_TYPE__)theInfo->m_unk18 + (__SIZE_TYPE__)theInfo);
    }
    count = theInfo->m_unk2C;
    for (i = 0; i < count; ++i) {
        register const char **name PS2_REG("$14") = theInfo->m_unk18;
        name += i;
        if (*name != 0) {
            *name = (const char *)((__SIZE_TYPE__)*name + (__SIZE_TYPE__)theInfo);
        }
    }

    if (theInfo->m_unk1C != 0) {
        theInfo->m_unk1C = (const unsigned short *)((__SIZE_TYPE__)theInfo->m_unk1C + (__SIZE_TYPE__)theInfo);
    }
    if (theInfo->m_unk20 != 0) {
        theInfo->m_unk20 = (const char **)((__SIZE_TYPE__)theInfo->m_unk20 + (__SIZE_TYPE__)theInfo);
    }
    count = theInfo->m_unk2E;
    for (i = 0; i < count; ++i) {
        register const char **name PS2_REG("$14") = theInfo->m_unk20;
        name += i;
        if (*name != 0) {
            *name = (const char *)((__SIZE_TYPE__)*name + (__SIZE_TYPE__)theInfo);
        }
    }
}

unsigned int func_0022AEC0(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022AED8(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

int func_0022AEF0(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(theItem->m_data, theName);
}

int func_0022AF08(I3rItem *theItem, int theN) { return theItem->m_data[0].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022AF20(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = theItem->m_data;
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022AF58(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(theItem->m_data, theName) != -1;
}

I3rItemEntry *func_0022AF80(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022AF90(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

I3rItemData *func_0022AFB0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022AFC0(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

unsigned int func_0022AFD0(I3rItem *theItem) { return I3D_U24(theItem->m_data[2].m_unk4); }

I3rItemEntry *func_0022AFE8(I3rItem *theItem, int theN) { return &theItem->m_data[2].m_entries[theN]; }

int func_0022B000(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[2], theName);
}

int func_0022B020(I3rItem *theItem, int theN) { return theItem->m_data[2].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022B038(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[2];
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022B078(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[2], theName) != -1;
}

I3rItemEntry *func_0022B0A0(I3rItem *theItem) { return theItem->m_data[2].m_entries; }

I3rItemEntry *func_0022B0B0(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[2];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

unsigned int func_0022B0D0(I3rItem *theItem) { return I3D_U24(theItem->m_data[3].m_unk4); }

I3rItemEntry *func_0022B0E8(I3rItem *theItem, int theN) { return &theItem->m_data[3].m_entries[theN]; }

I3rItemEntry *func_0022B100(I3rItem *theItem) { return theItem->m_data[3].m_entries; }

I3rItemEntry *func_0022B110(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[3];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

I3rItemData *func_0022B130(I3rItem *theItem) { return &theItem->m_data[4]; }

int func_0022B140(I3rItem *theItem) { return theItem->m_data[4].m_unk0 != 0; }

I3rItemData *func_0022B150(I3rItem *theItem) { return &theItem->m_data[5]; }

int func_0022B160(I3rItem *theItem) { return theItem->m_data[5].m_unk0 != 0; }

I3rItemData *func_0022B170(I3rItem *theItem) { return &theItem->m_data[6]; }

int func_0022B180(I3rItem *theItem) { return theItem->m_data[6].m_unk0 != 0; }

I3rItemData *func_0022B190(I3rItem *theItem) { return &theItem->m_data[7]; }

int func_0022B1A0(I3rItem *theItem) { return theItem->m_data[7].m_unk0 != 0; }

int func_0022B1B0(const char *const *theNames, unsigned int theCount, const char *theName)
{
    unsigned int index = 0;

    if (theCount != 0) {
        const char *const *entry = theNames;
        do {
            if (__builtin_strcmp(*entry++, theName) == 0) {
                return index;
            }
        } while (++index < theCount);
    }
    return -1;
}

int I3rRoot__CheckIdString(I3rRoot *theRoot)
{
    int comparison = __builtin_memcmp(theRoot->m_idString, "I3D_BIN", sizeof(theRoot->m_idString));
    int result = 0;

    if (comparison != 0 || (theRoot->m_unk17 & 0x7F) != 'R') {
        result = 3;
    }
    return result;
}

// Splat's D_003039D0 starts with the "I3D_BIN" string literal above; the
// rest is the adjacent read-only table (starting with " ").
extern const unsigned int D_003039D0_table[36] ALIGNED(8) = {
    0x20, 0x130, 0x130, 0x1E, 0x38, 0x38, 0x6, 0x18, 0x8, 0x20,
    0x20, 0x20, 0x20, 0x40, 0x40, 0x40, 0x40, 0x20, 0x4D0, 0x3B0,
    0x80, 0xA0, 0x8, 0x44, 0x18, 0x20, 0x12168, 0x12168, 0x10, 0x18,
    0x60, 0x400, 0x400, 0x18, 0x20, 0x38
};

int func_0022B280(I3rRoot *theRoot, int theMode)
{
    register int result PS2_REG("$13");
    I3rItemData *data;

    if (I3rRoot__CheckIdString(theRoot) != 0) {
        result = 3;
    } else if (theRoot->m_version != 0x100001) {
        result = 4;
    } else if (theRoot->m_unk0C == theMode) {
        result = 0;
    } else {
        switch (theMode) {
        case 0:
            func_0021A558(theRoot);
            data = &theRoot->m_itemData;
            func_0022C328(data, data);
            theRoot->m_unk0C = 0;
            goto success;
        case 1:
            data = &theRoot->m_itemData;
            result = func_0022C478(data, data);
            if (result != 0) {
                break;
            }
            theRoot->m_unk0C = theMode;
            func_0021A3E8(theRoot);
            result = 0;
            break;
        default:
        success:
            result = 0;
            break;
        }
    }
    return result;
}

int func_0022B330(I3rRoot *theRoot)
{
    func_0022B280(theRoot, 1);
    return 0;
}

int func_0022B350(I3rRoot *theRoot)
{
    func_0022B280(theRoot, 0);
    return 0;
}

int func_0022B370(I3rRoot *theRoot)
{
    return I3D_U24(theRoot->m_unk18[3].m_unk4);
}

const char *func_0022B388(const I3rRoot *theRoot, int theId)
{
    const I3rRootInfo *info = theRoot->m_unk10;
    const unsigned short *ids;
    unsigned int count = info->m_unk2E;
    unsigned int index = 0;

    if (index < count) {
        ids = info->m_unk1C;
        do {
            if (*ids++ == theId) {
                return info->m_unk20[index];
            }
        } while (++index < count);
    }
    return 0;
}

int func_0022B3D8(const I3rRoot *theRoot, const char *theName)
{
    const I3rRootInfo *info = theRoot->m_unk10;
    int index = func_0022B1B0(info->m_unk20, info->m_unk2E, theName);
    int id = -1;

    if (index >= 0) {
        id = info->m_unk1C[index];
    }
    return id;
}

int func_0022B428(I3rRoot *theRoot)
{
    return theRoot->m_unk10->m_unk2C;
}

const char *func_0022B438(I3rRoot *theRoot, int theTex)
{
    return theRoot->m_unk10->m_unk18[theTex];
}

int func_0022B450(const I3rRoot *theRoot, const char *theName)
{
    const I3rRootInfo *info = theRoot->m_unk10;

    return func_0022B1B0(info->m_unk18, info->m_unk2C, theName);
}

int func_0022B478(I3rRoot *theRoot)
{
    return theRoot->m_unk10->m_unk24;
}

I3dMatrix *func_0022B488(I3rRoot *theRoot, int theNode)
{
    return &theRoot->m_unk10->m_unk10[theNode];
}

I3dMatrix *func_0022B4A0(I3rRoot *theRoot, int theNode)
{
    return &theRoot->m_unk10->m_unk14[theNode];
}

int func_0022B4B8(const void *theData)
{
    return __builtin_memcmp(theData, "I3D_I3M", sizeof("I3D_I3M")) != 0 ? 3 : 0;
}

void func_0022B4E8(unsigned int *theOffset, const void *theBase)
{
    if (*theOffset != 0) {
        *theOffset += (__SIZE_TYPE__)theBase;
    }
}

int func_0022B500(const I3mRoot *theRoot)
{
    return theRoot->m_version == 0x20001;
}

int func_0022B518(I3mRoot *theRoot)
{
    register int status PS2_REG("$14") = func_0022B4B8(theRoot);

    int versionOk;

    if (status != 0) {
        goto done;
    }
    versionOk = func_0022B500(theRoot);
    status = 4;
    if (versionOk == 0) {
        goto done;
    }
    status = 0;
    if (theRoot->m_unk16 != 0) {
        unsigned short count = theRoot->m_nodeCount;
        I3mNode *node;
        register I3mNode *nodes PS2_REG("$4");
        unsigned int offset;

        func_0022B4E8((unsigned int *)&theRoot->m_nodes, theRoot);
        func_0022B4E8(&theRoot->m_unk20, theRoot);
        func_0022B4E8((unsigned int *)&theRoot->m_unk24, theRoot);
        func_0022B4E8(&theRoot->m_unk28, theRoot);

        if (count != 0) {
            unsigned int remaining = count;

            offset = 0;
            do {
                nodes = theRoot->m_nodes;
                remaining--;
                node = (I3mNode *)((unsigned char *)nodes + offset);
                func_0022B4E8((unsigned int *)&node->m_name, theRoot);
                nodes = theRoot->m_nodes;
                node = (I3mNode *)((unsigned char *)nodes + offset);
                offset += sizeof(*node);
                func_0022B4E8((unsigned int *)&node->m_unk08, theRoot);
            } while (remaining != 0);
        }

        theRoot->m_unk16 = 0;
        status = 0;
    }

done:
    return status;
}

int func_0022B5F8(I3mRoot *theRoot)
{
    register int status PS2_REG("$13") = func_0022B4B8(theRoot);
    int versionOk;

    if (status != 0) {
        goto done;
    }
    versionOk = func_0022B500(theRoot);
    status = 4;
    if (versionOk == 0) {
        goto done;
    }
    status = 0;
    if (theRoot->m_unk16 != 1) {
        int count = theRoot->m_nodeCount;
        int index = 0;
        const void *base;

        if (count != 0) {
            unsigned int offset;
            I3mNode *node;
            register I3mNode *nodes PS2_REG("$4");

            base = (const void *)(-(__SIZE_TYPE__)theRoot);
            offset = 0;
            do {
                nodes = theRoot->m_nodes;
                ++index;
                node = (I3mNode *)((unsigned char *)nodes + offset);
                func_0022B4E8((unsigned int *)&node->m_name, base);
                nodes = theRoot->m_nodes;
                node = (I3mNode *)((unsigned char *)nodes + offset);
                offset += sizeof(*node);
                func_0022B4E8((unsigned int *)&node->m_unk08, base);
            } while (index < count);
        } else {
            base = (const void *)(-(__SIZE_TYPE__)theRoot);
        }
        func_0022B4E8(&theRoot->m_unk20, base);
        func_0022B4E8((unsigned int *)&theRoot->m_unk24, base);
        func_0022B4E8(&theRoot->m_unk28, base);
        func_0022B4E8((unsigned int *)&theRoot->m_nodes, base);

        theRoot->m_unk16 = 1;
        status = 0;
    }

done:
    return status;
}

int func_0022B6F8(const I3mRoot *theRoot)
{
    int status = func_0022B4B8(theRoot);
    int count = -1;

    if (status == 0) {
        count = theRoot->m_nodeCount;
    }
    return count;
}

const char *func_0022B730(const I3mRoot *theRoot, unsigned short theIndex)
{
    int status = func_0022B4B8(theRoot);
    register const char *name PS2_REG("$4") = 0;

    if (status == 0 && theIndex < theRoot->m_nodeCount) {
        register const I3mNode *nodes PS2_REG("$15") = theRoot->m_nodes;

        name = nodes[theIndex].m_name;
    }
    return name;
}

int func_0022B790(void *theRoot, const char *theName)
{
    const I3mRoot *root = (const I3mRoot *)theRoot;
    int count = root->m_nodeCount;
    int index;

    for (index = 0; index < count; ++index) {
        if (__builtin_strcmp(theName, root->m_nodes[index].m_name) == 0) {
            return index;
        }
    }
    return -1;
}

I3mNode *func_0022B820(const I3mRoot *theRoot, unsigned short theIndex)
{
    int status = func_0022B4B8(theRoot);
    I3mNode *node = 0;

    if (status == 0 && theIndex < theRoot->m_nodeCount) {
        I3mNode *nodes = theRoot->m_nodes;
        register __SIZE_TYPE__ stride PS2_REG("$14") = sizeof(*nodes);

        node = (I3mNode *)((unsigned char *)nodes + theIndex * stride);
    }
    return node;
}

unsigned int func_0022B878(const I3mRoot *theRoot, unsigned short theIndex)
{
    int status = func_0022B4B8(theRoot);
    register unsigned int value PS2_REG("$4") = 0xFFFF;

    if (status == 0 && theIndex < theRoot->m_nodeCount) {
        register const I3mNode *nodes PS2_REG("$15") = theRoot->m_nodes;

        value = nodes[theIndex].m_unk06;
    }
    return value;
}

float func_0022B8D8(const I3mRoot *theRoot, unsigned short theNode, unsigned short theKeyframe)
{
    int status = func_0022B4B8(theRoot);
    float value = 0.0f;

    if (status == 0 && theNode < theRoot->m_nodeCount) {
        __SIZE_TYPE__ nodeOffset = theNode * sizeof(*theRoot->m_nodes);
        const I3mNode *node = (const I3mNode *)(nodeOffset + (__SIZE_TYPE__)theRoot->m_nodes);

        if (theKeyframe < node->m_unk06) {
            unsigned int index = (unsigned int)theRoot->m_unk12 * theKeyframe;
            value = theRoot->m_unk24[node->m_unk08[index]];
        }
    }
    return value;
}

unsigned int func_0022B970(const I3mRoot *theRoot, float *theValues, unsigned int theIndex)
{
    register const I3mRoot *root PS2_REG("$16") = theRoot;
    unsigned int index = (unsigned short)theIndex;
    register float *values PS2_REG("$18") = theValues;
    int status = func_0022B4B8(root);
    register unsigned int result PS2_REG("$14") = 0xFFFF;

    if (status == 0 && index < root->m_nodeCount) {
        __SIZE_TYPE__ offset = index * sizeof(*root->m_nodes);
        const I3mNode *nodes = root->m_nodes;
        register unsigned short stride PS2_REG("$13") = root->m_unk12;
        const I3mNode *node = (const I3mNode *)(offset + (__SIZE_TYPE__)nodes);
        register unsigned short frames PS2_REG("$15") = node->m_unk06;
        const unsigned short *key = node->m_unk08;

        if (frames != 0) {
            unsigned int step = stride * sizeof(*key);
            float *out = values;
            register int count PS2_REG("$13") = frames;
            do {
                const float *samples;
                __SIZE_TYPE__ valueOffset = *key * sizeof(*root->m_unk24);
                --count;
                __builtin_memcpy(&samples, &root->m_unk24, sizeof(samples));
                key = (const unsigned short *)((const char *)key + step);
                *out = *(const float *)(valueOffset + (__SIZE_TYPE__)samples);
                ++out;
            } while (count != 0);
        }
        result = index;
    }
    return result;
}

int func_0022BA20(const void *theData)
{
    return __builtin_memcmp(theData, "I3D_I3C", sizeof("I3D_I3C")) != 0 ? 3 : 0;
}

void func_0022BA50(I3cTreeNode *theNode, unsigned int theBase)
{
    unsigned int offset = theNode->m_dataOffset;
    unsigned short count = theNode->m_countAndFlags;

    if (offset < theBase) {
        if (offset == (unsigned int)-1) {
            theNode->m_dataOffset = 0;
            offset = 0;
        }
        if (offset != 0) {
            theNode->m_dataOffset = offset + theBase;
        }
    }

    if (count != 0 && !(count & 0x8000)) {
        register unsigned int dataAddress PS2_REG("$4") = theNode->m_dataOffset;
        I3cTreeNode *children = (I3cTreeNode *)(__SIZE_TYPE__)dataAddress;
        int index;

        for (index = 0; index < count; ++index) {
            func_0022BA50(&children[index], theBase);
        }
    }
}

// NON_MATCHING: 4/45 differ, 4 edits
#ifdef NON_MATCHING
void func_0022BAE8(I3cTreeNode *theNode, unsigned int theBase)
{
    register I3cTreeNode *node PS2_REG("$19") = theNode;
    register unsigned int base PS2_REG("$20") = theBase;
    register int count PS2_REG("$17") = theNode->m_countAndFlags;
    register unsigned int offset PS2_REG("$4");

    if (count != 0 && !(count & 0x8000)) {
        register unsigned int dataAddress PS2_REG("$4") = theNode->m_dataOffset;
        I3cTreeNode *child = (I3cTreeNode *)(__SIZE_TYPE__)dataAddress;
        register int index PS2_REG("$18") = 0;

        while (index < count) {
            func_0022BAE8(child, base);
            ++index;
            ++child;
        }
    }

    offset = node->m_dataOffset;
    if (offset >= base) {
        register unsigned int adjustment PS2_REG("$5") = -base;
        register unsigned int relative PS2_REG("$15");
        if (offset == (unsigned int)-1) {
            node->m_dataOffset = 0;
            offset = 0;
        }
        if (offset != 0) {
            relative = offset + adjustment;
            node->m_dataOffset = relative;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022BAE8);
#endif

int func_0022BBA0(I3cRoot *theRoot)
{
    if (theRoot->m_unk10 != 0) {
        unsigned int base = (unsigned int)(__SIZE_TYPE__)theRoot;
        unsigned short nodeCount;
        unsigned short groupCount;
        int i;

        nodeCount = theRoot->m_nodeCount;
        fixupU32((unsigned int *)&theRoot->m_nodes, base);

        if (nodeCount != 0) {
            unsigned int nodeIndex = 0;

            i = nodeCount;
            do {
                I3cNode *node = &theRoot->m_nodes[nodeIndex];
                unsigned short entryCount;

                entryCount = node->m_unk04;
                fixupU32((unsigned int *)&node->m_name, base);
                fixupU32((unsigned int *)&node->m_unk08, base);

                if (entryCount != 0) {
                    int entryRem = entryCount;
                    unsigned int entryIndex = 0;

                    do {
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_unk08))[entryIndex].m_unk28, base);
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_unk08))[entryIndex].m_unk24, base);
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_unk08))[entryIndex].m_unk2C, base);

                        --entryRem;
                        func_0022BA50(((I3cNodeEntry *)(*(unsigned int *)&node->m_unk08))[entryIndex].m_unk28, base);
                        ++entryIndex;
                    } while (entryRem != 0);
                }

                --i;
                ++nodeIndex;
            } while (i != 0);
        }

        groupCount = theRoot->m_unk16;
        fixupU32((unsigned int *)&theRoot->m_groupNames, base);

        for (i = 0; i < (int)groupCount; ++i) {
            fixupU32(&((unsigned int *)(*(unsigned int *)&theRoot->m_groupNames))[i], base);
        }

        theRoot->m_unk10 = 0;
    }

    return 0;
}

int func_0022BDB0(I3cRoot *theRoot)
{
    if (theRoot->m_unk10 != 1) {
        unsigned short groupCount = theRoot->m_unk16;
        unsigned short nodeCount;
        int i;

        for (i = 0; i < (int)groupCount; ++i) {
            fixupU32(&((unsigned int *)(*(unsigned int *)&theRoot->m_groupNames))[i],
                     -(unsigned int)(__SIZE_TYPE__)theRoot);
        }

        fixupU32((unsigned int *)&theRoot->m_groupNames, -(unsigned int)(__SIZE_TYPE__)theRoot);

        nodeCount = theRoot->m_nodeCount;
        if (nodeCount != 0) {
            __SIZE_TYPE__ nodeOffset = 0;

            i = nodeCount;
            do {
                I3cNode *node = (I3cNode *)(nodeOffset + (__SIZE_TYPE__)theRoot->m_nodes);
                unsigned short entryCount = node->m_unk04;

                if (entryCount != 0) {
                    int entryRem = entryCount;
                    unsigned int entryIndex = 0;

                    do {
                        func_0022BAE8(((I3cNodeEntry *)(*(unsigned int *)&node->m_unk08))[entryIndex].m_unk28,
                                      (unsigned int)(__SIZE_TYPE__)theRoot);
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_unk08))[entryIndex].m_unk2C,
                                 -(unsigned int)(__SIZE_TYPE__)theRoot);
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_unk08))[entryIndex].m_unk24,
                                 -(unsigned int)(__SIZE_TYPE__)theRoot);
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_unk08))[entryIndex].m_unk28,
                                 -(unsigned int)(__SIZE_TYPE__)theRoot);

                        --entryRem;
                        ++entryIndex;
                    } while (entryRem != 0);
                }

                fixupU32((unsigned int *)&node->m_unk08, -(unsigned int)(__SIZE_TYPE__)theRoot);
                if (node->m_name == (const char *)-1) {
                    node->m_name = 0;
                }
                fixupNonNullU32((unsigned int *)&node->m_name, -(unsigned int)(__SIZE_TYPE__)theRoot);

                --i;
                nodeOffset += sizeof(I3cNode);
            } while (i != 0);
        }

        fixupU32((unsigned int *)&theRoot->m_nodes, -(unsigned int)(__SIZE_TYPE__)theRoot);
        theRoot->m_unk10 = 1;
    }

    return 0;
}

int func_0022BFD8(void *theColli)
{
    const I3cRoot *root = (const I3cRoot *)theColli;
    return root->m_nodeCount;
}

const char *func_0022BFE0(void *theColli, unsigned short theNode)
{
    const I3cRoot *root = (const I3cRoot *)theColli;
    const char *name = 0;

    if (theNode < root->m_nodeCount) {
        name = root->m_nodes[theNode].m_name;
    }
    return name;
}

int func_0022C010(void *theColli)
{
    const I3cRoot *root = (const I3cRoot *)theColli;
    return root->m_unk16;
}

const char *func_0022C018(void *theColli, unsigned short theGroup)
{
    const I3cRoot *root = (const I3cRoot *)theColli;
    const char *name = 0;

    if (theGroup < root->m_unk16) {
        name = root->m_groupNames[theGroup];
    }
    return name;
}

int func_0022C048(const I3cRoot *theRoot, const char *theName)
{
    int count = theRoot->m_nodeCount;
    int index;

    for (index = 0; index < count; ++index) {
        if (__builtin_strcmp(theName, theRoot->m_nodes[index].m_name) == 0) {
            return index;
        }
    }
    return -1;
}

int func_0022C0D8(const I3cRoot *theRoot, const char *theName)
{
    int count = theRoot->m_unk16;
    int index;

    for (index = 0; index < count; ++index) {
        if (__builtin_strcmp(theName, theRoot->m_groupNames[index]) == 0) {
            return index;
        }
    }
    return -1;
}

unsigned short func_0022C158(const I3cRoot *theRoot, unsigned short theNode)
{
    unsigned short value = 0xFFFF;

    if (theNode < theRoot->m_nodeCount) {
        value = theRoot->m_nodes[theNode].m_unk06;
    }
    return value;
}

unsigned short func_0022C188(I3cRoot *theRoot, unsigned short theNode, unsigned short theValue)
{
    unsigned short previous = 0xFFFF;

    if (theNode < theRoot->m_nodeCount) {
        __SIZE_TYPE__ offset = theNode * sizeof(I3cNode);
        register I3cNode *nodes PS2_REG("$13") = theRoot->m_nodes;
        register I3cNode *node PS2_REG("$15") = (I3cNode *)(offset + (__SIZE_TYPE__)nodes);
        register unsigned short value PS2_REG("$14") = node->m_unk06;

        node->m_unk06 = theValue;
        previous = value;
    }
    return previous;
}

int func_0022C1C8(const I3cRoot *theRoot)
{
    return theRoot->m_unk12 == 1;
}

int func_0022C1D8(I3cRoot *theRoot, unsigned char enabled)
{
    unsigned char previous = theRoot->m_unk12;

    theRoot->m_unk12 = enabled != 0;
    return previous == 1;
}

// NON_MATCHING: 31/44 differ, 1 reloc differs, 13 edits
#ifdef NON_MATCHING
int func_0022C1F8(I3rItemData *theList, const char *theName)
{
    register int count PS2_REG("$15") = I3D_U24(theList->m_unk4);
    I3rItemEntry *entries = theList->m_entries;
    register int low PS2_REG("$17");
    register int high PS2_REG("$18");
    int middle;
    int order;

    if (count != 0) {
        high = count - 1;
        low = 0;
        do {
            register int span PS2_REG("$15") = high - low;
            middle = low + (span >> 1);
            order = __builtin_strcmp(theName, entries[middle].m_name);
            if (order < 0) {
                high = middle - 1;
            } else if (order > 0) {
                low = middle + 1;
            } else {
                return middle;
            }
        } while (low <= high);
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022C1F8);
#endif

int func_0022C2A0(unsigned int theType)
{
    if (theType == 0x04 || theType == 0x16 || theType == 0x24 ||
        theType == 0x2C || theType == 0x2E || theType == 0x2F ||
        theType == 0x36 || theType == 0x3F || theType == 0x40 ||
        theType == 0x41 || theType == 0x48 || theType == 0x4E ||
        theType == 0x51) {
        return 0;
    }
    return 1;
}

void func_0022C318(void) {
}

void func_0022C320(void) {
}

// NON_MATCHING: 38/81 differ, 22 edits
#ifdef NON_MATCHING
extern void (*D_002DB360[90])(void *);
int func_0022C328(I3rItemData *theData, const void *theBase)
{
    register I3rItemData *list PS2_REG("$18") = theData;
    register const void *base PS2_REG("$19") = theBase;
    register unsigned int header PS2_REG("$15") = list->m_unk4;
    register I3rItemEntry *entries PS2_REG("$22") = list->m_entries;
    unsigned int type = header >> 24;
    register int data PS2_REG("$20") = list->m_unk0;
    register int extra PS2_REG("$21") = list->m_unkC;
    int skipFixup = 0;
    unsigned int count;
    register I3rItemEntry *originalEntries PS2_REG("$23");
    struct {
        int data;
        int extra;
    } original;
    register int result PS2_REG("$14");
    int status;
    int childResult;
    register unsigned int index PS2_REG("$17");
    register int dataOffset PS2_REG("$14");
    register I3rItemEntry *entryOffset PS2_REG("$13");
    register int extraOffset PS2_REG("$15");

    type &= 0x7F;
    if ((int)header < 0) {
        skipFixup = 1;
    }
    count = I3D_U24(header);
    status = func_0022C2A0(type);
    originalEntries = entries;
    original.data = data;
    result = 4;
    original.extra = extra;
    if (status == 0) {
        goto done;
    }

    if (data && !skipFixup) {
        result = 3;
        if (type >= 90) {
            goto done;
        }
        D_002DB360[type]((void *)(__SIZE_TYPE__)data);
    }

    index = 0;
    if (count != 0) {
        I3rItemData *entry = (I3rItemData *)originalEntries;
        do {
            register const void *childBase PS2_REG("$5") = base;
            I3rItemData *child = entry++;

            childResult = func_0022C328(child, childBase);
            if (childResult != 0) {
                goto childFailed;
            }
        } while (++index < count);
    }

    dataOffset = original.data - (__SIZE_TYPE__)base;
    entryOffset = (I3rItemEntry *)((__SIZE_TYPE__)originalEntries - (__SIZE_TYPE__)base);
    extraOffset = original.extra - (__SIZE_TYPE__)base;
    entries = originalEntries ? entryOffset : entries;
    data = original.data ? dataOffset : data;
    extra = original.extra ? extraOffset : extra;
    list->m_unk0 = data;
    list->m_unkC = extra;
    list->m_entries = entries;
    result = 0;
done:
    return result;

childFailed:
    result = childResult;
    goto done;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022C328);
#endif

int func_0022C478(I3rItemData *theData, const void *theBase)
{
    unsigned int header = theData->m_unk4;
    I3rItemEntry *entries = theData->m_entries;
    int data = theData->m_unk0;
    int extra = theData->m_unkC;
    unsigned int type = (header >> 24) & 0x7F;
    int skipFixup = 0;
    if ((int)header < 0) {
        skipFixup = 1;
    }
    unsigned int count = I3D_U24(header);
    __SIZE_TYPE__ base = (__SIZE_TYPE__)theBase;
    unsigned int i;

    if (!func_0022C2A0(type)) {
        return 4;
    }

    if (data) {
        data = base + data;
    }
    if (entries) {
        entries = (I3rItemEntry *)(base + (__SIZE_TYPE__)entries);
    }
    if (extra) {
        extra = base + extra;
    }
    theData->m_unk0 = data;
    theData->m_entries = entries;
    theData->m_unkC = extra;

    if (data && !skipFixup) {
        if (type >= 90) {
            return 3;
        }
        D_002DB4C8[type]((void *)(__SIZE_TYPE__)data);
    }

    for (i = 0; i < count; ++i) {
        int result = func_0022C478((I3rItemData *)&entries[i], theBase);
        if (result) {
            return result;
        }
    }
    return 0;
}

void func_0022C5A0(void)
{
}

void func_0022C5A8(void) {
}

void func_0022C5B0(void) {
}

void func_0022C5B8(void) {
}

void func_0022C5C0(void) {
}

void func_0022C5C8(void) {
}

void func_0022C5D0(I3rItemFixupData *theData)
{
    if (theData->m_unk20 != 0) {
        theData->m_unk20 -= (__SIZE_TYPE__)theData;
    }
    if (theData->m_unk24 != 0) {
        theData->m_unk24 -= (__SIZE_TYPE__)theData;
    }
    if (theData->m_unk28 != 0) {
        theData->m_unk28 -= (__SIZE_TYPE__)theData;
    }
}

void func_0022C608(I3rItemFixupData *theData)
{
    if (theData->m_unk20 != 0) {
        theData->m_unk20 += (__SIZE_TYPE__)theData;
    }
    if (theData->m_unk24 != 0) {
        theData->m_unk24 += (__SIZE_TYPE__)theData;
    }
    if (theData->m_unk28 != 0) {
        theData->m_unk28 += (__SIZE_TYPE__)theData;
    }
}

I3rItemData *func_0022C640(I3rItem *theItem) { return theItem->m_data; }

int func_0022C648(I3rItem *theItem) { return theItem->m_data->m_unk0 != 0; }

void func_0022C658(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022C670(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

unsigned int func_0022C688(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022C6A0(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022C6B8(I3rItem *theItem) { return theItem->m_data->m_entries; }

I3rItemEntry *func_0022C6C8(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022C6E8(void) {
}

void func_0022C6F0(void) {
}

void func_0022C6F8(I3rItemData *theData)
{
    if (theData[0].m_entries != 0) {
        theData[0].m_entries = (I3rItemEntry *)((__SIZE_TYPE__)theData[0].m_entries - (__SIZE_TYPE__)theData);
    }
    if (theData[1].m_unk0 != 0) {
        theData[1].m_unk0 -= (__SIZE_TYPE__)theData;
    }
    if (theData[1].m_entries != 0) {
        theData[1].m_entries = (I3rItemEntry *)((__SIZE_TYPE__)theData[1].m_entries - (__SIZE_TYPE__)theData);
    }
}

void func_0022C730(I3rItemData *theData)
{
    if (theData[0].m_entries != 0) {
        theData[0].m_entries = (I3rItemEntry *)((__SIZE_TYPE__)theData[0].m_entries + (__SIZE_TYPE__)theData);
    }
    if (theData[1].m_unk0 != 0) {
        theData[1].m_unk0 += (__SIZE_TYPE__)theData;
    }
    if (theData[1].m_entries != 0) {
        theData[1].m_entries = (I3rItemEntry *)((__SIZE_TYPE__)theData[1].m_entries + (__SIZE_TYPE__)theData);
    }
}

I3rItemData *func_0022C768(I3rItem *theItem) { return theItem->m_data; }

int func_0022C770(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022C780(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022C790(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

I3rItemData *func_0022C7A0(I3rItem *theItem) { return &theItem->m_data[2]; }

int func_0022C7B0(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

I3rItemData *func_0022C7C0(I3rItem *theItem) { return &theItem->m_data[3]; }

int func_0022C7D0(I3rItem *theItem) { return theItem->m_data[3].m_unk0 != 0; }

void func_0022C7E0(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022C7F8(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

unsigned int func_0022C810(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022C828(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

int func_0022C840(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(theItem->m_data, theName);
}

int func_0022C858(I3rItem *theItem, int theN) { return theItem->m_data[0].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022C870(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = theItem->m_data;
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022C8A8(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(theItem->m_data, theName) != -1;
}

I3rItemEntry *func_0022C8D0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022C8E0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

unsigned int func_0022C900(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_unk4); }

I3rItemEntry *func_0022C918(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

int func_0022C930(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[1], theName);
}

int func_0022C950(I3rItem *theItem, int theN) { return theItem->m_data[1].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022C968(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[1];
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022C9A8(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[1], theName) != -1;
}

I3rItemEntry *func_0022C9D0(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022C9E0(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

void func_0022CA00(void) {
}

void func_0022CA08(void) {
}

unsigned int func_0022CA10(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022CA28(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022CA40(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022CA50(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022CA70(void) {
}

void func_0022CA78(void) {
}

unsigned int func_0022CA80(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022CA98(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022CAB0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022CAC0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022CAE0(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022CAF8(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

void func_0022CB10(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022CB28(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

unsigned int func_0022CB40(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022CB58(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022CB70(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022CB80(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

unsigned int func_0022CBA0(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_unk4); }

I3rItemEntry *func_0022CBB8(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

int func_0022CBD0(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[1], theName);
}

int func_0022CBF0(I3rItem *theItem, int theN) { return theItem->m_data[1].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022CC08(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[1];
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022CC48(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[1], theName) != -1;
}

I3rItemEntry *func_0022CC70(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022CC80(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

unsigned int func_0022CCA0(I3rItem *theItem) { return I3D_U24(theItem->m_data[2].m_unk4); }

I3rItemEntry *func_0022CCB8(I3rItem *theItem, int theN) { return &theItem->m_data[2].m_entries[theN]; }

int func_0022CCD0(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[2], theName);
}

int func_0022CCF0(I3rItem *theItem, int theN) { return theItem->m_data[2].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022CD08(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[2];
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022CD48(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[2], theName) != -1;
}

I3rItemEntry *func_0022CD70(I3rItem *theItem) { return theItem->m_data[2].m_entries; }

I3rItemEntry *func_0022CD80(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[2];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

I3rItemData *func_0022CDA0(I3rItem *theItem) { return &theItem->m_data[3]; }

int func_0022CDB0(I3rItem *theItem) { return theItem->m_data[3].m_unk0 != 0; }

unsigned int func_0022CDC0(I3rItem *theItem) { return I3D_U24(theItem->m_data[4].m_unk4); }

I3rItemEntry *func_0022CDD8(I3rItem *theItem, int theN) { return &theItem->m_data[4].m_entries[theN]; }

int func_0022CDF0(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[4], theName);
}

int func_0022CE10(I3rItem *theItem, int theN) { return theItem->m_data[4].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022CE28(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[4];
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022CE68(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[4], theName) != -1;
}

I3rItemEntry *func_0022CE90(I3rItem *theItem) { return theItem->m_data[4].m_entries; }

I3rItemEntry *func_0022CEA0(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[4];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

unsigned int func_0022CEC0(I3rItem *theItem) { return I3D_U24(theItem->m_data[5].m_unk4); }

I3rItemEntry *func_0022CED8(I3rItem *theItem, int theN) { return &theItem->m_data[5].m_entries[theN]; }

I3rItemEntry *func_0022CEF0(I3rItem *theItem) { return theItem->m_data[5].m_entries; }

I3rItemEntry *func_0022CF00(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[5];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

void func_0022CF20(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022CF38(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

unsigned int func_0022CF50(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022CF68(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022CF80(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022CF90(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

I3rItemData *func_0022CFB0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022CFC0(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022CFD0(void) {
}

void func_0022CFD8(void) {
}

I3rItemData *func_0022CFE0(I3rItem *theItem) { return theItem->m_data; }

int func_0022CFE8(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void func_0022CFF8(I3rItemData *theData)
{
    if (theData[0].m_entries != 0) {
        theData[0].m_entries = (I3rItemEntry *)((__SIZE_TYPE__)theData[0].m_entries - (__SIZE_TYPE__)theData);
    }
    if (theData[0].m_unkC != 0) {
        theData[0].m_unkC -= (__SIZE_TYPE__)theData;
    }
    if (theData[1].m_unk0 != 0) {
        theData[1].m_unk0 -= (__SIZE_TYPE__)theData;
    }
}

void func_0022D030(I3rItemData *theData)
{
    if (theData[0].m_entries != 0) {
        theData[0].m_entries = (I3rItemEntry *)((__SIZE_TYPE__)theData[0].m_entries + (__SIZE_TYPE__)theData);
    }
    if (theData[0].m_unkC != 0) {
        theData[0].m_unkC += (__SIZE_TYPE__)theData;
    }
    if (theData[1].m_unk0 != 0) {
        theData[1].m_unk0 += (__SIZE_TYPE__)theData;
    }
}

I3rItemData *func_0022D068(I3rItem *theItem) { return theItem->m_data; }

int func_0022D070(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void func_0022D080(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022D098(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

void func_0022D0B0(void) {
}

void func_0022D0B8(void) {
}

I3rItemData *func_0022D0C0(I3rItem *theItem) { return theItem->m_data; }

int func_0022D0C8(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022D0D8(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022D0E8(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022D0F8(void) {
}

void func_0022D100(void) {
}

I3rItemData *func_0022D108(I3rItem *theItem) { return theItem->m_data; }

int func_0022D110(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void func_0022D120(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022D138(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

unsigned int func_0022D150(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022D168(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D180(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D190(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022D1B0(void) {
}

void func_0022D1B8(void) {
}

unsigned int func_0022D1C0(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022D1D8(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D1F0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D200(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022D220(void) {
}

void func_0022D228(void) {
}

void func_0022D230(void) {
}

void func_0022D238(void) {
}

void func_0022D240(I3rItemPointerBlock *theBlock)
{
    register unsigned int count PS2_REG("$9");
    register unsigned int i PS2_REG("$10");
    register void **entries PS2_REG("$11");
    register void **offset PS2_REG("$15");

    if (theBlock->m_unk00 != 0) {
        theBlock->m_unk00 = (void *)((__SIZE_TYPE__)theBlock->m_unk00 - (__SIZE_TYPE__)theBlock);
    }
    if (theBlock->m_unk04 != 0) {
        theBlock->m_unk04 = (void *)((__SIZE_TYPE__)theBlock->m_unk04 - (__SIZE_TYPE__)theBlock);
    }
    count = theBlock->m_count;
    i = 0;
    if (count != 0) {
        entries = theBlock->m_entries;
        do {
            register void **entry PS2_REG("$13") = &entries[i];

            ++i;
            if (*entry != 0) {
                void *entryOffset = (void *)((__SIZE_TYPE__)*entry - (__SIZE_TYPE__)theBlock);

                __builtin_memcpy(entry, &entryOffset, sizeof(entryOffset));
                entries = theBlock->m_entries;
            }
        } while (i < count);
    } else {
        void **emptyEntries;

        __builtin_memcpy(&emptyEntries, &theBlock->m_entries, sizeof(emptyEntries));
        entries = emptyEntries;
    }
    offset = (void **)((__SIZE_TYPE__)entries - (__SIZE_TYPE__)theBlock);
    if (entries != 0) {
        theBlock->m_entries = offset;
    }
}

void func_0022D2B8(I3rItemPointerBlock *theBlock)
{
    register unsigned int count PS2_REG("$10");
    unsigned int i;

    if (theBlock->m_unk00 != 0) {
        theBlock->m_unk00 = (void *)((__SIZE_TYPE__)theBlock->m_unk00 + (__SIZE_TYPE__)theBlock);
    }
    if (theBlock->m_unk04 != 0) {
        theBlock->m_unk04 = (void *)((__SIZE_TYPE__)theBlock->m_unk04 + (__SIZE_TYPE__)theBlock);
    }
    if (theBlock->m_entries != 0) {
        theBlock->m_entries = (void **)((__SIZE_TYPE__)theBlock->m_entries + (__SIZE_TYPE__)theBlock);
    }
    count = theBlock->m_count;
    for (i = 0; i < count; ++i) {
        register void **entry PS2_REG("$14") = theBlock->m_entries;
        entry += i;

        if (*entry != 0) {
            *entry = (void *)((__SIZE_TYPE__)*entry + (__SIZE_TYPE__)theBlock);
        }
    }
}

unsigned int func_0022D328(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022D340(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D358(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D368(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022D388(void) {
}

void func_0022D390(void) {
}

I3rItemData *func_0022D398(I3rItem *theItem) { return theItem->m_data; }

int func_0022D3A0(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

unsigned int func_0022D3B0(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_unk4); }

I3rItemEntry *func_0022D3C8(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

I3rItemEntry *func_0022D3E0(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022D3F0(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

void func_0022D410(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022D428(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

void func_0022D440(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022D458(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

void func_0022D470(void) {
}

void func_0022D478(void) {
}

void func_0022D480(void) {
}

void func_0022D488(void) {
}

void func_0022D490(void) {
}

void func_0022D498(void) {
}

unsigned int func_0022D4A0(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022D4B8(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D4D0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D4E0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

I3rItemData *func_0022D500(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022D510(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022D520(I3rItemData *theData)
{
    if (theData->m_unk4 != 0) {
        theData->m_unk4 = theData->m_unk4 - (__SIZE_TYPE__)theData;
    }
}

void func_0022D538(I3rItemData *theData)
{
    if (theData->m_unk4 != 0) {
        theData->m_unk4 = theData->m_unk4 + (__SIZE_TYPE__)theData;
    }
}

void func_0022D550(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022D568(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

unsigned int func_0022D580(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022D598(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D5B0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D5C0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

I3rItemData *func_0022D5E0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022D5F0(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022D600(void) {
}

void func_0022D608(void) {
}

void func_0022D610(void) {
}

void func_0022D618(void) {
}

unsigned int func_0022D620(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022D638(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D650(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D660(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

I3rItemData *func_0022D680(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022D690(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022D6A0(void) {
}

void func_0022D6A8(void) {
}

void func_0022D6B0(I3rItemPointerTable *theTable)
{
    register unsigned int count PS2_REG("$10") = theTable->m_count;
    unsigned int i;

    for (i = 0; i < count; ++i) {
        register void **entry PS2_REG("$14") = theTable->m_unk04;
        entry += i;

        if (*entry != 0) {
            *entry = (void *)((__SIZE_TYPE__)*entry - (__SIZE_TYPE__)theTable);
        }
    }
    if (theTable->m_unk00 != 0) {
        theTable->m_unk00 = (void *)((__SIZE_TYPE__)theTable->m_unk00 - (__SIZE_TYPE__)theTable);
    }
    if (theTable->m_unk04 != 0) {
        theTable->m_unk04 = (void **)((__SIZE_TYPE__)theTable->m_unk04 - (__SIZE_TYPE__)theTable);
    }
}

void func_0022D710(I3rItemPointerTable *theTable)
{
    register unsigned int count PS2_REG("$10");
    unsigned int i;

    if (theTable->m_unk00 != 0) {
        theTable->m_unk00 = (void *)((__SIZE_TYPE__)theTable->m_unk00 + (__SIZE_TYPE__)theTable);
    }
    if (theTable->m_unk04 != 0) {
        theTable->m_unk04 = (void **)((__SIZE_TYPE__)theTable->m_unk04 + (__SIZE_TYPE__)theTable);
    }

    count = theTable->m_count;
    for (i = 0; i < count; ++i) {
        register void **entry PS2_REG("$14") = theTable->m_unk04;
        entry += i;

        if (*entry != 0) {
            *entry = (void *)((__SIZE_TYPE__)*entry + (__SIZE_TYPE__)theTable);
        }
    }
}

I3rItemData *func_0022D770(I3rItem *theItem) { return theItem->m_data; }

int func_0022D778(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022D788(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022D798(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

I3rItemData *func_0022D7A8(I3rItem *theItem) { return &theItem->m_data[2]; }

int func_0022D7B8(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

I3rItemData *func_0022D7C8(I3rItem *theItem) { return &theItem->m_data[3]; }

int func_0022D7D8(I3rItem *theItem) { return theItem->m_data[3].m_unk0 != 0; }

I3rItemData *func_0022D7E8(I3rItem *theItem) { return &theItem->m_data[4]; }

int func_0022D7F8(I3rItem *theItem) { return theItem->m_data[4].m_unk0 != 0; }

void func_0022D808(void) {
}

void func_0022D810(void) {
}

void func_0022D818(void) {
}

void func_0022D820(void) {
}

unsigned int func_0022D828(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022D840(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D858(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D868(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022D888(void) {
}

void func_0022D890(void) {
}

void func_0022D898(void) {
}

void func_0022D8A0(void) {
}

void func_0022D8A8(void) {
}

void func_0022D8B0(void) {
}

I3rItemData *func_0022D8B8(I3rItem *theItem) { return theItem->m_data; }

int func_0022D8C0(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022D8D0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022D8E0(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022D8F0(void) {
}

void func_0022D8F8(void) {
}

I3rItemData *func_0022D900(I3rItem *theItem) { return theItem->m_data; }

int func_0022D908(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022D918(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022D928(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

I3rItemData *func_0022D938(I3rItem *theItem) { return &theItem->m_data[2]; }

int func_0022D948(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

void func_0022D958(void) {
}

void func_0022D960(void) {
}

I3rItemData *func_0022D968(I3rItem *theItem) { return theItem->m_data; }

int func_0022D970(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void func_0022D980(void) {
}

void func_0022D988(void) {
}

unsigned int func_0022D990(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022D9A8(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D9C0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D9D0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

I3rItemData *func_0022D9F0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022DA00(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022DA10(void) {
}

void func_0022DA18(void) {
}

unsigned int func_0022DA20(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022DA38(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022DA50(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022DA60(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022DA80(void) {
}

void func_0022DA88(void) {
}

I3rItemData *func_0022DA90(I3rItem *theItem) { return theItem->m_data; }

int func_0022DA98(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void func_0022DAA8(void) {
}

void func_0022DAB0(void) {
}

I3rItemData *func_0022DAB8(I3rItem *theItem) { return theItem->m_data; }

int func_0022DAC0(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void func_0022DAD0(void) {
}

void func_0022DAD8(void) {
}

void func_0022DAE0(void) {
}

void func_0022DAE8(void) {
}

void func_0022DAF0(void) {
}

void func_0022DAF8(void) {
}

I3rItemData *func_0022DB00(I3rItem *theItem) { return theItem->m_data; }

int func_0022DB08(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void func_0022DB18(void) {
}

void func_0022DB20(void) {
}

void func_0022DB28(void) {
}

void func_0022DB30(void) {
}

void func_0022DB38(void) {
}

void func_0022DB40(void) {
}

I3rItemData *func_0022DB48(I3rItem *theItem) { return theItem->m_data; }

int func_0022DB50(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022DB60(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022DB70(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

I3rItemData *func_0022DB80(I3rItem *theItem) { return &theItem->m_data[2]; }

int func_0022DB90(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

void func_0022DBA0(void) {
}

void func_0022DBA8(void) {
}

I3rItemData *func_0022DBB0(I3rItem *theItem) { return theItem->m_data; }

int func_0022DBB8(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void func_0022DBC8(void) {
}

void func_0022DBD0(void) {
}

I3rItemData *func_0022DBD8(I3rItem *theItem) { return theItem->m_data; }

int func_0022DBE0(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022DBF0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022DC00(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022DC10(void) {
}

void func_0022DC18(void) {
}

I3rItemData *func_0022DC20(I3rItem *theItem) { return theItem->m_data; }

int func_0022DC28(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022DC38(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022DC48(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022DC58(void) {
}

void func_0022DC60(void) {
}

I3rItemData *func_0022DC68(I3rItem *theItem) { return theItem->m_data; }

int func_0022DC70(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *func_0022DC80(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022DC90(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

I3rItemData *func_0022DCA0(I3rItem *theItem) { return &theItem->m_data[2]; }

int func_0022DCB0(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

I3rItemData *func_0022DCC0(I3rItem *theItem) { return &theItem->m_data[3]; }

int func_0022DCD0(I3rItem *theItem) { return theItem->m_data[3].m_unk0 != 0; }

I3rItemData *func_0022DCE0(I3rItem *theItem) { return &theItem->m_data[4]; }

int func_0022DCF0(I3rItem *theItem) { return theItem->m_data[4].m_unk0 != 0; }

I3rItemData *func_0022DD00(I3rItem *theItem) { return &theItem->m_data[5]; }

int func_0022DD10(I3rItem *theItem) { return theItem->m_data[5].m_unk0 != 0; }

I3rItemData *func_0022DD20(I3rItem *theItem) { return &theItem->m_data[6]; }

int func_0022DD30(I3rItem *theItem) { return theItem->m_data[6].m_unk0 != 0; }

I3rItemData *func_0022DD40(I3rItem *theItem) { return &theItem->m_data[7]; }

int func_0022DD50(I3rItem *theItem) { return theItem->m_data[7].m_unk0 != 0; }

I3rItemData *func_0022DD60(I3rItem *theItem) { return &theItem->m_data[8]; }

int func_0022DD70(I3rItem *theItem) { return theItem->m_data[8].m_unk0 != 0; }

I3rItemData *func_0022DD80(I3rItem *theItem) { return &theItem->m_data[9]; }

int func_0022DD90(I3rItem *theItem) { return theItem->m_data[9].m_unk0 != 0; }

I3rItemData *func_0022DDA0(I3rItem *theItem) { return &theItem->m_data[10]; }

int func_0022DDB0(I3rItem *theItem) { return theItem->m_data[10].m_unk0 != 0; }

I3rItemData *func_0022DDC0(I3rItem *theItem) { return &theItem->m_data[11]; }

int func_0022DDD0(I3rItem *theItem) { return theItem->m_data[11].m_unk0 != 0; }

I3rItemData *func_0022DDE0(I3rItem *theItem) { return &theItem->m_data[12]; }

int func_0022DDF0(I3rItem *theItem) { return theItem->m_data[12].m_unk0 != 0; }

I3rItemData *func_0022DE00(I3rItem *theItem) { return &theItem->m_data[13]; }

int func_0022DE10(I3rItem *theItem) { return theItem->m_data[13].m_unk0 != 0; }

I3rItemData *func_0022DE20(I3rItem *theItem) { return &theItem->m_data[14]; }

int func_0022DE30(I3rItem *theItem) { return theItem->m_data[14].m_unk0 != 0; }

unsigned int func_0022DE40(I3rItem *theItem) { return I3D_U24(theItem->m_data[15].m_unk4); }

I3rItemEntry *func_0022DE58(I3rItem *theItem, int theN) { return &theItem->m_data[15].m_entries[theN]; }

I3rItemEntry *func_0022DE70(I3rItem *theItem) { return theItem->m_data[15].m_entries; }

I3rItemEntry *func_0022DE80(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[15];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

I3rItemData *func_0022DEA0(I3rItem *theItem) { return &theItem->m_data[16]; }

int func_0022DEB0(I3rItem *theItem) { return theItem->m_data[16].m_unk0 != 0; }

void func_0022DEC0(I3rItemPointerTable *theTable)
{
    unsigned int count = theTable->m_count;
    unsigned int index = 0;
    __SIZE_TYPE__ base = (__SIZE_TYPE__)theTable;

    if (count != 0) {
        do {
            unsigned int slot = index++;
            register void **list PS2_REG("$15") = theTable->m_unk04;
            void **entry = &list[slot];
            register void **otherEntry PS2_REG("$15");
            void *relative;

            if (*entry != 0) {
                relative = (void *)((__SIZE_TYPE__)*entry - base);
                __builtin_memcpy(entry, &relative, sizeof(relative));
            }

            otherEntry = (void **)theTable->m_unk00;
            otherEntry += slot;
            if (*otherEntry != 0) {
                relative = (void *)((__SIZE_TYPE__)*otherEntry - base);
                __builtin_memcpy(otherEntry, &relative, sizeof(relative));
            }
        } while (index < count);
    }

    if (theTable->m_unk00 != 0) {
        theTable->m_unk00 = (void *)((__SIZE_TYPE__)theTable->m_unk00 - base);
    }
    if (theTable->m_unk04 != 0) {
        theTable->m_unk04 = (void **)((__SIZE_TYPE__)theTable->m_unk04 - base);
    }
}

void func_0022DF38(I3rItemPointerTable *theTable)
{
    unsigned int count;
    unsigned int index;
    __SIZE_TYPE__ base = (__SIZE_TYPE__)theTable;

    if (theTable->m_unk00 != 0) {
        theTable->m_unk00 = (void *)((__SIZE_TYPE__)theTable->m_unk00 + base);
    }
    if (theTable->m_unk04 != 0) {
        theTable->m_unk04 = (void **)((__SIZE_TYPE__)theTable->m_unk04 + base);
    }

    count = theTable->m_count;
    index = 0;
    if (count != 0) {
        do {
            unsigned int slot = index++;
            register void **list PS2_REG("$15") = theTable->m_unk04;
            void **entry = &list[slot];
            register void **otherEntry PS2_REG("$15");
            void *address;

            if (*entry != 0) {
                address = (void *)((__SIZE_TYPE__)*entry + base);
                __builtin_memcpy(entry, &address, sizeof(address));
            }

            otherEntry = (void **)theTable->m_unk00;
            otherEntry += slot;
            if (*otherEntry != 0) {
                address = (void *)((__SIZE_TYPE__)*otherEntry + base);
                __builtin_memcpy(otherEntry, &address, sizeof(address));
            }
        } while (index < count);
    }
}

I3rItemData *func_0022DFB0(I3rItem *theItem) { return theItem->m_data; }

int func_0022DFB8(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void func_0022DFC8(void) {
}

void func_0022DFD0(void) {
}

I3rItemData *func_0022DFD8(I3rItem *theItem) { return theItem->m_data; }

int func_0022DFE0(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

unsigned int func_0022DFF0(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_unk4); }

I3rItemEntry *func_0022E008(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

int func_0022E020(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[1], theName);
}

int func_0022E040(I3rItem *theItem, int theN) { return theItem->m_data[1].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022E058(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[1];
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022E098(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[1], theName) != -1;
}

I3rItemEntry *func_0022E0C0(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022E0D0(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

void func_0022E0F0(void) {
}

void func_0022E0F8(void) {
}

void func_0022E100(void) {
}

void func_0022E108(void) {
}

void func_0022E110(void) {
}

void func_0022E118(void) {
}

unsigned int func_0022E120(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022E138(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022E150(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E160(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022E180(I3rItemPointerTable *theTable)
{
    register unsigned int count PS2_REG("$10") = theTable->m_count;
    unsigned int i;

    for (i = 0; i < count; ++i) {
        register void **entry PS2_REG("$14") = theTable->m_unk04;
        entry += i;

        if (*entry != 0) {
            *entry = (void *)((__SIZE_TYPE__)*entry - (__SIZE_TYPE__)theTable);
        }
    }
    if (theTable->m_unk00 != 0) {
        theTable->m_unk00 = (void *)((__SIZE_TYPE__)theTable->m_unk00 - (__SIZE_TYPE__)theTable);
    }
    if (theTable->m_unk04 != 0) {
        theTable->m_unk04 = (void **)((__SIZE_TYPE__)theTable->m_unk04 - (__SIZE_TYPE__)theTable);
    }
}

void func_0022E1E0(I3rItemPointerTable *theTable)
{
    register unsigned int count PS2_REG("$10");
    unsigned int i;

    if (theTable->m_unk00 != 0) {
        theTable->m_unk00 = (void *)((__SIZE_TYPE__)theTable->m_unk00 + (__SIZE_TYPE__)theTable);
    }
    if (theTable->m_unk04 != 0) {
        theTable->m_unk04 = (void **)((__SIZE_TYPE__)theTable->m_unk04 + (__SIZE_TYPE__)theTable);
    }

    count = theTable->m_count;
    for (i = 0; i < count; ++i) {
        register void **entry PS2_REG("$14") = theTable->m_unk04;
        entry += i;

        if (*entry != 0) {
            *entry = (void *)((__SIZE_TYPE__)*entry + (__SIZE_TYPE__)theTable);
        }
    }
}

unsigned int func_0022E240(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022E258(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022E270(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E280(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

void func_0022E2A0(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 - (__SIZE_TYPE__)theData;
    }
}

void func_0022E2B8(I3rItemData *theData)
{
    if (theData->m_unk0 != 0) {
        theData->m_unk0 = theData->m_unk0 + (__SIZE_TYPE__)theData;
    }
}

unsigned int func_0022E2D0(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022E2E8(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

int func_0022E300(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(theItem->m_data, theName);
}

int func_0022E318(I3rItem *theItem, int theN) { return theItem->m_data[0].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022E330(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = theItem->m_data;
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022E368(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(theItem->m_data, theName) != -1;
}

I3rItemEntry *func_0022E390(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E3A0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

I3rItemData *func_0022E3C0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022E3D0(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022E3E0(void) {
}

void func_0022E3E8(void) {
}

unsigned int func_0022E3F0(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022E408(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022E420(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E430(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

I3rItemData *func_0022E450(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022E460(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022E470(void) {
}

void func_0022E478(void) {
}

unsigned int func_0022E480(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022E498(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022E4B0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E4C0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

I3rItemData *func_0022E4E0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022E4F0(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022E500(void) {
}

void func_0022E508(void) {
}

unsigned int func_0022E510(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_unk4); }

I3rItemEntry *func_0022E528(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

int func_0022E540(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(theItem->m_data, theName);
}

int func_0022E558(I3rItem *theItem, int theN) { return theItem->m_data[0].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022E570(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = theItem->m_data;
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022E5A8(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(theItem->m_data, theName) != -1;
}

I3rItemEntry *func_0022E5D0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E5E0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_unk4)];
}

I3rItemData *func_0022E600(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022E610(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

unsigned int func_0022E620(I3rItem *theItem) { return I3D_U24(theItem->m_data[2].m_unk4); }

I3rItemEntry *func_0022E638(I3rItem *theItem, int theN) { return &theItem->m_data[2].m_entries[theN]; }

int func_0022E650(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[2], theName);
}

int func_0022E670(I3rItem *theItem, int theN) { return theItem->m_data[2].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022E688(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[2];
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022E6C8(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[2], theName) != -1;
}

I3rItemEntry *func_0022E6F0(I3rItem *theItem) { return theItem->m_data[2].m_entries; }

I3rItemEntry *func_0022E700(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[2];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

unsigned int func_0022E720(I3rItem *theItem) { return I3D_U24(theItem->m_data[3].m_unk4); }

I3rItemEntry *func_0022E738(I3rItem *theItem, int theN) { return &theItem->m_data[3].m_entries[theN]; }

int func_0022E750(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[3], theName);
}

int func_0022E770(I3rItem *theItem, int theN) { return theItem->m_data[3].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022E788(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[3];
    int index = func_0022C1F8(list, theName);
    return &list->m_entries[index];
}

int func_0022E7C8(I3rItem *theItem, const char *theName)
{
    return func_0022C1F8(&theItem->m_data[3], theName) != -1;
}

I3rItemEntry *func_0022E7F0(I3rItem *theItem) { return theItem->m_data[3].m_entries; }

I3rItemEntry *func_0022E800(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[3];
    return &list->m_entries[I3D_U24(list->m_unk4)];
}

I3rItemData *func_0022E820(I3rItem *theItem) { return &theItem->m_data[4]; }

int func_0022E830(I3rItem *theItem) { return theItem->m_data[4].m_unk0 != 0; }

// NON_MATCHING: 3/69 differ, 4 edits
#ifdef NON_MATCHING
void func_0022E840(I3dVector (*theOut)[3], const I3mRoot *theFirst, const I3mNode *theNodeA,
                  const I3mRoot *theSecond, const I3mNode *theNodeB, int theFlags,
                  float theTimeA, float theTimeB, float theRate)
{
    I3dVector sample[3] ALIGNED(16);
    struct {
        const unsigned short *first;
        const unsigned short *second;
    } selected ALIGNED(8), keys ALIGNED(8);
    int sampledA;
    int sampledB;

    {
        register const unsigned short *first PS2_REG("$2");
        register const float *times PS2_REG("$5");

        first = func_00230380(theNodeA, theFirst->m_unk24, theTimeA);
        times = theSecond->m_unk24;
        keys.first = first;
        keys.second = func_00230380(theNodeB, times, theTimeB);
    }
    selected = keys;
    sampledA = func_00230160(selected.first, theOut, theFlags, theFirst, theTimeA);
    sampledB = func_00230160(selected.second, &sample, theFlags, theSecond, theTimeB);

    if (sampledA) {
        if (sampledB) {
            func_0022F610(theOut, theOut, &sample, theRate);
        }
    } else if (sampledB) {
        u_long128 row0 = *(const u_long128 *)sample[0];
        u_long128 row1 = *(const u_long128 *)sample[1];
        u_long128 row2 = *(const u_long128 *)sample[2];

        *(u_long128 *)(*theOut)[0] = row0;
        *(u_long128 *)(*theOut)[1] = row1;
        *(u_long128 *)(*theOut)[2] = row2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022E840);
#endif

float func_0022E958(void *theRoot)
{
    const I3mRoot *root = (const I3mRoot *)theRoot;
    return root->m_unk18;
}

void func_0022E960(void *theRoot, I3dVector (*theOut)[3], int theFlags, float theTime)
{
    const I3mRoot *root = (const I3mRoot *)theRoot;
    unsigned short count = root->m_nodeCount;

    if (count != 0) {
        I3dVector (*posture)[3] = theOut;
        int remaining = count;
        int index = 0;

        do {
            const unsigned short *keyframe;

            --remaining;
            keyframe = func_00230380(&root->m_nodes[index++], root->m_unk24, theTime);
            func_00230160(keyframe, posture, theFlags, root, theTime);
            ++posture;
        } while (remaining != 0);
    }
}

void func_0022EA08(void *theRoot, I3dVector (*theOut)[3], const float *theTimes, int theFlags)
{
    const I3mRoot *root = (const I3mRoot *)theRoot;
    unsigned short count = root->m_nodeCount;

    if (count != 0) {
        I3dVector (*posture)[3] = theOut;
        const float *time = theTimes;
        int remaining = count;
        int index = 0;

        do {
            const unsigned short *keyframe;

            --remaining;
            keyframe = func_00230380(&root->m_nodes[index++], root->m_unk24, *time);
            func_00230160(keyframe, posture, theFlags, root, *time);
            ++posture;
            ++time;
        } while (remaining != 0);
    }
}

void func_0022EAB0(void *theFirst, I3dVector (*theOut)[3], void *theSecond, int theFlags,
                   float theTimeA, float theTimeB, float theRate)
{
    const I3mRoot *first = (const I3mRoot *)theFirst;
    const I3mRoot *second = (const I3mRoot *)theSecond;
    unsigned short count = first->m_nodeCount;

    if (count != 0) {
        I3dVector (*posture)[3] = theOut;
        int remaining = count;
        __SIZE_TYPE__ offset = 0;

        do {
            const I3mNode *nodeA = (const I3mNode *)((const char *)first->m_nodes + offset);
            const I3mNode *nodeB = (const I3mNode *)((const char *)second->m_nodes + offset);

            offset += sizeof(*nodeA);
            func_0022E840(posture, first, nodeA, second, nodeB, theFlags, theTimeA, theTimeB, theRate);
            --remaining;
            ++posture;
        } while (remaining != 0);
    }
}

// NON_MATCHING: 2/51 differ, 2 edits
#ifdef NON_MATCHING
void func_0022EB78(void *theFirst, I3dVector (*theOut)[3], void *theSecond,
                   const float *theRates, int theFlags, float theTimeA, float theTimeB)
{
    const I3mRoot *first = (const I3mRoot *)theFirst;
    const I3mRoot *second = (const I3mRoot *)theSecond;
    unsigned short count = first->m_nodeCount;

    if (count != 0) {
        const float *rate = theRates;
        I3dVector (*posture)[3] = theOut;
        int remaining = count;
        unsigned int index = 0;

        do {
            const I3mNode *nodeA = &first->m_nodes[index];
            const I3mNode *nodeB = &second->m_nodes[index];

            func_0022E840(posture, first, nodeA, second, nodeB, theFlags, theTimeA, theTimeB, *rate++);
            ++index;
            --remaining;
            ++posture;
        } while (remaining != 0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022EB78);
#endif

void func_0022EC48(const I3mRoot *theFirst, I3dVector (*theOut)[3], const float *theTimesA,
                   const I3mRoot *theSecond, const float *theTimesB, int theFlags, float theRate)
{
    int index = 0;
    register int count PS2_REG("$23") = theFirst->m_nodeCount;

    if (count != 0) {
        I3dVector (*posture)[3] = theOut;
        __SIZE_TYPE__ offset = 0;

        do {
            const I3mNode *nodeA = (const I3mNode *)((const char *)theFirst->m_nodes + offset);
            const I3mNode *nodeB = (const I3mNode *)((const char *)theSecond->m_nodes + offset);

            func_0022E840(posture, theFirst, nodeA, theSecond, nodeB, theFlags,
                          theTimesA[index], theTimesB[index], theRate);
            ++index;
            offset += sizeof(*nodeA);
            ++posture;
        } while (index < count);
    }
}

// NON_MATCHING: 4/56 differ, 3 edits
#ifdef NON_MATCHING
void func_0022ED28(const I3mRoot *theFirst, I3dVector (*theOut)[3], const float *theTimesA,
                   const I3mRoot *theSecond, const float *theTimesB,
                   const float *theRates, int theFlags)
{
    register int count PS2_REG("$22") = theFirst->m_nodeCount;
    register int index PS2_REG("$18") = 0;

    if (count != 0) {
        I3dVector (*posture)[3] = theOut;
        __SIZE_TYPE__ offset = 0;

        do {
            const I3mNode *nodeA = (const I3mNode *)((const char *)theFirst->m_nodes + offset);
            const I3mNode *nodeB = (const I3mNode *)((const char *)theSecond->m_nodes + offset);

            float timeA = theTimesA[index];
            float timeB = theTimesB[index];
            float rate = theRates[index];

            ++index;
            func_0022E840(posture, theFirst, nodeA, theSecond, nodeB, theFlags, timeA, timeB, rate);
            offset += sizeof(*nodeA);
            ++posture;
        } while (index < count);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022ED28);
#endif

void func_0022EE08(void *theRoot, I3dVector (*theOut)[3], int theFlags,
                   float theTime, float theRate)
{
    const I3mRoot *root = (const I3mRoot *)theRoot;
    unsigned short count = root->m_nodeCount;
    I3dVector sample[3] ALIGNED(16);

    if (count != 0) {
        register I3dVector (*posture)[3] PS2_REG("$16") = theOut;
        int remaining = count;
        __SIZE_TYPE__ offset = 0;

        do {
            const I3mNode *node = (const I3mNode *)((const char *)root->m_nodes + offset);
            const unsigned short *keyframe;
            register I3dVector (*target)[3] PS2_REG("$4");
            register I3dVector (*source)[3] PS2_REG("$5");
            int sampled;

            offset += sizeof(*node);
            keyframe = func_00230380(node, root->m_unk24, theTime);
            sampled = func_00230160(keyframe, &sample, theFlags, root, theTime);
            target = posture;
            source = posture++;
            if (sampled != 0) {
                func_0022F610(target, source, &sample, theRate);
            }
            --remaining;
        } while (remaining != 0);
    }
}

void func_0022EED8(void *theRoot, I3dVector (*theOut)[3], const float *theRates,
                   int theFlags, float theTime)
{
    const I3mRoot *root = (const I3mRoot *)theRoot;
    unsigned short count = root->m_nodeCount;
    I3dVector sample[3] ALIGNED(16);

    if (count != 0) {
        const float *rate = theRates;
        register I3dVector (*posture)[3] PS2_REG("$16") = theOut;
        int remaining = count;
        __SIZE_TYPE__ offset = 0;

        do {
            const I3mNode *node = (const I3mNode *)((const char *)root->m_nodes + offset);
            const unsigned short *keyframe;
            register I3dVector (*target)[3] PS2_REG("$4");
            register I3dVector (*source)[3] PS2_REG("$5");
            int sampled;

            offset += sizeof(*node);
            keyframe = func_00230380(node, root->m_unk24, theTime);
            sampled = func_00230160(keyframe, &sample, theFlags, root, theTime);
            target = posture;
            source = posture++;
            if (sampled != 0) {
                func_0022F610(target, source, &sample, *rate);
            }
            --remaining;
            ++rate;
        } while (remaining != 0);
    }
}

void func_0022EFA0(void *theRoot, I3dVector (*theOut)[3], const float *theTimes,
                   int theFlags, float theRate)
{
    const I3mRoot *root = (const I3mRoot *)theRoot;
    unsigned short count = root->m_nodeCount;
    I3dVector sample[3] ALIGNED(16);

    if (count != 0) {
        I3dVector (*posture)[3] = theOut;
        const float *time = theTimes;
        int remaining = count;
        __SIZE_TYPE__ offset = 0;

        do {
            const I3mNode *node = (const I3mNode *)((const char *)root->m_nodes + offset);
            const unsigned short *keyframe;
            register I3dVector (*target)[3] PS2_REG("$4");
            register I3dVector (*source)[3] PS2_REG("$5");
            register I3dVector (*buffer)[3] PS2_REG("$5");
            int sampled;

            offset += sizeof(*node);
            keyframe = func_00230380(node, root->m_unk24, *time);
            buffer = &sample;
            sampled = func_00230160(keyframe, buffer, theFlags, root, *time++);
            target = posture;
            source = posture++;
            if (sampled != 0) {
                func_0022F610(target, source, &sample, theRate);
            }
            --remaining;
        } while (remaining != 0);
    }
}

// NON_MATCHING: 27/59 differ, 2 relocs differ, 12 edits
#ifdef NON_MATCHING
void func_0022F070(const void *theRoot, I3dVector (*theOut)[3], const float *theTimes,
                   const float *theRates, int theFlags)
{
    const I3mRoot *root = (const I3mRoot *)theRoot;
    register int index PS2_REG("$20") = 0;
    register int count PS2_REG("$22") = root->m_nodeCount;
    I3dVector sample[3] ALIGNED(16);

    if (count != 0) {
        register I3dVector (*posture)[3] PS2_REG("$18") = theOut;
        __SIZE_TYPE__ offset = 0;

        do {
            const I3mNode *node = (const I3mNode *)((const char *)root->m_nodes + offset);
            register __SIZE_TYPE__ sampleOffset PS2_REG("$17") = index * sizeof(float);
            const float *time = (const float *)(sampleOffset + (__SIZE_TYPE__)theTimes);
            const unsigned short *keyframe;
            register I3dVector (*blendSample)[3] PS2_REG("$6");
            register const float *rate PS2_REG("$17");
            register I3dVector (*target)[3] PS2_REG("$4");
            register I3dVector (*source)[3] PS2_REG("$5");
            int sampled;

            ++index;
            offset += sizeof(*node);
            keyframe = func_00230380(node, root->m_unk24, *time);
            sampled = func_00230160(keyframe, &sample, theFlags, root, *time);
            target = posture;
            source = posture++;
            blendSample = &sample;
            rate = (const float *)(sampleOffset + (__SIZE_TYPE__)theRates);
            if (sampled != 0) {
                func_0022F610(target, source, blendSample, *rate);
            }
        } while (index < count);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022F070);
#endif

int func_0022F160(const I3mRoot *theFirst, const I3mRoot *theSecond)
{
    int count = func_0022B6F8(theFirst);
    int secondCount = func_0022B6F8(theSecond);
    register int result PS2_REG("$15") = 0;

    if (count == secondCount) {
        int index;

        for (index = 0; index < count; ++index) {
            unsigned short node = index;
            const char *first = func_0022B730(theFirst, node);
            const char *second = func_0022B730(theSecond, node);

            if (__builtin_strcmp(first, second) != 0) {
                goto different;
            }
        }
        result = 1;
    }
    goto done;

different:
    result = 0;
done:
    return result;
}

void *func_0022F220(I3dVector (*theTransforms)[3], int theCount)
{
    return __builtin_memset(theTransforms, 0, theCount * sizeof(*theTransforms));
}

void func_0022F240(I3dVector (*theTransforms)[3], int theCount,
                  const I3dVector (*thePoses)[3], float theWeight)
{
    I3dVector scaled ALIGNED(16);
    int index = theCount - 1;

    if (index >= 0) {
        __SIZE_TYPE__ offset = index * sizeof(*thePoses);
        register __SIZE_TYPE__ pose PS2_REG("$19") = offset + (__SIZE_TYPE__)thePoses;
        __SIZE_TYPE__ transform = offset + (__SIZE_TYPE__)theTransforms;
        __SIZE_TYPE__ rotation = transform + sizeof(I3dVector);
        register __SIZE_TYPE__ poseRotation PS2_REG("$20") = pose + sizeof(I3dVector);

        do {
            func_00237360(scaled, (const float *)poseRotation, theWeight);
            if (func_00230610((const float *)rotation, scaled) < 0.0f) {
                func_00237408((float *)rotation, (const float *)rotation, scaled);
            } else {
                func_002373D8((float *)rotation, (const float *)rotation, scaled);
            }

            --index;
            rotation -= sizeof(*theTransforms);
            func_00237360(scaled, (*(const I3dVector (*)[3])pose)[0], theWeight);
            poseRotation -= sizeof(*thePoses);
            func_002373D8((*(I3dVector (*)[3])transform)[0], (*(const I3dVector (*)[3])transform)[0], scaled);

            {
                const I3dVector *poseTail = &(*(const I3dVector (*)[3])pose)[2];
                I3dVector *transformTail;

                func_00237360(scaled, *poseTail, theWeight);
                pose -= sizeof(*thePoses);
                transformTail = &(*(I3dVector (*)[3])transform)[2];
                transform -= sizeof(*theTransforms);
                func_002373D8(*transformTail, *transformTail, scaled);
            }
        } while (index >= 0);
    }
}

void func_0022F358(I3dVector (*theTransforms)[3], int theCount,
                  const I3dVector (*thePoses)[3], const float *theWeights)
{
    I3dVector scaled ALIGNED(16);
    int index = theCount - 1;

    if (index >= 0) {
        register __SIZE_TYPE__ offset PS2_REG("$14") = index * sizeof(*thePoses);
        __SIZE_TYPE__ weights = index * sizeof(*theWeights) + (__SIZE_TYPE__)theWeights;
        register __SIZE_TYPE__ pose PS2_REG("$20") = offset + (__SIZE_TYPE__)thePoses;
        __SIZE_TYPE__ transform = offset + (__SIZE_TYPE__)theTransforms;
        __SIZE_TYPE__ rotation = transform + sizeof(I3dVector);
        register __SIZE_TYPE__ poseRotation PS2_REG("$21") = pose + sizeof(I3dVector);

        do {
            func_00237360(scaled, (const float *)poseRotation, *(const float *)weights);
            if (func_00230610((const float *)rotation, scaled) < 0.0f) {
                func_00237408((float *)rotation, (const float *)rotation, scaled);
            } else {
                func_002373D8((float *)rotation, (const float *)rotation, scaled);
            }

            --index;
            rotation -= sizeof(*theTransforms);
            func_00237360(scaled, (*(const I3dVector (*)[3])pose)[0], *(const float *)weights);
            poseRotation -= sizeof(*thePoses);
            func_002373D8((*(I3dVector (*)[3])transform)[0], (*(I3dVector (*)[3])transform)[0], scaled);

            {
                const I3dVector *poseTail = &(*(const I3dVector (*)[3])pose)[2];
                I3dVector *transformTail;

                func_00237360(scaled, *poseTail, *(const float *)weights);
                pose -= sizeof(*thePoses);
                weights -= sizeof(*theWeights);
                transformTail = &(*(I3dVector (*)[3])transform)[2];
                transform -= sizeof(*theTransforms);
                func_002373D8(*transformTail, *transformTail, scaled);
            }
        } while (index >= 0);
    }
}

void func_0022F478(I3dVector (*theTransforms)[3], int theCount)
{
    int index = theCount - 1;

    if (index >= 0) {
        __SIZE_TYPE__ offset = index * sizeof(*theTransforms);
        __SIZE_TYPE__ transform = offset + (__SIZE_TYPE__)theTransforms;
        __SIZE_TYPE__ rotation = transform + sizeof(I3dVector);

        do {
            func_00230660((float *)rotation, (const float *)rotation);
            --index;
            rotation -= sizeof(*theTransforms);
        } while (index >= 0);
    }
}

void func_0022F4D0(I3dVector (*theTransforms)[3], int theTransformCount, int thePoseCount,
                   const I3dVector (*const thePoses[])[3], const float *theWeights)
{
    int index;

    func_0022F220(theTransforms, theTransformCount);
    for (index = 0; index < thePoseCount; ++index) {
        func_0022F240(theTransforms, theTransformCount, thePoses[index], theWeights[index]);
    }
    return func_0022F478(theTransforms, theTransformCount);
}

void func_0022F570(I3dVector (*theTransforms)[3], int theTransformCount, int thePoseCount,
                   const I3dVector (*const thePoses[])[3], const float *const theWeights[])
{
    int index;

    func_0022F220(theTransforms, theTransformCount);
    for (index = 0; index < thePoseCount; ++index) {
        func_0022F358(theTransforms, theTransformCount, thePoses[index], theWeights[index]);
    }
    return func_0022F478(theTransforms, theTransformCount);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022F610);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022F7A0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022F870);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022F8D0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022F9D8);

void func_0022FB90(I3dVector (*theOut)[3], const unsigned short *theKeyframe,
                   const I3mRoot *theRoot, unsigned int theFlags)
{
    register unsigned int flags PS2_REG("$16") = theFlags;

    func_0022F9D8(theOut, theKeyframe, theRoot);
    flags &= 0x222;
    if (flags != 0) {
        flags = theRoot->m_unk10;
        flags >>= 1;
        flags &= 1;

        func_0022F8D0(theOut + 2, flags != 0 ? theKeyframe + 4 : theKeyframe + 6, theRoot);
        return func_0022F8D0(theOut + 3, flags != 0 ? theKeyframe + 2 : theKeyframe + 3, theRoot);
    }
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303A80);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022FC38);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022FD58);

// NON_MATCHING: 56/62 differ, 5 relocs differ, 19 edits
#ifdef NON_MATCHING
extern void func_0022FD58(const unsigned short *, const I3mRoot *, I3dVector (*)[3], int, float);
int func_00230160(const unsigned short *theKeyframe, I3dVector (*theOut)[3],
                  int theFlags, const I3mRoot *theRoot, float theTime)
{
    register float time PS2_REG("$f0") = theTime;
    int flags = theFlags;
    register const unsigned short *keyframe PS2_REG("$13") = theKeyframe;
    register I3dVector (*out)[3] PS2_REG("$11") = theOut;
    register const I3mRoot *root PS2_REG("$6") = theRoot;
    register const float *times PS2_REG("$14");
    register float start PS2_REG("$f2");
    register float rate PS2_REG("$f12");
    int result = 0;
    register int channels PS2_REG("$14");

    if (theKeyframe == 0) {
        goto done;
    }
    if (theRoot == 0) {
        goto done;
    }
    times = theRoot->m_unk24;
    start = times[theKeyframe[0]];
    rate = 1.0f;
    if (!(time < start)) {
        float elapsed = time - start;
        unsigned short scaleIndex = theKeyframe[1];
        register float zero PS2_REG("$f3") = 0.0f;

        time = times[scaleIndex];
        rate = 1.0f - elapsed * time;
        if (rate < zero) {
            rate = zero;
        }
    }

    if (rate != 1.0f) {
        goto blend;
    }
    func_0022F8D0(out, keyframe, root);
    result = 1;

done:
    return result;

blend:
    channels = flags & 0x222;
    if (channels != 0 && (root->m_unk10 & 4)) {
        register int mask PS2_REG("$15") = ~0x222;

        int shifted = channels >> 1;

        mask &= flags;
        flags = mask | shifted;
    }
    func_0022FD58(keyframe, root, out, flags, rate);
    result = 1;
    goto done;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230160);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230258);

unsigned short func_00230378(const I3mTrack *theTrack)
{
    return theTrack->m_unk06;
}

const unsigned short *func_00230380(const I3mNode *theNode, const float *theTimes,
                                     float theTime)
{
    int stride = (unsigned char)theNode->m_unk04;
    int count = theNode->m_unk06;
    register const unsigned short *keys PS2_REG("$4");
    const unsigned short *key = 0;
    register const unsigned short *base PS2_REG("$12");
    int step;
    int words;
    register int lastIndex PS2_REG("$15");
    register __SIZE_TYPE__ lastTime PS2_REG("$14");

    if (count == 0) {
        goto done;
    }
    keys = theNode->m_unk08;
    if (keys == 0) {
        goto done;
    }
    key = keys;
    if (theTime <= theTimes[*keys]) {
        goto done;
    }
    lastIndex = count - 1;
    base = keys;
    words = lastIndex * stride;
    keys += words;
    key = keys;
    lastTime = *keys;
    lastTime *= sizeof(float);
    lastTime += (__SIZE_TYPE__)theTimes;
    if (*(const float *)lastTime <= theTime) {
        goto done;
    }

    words = (count >> 1) * stride;
    step = (count + 3) >> 2;
    key = base + words;
    for (;;) {
        int distance = stride * step;

        if (theTime < theTimes[*key]) {
            key -= distance;
        } else {
            if (theTime <= theTimes[key[stride]]) {
                goto done;
            }
            key += distance;
        }
        if (step != 1) {
            step >>= 1;
        }
    }

done:
    return key;
}

void func_00230470(float *theOut, const float *a, const float *b)
{
    float ay = a[1];
    float bz = b[2];
    float az = a[2];
    float by = b[1];
    float aw = a[3];
    float bx = b[0];
    float bw = b[3];
    float ax = a[0];

    theOut[0] = ((ay * bz - az * by) + aw * bx) + ax * bw;
    theOut[1] = ((az * bx - ax * bz) + aw * by) + ay * bw;
    theOut[2] = ((ax * by - ay * bx) + aw * bz) + az * bw;
    theOut[3] = ((aw * bw - ax * bx) - ay * by) - az * bz;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002304E8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230570);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230610);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230638);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230660);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230688);

extern void func_00237480(I3dVector, const I3dVector, const I3dVector, float);
extern float acosf(float);

void func_00230998(I3dVector theOut, const I3dVector theFirst, const I3dVector theSecond,
                    float theWeight)
{
    float dot = func_00230610(theFirst, theSecond);

    if (dot < -0.9f || 0.9f < dot) {
        func_00237480(theOut, theFirst, theSecond, theWeight);
    } else {
        I3dVector weighted[2] ALIGNED(16);
        float angle = acosf(dot);
        float scale = 1.0f / __builtin_sinf(angle);
        float firstWeight = __builtin_sinf(angle * theWeight) * scale;
        float secondWeight = __builtin_sinf(angle * (1.0f - theWeight)) * scale;

        func_00237360(weighted[0], theFirst, firstWeight);
        func_00237360(weighted[1], theSecond, secondWeight);
        func_002373D8(theOut, weighted[0], weighted[1]);
    }
    func_00230660(theOut, theOut);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230AE8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230D70);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230DF8);

void func_00231198(I3dVector theOut, const I3dVector theAngles)
{
    register float half PS2_REG("$f21") = 0.5f;
    register float angle PS2_REG("$f20");
    float sinZ;
    register float cosZ PS2_REG("$f22");
    register float sinY PS2_REG("$f25");
    register float cosY PS2_REG("$f24");
    register float sinX PS2_REG("$f21");
    float cosX;
    float sinXCosY;
    float cosXSinY;
    float cosXCosY;
    float sinXSinY;

    angle = theAngles[2] * half;
    sinZ = __builtin_sinf(angle);
    cosZ = __builtin_cosf(angle);
    angle = theAngles[1] * half;
    sinY = __builtin_sinf(angle);
    cosY = __builtin_cosf(angle);
    angle = theAngles[0] * half;
    sinX = __builtin_sinf(angle);
    cosX = __builtin_cosf(angle);

    sinXCosY = sinX * cosY;
    cosXSinY = cosX * sinY;
    cosXCosY = cosX * cosY;
    sinXSinY = sinX * sinY;

    {
        float x = sinXCosY * cosZ - cosXSinY * sinZ;
        float y = cosXSinY * cosZ - sinXCosY * sinZ;
        float z = cosXCosY * sinZ - sinXSinY * cosZ;
        float w = cosXCosY * cosZ - sinXSinY * sinZ;

        theOut[0] = x;
        theOut[1] = y;
        theOut[2] = z;
        theOut[3] = w;
    }
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002312A0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002312E0);

extern int func_002312E0(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, int);

int func_002314C8(const float *theRay, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theUnusedMat)
{
    return func_002312E0(theRay, theTriangle, theVertices, theQuery, theNode, theTwoSided, 0);
}

int func_002314E8(const float *theRay, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theUnusedMat)
{
    return func_002312E0(theRay, theTriangle, theVertices, theQuery, theNode, theTwoSided, 1);
}

int func_00231508(const float *theRay, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theUnusedMat)
{
    return func_002312E0(theRay, theTriangle, theVertices, theQuery, theNode, theTwoSided, 3);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00231528);

extern int func_00231948(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char,
                         I3dMatrix *, int);

int func_00231E90(const float *theShape, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theMat)
{
    return func_00231948(theShape, theTriangle, theVertices, theQuery, theNode, theTwoSided, theMat, 1);
}

int func_00231EB0(const float *theShape, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theMat)
{
    return func_00231948(theShape, theTriangle, theVertices, theQuery, theNode, theTwoSided, theMat, 2);
}

// NON_MATCHING: 31/147 differ, 1 reloc differs, 7 edits
#ifdef NON_MATCHING
int func_00231ED0(const I3cTraverseContext *theContext, I3cTreeNode *theNode,
                  I3dVector *theVertices, const I3dVector theParentCenter,
                  const I3dVector theParentExtent, unsigned char theTwoSided);
int func_00231ED0(const I3cTraverseContext *theContext, I3cTreeNode *theNode,
                  I3dVector *theVertices, const I3dVector theParentCenter,
                  const I3dVector theParentExtent, unsigned char theTwoSided)
{
    I3dVector center;
    I3dVector halfSize;
    I3dVector delta;
    register int hits PS2_REG("$19");

    center[0] = theParentCenter[0] + (theParentExtent[0] * (1.0f / 127.0f)) * (float)theNode->m_center[0];
    center[1] = theParentCenter[1] + (theParentExtent[1] * (1.0f / 127.0f)) * (float)theNode->m_center[1];
    center[2] = theParentCenter[2] + (theParentExtent[2] * (1.0f / 127.0f)) * (float)theNode->m_center[2];
    center[3] = 0.0f;
    halfSize[0] = (theParentExtent[0] * (1.0f / 127.0f)) * (float)theNode->m_extent[0];
    halfSize[1] = (theParentExtent[1] * (1.0f / 127.0f)) * (float)theNode->m_extent[1];
    halfSize[2] = (theParentExtent[2] * (1.0f / 127.0f)) * (float)theNode->m_extent[2];
    halfSize[3] = 0.0f;

    func_00236A50(delta, theContext->m_shape, center);
    hits = theContext->m_boundsTest(delta, theContext->m_shape + 4, halfSize) != 0;
    if (hits != 0) {
        I3cQuery *query = theContext->m_query;
        unsigned short countAndFlags = theNode->m_countAndFlags;
        unsigned int dataOffset;

        if (query->m_nodeFunc != 0 && !query->m_nodeFunc(query, theNode, center, halfSize, theContext->m_group)) {
            return -1;
        }

        dataOffset = theNode->m_dataOffset;
        if (countAndFlags & 0x8000) {
            int count = countAndFlags & 0x7FFF;
            int i = 0;

            if (count != 0) {
                unsigned short *tri = (unsigned short *)(__SIZE_TYPE__)dataOffset;

                do {
                    int res = theContext->m_triTest(theContext->m_shape, tri, theVertices, query,
                                                     theContext->m_group, theTwoSided, theContext->m_mat);
                    hits += res;
                    if (res < 0) {
                        hits = -1;
                        break;
                    }
                    i++;
                    tri += 4;
                } while (i < count);
            }
        } else {
            int i = 0;

            if (countAndFlags != 0) {
                I3cTreeNode *child = (I3cTreeNode *)(__SIZE_TYPE__)dataOffset;

                do {
                    int res = func_00231ED0(theContext, child, theVertices, center, halfSize, theTwoSided);
                    hits += res;
                    if (res < 0) {
                        hits = -1;
                        break;
                    }
                    i++;
                    child++;
                } while (i < countAndFlags);
            }
        }
    }

    return hits;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00231ED0);
#endif

int func_002324B8(I3cQuery *theQuery, float *theSphere, I3dMatrix *theMat)
{
    return func_00232120(theQuery, theSphere, theMat, D_002348F8, func_00231528, 1);
}

extern int func_00234AE8(const float *, const float *, const float *);

int func_002324E0(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return func_00232120(theQuery, theShape, theMat, func_00234AE8, func_002314C8, 0);
}

extern int func_00234B38(const float *, const float *, const float *);

void func_00232508(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    func_00232120(theQuery, theShape, theMat, func_00234B38, func_002314E8, 0);
}

extern int func_00234A50(const float *, const float *, const float *);

int func_00232530(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return func_00232120(theQuery, theShape, theMat, func_00234A50, func_00231508, 0);
}

extern int func_00234CE8(const float *, const float *, const float *);
extern int D_00231E70(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);

int func_00232558(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return func_00232120(theQuery, theShape, theMat, func_00234CE8, D_00231E70, 1);
}

extern int func_00234C30(const float *, const float *, const float *);
extern int func_00231E90(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);

int func_00232580(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return func_00232120(theQuery, theShape, theMat, func_00234C30, func_00231E90, 1);
}

extern int func_00234BE8(const float *, const float *, const float *);
extern int func_00231EB0(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);

int func_002325A8(I3cQuery *theQuery, float *theCapsule, I3dMatrix *theMat)
{
    return func_00232120(theQuery, theCapsule, theMat, func_00234BE8, func_00231EB0, 1);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002325D0);

extern int D_00232BE8(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);

int func_002331F0(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return func_00232120(theQuery, theShape, theMat, func_00234C30, D_00232BE8, 1);
}

void func_00233218(float theValue)
{
    D_002DB630 = theValue;
}

float func_00233228(void)
{
    return D_002DB630;
}

void func_00233238(int theValue)
{
    D_002DB634 = theValue;
}

unsigned char func_00233248(void)
{
    return D_002DB634;
}

void func_00233258(I3dVector theWeights, const I3dVector *theVertices,
                  const unsigned short *theTriangle, const I3dVector thePoint)
{
    I3dVector a ALIGNED(16);
    I3dVector b ALIGNED(16);
    I3dVector c ALIGNED(16);
    I3dVector crossA ALIGNED(16);
    I3dVector crossB ALIGNED(16);
    I3dVector crossC ALIGNED(16);
    I3dVector areas ALIGNED(16);
    float areaC;

    func_00237408(a, theVertices[theTriangle[0]], thePoint);
    func_00237408(b, theVertices[theTriangle[1]], thePoint);
    func_00237408(c, theVertices[theTriangle[2]], thePoint);
    func_00237560(crossA, b, c);
    func_00237560(crossB, c, a);
    func_00237560(crossC, a, b);
    areas[0] = func_002375A8(crossA);
    areas[1] = func_002375A8(crossB);
    areaC = func_002375A8(crossC);
    areas[2] = areaC;
    func_00237360(theWeights, areas, 1.0f / (areas[0] + areas[1] + areaC));
}

// NON_MATCHING: 52/157 differ, 55 edits
#ifdef NON_MATCHING
typedef struct I3cAttrPtrs {
    const float *p[3];
} I3cAttrPtrs;

int func_002333B0(float *theOut, const I3cQuery *theQuery, const unsigned short *theTriangle,
                  const I3dVector *theVertices, const float *theDefault, const I3dVector thePoint)
{
    int ret = 0;
    const I3cNodeEntry *entry = (const I3cNodeEntry *)theQuery->m_unk1C;
    const I3cTriangleAttr *table = (const I3cTriangleAttr *)entry->m_unk24;
    register const float *def PS2_REG("$17") = theDefault;

    if (table != 0) {
        const I3cRoot *root = (const I3cRoot *)theQuery->m_root;
        const I3cTriangleAttr *attr = &table[theTriangle[3]];
        unsigned int stride = root->m_unk11;
        const unsigned char *base = (const unsigned char *)(root + 1);
        I3cAttrPtrs verts;
        {
            I3cAttrPtrs tmp;
            tmp.p[0] = (const float *)(base + attr->m_unk00[0] * stride);
            tmp.p[1] = (const float *)(base + attr->m_unk00[1] * stride);
            tmp.p[2] = (const float *)(base + attr->m_unk00[2] * stride);
            verts = tmp;
        }
        {
            I3dVector weights ALIGNED(16);

            func_00233258(weights, theVertices, theTriangle, thePoint);

            switch (attr->m_unk06 >> 4) {
            default:
                __builtin_memset(theOut, 0, 20);
                break;
            case 1:
                theOut[0] = verts.p[0][0] * weights[0] + verts.p[1][0] * weights[1] + verts.p[2][0] * weights[2];
                theOut[1] = verts.p[0][1] * weights[0] + verts.p[1][1] * weights[1] + verts.p[2][1] * weights[2];
                theOut[2] = def[0];
                theOut[3] = def[1];
                theOut[4] = def[2];
                break;
            case 3:
                {
                    register float w0 PS2_REG("$f7") = weights[0];
                    register float w1 PS2_REG("$f6") = weights[1];
                    register float w2 PS2_REG("$f5") = weights[2];
                    float v0 = verts.p[0][0] * w0 + verts.p[1][0] * w1 + verts.p[2][0] * w2;
                    float v1 = verts.p[0][1] * w0 + verts.p[1][1] * w1 + verts.p[2][1] * w2;
                    float v2 = verts.p[0][2] * w0 + verts.p[1][2] * w1 + verts.p[2][2] * w2;
                    float v3 = verts.p[0][3] * w0 + verts.p[1][3] * w1 + verts.p[2][3] * w2;
                    float v4 = verts.p[0][4] * w0 + verts.p[1][4] * w1 + verts.p[2][4] * w2;

                    theOut[0] = v0;
                    theOut[1] = v1;
                    theOut[2] = v2;
                    theOut[3] = v3;
                    theOut[4] = v4;
                }
                break;
            case 2:
                theOut[0] = 0.0f;
                theOut[1] = 0.0f;
                theOut[2] = verts.p[0][0] * weights[0] + verts.p[1][0] * weights[1] + verts.p[2][0] * weights[2];
                theOut[3] = verts.p[0][1] * weights[0] + verts.p[1][1] * weights[1] + verts.p[2][1] * weights[2];
                theOut[4] = verts.p[0][2] * weights[0] + verts.p[1][2] * weights[1] + verts.p[2][2] * weights[2];
                break;
            }
            ret = attr->m_unk06 >> 4;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002333B0);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00233628);

float func_00233650(const I3dVector thePoint, const I3dVector theOrigin,
                    const I3dVector theDirection, float *theProjection)
{
    I3dVector delta ALIGNED(16);
    I3dVector projected ALIGNED(16);
    register float lengthSq PS2_REG("$f20");
    float projection;
    register float zero PS2_REG("$f0");

    func_00236A50(delta, thePoint, theOrigin);
    lengthSq = func_00236B10(theDirection, theDirection);
    zero = 0.0f;
    projection = zero;
    if (lengthSq > zero) {
        float dot = func_00236B10(delta, theDirection);
        projection = dot / lengthSq;
        func_002369D8(projected, theDirection, projection);
        func_00236A50(delta, delta, projected);
    }
    if (theProjection != 0) {
        *theProjection = projection;
    }
    return func_00236B10(delta, delta);
}

float func_00233718(const I3dVector thePoint, const I3dVector theOrigin,
                    const I3dVector theDirection, float *theProjection)
{
    I3dVector delta ALIGNED(16);
    I3dVector projected ALIGNED(16);
    register float projection PS2_REG("$f20");
    register float zero PS2_REG("$f0");

    func_00236A50(delta, thePoint, theOrigin);
    projection = func_00236B10(delta, theDirection);
    zero = 0.0f;
    if (projection <= zero) {
        projection = zero;
    } else {
        float lengthSq = func_00236B10(theDirection, theDirection);
        projection /= lengthSq;
        func_002369D8(projected, theDirection, projection);
        func_00236A50(delta, delta, projected);
    }
    if (theProjection != 0) {
        *theProjection = projection;
    }
    return func_00236B10(delta, delta);
}

// NON_MATCHING: 6 relocs differ, 6 edits
#ifdef NON_MATCHING
float func_002337E0(const I3dVector thePoint, const I3dVector theOrigin,
                    const I3dVector theDirection, float *theProjection)
{
    I3dVector delta ALIGNED(16);
    I3dVector projected ALIGNED(16);
    register float projection PS2_REG("$f20");
    register float zero PS2_REG("$f0");

    func_00236A50(delta, thePoint, theOrigin);
    projection = func_00236B10(delta, theDirection);
    zero = 0.0f;
    if (projection <= zero) {
        projection = zero;
    } else {
        float lengthSq = func_00236B10(theDirection, theDirection);

        if (lengthSq <= projection) {
            projection = 1.0f;
            func_00236A50(delta, delta, theDirection);
        } else {
            projection /= lengthSq;
            func_002369D8(projected, theDirection, projection);
            func_00236A50(delta, delta, projected);
        }
    }
    if (theProjection != 0) {
        *theProjection = projection;
    }
    return func_00236B10(delta, delta);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002337E0);
#endif

// NON_MATCHING: 7 relocs differ, 7 edits
#ifdef NON_MATCHING
float func_00233C10(const I3dVector theOrigin0, const I3dVector theDir0,
                    const I3dVector theOrigin1, const I3dVector theDir1,
                    float *theParam0, float *theParam1)
{
    I3dVector r ALIGNED(16);
    float a;
    float b;
    float e;
    float c;
    float f;
    float det;
    float d;
    float s;
    float t;
    float distSq;

    func_00236A50(r, theOrigin1, theOrigin0);
    a = func_00236B10(theDir0, theDir0);
    b = func_00236B10(theDir0, theDir1);
    e = func_00236B10(theDir1, theDir1);
    c = func_00236B10(r, theDir0);
    f = func_00236B10(r, r);
    det = __builtin_fabsf(a * e - b * b);

    if (det >= 0.0001f) {
        d = func_00236B10(r, theDir1);
        t = b * c - a * d;
        if (t >= 0.0f) {
            if (t <= det) {
                float invDet = 1.0f / det;

                s = (e * c - b * d) * invDet;
                t *= invDet;
                distSq = s * (a * s - b * t - 2.0f * c) +
                         t * (e * t - b * s + 2.0f * d) + f;
            } else {
                float tmp = b + c;

                t = 1.0f;
                s = tmp / a;
                distSq = ((e - tmp * s) + 2.0f * d) + f;
            }
        } else {
            s = c / a;
            t = 0.0f;
            distSq = f - c * s;
        }
    } else {
        s = c / a;
        t = 0.0f;
        distSq = f - c * s;
    }

    if (theParam0 != 0) {
        *theParam0 = s;
    }
    if (theParam1 != 0) {
        *theParam1 = t;
    }
    return __builtin_fabsf(distSq);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00233C10);
#endif

float func_00234050(const I3dVector theOrigin0, const I3dVector theDir0,
                    const I3dVector theOrigin1, const I3dVector theDir1,
                    float *theParam0, float *theParam1)
{
    I3dVector r ALIGNED(16);
    float a;
    float b;
    float e;
    float c;
    float f;
    float det;
    float s;
    float t;
    float distSq;
    float tmp;

    func_00236A50(r, theOrigin1, theOrigin0);
    a = func_00236B10(theDir0, theDir0);
    b = func_00236B10(theDir0, theDir1);
    e = func_00236B10(theDir1, theDir1);
    c = func_00236B10(r, theDir0);
    f = func_00236B10(r, r);
    det = __builtin_fabsf(a * e - b * b);

    if (det >= 0.0001f) {
        float d = -func_00236B10(r, theDir1);

        s = e * c + b * d;
        t = b * c + a * d;

        if (s >= 0.0f) {
            if (t >= 0.0f) {
                if (t <= det) {
                    float invDet = 1.0f / det;

                    s *= invDet;
                    t *= invDet;
                    distSq = s * (a * s - b * t - 2.0f * c) +
                             t * (e * t - b * s - 2.0f * d) + f;
                } else {
                    t = 1.0f;
                    if (b <= -c) {
                        s = 0.0f;
                        distSq = (e - 2.0f * d) + f;
                    } else {
                        tmp = c + b;
                        s = tmp / a;
                        distSq = ((e - tmp * s) - 2.0f * d) + f;
                    }
                }
            } else {
                t = 0.0f;
                if (c <= 0.0f) {
                    s = 0.0f;
                    distSq = f;
                } else {
                    s = c / a;
                    distSq = f - c * s;
                }
            }
        } else {
            if (t <= 0.0f) {
                if (c >= 0.0f) {
                    t = 0.0f;
                    s = c / a;
                    distSq = f - c * s;
                } else {
                    s = 0.0f;
                    if (d <= 0.0f) {
                        t = 0.0f;
                        distSq = f;
                    } else if (e <= d) {
                        t = 1.0f;
                        distSq = (e - 2.0f * d) + f;
                    } else {
                        t = d / e;
                        distSq = f - d * t;
                    }
                }
            } else if (t <= det) {
                s = 0.0f;
                if (d <= 0.0f) {
                    t = 0.0f;
                    distSq = f;
                } else if (e <= d) {
                    t = 1.0f;
                    distSq = (e - 2.0f * d) + f;
                } else {
                    t = d / e;
                    distSq = f - d * t;
                }
            } else {
                tmp = b + c;
                if (tmp > 0.0f) {
                    s = tmp / a;
                    t = 1.0f;
                    distSq = ((e - tmp * s) - 2.0f * d) + f;
                } else {
                    s = 0.0f;
                    if (d <= 0.0f) {
                        t = 0.0f;
                        distSq = f;
                    } else if (e <= d) {
                        t = 1.0f;
                        distSq = (e - 2.0f * d) + f;
                    } else {
                        t = d / e;
                        distSq = f - d * t;
                    }
                }
            }
        }
    } else if (b < 0.0f) {
        t = 0.0f;
        if (c <= 0.0f) {
            s = 0.0f;
            distSq = f;
        } else {
            s = c / a;
            distSq = f - c * s;
        }
    } else {
        float d = -func_00236B10(r, theDir1);

        tmp = b + c;
        t = 1.0f;
        if (tmp <= 0.0f) {
            s = 0.0f;
            distSq = (e - 2.0f * d) + f;
        } else {
            s = tmp / a;
            distSq = ((e - tmp * s) - 2.0f * d) + f;
        }
    }

    if (theParam0 != 0) {
        *theParam0 = s;
    }
    if (theParam1 != 0) {
        *theParam1 = t;
    }
    return __builtin_fabsf(distSq);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00234390);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00234A50);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00234AE8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00234B38);

int func_00234BE8(const I3dVector theCapsule, const I3dVector theAxis, const I3dVector theHalfExtents)
{
    I3dVector expanded ALIGNED(16);
    float radius = theCapsule[3];
    int axis;

    for (axis = 0; axis < 3; ++axis) {
        expanded[axis] = theHalfExtents[axis] + radius;
    }
    return func_00234A50(theCapsule, theAxis, expanded);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00234C30);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00234CE8);

int func_00234D40(const I3dVector theFirstSphere, const I3dVector theSecondSphere)
{
    float radius = theFirstSphere[3] + theSecondSphere[3];
    float radiusSq = radius * radius;

    return func_00233628(theFirstSphere, theSecondSphere) <= radiusSq;
}

int func_00234D80(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];

    return func_00233650(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int func_00234DC0(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];
    return func_00233718(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int func_00234E00(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];
    return func_002337E0(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int func_00234E40(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radius = theSphere[3] + theLinePoint[3];
    float radiusSq = radius * radius;

    return func_00233650(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int func_00234E88(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radius = theSphere[3] + theLinePoint[3];
    float radiusSq = radius * radius;
    return func_00233718(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int func_00234ED0(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radius = theSphere[3] + theLinePoint[3];
    float radiusSq = radius * radius;
    return func_002337E0(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int func_00234F18(const I3dVector theSphere, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];
    return func_00233C10(theLinePoint, theLineDir, theSphere, theAxis, 0, 0) <= radiusSq;
}

int func_00234F70(const I3dVector theSphere, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];
    return func_00234050(theLinePoint, theLineDir, theSphere, theAxis, 0, 0) <= radiusSq;
}

int func_00234FC8(const I3dVector theSphere, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];
    return func_00234390(theLinePoint, theLineDir, theSphere, theAxis, 0, 0) <= radiusSq;
}

int func_00235020(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theOtherCapsule, const I3dVector theOtherAxis)
{
    float radius = theCapsule[3] + theOtherCapsule[3];
    float radiusSq = radius * radius;

    return func_00233C10(theOtherCapsule, theOtherAxis, theCapsule, theAxis, 0, 0) <= radiusSq;
}

int func_00235080(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theOtherCapsule, const I3dVector theOtherAxis)
{
    float radius = theCapsule[3] + theOtherCapsule[3];
    float radiusSq = radius * radius;

    return func_00234050(theOtherCapsule, theOtherAxis, theCapsule, theAxis, 0, 0) <= radiusSq;
}

int func_002350E0(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theOtherCapsule, const I3dVector theOtherAxis)
{
    float radius = theCapsule[3] + theOtherCapsule[3];
    float radiusSq = radius * radius;

    return func_00234390(theCapsule, theAxis, theOtherCapsule, theOtherAxis, 0, 0) <= radiusSq;
}

int func_00235128(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    I3dVector delta ALIGNED(16);
    float radius = theSphere[3];
    float radiusSq;
    float axisSq;
    float projection;
    float distanceSq;
    float discriminant;
    float root;
    float invAxisSq;

    func_00236A50(delta, theSphere, theCapsule);
    radiusSq = radius * radius;
    axisSq = func_00236B10(theAxis, theAxis);
    projection = func_00236B10(delta, theAxis);
    distanceSq = func_00236B10(delta, delta);
    discriminant = projection * projection - axisSq * (distanceSq - radiusSq);
    if (discriminant < 0.0f) {
        return 0;
    }

    root = __builtin_sqrtf(discriminant);
    invAxisSq = 1.0f / axisSq;
    if (theNear) {
        *theNear = (projection - root) * invAxisSq;
    }
    if (theFar) {
        *theFar = (projection + root) * invAxisSq;
    }
    return 0x111;
}

int func_00235228(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = func_00235128(theCapsule, theAxis, theSphere, &near, &far);

    if (!hit) {
        return 0;
    }
    if (theNear) {
        *theNear = near;
    }
    if (theFar) {
        *theFar = far;
    }
    if (near < 0.0f) {
        if (far < 0.0f) {
            return 0;
        }
        --hit;
    }
    return hit;
}

int func_002352A8(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = func_00235128(theCapsule, theAxis, theSphere, &near, &far);

    if (!hit) {
        return 0;
    }
    if (theNear) {
        *theNear = near;
    }
    if (theFar) {
        *theFar = far;
    }
    if (far < 0.0f || near > 1.0f) {
        return 0;
    }
    if (near < 0.0f) {
        --hit;
    }
    if (far > 1.0f) {
        hit -= 16;
    }
    return hit;
}

int func_00235350(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    I3dVector sphere;

    func_00236980(sphere, theSphere);
    sphere[3] += theCapsule[3];
    return func_002352A8(theCapsule, theAxis, sphere, theNear, theFar);
}

int func_002353C8(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    I3dVector sphere;

    func_00236980(sphere, theSphere);
    sphere[3] += theCapsule[3];
    return func_00235128(theCapsule, theAxis, sphere, theNear, theFar);
}

int func_00235440(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    I3dVector sphere;

    func_00236980(sphere, theSphere);
    sphere[3] += theCapsule[3];
    return func_00235228(theCapsule, theAxis, sphere, theNear, theFar);
}

int func_002354B8(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere)
{
    I3dVector end ALIGNED(16);
    I3dVector direction ALIGNED(16);
    I3dVector delta ALIGNED(16);
    float radius = theCapsule[3] + theSphere[3];
    float radiusSq = radius * radius;
    float projection;

    if (func_002337E0(theSphere, theCapsule, theAxis, 0) > radiusSq) {
        return 0;
    }
    func_00236A38(end, theCapsule, theAxis);
    func_00236B38(direction, theAxis);
    func_00236A50(delta, theCapsule, theSphere);
    projection = func_00236B10(direction, delta);
    if (projection > theSphere[3]) {
        return 0;
    }
    func_00236A50(delta, theSphere, end);
    projection = func_00236B10(direction, delta);
    if (projection > theSphere[3]) {
        return 0;
    }
    return 1;
}

int func_002355C8(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    return func_00236168(theLinePoint, theLineDir, theCapsule, theAxis, 0, 0) != 0;
}

int func_00235608(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    return func_00236228(theLinePoint, theLineDir, theCapsule, theAxis, 0, 0) != 0;
}

int func_00235648(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    return func_002362A8(theLinePoint, theLineDir, theCapsule, theAxis, 0, 0) != 0;
}

// NON_MATCHING: 8/55 differ, 7 edits
#ifdef NON_MATCHING
void func_00235688(I3dVector thePerpendicular, I3dVector theCross, const I3dVector theDirection)
{
    register float *perpendicular PS2_REG("$15") = thePerpendicular;
    register float x PS2_REG("$f3") = theDirection[0];
    register float y PS2_REG("$f2") = theDirection[1];

    register float absX PS2_REG("$f1") = __builtin_fabsf(x);
    register float absY PS2_REG("$f0") = __builtin_fabsf(y);

    if (absX >= absY) {
        register float z PS2_REG("$f1") = theDirection[2];
        register float lengthSquared PS2_REG("$f2") = x * x + z * z;
        float one = 1.0f;
        float scale;
        register float negZ PS2_REG("$f1");

        perpendicular[1] = 0.0f;
        lengthSquared = __builtin_sqrtf(lengthSquared);
        negZ = -z;
        scale = one / lengthSquared;
        perpendicular[0] = negZ * scale;
        perpendicular[2] = theDirection[0] * scale;
    } else {
        register float z PS2_REG("$f1") = theDirection[2];
        register float lengthSquared PS2_REG("$f1") = y * y + z * z;
        float one = 1.0f;
        float scale;
        register float outY PS2_REG("$f0");
        register float outZ PS2_REG("$f1");

        perpendicular[0] = 0.0f;
        lengthSquared = __builtin_sqrtf(lengthSquared);
        outY = theDirection[2];
        scale = one / lengthSquared;
        perpendicular[1] = outY * scale;
        outZ = -theDirection[1];
        perpendicular[2] = outZ * scale;
    }
    func_00236AF0(theCross, theDirection, perpendicular);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00235688);
#endif

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303BB4);

// NON_MATCHING: 102/287 differ, 53 edits
#ifdef NON_MATCHING
int func_00235768(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCenter, const I3dVector theAxis,
                  float *theNear, float *theFar,
                  float theLength, float theRadius)
{
    I3dVector u ALIGNED(16);
    I3dVector v ALIGNED(16);
    I3dVector w ALIGNED(16);
    I3dVector dirLocal ALIGNED(16);
    I3dVector originLocal ALIGNED(16);
    I3dVector delta ALIGNED(16);
    float t[2];
    int hitCount = 0;
    float invLen;
    float pz;
    float dz;
    float absDz;

    theRadius *= theRadius;
    func_00236B38(w, theAxis);
    func_00235688(u, v, w);
    dirLocal[0] = func_00236B10(u, theLineDir);
    dirLocal[1] = func_00236B10(v, theLineDir);
    dirLocal[2] = func_00236B10(w, theLineDir);
    invLen = 1.0f / __builtin_sqrtf(func_00236B10(dirLocal, dirLocal));
    func_002369D8(dirLocal, dirLocal, invLen);

    func_00236A50(delta, theLinePoint, theCenter);
    originLocal[0] = func_00236B10(u, delta);
    originLocal[1] = func_00236B10(v, delta);
    pz = func_00236B10(w, delta);
    originLocal[2] = pz;

    dz = dirLocal[2];
    absDz = __builtin_fabsf(dz);
    theLength *= 0.5f;

    if (1.0f - absDz <= 1e-7f) {
        hitCount = 2;
        if (originLocal[0] * originLocal[0] + originLocal[1] * originLocal[1] <= theRadius) {
            float invDz = -invLen / dz;

            t[1] = (pz + theLength) * invDz;
            t[0] = (pz - theLength) * invDz;
        } else {
            return 0;
        }
    } else if (absDz <= 1e-7f) {
        if (theLength < __builtin_fabsf(pz)) {
            return 0;
        } else {
            float dx = dirLocal[0];
            float dy = dirLocal[1];
            float a = dx * dx + dy * dy;
            float px = originLocal[0];
            float py = originLocal[1];
            float b = px * dx + py * dy;
            float c = px * px + py * py - theRadius;
            float disc = b * b - a * c;

            if (disc < 0.0f) {
                return 0;
            }
            {
                float root = __builtin_sqrtf(disc);
                float invA = -invLen / a;

                hitCount = 2;
                t[1] = (b - root) * invA;
                t[0] = (b + root) * invA;
            }
        }
    } else {
        float invDz = 1.0f / dz;
        float tCap0 = (theLength - pz) * invDz;
        float tCap1 = (-theLength - pz) * invDz;
        float dx = dirLocal[0];
        float dy = dirLocal[1];
        float px = originLocal[0];
        float py = originLocal[1];
        float x0 = px + tCap0 * dx;
        float y0 = py + tCap0 * dy;
        float x1;
        float y1;

        if (x0 * x0 + y0 * y0 <= theRadius) {
            t[hitCount++] = tCap0 * invLen;
        }
        x1 = px + tCap1 * dx;
        y1 = py + tCap1 * dy;
        if (x1 * x1 + y1 * y1 <= theRadius) {
            t[hitCount++] = tCap1 * invLen;
        }
        if (hitCount < 2) {
            float a = dx * dx + dy * dy;
            float b = px * dx + py * dy;
            float c = px * px + py * py - theRadius;
            float disc = b * b - a * c;

            if (disc < 0.0f) {
                return 0;
            }
            if (a == 0.0f) {
                return 0;
            }
            {
                float root = __builtin_sqrtf(disc);
                float invA = 1.0f / a;
                float t0 = (-b - root) * invA;

                if (tCap0 <= tCap1) {
                    if (tCap0 <= t0 && t0 <= tCap1) {
                        t[hitCount++] = t0 * invLen;
                    }
                } else {
                    if (tCap1 <= t0 && t0 <= tCap0) {
                        t[hitCount++] = t0 * invLen;
                    }
                }
                if (hitCount < 2) {
                    float t1 = (root - b) * invA;

                    if (tCap0 <= tCap1) {
                        if (tCap0 <= t1 && t1 <= tCap1) {
                            t[hitCount++] = t1 * invLen;
                        }
                    } else {
                        if (tCap1 <= t1 && t1 <= tCap0) {
                            t[hitCount++] = t1 * invLen;
                        }
                    }
                }
            }
        }
    }

    if (hitCount != 2) {
        return 0;
    }
    if (t[0] < t[1]) {
        if (theNear != 0) {
            *theNear = t[0];
        }
        if (theFar != 0) {
            *theFar = t[1];
        }
    } else {
        if (theNear != 0) {
            *theNear = t[1];
        }
        if (theFar != 0) {
            *theFar = t[0];
        }
    }
    return 0x111;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00235768);
#endif

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303BC8);

// NON_MATCHING: 136/339 differ, 12 relocs differ, 104 edits
#ifdef NON_MATCHING
int func_00235BE8(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    I3dVector dirLocal ALIGNED(16);
    I3dVector originLocal ALIGNED(16);
    float t[2];
    I3dVector u ALIGNED(16);
    I3dVector v ALIGNED(16);
    I3dVector w ALIGNED(16);
    I3dVector delta ALIGNED(16);
    int hitCount = 0;
    float one;
    float dirLen;
    float invLen;
    float radiusSq;
    float axisLen;
    float dz;

    func_00236B38(w, theAxis);
    one = 1.0f;
    func_00235688(u, v, w);

    dirLocal[0] = func_00236B10(u, theLineDir);
    dirLocal[1] = func_00236B10(v, theLineDir);
    dirLocal[2] = func_00236B10(w, theLineDir);
    dirLen = __builtin_sqrtf(func_00236B10(dirLocal, dirLocal));
    invLen = one / dirLen;
    func_002369D8(dirLocal, dirLocal, invLen);

    func_00236A50(delta, theLinePoint, theCapsule);
    originLocal[0] = func_00236B10(u, delta);
    originLocal[1] = func_00236B10(v, delta);
    originLocal[2] = func_00236B10(w, delta);
    radiusSq = theCapsule[3] * theCapsule[3];
    axisLen = __builtin_sqrtf(func_00236B10(theAxis, theAxis));

    dz = dirLocal[2];
    if (__builtin_fabsf(dz) >= 0.9999998808f || dirLen < 1e-7f) {
        float dot = func_00236B10(theLineDir, theAxis);
        float d = radiusSq - originLocal[0] * originLocal[0] - originLocal[1] * originLocal[1];

        if (dot < 0.0f && d >= 0.0f) {
            float root = __builtin_sqrtf(d);

            t[0] = (originLocal[2] + root) * invLen;
            t[1] = ((originLocal[2] - root) - axisLen) * invLen;
            return 0x111;
        }
        if (dot > 0.0f && d >= 0.0f) {
            float root = __builtin_sqrtf(d);
            float t1 = ((root - originLocal[2]) + axisLen) * invLen;
            float t0 = -(root + originLocal[2]) * invLen;

            t[1] = t1;
            t[0] = t0;
            return 0x111;
        }
        return 0;
    } else {
        float dx = dirLocal[0];
        float dy = dirLocal[1];
        float a = dx * dx + dy * dy;
        float px = originLocal[0];
        float py = originLocal[1];
        float b = px * dx + py * dy;
        float c = (px * px + py * py) - radiusSq;
        float disc = b * b - a * c;

        if (disc < 0.0f) {
            return 0;
        }
        if (disc > 0.0f) {
            float root = __builtin_sqrtf(disc);
            float invA = one / a;
            float t0 = (-b - root) * invA;
            float z0 = originLocal[2] + t0 * dz;
            float t1;
            float z1;

            if (z0 >= 0.0f && z0 <= axisLen) {
                t[hitCount++] = t0 * invLen;
            }
            t1 = (root - b) * invA;
            z1 = originLocal[2] + t1 * dz;
            if (z1 >= 0.0f && z1 <= axisLen) {
                t[hitCount++] = t1 * invLen;
            }
        } else {
            float t0 = -b / a;
            float z0 = originLocal[2] + t0 * dz;

            if (z0 >= 0.0f && z0 <= axisLen) {
                float hit = t0 * invLen;

                if (theNear != 0) {
                    *theNear = hit;
                }
                if (theFar != 0) {
                    *theFar = hit;
                }
                return 0x111;
            }
        }

        if (hitCount != 2) {
            b = b + originLocal[2] * dz;
            c = c + originLocal[2] * originLocal[2];
            disc = b * b - c;

            if (disc > 0.0f) {
                float root = __builtin_sqrtf(disc);
                float t0 = -b - root;

                if (originLocal[2] + t0 * dz <= 0.0f) {
                    t[hitCount++] = t0 * invLen;
                }
                if (hitCount < 2) {
                    float t1 = root - b;

                    if (originLocal[2] + t1 * dz <= 0.0f) {
                        t[hitCount++] = t1 * invLen;
                    }
                }
            } else if (disc == 0.0f) {
                float t0 = -b;

                if (originLocal[2] + t0 * dz <= 0.0f) {
                    t[hitCount++] = t0 * invLen;
                }
            }

            if (hitCount != 2) {
                b = b - dz * axisLen;
                c = c + axisLen * (axisLen - 2.0f * originLocal[2]);
                disc = b * b - c;

                if (disc > 0.0f) {
                    float root = __builtin_sqrtf(disc);
                    float t0 = -b - root;

                    if (originLocal[2] + t0 * dz >= axisLen) {
                        t[hitCount++] = t0 * invLen;
                    }
                    if (hitCount < 2) {
                        float t1 = root - b;

                        if (originLocal[2] + t1 * dz >= axisLen) {
                            t[hitCount++] = t1 * invLen;
                        }
                    }
                } else if (disc == 0.0f) {
                    float t0 = -b;

                    if (originLocal[2] + t0 * dz >= axisLen) {
                        t[hitCount++] = t0 * invLen;
                    }
                }
            }
        }
    }

    if (t[0] < t[1]) {
        if (theNear != 0) {
            *theNear = t[0];
        }
        if (theFar != 0) {
            *theFar = t[1];
        }
    } else {
        if (theNear != 0) {
            *theNear = t[1];
        }
        if (theFar != 0) {
            *theFar = t[0];
        }
    }
    return 0x111;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00235BE8);
#endif

int func_00236168(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    I3dVector center ALIGNED(16);
    float length;

    func_002369D8(center, theAxis, 0.5f);
    func_00236A38(center, center, theCapsule);
    length = __builtin_sqrtf(func_00236B10(theAxis, theAxis));
    return func_00235768(theLinePoint, theLineDir, center, theAxis,
                         theNear, theFar, length, theCapsule[3]);
}

int func_00236228(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = func_00236168(theLinePoint, theLineDir, theCapsule, theAxis, &near, &far);

    if (!hit || far < 0.0f) {
        return 0;
    }
    if (near < 0.0f) {
        hit ^= 1;
    }
    if (theNear) {
        *theNear = near;
    }
    if (theFar) {
        *theFar = far;
    }
    return hit;
}

int func_002362A8(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = func_00236168(theLinePoint, theLineDir, theCapsule, theAxis, &near, &far);

    if (!hit || near > 1.0f || far < 0.0f) {
        return 0;
    }
    if (near < 0.0f) {
        hit ^= 1;
    }
    if (far > 1.0f) {
        hit ^= 0x10;
    }
    if (theNear) {
        *theNear = near;
    }
    if (theFar) {
        *theFar = far;
    }
    return hit;
}

int func_00236348(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, const I3dVector theRay)
{
    I3dVector center ALIGNED(16);
    float length;
    float radius;

    func_002369D8(center, theAxis, 0.5f);
    func_00236A38(center, center, theCapsule);
    length = __builtin_sqrtf(func_00236B10(theAxis, theAxis));
    radius = theSphere[3];
    return func_00235768(theSphere, theRay, center, theAxis, 0, 0,
                         length + 2.0f * radius, theCapsule[3] + radius) != 0;
}

// NON_MATCHING: 3/59 differ, 3 edits
#ifdef NON_MATCHING
int func_00236400(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, const I3dVector theRay)
{
    I3dVector center ALIGNED(16);
    float near;
    float far;
    float length;
    float radius;
    int hit;
    register int result PS2_REG("$15");
    int overlap = func_002354B8(theCapsule, theAxis, theSphere);
    register float half PS2_REG("$f12") = 0.5f;

    result = 1;
    if (overlap != 0) {
        goto done;
    }
    func_002369D8(center, theAxis, half);
    func_00236A38(center, center, theCapsule);
    length = __builtin_sqrtf(func_00236B10(theAxis, theAxis));
    radius = theSphere[3];
    hit = func_00235768(theSphere, theRay, center, theAxis, &near, &far,
                        length + 2.0f * radius, theCapsule[3] + radius);
    result = 1;
    if (hit == 0 || far < 0.0f) {
        result = 0;
    }

done:
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236400);
#endif

// NON_MATCHING: 14/65 differ, 1 reloc differs, 8 edits
#ifdef NON_MATCHING
int func_002364F0(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, const I3dVector theRay)
{
    I3dVector center ALIGNED(16);
    float near;
    float far;
    float length;
    float radius;
    int hit;
    int overlap = func_002354B8(theCapsule, theAxis, theSphere);
    register float half PS2_REG("$f12") = 0.5f;

    if (overlap != 0) {
        return 1;
    }
    func_002369D8(center, theAxis, half);
    func_00236A38(center, center, theCapsule);
    length = __builtin_sqrtf(func_00236B10(theAxis, theAxis));
    radius = theSphere[3];
    hit = func_00235768(theSphere, theRay, center, theAxis, &near, &far,
                        length + 2.0f * radius, theCapsule[3] + radius);
    if (hit == 0) {
        return hit;
    }
    if (near > 1.0f) {
        return 0;
    }
    if (far < 0.0f) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002364F0);
#endif

int func_002365F8(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = func_00235BE8(theLinePoint, theLineDir, theCapsule, theAxis, &near, &far);

    if (!hit || far < 0.0f) {
        return 0;
    }
    if (near < 0.0f) {
        hit ^= 1;
    }
    if (theNear) {
        *theNear = near;
    }
    if (theFar) {
        *theFar = far;
    }
    return hit;
}

int func_00236678(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = func_00235BE8(theLinePoint, theLineDir, theCapsule, theAxis, &near, &far);

    if (!hit || near > 1.0f || far < 0.0f) {
        return 0;
    }
    if (near < 0.0f) {
        hit ^= 1;
    }
    if (far > 1.0f) {
        hit ^= 0x10;
    }
    if (theNear) {
        *theNear = near;
    }
    if (theFar) {
        *theFar = far;
    }
    return hit;
}

int func_00236718(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    I3dVector capsule;

    func_00236980(capsule, theCapsule);
    capsule[3] += theLinePoint[3];
    return func_00235BE8(theLinePoint, theLineDir, capsule, theAxis, theNear, theFar);
}

int func_002367A0(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    I3dVector capsule;
    float near;
    float far;
    int hit;

    func_00236980(capsule, theCapsule);
    capsule[3] += theLinePoint[3];
    hit = func_00235BE8(theLinePoint, theLineDir, capsule, theAxis, &near, &far);
    if (!hit || far < 0.0f) {
        return 0;
    }
    if (near < 0.0f) {
        hit ^= 1;
    }
    if (theNear) {
        *theNear = near;
    }
    if (theFar) {
        *theFar = far;
    }
    return hit;
}

int func_00236870(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    I3dVector capsule;
    float near;
    float far;
    int hit;

    func_00236980(capsule, theCapsule);
    capsule[3] += theLinePoint[3];
    hit = func_00235BE8(theLinePoint, theLineDir, capsule, theAxis, &near, &far);
    if (!hit || near > 1.0f || far < 0.0f) {
        return 0;
    }
    if (near < 0.0f) {
        hit ^= 1;
    }
    if (far > 1.0f) {
        hit ^= 0x10;
    }
    if (theNear) {
        *theNear = near;
    }
    if (theFar) {
        *theFar = far;
    }
    return hit;
}

// NON_MATCHING: 3/3 differ, 3 edits
#ifdef NON_MATCHING
void func_00236960(I3dVector theVector)
{
#ifdef TARGET_PS2
    const u_long128 zero = 0;
#else
    const u_long128 zero = {{0, 0, 0, 0}};
#endif

    *(u_long128 *)theVector = zero;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236960);
#endif

// NON_MATCHING: 6/6 differ, 6 edits
#ifdef NON_MATCHING
void func_00236968(I3dMatrix theMatrix)
{
    u_long128 *rows = (u_long128 *)theMatrix;
#ifdef TARGET_PS2
    const u_long128 zero = 0;
#else
    const u_long128 zero = {{0, 0, 0, 0}};
#endif

    rows[1] = zero;
    rows[2] = zero;
    rows[3] = zero;
    rows[0] = zero;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236968);
#endif

void func_00236980(I3dVector theOut, const I3dVector theIn)
{
    *(u_long128 *)theOut = *(const u_long128 *)theIn;
}

void func_00236990(I3dMatrix theOut, const I3dMatrix theIn)
{
    u_long128 row0 = *(const u_long128 *)theIn[0];
    u_long128 row1 = *(const u_long128 *)theIn[1];
    u_long128 row2 = *(const u_long128 *)theIn[2];
    u_long128 row3 = *(const u_long128 *)theIn[3];

    *(u_long128 *)theOut[0] = row0;
    *(u_long128 *)theOut[1] = row1;
    *(u_long128 *)theOut[2] = row2;
    *(u_long128 *)theOut[3] = row3;
}

// NON_MATCHING: 12/12 differ, 15 edits
#ifdef NON_MATCHING
void func_002369B8(I3dMatrix theMatrix)
{
    static const I3dMatrix identity ALIGNED(16) = {
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f}
    };
    int row;

    for (row = 3; row >= 0; --row) {
        *(u_long128 *)theMatrix[row] = *(const u_long128 *)identity[row];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002369B8);
#endif

// NON_MATCHING: 10/10 differ, 13 edits
#ifdef NON_MATCHING
void func_002369D8(I3dVector theOut, const I3dVector theIn, float theScale)
{
    int count;

    for (count = 4; count != 0; --count) {
        *theOut = *theIn * theScale;
        ++theOut;
        ++theIn;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002369D8);
#endif

// NON_MATCHING: 12/12 differ, 17 edits
#ifdef NON_MATCHING
void func_002369F0(I3dVector theOut, const I3dVector theIn, float theScale)
{
    *(u_long128 *)theOut = *(const u_long128 *)theIn;
    theOut[0] *= theScale;
    theOut[1] *= theScale;
    theOut[2] *= theScale;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002369F0);
#endif

// NON_MATCHING: 25/25 differ, 38 edits
#ifdef NON_MATCHING
void func_00236A08(I3dVector theOut, const I3dMatrix theMatrix, const I3dVector theIn)
{
    float x = theIn[0], y = theIn[1], z = theIn[2], w = theIn[3];
    union {
        I3dVector lanes;
        u_long128 quadword;
    } result;
    int lane;

    for (lane = 0; lane < 4; ++lane) {
        result.lanes[lane] = ((theMatrix[0][lane] * x + theMatrix[1][lane] * y) +
                  theMatrix[2][lane] * z) + theMatrix[3][lane] * w;
    }
    *(u_long128 *)theOut = result.quadword;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236A08);
#endif

// NON_MATCHING: 16/17 differ, 28 edits
#ifdef NON_MATCHING
void func_00236A38(I3dVector theOut, const I3dVector theLeft, const I3dVector theRight)
{
    float x = theLeft[0] + theRight[0];
    float y = theLeft[1] + theRight[1];
    float z = theLeft[2] + theRight[2];
    float w = theLeft[3] + theRight[3];

    theOut[0] = x;
    theOut[1] = y;
    theOut[2] = z;
    theOut[3] = w;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236A38);
#endif

// NON_MATCHING: 10/11 differ, 15 edits
#ifdef NON_MATCHING
void func_00236A50(I3dVector theOut, const I3dVector theLeft, const I3dVector theRight)
{
    float *end = theOut + 4;

    do {
        *theOut = *theLeft - *theRight;
        ++theOut;
        ++theLeft;
        ++theRight;
    } while (theOut != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236A50);
#endif

// NON_MATCHING: 10/10 differ, 13 edits
#ifdef NON_MATCHING
void func_00236A68(I3dVector theOut, const I3dVector theIn)
{
    const float *end = theIn + 4;

    do {
        *theOut++ = 0.0f - *theIn++;
    } while (theIn != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236A68);
#endif

// NON_MATCHING: 11/11 differ, 15 edits
#ifdef NON_MATCHING
void func_00236A80(I3dVector theOut, const I3dVector theLeft, const I3dVector theRight)
{
    float *end = theOut + 4;

    do {
        *theOut = *theLeft * *theRight;
        ++theOut;
        ++theLeft;
        ++theRight;
    } while (theOut != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236A80);
#endif

// NON_MATCHING: 16/16 differ, 19 edits
#ifdef NON_MATCHING
void func_00236A98(I3dVector theOut, const I3dVector theLeft, const I3dVector theRight, float theWeight)
{
    float rightWeight = 1.0f - theWeight;
    const float *end = theRight + 4;

    do {
        float left = *theLeft++ * theWeight;
        float right = *theRight++ * rightWeight;
        *theOut++ = left + right;
    } while (theRight != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236A98);
#endif

// NON_MATCHING: 14/14 differ, 17 edits
#ifdef NON_MATCHING
void func_00236AC8(I3dVector theOut, const I3dVector theIn, float theMin, float theMax)
{
    const float *end = theIn + 4;

    do {
        float value = *theIn++;
        if (value < theMin)
            value = theMin;
        if (value > theMax)
            value = theMax;
        *theOut++ = value;
    } while (theIn != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236AC8);
#endif

// NON_MATCHING: 16/17 differ, 26 edits
#ifdef NON_MATCHING
void func_00236AF0(I3dVector theOut, const I3dVector theLeft, const I3dVector theRight)
{
    float x = theLeft[1] * theRight[2] - theLeft[2] * theRight[1];
    float y = theLeft[2] * theRight[0] - theLeft[0] * theRight[2];
    float z = theLeft[0] * theRight[1] - theLeft[1] * theRight[0];

    theOut[3] = 0.0f;
    theOut[0] = x;
    theOut[1] = y;
    theOut[2] = z;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236AF0);
#endif

// NON_MATCHING: 10/10 differ, 10 edits
#ifdef NON_MATCHING
float func_00236B10(const I3dVector theLeft, const I3dVector theRight)
{
    float x = theLeft[0] * theRight[0];
    float y = theLeft[1] * theRight[1];
    float z = theLeft[2] * theRight[2];

    return (x + y) + z;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236B10);
#endif

// NON_MATCHING: 27/27 differ, 43 edits
#ifdef NON_MATCHING
void func_00236B38(I3dVector theOut, const I3dVector theIn)
{
    float x = theIn[0], y = theIn[1], z = theIn[2];
    float xSq = x * x;
    float ySq = y * y;
    float zSq = z * z;
    float lengthSq = (xSq + ySq) + zSq;
    float invLength = lengthSq == 0.0f ? 0.0f : 1.0f / __builtin_sqrtf(lengthSq);

    theOut[3] = 0.0f;
    theOut[0] = x * invLength;
    theOut[1] = y * invLength;
    theOut[2] = z * invLength;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236B38);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236B60);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236B70);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236B80);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236B90);

// NON_MATCHING: 15/22 differ, 23 edits
#ifdef NON_MATCHING
void func_00236BA0(I3dMatrix theOut, const I3dMatrix theIn, const I3dVector theTranslation)
{
    int axis;

    if (theOut != theIn) {
        u_long128 row0 = *(const u_long128 *)theIn[0];
        u_long128 row1 = *(const u_long128 *)theIn[1];
        u_long128 row2 = *(const u_long128 *)theIn[2];

        *(u_long128 *)theOut[0] = row0;
        *(u_long128 *)theOut[1] = row1;
        *(u_long128 *)theOut[2] = row2;
    }
    for (axis = 0; axis < 3; ++axis) {
        theOut[3][axis] = theIn[3][axis] + theTranslation[axis];
    }
    theOut[3][3] = theIn[3][3];
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236BA0);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236BD8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236C78);

// NON_MATCHING: 25/25 differ, 32 edits
#ifdef NON_MATCHING
void func_00236CE8(I3dMatrix theOut, const I3dMatrix theIn)
{
    union {
        I3dMatrix matrix;
        u_long128 rows[4];
    } in;
    int row;

    in.rows[0] = *(const u_long128 *)theIn[0];
    in.rows[1] = *(const u_long128 *)theIn[1];
    in.rows[2] = *(const u_long128 *)theIn[2];
    in.rows[3] = *(const u_long128 *)theIn[3];

    for (row = 0; row < 4; ++row) {
        theOut[row][0] = in.matrix[0][row];
        theOut[row][1] = in.matrix[1][row];
        theOut[row][2] = in.matrix[2][row];
        theOut[row][3] = in.matrix[3][row];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236CE8);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236D30);

void func_00236D78(I3dMatrix theOut, I3dMatrix theIn, float theAngle)
{
    I3dMatrix rotation;

    func_002369B8(rotation);
    rotation[1][1] = __builtin_cosf(theAngle);
    rotation[1][2] = -__builtin_sinf(theAngle);
    rotation[2][1] = __builtin_sinf(theAngle);
    rotation[2][2] = __builtin_cosf(theAngle);
    func_00236D30(theOut, rotation, theIn);
}

void func_00236E00(I3dMatrix theOut, I3dMatrix theIn, float theAngle)
{
    I3dMatrix rotation;

    func_002369B8(rotation);
    rotation[0][0] = __builtin_cosf(theAngle);
    rotation[2][0] = __builtin_sinf(theAngle);
    rotation[0][2] = -__builtin_sinf(theAngle);
    rotation[2][2] = __builtin_cosf(theAngle);
    func_00236D30(theOut, rotation, theIn);
}

void func_00236E88(I3dMatrix theOut, I3dMatrix theIn, float theAngle)
{
    I3dMatrix rotation;

    func_002369B8(rotation);
    rotation[0][0] = __builtin_cosf(theAngle);
    rotation[0][1] = -__builtin_sinf(theAngle);
    rotation[1][0] = __builtin_sinf(theAngle);
    rotation[1][1] = __builtin_cosf(theAngle);
    func_00236D30(theOut, rotation, theIn);
}

void func_00236F10(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    func_00236E88(theOut, theIn, theAngles[2]);
    func_00236E00(theOut, theOut, theAngles[1]);
    return func_00236D78(theOut, theOut, theAngles[0]);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236F60);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236F98);

// NON_MATCHING: 10/56 differ, 10 edits
#ifdef NON_MATCHING
extern void func_00236A08(I3dVector, const I3dMatrix, const I3dVector);
extern void func_00236BA0(I3dMatrix, const I3dMatrix, const I3dVector);
void func_00236FD0(int theOut[4], const I3dMatrix theMatrix, const I3dVector theVertex, int theMode)
{
    I3dVector projected ALIGNED(16);
    register float w PS2_REG("$f6");
    float reciprocal;
    float scale;
    float x;
    float y;
    float z;

    func_00236A08(projected, theMatrix, theVertex);
    w = projected[3];
    reciprocal = 1.0f / w;
    scale = 16.0f;
    x = projected[0] * reciprocal;
    y = projected[1] * reciprocal;
    projected[0] = x;
    z = projected[2] * reciprocal;
    projected[1] = y;
    projected[2] = z;
    theOut[0] = (int)(x * scale);
    theOut[1] = (int)(y * scale);

    switch (theMode) {
    case 0: {
        float fixedW = w * scale;
        float fixedZ = z * scale;
        int wWord = (int)fixedW;
        int zWord = (int)fixedZ;

        theOut[3] = wWord;
        theOut[2] = zWord;
        break;
    }
    case 1: {
        int wWord = (int)w;
        int zWord = (int)z;

        theOut[3] = wWord;
        theOut[2] = zWord;
        break;
    }
    default:
        break;
    }
}

void func_002370B0(I3dMatrix theOut, const I3dVector theTranslation,
                  const I3dVector theForward, const I3dVector theUp)
{
    I3dMatrix view ALIGNED(16);
    I3dVector right ALIGNED(16);

    func_002369B8(view);
    func_00236AF0(right, theUp, theForward);
    func_00236B38(view[0], right);
    func_00236B38(view[2], theForward);
    func_00236AF0(view[1], view[2], view[0]);
    func_00236BA0(view, view, theTranslation);
    func_00236BD8(theOut, view);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236FD0);
#endif

const I3dMatrix *func_00237168(void)
{
    return &D_00303C10;
}

void func_00237178(void) {
}

void func_00237180(I3dVector theVector)
{
#ifdef TARGET_PS2
    *(u_long128 *)theVector = i3dZeroQuadword;
#else
    __builtin_memset(theVector, 0, sizeof(I3dVector));
#endif
}

void func_00237188(I3dVector theVector)
{
#ifdef TARGET_PS2
    *(u_long128 *)theVector = i3dZeroQuadword;
#else
    __builtin_memset(theVector, 0, sizeof(I3dVector));
#endif
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237190);

void func_00237198(I3dVector theOut, float theX, float theY, float theZ, float theW)
{
    theOut[0] = theX;
    theOut[1] = theY;
    theOut[2] = theZ;
    theOut[3] = theW;
}

void func_002371B0(I3dVector theOut, float theX, float theY, float theZ, float theW)
{
    theOut[0] = theX;
    theOut[1] = theY;
    theOut[2] = theZ;
    theOut[3] = theW;
}

void func_002371C8(I3dMatrix theMatrix)
{
#ifdef TARGET_PS2
    u_long128 *rows = (u_long128 *)theMatrix;

    rows[1] = i3dZeroQuadword;
    rows[2] = i3dZeroQuadword;
    rows[3] = i3dZeroQuadword;
    rows[0] = i3dZeroQuadword;
#else
    __builtin_memset(theMatrix, 0, sizeof(I3dMatrix));
#endif
}

unsigned char func_002371E0(const unsigned long long *theLeft, const unsigned long long *theRight)
{
    char equal;

    if (theLeft[0] != theRight[0]) {
        goto unequal;
    }
    if (theLeft[1] != theRight[1]) {
        goto unequal;
    }
    equal = 1;
    goto done;
unequal:
    equal = 0;
done:
    return equal;
}

unsigned char func_00237210(const unsigned long long *theLeft, const unsigned long long *theRight)
{
    int equal;

    if (theLeft[0] != theRight[0] ||
        (equal = 1, theLeft[1] != theRight[1])) {
        equal = 0;
    }
    return equal;
}

// NON_MATCHING: 8/8 differ, 1 reloc differs, 8 edits
#ifdef NON_MATCHING
unsigned char func_00237240(const u_long128 theLeft[4], const u_long128 theRight[4])
{
    return __builtin_memcmp(theLeft, theRight, 4 * sizeof(*theLeft)) == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237240);
#endif

void func_002372D0(I3dVector theOut, const I3dVector theIn)
{
    *(u_long128 *)theOut = *(const u_long128 *)theIn;
}

void func_002372E0(I3dVector theOut, const I3dVector theIn)
{
    *(u_long128 *)theOut = *(const u_long128 *)theIn;
}

void func_002372F0(I3dMatrix theOut, const I3dMatrix theIn)
{
    u_long128 row0 = *(const u_long128 *)theIn[0];
    u_long128 row1 = *(const u_long128 *)theIn[1];
    u_long128 row2 = *(const u_long128 *)theIn[2];
    u_long128 row3 = *(const u_long128 *)theIn[3];

    *(u_long128 *)theOut[0] = row0;
    *(u_long128 *)theOut[1] = row1;
    *(u_long128 *)theOut[2] = row2;
    *(u_long128 *)theOut[3] = row3;
}

void func_00237318(I3dMatrix theOut, const I3dVector row0, const I3dVector row1,
                   const I3dVector row2, const I3dVector row3)
{
    *(u_long128 *)theOut[0] = *(const u_long128 *)row0;
    *(u_long128 *)theOut[1] = *(const u_long128 *)row1;
    *(u_long128 *)theOut[2] = *(const u_long128 *)row2;
    *(u_long128 *)theOut[3] = *(const u_long128 *)row3;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237340);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237360);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237378);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237390);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002373A8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002373D8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002373F0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237408);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237420);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237438);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237450);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237468);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237480);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002374B0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002374E0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237508);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237530);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237560);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237580);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002375A8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002375D8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237600);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237610);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237620);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237630);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237640);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237678);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237718);

// NON_MATCHING: 25/25 differ, 32 edits
#ifdef NON_MATCHING
void func_00237788(I3dMatrix theOut, const I3dMatrix theIn)
{
    union {
        unsigned int words[4][4];
        u_long128 rows[4];
    } transposed;
    int row;

    for (row = 0; row < 4; ++row) {
        __builtin_memcpy(&transposed.words[row][0], &theIn[0][row], sizeof(unsigned int));
        __builtin_memcpy(&transposed.words[row][1], &theIn[1][row], sizeof(unsigned int));
        __builtin_memcpy(&transposed.words[row][2], &theIn[2][row], sizeof(unsigned int));
        __builtin_memcpy(&transposed.words[row][3], &theIn[3][row], sizeof(unsigned int));
    }
#ifdef TARGET_PS2
    *(u_long128 *)theOut[0] = transposed.rows[0];
    *(u_long128 *)theOut[1] = transposed.rows[1];
    *(u_long128 *)theOut[2] = transposed.rows[2];
    *(u_long128 *)theOut[3] = transposed.rows[3];
#else
    __builtin_memcpy(theOut, transposed.words, sizeof(transposed.words));
#endif
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237788);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002377D0);

void func_00237818(I3dMatrix theOut, I3dMatrix theIn, float theRot)
{
    return sceVu0RotMatrixX(theOut, theIn, theRot);
}

void func_00237830(I3dMatrix theOut, I3dMatrix theIn, float theRot)
{
    return sceVu0RotMatrixY(theOut, theIn, theRot);
}

void func_00237848(I3dMatrix theOut, I3dMatrix theIn, float theRot)
{
    return sceVu0RotMatrixZ(theOut, theIn, theRot);
}

void func_00237860(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    func_00237848(theOut, theIn, theAngles[2]);
    func_00237830(theOut, theOut, theAngles[1]);
    return func_00237818(theOut, theOut, theAngles[0]);
}

void func_002378B0(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    func_00237848(theOut, theIn, theAngles[2]);
    func_00237818(theOut, theOut, theAngles[0]);
    return func_00237830(theOut, theOut, theAngles[1]);
}

void func_00237900(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    func_00237818(theOut, theIn, theAngles[0]);
    func_00237830(theOut, theOut, theAngles[1]);
    return func_00237848(theOut, theOut, theAngles[2]);
}

void func_00237950(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    func_00237818(theOut, theIn, theAngles[0]);
    func_00237848(theOut, theOut, theAngles[2]);
    return func_00237830(theOut, theOut, theAngles[1]);
}

void func_002379A0(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    func_00237830(theOut, theIn, theAngles[1]);
    func_00237818(theOut, theOut, theAngles[0]);
    return func_00237848(theOut, theOut, theAngles[2]);
}

void func_002379F0(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    func_00237830(theOut, theIn, theAngles[1]);
    func_00237848(theOut, theOut, theAngles[2]);
    return func_00237818(theOut, theOut, theAngles[0]);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237A40);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237A78);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303C10);

extern void func_002373A8(I3dVector, const I3dMatrix, const I3dVector);
extern void func_00237390(I3dVector, const I3dVector, float);
void func_00237AB0(int theOut[4], const I3dMatrix theMatrix, const I3dVector thePoint,
                   int theMode)
{
    I3dVector projected ALIGNED(16);
    float x;
    float y;

    func_002373A8(projected, theMatrix, thePoint);
    func_00237390(projected, projected, 1.0f / projected[3]);
    x = projected[0] * 16.0f;
    y = projected[1] * 16.0f;
    theOut[0] = (int)x;
    theOut[1] = (int)y;

    switch (theMode) {
        case 0: {
            float z = projected[2] * 16.0f;
            float w = projected[3] * 16.0f;
            int zWord = (int)z;
            int wWord = (int)w;

            theOut[2] = zWord;
            theOut[3] = wWord;
            break;
        }
        case 1: {
            float w = projected[3];
            register float z PS2_REG("$f1") = projected[2];
            int zWord = (int)z;
            int wWord = (int)w;

            theOut[2] = zWord;
            theOut[3] = wWord;
            break;
        }
        default:
            break;
    }
}

// The game has eight zero bytes after func_00237AB0's float constants
// (splat groups them into D_00303C54) before the D_00303C60 matrix.
extern const unsigned int D_00303C58_pad[2] ALIGNED(8) = { 0, 0 };

void func_00237BA0(I3dMatrix theOut, const I3dVector thePosition,
                   const I3dVector theDirection, const I3dVector theUp)
{
    I3dMatrix matrix ALIGNED(16);
    I3dVector side ALIGNED(16);

    func_00237340(matrix);
    func_00237560(side, theUp, theDirection);
    func_002375D8(matrix[0], side);
    func_002375D8(matrix[2], theDirection);
    func_00237560(matrix[1], matrix[2], matrix[0]);
    func_00237640(matrix, matrix, thePosition);
    func_00237678(theOut, matrix);
}

const I3dMatrix *func_00237C58(void)
{
    return &D_00303C60;
}

int func_00237C68(const char *theFormat, ...)
{
    char message[1024];
    va_list args;

    va_start(args, theFormat);
    vsprintf(message, theFormat, args);
    va_end(args);
    printf(message);
#ifdef TARGET_PS2
    fflush(_impure_ptr->_stdout);
#else
    fflush(stdout);
#endif
    return 0;
}

int func_00237CC8(void)
{
    FlushCache(0);
    return 0;
}

int func_00237CE8(int theThread)
{
    return rxSndChangeThread(theThread);
}


INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303C60);
