#include "include_asm.h"
#include "mw/i3ditem.h"
#include "sdk/libvu0.h"
#include "mw/i3dpicture.h"
#include "sdk/eekernel.h"
#include "utl/utltm2.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "sdk/libdma.h"
extern void i3rItemDrawShiftedUnsorted(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, I3dRenderStage *, I3dRenderItemContext *);
extern void i3rItemDrawShiftedInsideSorted(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, I3dRenderStage *, I3dRenderItemContext *);
extern void i3rItemDrawShiftedClippedSorted(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, I3dRenderStage *, I3dRenderItemContext *);
extern unsigned long long *i3dWriteModelDrawCall(unsigned long long *, const I3dVector, unsigned char, unsigned int);
extern unsigned long long *i3dWriteStripCallList(unsigned long long *, const signed char *, const unsigned int *, const unsigned int *, unsigned int);
extern I3rItemEntry *i3rItemGetPartsBegin(I3rItem *);
extern I3rItemEntry *i3rItemGetPartsEnd(I3rItem *);
extern unsigned long long *i3dPacketStateBeginRawDmaPair(I3dPacketState *, unsigned int, unsigned int, unsigned int);
extern int i3dPacketStateFinishRawDmaPair(I3dPacketState *, unsigned long long *);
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
#ifdef ROR_GUEST_MOVED
#define I3D_UNCACHED ((unsigned int)(__SIZE_TYPE__)ror_guest_ram & 0xF0000000U)
#elif defined(TARGET_PC)
#define I3D_UNCACHED 0U
#else
#define I3D_UNCACHED 0x30000000U
#endif
/* What `<< 4 >> 4` takes off a pointer that our own code follows: on the PS2
   the rest is one too (the cached view), elsewhere only if it is put back. */
#ifdef ROR_GUEST_MOVED
#define I3D_SAME_VIEW I3D_UNCACHED
#define I3D_WHOLE(address) ((address) |= I3D_UNCACHED)
#else
#define I3D_SAME_VIEW 0U
#define I3D_WHOLE(address) ((void)0)
#endif
extern int i3dTextureCacheAcquireResources(I3dTextureCache *, I3dTextureResource **, unsigned int);
extern int i3rItemHasInitPrimaryGroups(I3rItem *);
extern I3rItemData *i3rItemGetInitPrimaryGroups(I3rItem *);
extern int i3rItemHasInitSecondaryGroups(I3rItem *);
extern I3rItemData *i3rItemGetInitSecondaryGroups(I3rItem *);
extern u_long128 *i3rItemEntryBuildItemPackets(const I3rItemEntry *, u_long128 *);
extern const unsigned char D_00302038[32][2];
extern float func_002375A8(const I3dVector);
extern void i3dPacketStateResetPacketLinks(I3dPacketState *);
extern int i3dRenderStageFlushTextureBatches(I3dRenderStage *, int);
extern void i3dPacketStateQueueStageCallback(I3dPacketState *, unsigned int, int (*)(I3dRenderStage *, int), I3dRenderStage *, int);
extern void (*D_002DB4C8[90])(void *);
extern float func_00230610(const I3dVector, const I3dVector);
extern void func_00230660(I3dVector, const I3dVector);
extern void i3dVuSubtractVector(I3dVector, const I3dVector, const I3dVector);
extern const unsigned char D_00301E78[32][2];
extern const unsigned char D_00301EB8[128];
extern const unsigned char D_00301F38[128];
extern const int D_00302A68[16];
extern const unsigned char D_00302AA8[16];
extern const float D_00302AB8[5];
extern void i3dCrossVector(I3dVector, const I3dVector, const I3dVector);
extern void i3dNormalizeVector(I3dVector, const I3dVector);
extern void i3dInvertAffineMatrix(I3dMatrix, const I3dMatrix);
extern I3dTextureCacheNode *i3dTextureCacheEvictByLru(I3dTextureCache *, unsigned int, I3dTextureCacheNode *);
extern int i3dTextureCacheMergeFreeNeighbors(I3dTextureCache *, I3dTextureCacheNode *);
extern void i3dRenderDataInitZero(I3dRenderData *);
extern int i3dRenderDataSetSpotLights(I3dRenderData *, unsigned int, const void *);
extern void i3dPacketStateQueueStopMarker(I3dPacketState *, unsigned int);
extern void i3dSubtractVector(I3dVector, const I3dVector, const I3dVector);
extern void func_0022F610(I3dVector (*)[3], I3dVector (*)[3], I3dVector (*)[3], float);
extern void i3dBlendNodeKeyframes(I3dVector (*)[3], const I3mRoot *, const I3mNode *,
                         const I3mRoot *, const I3mNode *, int, float, float, float);
extern const I3dMatrix *i3dGetUnitMatrixPtr(void);
extern unsigned long long *i3dEmitClippedLineList(unsigned long long *, I3dRenderStage *,
                                         const I3dMatrix *, int, const I3dVector,
                                         const I3dVector *, const unsigned char *);
extern void i3dBuildOrthoRemapMatrix(const I3dVector, const I3dVector, const I3dVector,
                          const I3dVector, I3dMatrix);
extern void i3dScaleVectorFour(I3dVector, const I3dVector, float);
extern void i3dAddVector(I3dVector, const I3dVector, const I3dVector);
extern float i3dDotVector(const I3dVector, const I3dVector);
extern int i3dTestCylinderSphereOverlap(const I3dVector, const I3dVector, const I3dVector);
extern int i3dIntersectLineCylinder(const I3dVector, const I3dVector, const I3dVector,
                        const I3dVector, float *, float *, float, float);
extern void i3dVuIdentityMatrix(I3dMatrix);
extern void i3dVuCrossVector(I3dVector, const I3dVector, const I3dVector);
extern void i3dVuTranslateMatrix(I3dMatrix, const I3dMatrix, const I3dVector);
extern void i3dVuInvertAffineMatrix(I3dMatrix, const I3dMatrix);
extern void i3dVuNormalizeVector(I3dVector, const I3dVector);
extern int I3rRoot__CheckIdString(I3rRoot *);
extern int i3rRootRebuildPackets(I3rRoot *);
extern I3rItemData *i3rItemGetRootPacketSlotData(I3rItem *);
extern int i3rRootClearPackets(I3rRoot *);
extern int i3rItemDataPackItemTree(I3rItemData *, const void *);
extern int i3rItemDataUnpackItemTree(I3rItemData *, const void *);
extern I3dRenderNode *i3dRenderStageReserveRenderNode(I3dRenderStage *, const I3dRenderNodeParams *);
extern void i3dDecodeSingleKeyframe(I3dVector (*)[3], const unsigned short *, const I3mRoot *);
extern void i3dDecodeKeyframePair(I3dVector (*)[3], const unsigned short *, const I3mRoot *);
extern const unsigned short *i3mNodeFindKeyframeAtTime(const I3mNode *, const float *, float);
extern int i3dSampleKeyframeAtTime(const unsigned short *, I3dVector (*)[3], int, const I3mRoot *, float);
extern unsigned long long *i3dEmitWireBoxPacket(unsigned long long *, I3dRenderStage *, const I3dMatrix,
                                         const I3dVector, const I3dVector, const I3dVector);
extern void i3dAccumPerNodeWeightedTransforms(I3dVector (*)[3], int, const I3dVector (*)[3], const float *);
extern void i3dAccumWeightedTransforms(I3dVector (*)[3], int, const I3dVector (*)[3], float);
extern void i3dNormalizeTransformRotations(I3dVector (*)[3], int);
extern const unsigned char D_00301FB8[64];
extern const unsigned char D_00301FF8[64];
extern unsigned long long *i3dEmitUnitCubePacket(unsigned long long *, I3dRenderStage *,
                                         const I3dMatrix, const I3dMatrix, const I3dVector);
extern I3dRenderNode *i3dRenderStageGetOwnRenderNode(I3dRenderStage *);
extern int i3dRenderStageSetRenderNode(I3dRenderStage *, I3dRenderNode *);
extern unsigned int i3dRenderStageOpenRawKeyedColorPacket(I3dRenderStage *, unsigned int);
extern unsigned long long *i3dEmitWireSpherePacket(unsigned long long *, I3dRenderStage *,
                                         const I3dMatrix, const I3dVector, float);
extern int i3dRenderStageCloseRawColorPacket(I3dRenderStage *, void *);
extern unsigned long long *i3dPackImageTransfer(unsigned long long *, unsigned long long, unsigned long long, unsigned long long, const void *, int);
int i3dTextureCacheSetBaseBlock(I3dTextureCache *theCache, int value);
int i3dTextureCacheSetCapacityBlocks(I3dTextureCache *theCache, int value);
extern void i3dVuScaleVector(I3dVector, const I3dVector, float);
extern void *i3dDrawAllocTailQuadwords(I3dDraw *, unsigned int);
extern I3dPacketState *i3dDrawCreatePacketState(I3dDraw *, int, int, int);
extern int i3dPacketStateSetupPacketState(I3dPacketState *, I3dDraw *, int, int, int);
extern void i3dWriteTexFlushPacket(unsigned long long [12]);
extern int i3dRenderStageInitRenderStage(I3dRenderStage *, I3dDraw *);
extern void i3dPacketStateQueueChildState(I3dPacketState *, unsigned int, I3dPacketState *);
extern void *i3dDrawGetDmaHead(I3dDraw *);
extern struct I3dPacketList *(*const D_003031F0[])(struct I3dPacketList *, int, int, unsigned int);
extern int i3dFlushDataCache(void);
extern int i3dDrawFinalizeDmaChain(I3dDraw *);
#ifdef TARGET_PS2
extern struct _reent *_impure_ptr;
#endif
extern void func_00237438(I3dVector, const I3dVector, const I3dVector);
extern void i3dVuAddVector(I3dVector, const I3dVector, const I3dVector);
extern int func_00234A50(const I3dVector, const I3dVector, const I3dVector);
extern float func_00233628(const I3dVector, const I3dVector);
extern const unsigned char D_002949F0[];
extern void *__tf9type_info(void);
extern void func_00225148(const I3dVectorCurve *, I3dVector, float);
extern float i3dScalarCurveEvalScalarCurve(const I3dScalarCurve *, float);
extern int i3dTextureCacheUnlockAllNodes(I3dTextureCache *);
extern void i3dTextureResourceSetCacheNode(I3dTextureResource *, I3dTextureCacheNode *);
extern unsigned long long *i3dPackViewDmaCall(unsigned long long *, const I3dRenderStage *);
extern unsigned long long *i3dPackFogDmaCall(unsigned long long *, const I3dRenderStage *);
extern I3dViewState *i3dRenderStageGetViewState(I3dRenderStage *);
extern I3dMatrix *i3dViewStateGetInvViewMatrix(I3dViewState *);
struct I3dPacketList;
extern struct I3dPacketList *i3dBubbleSortPackets(struct I3dPacketList *, int);
extern struct I3dPacketList *i3dRadixSortPackets(struct I3dPacketList *, int);
extern void func_00237450(I3dVector, const I3dVector, const I3dVector);
extern void func_00237600(int [4], const I3dVector);
extern void func_00237610(int theOut[4], const I3dVector theIn);
extern void i3dZeroVectorQuad(I3dVector);
extern int i3dDrawSetWriteCursor(I3dDraw *, unsigned int);
extern unsigned int i3dDrawGetWriteCursor(I3dDraw *);
extern unsigned long long *i3dPackClutTransfer(unsigned long long *, int, int, int, int);
extern void i3dClearVectorZero(I3dVector);
extern void i3dTextureCacheNodeUnbindResource(I3dTextureCacheNode *);
extern unsigned long long *i3dPackAlphaBlendMode(unsigned long long *, unsigned int);
extern unsigned long long *i3dPackGsRegWrite(unsigned long long *, unsigned long long, unsigned long long);
extern const int D_00302BA0[0x24];
extern unsigned long long *i3dPackVramCopy(unsigned long long *, unsigned int, unsigned int, unsigned int);
extern int i3dFindStringInArray(const char *const *, unsigned int, const char *);
extern int i3dPrintf(const char *, ...);
extern int i3dPacketContextBuildDmaChain(I3dPacketContext *, I3dPacketState *);
extern I3dTextureCacheNode *i3dTextureCacheAllocCacheNode(I3dTextureCache *, int, I3dTextureCacheNode *);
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
extern void i3dVecToGsFixed(int theOut[4], const I3dVector theIn);
extern void i3dVecScaleToInt(int theOut[4], const I3dVector theIn, const I3dVector theScale);
extern int i3dIntersectLineCapsule(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern int i3dIntersectRaySphere(const I3dVector, const I3dVector, const I3dVector, float *, float *);
void i3dSetIdentityMatrix(I3dMatrix);
extern int i3dMultiplyMatrix(I3dMatrix, I3dMatrix, I3dMatrix);
extern void i3dCopyVectorQuad(I3dVector, const I3dVector);
extern int i3dIntersectLineSphere(const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern void i3dTextureCacheNodeUnlinkRing(I3dTextureCacheNode *, int);
extern unsigned long long *i3dPackDmaVifTag(unsigned long long *, unsigned short, unsigned int,
                                         unsigned int, unsigned int, unsigned int);
void i3dCopyMatrixRowsCopy(I3dMatrix, const I3dMatrix);
extern void i3dPackByteFlagsVec(unsigned int [][4], const unsigned char *, unsigned int);
extern int i3dTextureResourceZeroFields(I3dTextureResource *);
extern int i3dTextureCacheUnlinkAllCacheNodes(I3dTextureCache *);
extern unsigned int i3dPacketStateBeginRawDmaCall(I3dPacketState *, unsigned int, unsigned int);
extern int i3dExecCachedDmaPair(I3dPacketContext *, I3dPacketCommand *);
extern int i3dExecDirectDmaCall(I3dPacketContext *, I3dPacketCommand *);
extern unsigned int i3dPacketStateBeginAlignedDmaCall(I3dPacketState *, unsigned int, unsigned int);
extern int i3rItemHasTexExtraSlot(I3rItem *);
extern I3rItemData *i3rItemGetTexExtraSlot(I3rItem *);
extern int i3rItemHasTexImageSlot(I3rItem *);
extern I3rItemData *i3rItemGetTexImageSlot(I3rItem *);
extern int i3rItemHasTextureChildItem(I3rItem *);
extern I3rItemData *i3rItemGetTextureChildItem(I3rItem *);
extern int i3rItemHasTexRectSlot(I3rItem *);
extern I3rItemData *i3rItemGetTexRectSlot(I3rItem *);
extern float func_00234390(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern float i3dDistSqSegmentSegment(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern float i3dDistanceSqLineSegment(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern int i3dIntersectSegmentCylinder(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern int i3dIntersectRayCylinder(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern float i3dDistSqPointSegment(const I3dVector, const I3dVector, const I3dVector, float *);
extern float i3dDistanceSqPointRay(const I3dVector, const I3dVector, const I3dVector, float *);
extern int i3dIntersectCenteredCylinder(const I3dVector, const I3dVector, const I3dVector, const I3dVector, float *, float *);
extern float i3dDistanceSqPointLine(const I3dVector, const I3dVector, const I3dVector, float *);
extern void i3dRotateMatrixX(I3dMatrix, I3dMatrix, float);
extern void i3dRotateMatrixY(I3dMatrix, I3dMatrix, float);
extern void i3dRotateMatrixZ(I3dMatrix, I3dMatrix, float);
extern int rxSndChangeThread(int);
typedef struct I3dPacketList I3dPacketList;
extern I3dPacketList *i3dSortPacketChain(I3dPacketList *, int, int, unsigned int);
typedef struct I3cQuery I3cQuery;
typedef int (*I3cBoundsTest)(const float *, const float *, const float *);
typedef int (*I3cTriangleTest)(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);
extern int i3cQueryQueryShape(I3cQuery *, float *, I3dMatrix *, I3cBoundsTest, I3cTriangleTest, unsigned char);
extern int func_002348F8(const float *, const float *, const float *);
extern int func_00231528(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);
extern int i3rRootSetPackedState(I3rRoot *, int);
extern int i3dTextureResourceEvictResource(I3dTextureResource *);
extern void *func_0021C960(void *, const I3dMatrix *, int, const I3dVector *,
                          const I3dVector *, const I3dVector *, const I3dVector *,
                          const unsigned char *);
struct I3dPicture;
extern int i3dPictureReleaseResource(struct I3dPicture *);
extern float D_002DB340[4];
extern void i3dCopyPointQuad(float *, const float *);
extern float D_002DB330[4];
extern int i3dClutReleaseResource(I3dClut *);
extern int i3rItemDataBinarySearchName(I3rItemData *, const char *);
extern int i3dTextureCacheResetCache(I3dTextureCache *);
extern int i3dPacketStateFinishRawDmaCall(I3dPacketState *, void *);
extern int i3dPacketStateFinishAlignedDmaCall(I3dPacketState *, void *);
void *i3dClutPackUpload(I3dClut *, void *, int);

// Writes a 4-bit texel of a packed picture (I3D_I3C): two per byte, low half first.
void i3dWriteNibble(unsigned char *dst, unsigned int idx, unsigned int val)
{
    if ((idx & 1) == 0) {
        dst[idx >> 1] = (dst[idx >> 1] & 0xF0) | (val & 0xF);
    } else {
        dst[idx >> 1] = (dst[idx >> 1] & 0xF) | ((val & 0xF) << 4);
    }
}

unsigned int i3dReadNibble(const unsigned char *theData, unsigned int theIndex)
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

void i3dSwizzleNibbleRows(const unsigned char (*theSource)[64], unsigned char (*theDestination)[64])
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
                unsigned int pixel = i3dReadNibble(source, *(const unsigned char *)((__SIZE_TYPE__)index + (__SIZE_TYPE__)indices));
                i3dWriteNibble(destination, index++, pixel);
            } while (index < 128);
        } else {
            index = 0;
            const unsigned char *indices = D_00301F38;
            do {
                unsigned int pixel = i3dReadNibble(source, *(const unsigned char *)((__SIZE_TYPE__)index + (__SIZE_TYPE__)indices));
                i3dWriteNibble(destination, index++, pixel);
            } while (index < 128);
        }
    }
}

extern const unsigned char D_00302078[32][2];
extern void i3dSwizzleByteBlocks(const unsigned char [4][64], unsigned char [4][64]);
// Rearranges a page of 8-bit texels as the 32-bit pixels that fill the same
// video memory: block by block, 16 x 16 texels to 8 x 8 pixels.
void i3dSwizzleBytePage(const unsigned char *theSource, unsigned int *theDestination)
{
    struct {
        unsigned char texels[16][16];
        unsigned int pixels[8][8];
    } buffer;
    unsigned int block;

    for (block = 0; block < 32; ++block) {
        {
            unsigned int row;
            unsigned int column;
            unsigned int y = D_00302078[block][1];
            unsigned int x = D_00302078[block][0];
            unsigned int start = (y << 7) + x;

            for (row = 0; row < 16; ++row) {
                for (column = 0; column < 16; ++column) {
                    buffer.texels[row][column] = theSource[start + row * 128 + column];
                }
            }
        }
        i3dSwizzleByteBlocks((const unsigned char (*)[64])buffer.texels,
                      (unsigned char (*)[64])buffer.pixels);
        {
            unsigned int row;
            unsigned int column;
            unsigned int y = D_00301E78[block][1];
            unsigned int x = D_00301E78[block][0];
            unsigned int start = (y << 6) + x;

            for (row = 0; row < 8; ++row) {
                for (column = 0; column < 8; ++column) {
                    theDestination[start + row * 64 + column] = buffer.pixels[row][column];
                }
            }
        }
    }
}

extern void i3dSwizzleNibblePage(const unsigned char *theSource, unsigned int *theDestination);
// Rearranges the levels of a 4-bit or 8-bit picture whose size is a multiple
// of a video memory page, so that they are sent as 32-bit pixels (faster), and
// sets the width of their buffer and their size in those pixels.
int i3dPictureSwizzleMipLevels(struct I3dPicture *thePicture)
{
    union {
        struct {
            unsigned int source[512];
            unsigned int converted[512];
            unsigned int pageSource[2048];
            unsigned int pageConverted[2048];
        } bits4;
        struct {
            unsigned int source[1024];
            unsigned int converted[1024];
        } bits8Row;
        struct {
            unsigned int pageSource[2048];
            unsigned int pageConverted[2048];
        } bits8;
    } buffer;
    unsigned int count = thePicture->m_levelCount;
    unsigned int level;

    for (level = 0; level < count; ++level) {
        unsigned long long size = thePicture->m_levels[level].m_trxreg;
        unsigned int newWidth = 0;
        unsigned int rows = 0;
        int converted = 0;
        unsigned int *pixels = (unsigned int *)thePicture->m_levels[level].m_pixels;
        int format = (int)((thePicture->m_levels[level].m_bitbltbuf >> 24) & 0x3F);
        unsigned int width = (int)(size & 0xFFF);
        unsigned int height = (int)((size >> 32) & 0xFFF);

        switch (format) {
        case 0x14:
            if ((width & 0x7F) == 0 && (height & 0x7F) == 0) {
                unsigned int blocksY;
                unsigned int blocksX;
                unsigned int row;
                unsigned int blockX;
                unsigned int blockY;

                newWidth = width >> 1;
                rows = height >> 2;
                blocksX = width >> 7;
                blocksY = height >> 7;
                // 4-bit texels: a row holds four lines.
                for (row = 0; row < rows; ++row) {
                    {
                        unsigned int i;
                        for (i = 0; i < newWidth; ++i) {
                            buffer.bits4.source[i] = pixels[row * newWidth + i];
                        }
                    }
                    {
                        unsigned int i;
                        for (i = 0; i < newWidth; ++i) {
                            buffer.bits4.converted[((i & 0xF) + ((i >> 4) << 6)) % newWidth |
                                               ((i / (newWidth >> 2)) << 4)] = buffer.bits4.source[i];
                        }
                    }
                    {
                        unsigned int i;
                        for (i = 0; i < newWidth; ++i) {
                            pixels[row * newWidth + i] = buffer.bits4.converted[i];
                        }
                    }
                }
                for (blockY = 0; blockY < blocksY; ++blockY) {
                    for (blockX = 0; blockX < blocksX; ++blockX) {
                        {
                            unsigned int n = 0;
                            unsigned int x;
                            unsigned int y;
                            for (y = blockY << 5; y < (blockY << 5) + 32; ++y) {
                                for (x = blockX << 6; x < (blockX << 6) + 64; ++x) {
                                    buffer.bits4.pageSource[n++] = pixels[y * newWidth + x];
                                }
                            }
                        }
                        i3dSwizzleNibblePage((const unsigned char *)buffer.bits4.pageSource,
                                      buffer.bits4.pageConverted);
                        {
                            unsigned int n = 0;
                            unsigned int x;
                            unsigned int y;
                            for (y = blockY << 5; y < (blockY << 5) + 32; ++y) {
                                for (x = blockX << 6; x < (blockX << 6) + 64; ++x) {
                                    pixels[y * newWidth + x] = buffer.bits4.pageConverted[n++];
                                }
                            }
                        }
                    }
                }
                converted = 1;
            }
            break;
        case 0x13:
            if ((width & 0x7F) == 0 && (height & 0x3F) == 0) {
                unsigned int blocksY;
                unsigned int blocksX;
                unsigned int row;
                unsigned int blockX;
                unsigned int blockY;

                newWidth = width >> 1;
                rows = height >> 1;
                blocksX = width >> 7;
                blocksY = height >> 6;
                // 8-bit texels: a row holds two lines.
                for (row = 0; row < rows; ++row) {
                    {
                        unsigned int i;
                        for (i = 0; i < newWidth; ++i) {
                            buffer.bits8Row.source[i] = pixels[row * newWidth + i];
                        }
                    }
                    {
                        unsigned int i;
                        for (i = 0; i < newWidth; ++i) {
                            buffer.bits8Row.converted[((i & 0x1F) + ((i >> 5) << 6)) % newWidth |
                                               ((i / (newWidth >> 1)) << 5)] = buffer.bits8Row.source[i];
                        }
                    }
                    {
                        unsigned int i;
                        for (i = 0; i < newWidth; ++i) {
                            pixels[row * newWidth + i] = buffer.bits8Row.converted[i];
                        }
                    }
                }
                for (blockY = 0; blockY < blocksY; ++blockY) {
                    for (blockX = 0; blockX < blocksX; ++blockX) {
                        {
                            unsigned int n = 0;
                            unsigned int x;
                            unsigned int y;
                            for (y = blockY << 5; y < (blockY << 5) + 32; ++y) {
                                for (x = blockX << 6; x < (blockX << 6) + 64; ++x) {
                                    buffer.bits8.pageSource[n++] = pixels[y * newWidth + x];
                                }
                            }
                        }
                        i3dSwizzleBytePage((const unsigned char *)buffer.bits8.pageSource,
                                      buffer.bits8.pageConverted);
                        {
                            unsigned int n = 0;
                            unsigned int x;
                            unsigned int y;
                            for (y = blockY << 5; y < (blockY << 5) + 32; ++y) {
                                for (x = blockX << 6; x < (blockX << 6) + 64; ++x) {
                                    pixels[y * newWidth + x] = buffer.bits8.pageConverted[n++];
                                }
                            }
                        }
                    }
                }
                converted = 1;
            }
            break;
        }

        if (converted) {
            // The base addresses stay; the widths are in 64-pixel units.
            unsigned long long bitbltbuf = thePicture->m_levels[level].m_bitbltbuf;
            unsigned long long bufferWidth = (newWidth + 0x3F) >> 6;
            unsigned long long value = (bitbltbuf & 0x3FFFULL) | (bufferWidth << 48);
            long long heightBits;

            value |= (bitbltbuf & (0x3FFFULL << 32)) | (bufferWidth << 16);
            thePicture->m_levels[level].m_bitbltbuf = value;
            heightBits = (long long)(int)rows << 32;
            thePicture->m_levels[level].m_trxreg = (newWidth & 0x7FF) | heightBits;
        }
    }
    return 0;
}

// NON_MATCHING: 14/15 differ, 22 edits
#ifdef NON_MATCHING
long long i3dCalcLogSize(unsigned int value)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dCalcLogSize);
#endif

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00301E78);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00301EB8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00301F38);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00301FB8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00301FF8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302038);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302078);

int i3dGetPixelBpp(unsigned int theFormat)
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

int i3dGetPageBpp(unsigned int theFormat)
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

extern const unsigned char D_00302220[4][8];
extern const unsigned char D_00302240[8][4];
extern const unsigned char D_00302260[8][4];
extern const unsigned char D_00302280[4][8];
extern const unsigned char D_003022A0[8][4];
// The block of video memory after the last one a texture uses. The GS keeps the
// blocks of a page in an order of its own for each pixel format: a texture
// smaller than a page looks its last block up, a bigger one takes whole pages.
unsigned int i3dAdvanceVramBlock(unsigned int theBase, int theWidth, int theHeight, unsigned int theFormat)
{
    unsigned int blocks = 0;

    switch (theFormat) {
    case 0:
    case 1:
    case 27:
    case 36:
    case 44:
        if (theWidth <= 64 && theHeight <= 32) {
            blocks = D_00302220[(theHeight - 1) >> 3][(theWidth - 1) >> 3] + 1;
        } else {
            blocks = ((theWidth + 63) >> 6) * ((theHeight + 31) >> 5) * 32;
        }
        break;
    case 2:
        if (theWidth <= 64 && theHeight <= 64) {
            blocks = D_00302240[(theHeight - 1) >> 3][(theWidth - 1) >> 4] + 1;
        } else {
            blocks = ((theWidth + 63) >> 6) * ((theHeight + 63) >> 6) * 32;
        }
        break;
    case 10:
        if (theWidth <= 64 && theHeight <= 64) {
            blocks = D_00302260[(theHeight - 1) >> 3][(theWidth - 1) >> 4] + 1;
        } else {
            blocks = ((theWidth + 63) >> 6) * ((theHeight + 63) >> 6) * 32;
        }
        break;
    case 19:
        if (theWidth <= 128 && theHeight <= 64) {
            blocks = D_00302280[(theHeight - 1) >> 4][(theWidth - 1) >> 4] + 1;
        } else {
            blocks = ((theWidth + 127) >> 7) * ((theHeight + 63) >> 6) * 32;
        }
        break;
    case 20:
        if (theWidth <= 128 && theHeight <= 128) {
            blocks = D_003022A0[(theHeight - 1) >> 4][(theWidth - 1) >> 5] + 1;
        } else {
            blocks = ((theWidth + 127) >> 7) * ((theHeight + 127) >> 7) * 32;
        }
        break;
    }
    return theBase + blocks;
}

// Sends pixels to video memory: the three registers that say where they go, the
// one that starts the transfer, and then the pixels themselves, by reference and
// in pieces of at most 0x7FFF quadwords.
static inline __attribute__((always_inline)) void i3dWriteImageTransfer(
    unsigned long long **thePacket, unsigned long long theBitbltbuf,
    unsigned long long theTrxpos, unsigned long long theTrxreg, const void *thePixels, int theCount)
{
    unsigned long long *packet = *thePacket;
    const char *pixels = (const char *)thePixels;

    packet[0] = 0x10000005ULL;
    packet[1] = 0x5000000500000000ULL;
    packet += 2;
    packet[0] = 0x1000000000008004ULL;
    packet[1] = 0xE;
    packet += 2;
    packet[0] = theBitbltbuf;
    packet[1] = 0x50;
    packet += 2;
    packet[0] = theTrxpos;
    packet[1] = 0x51;
    packet += 2;
    packet[0] = theTrxreg;
    packet[1] = 0x52;
    packet += 2;
    packet[0] = 0;
    packet[1] = 0x53;
    packet += 2;
    do {
        int count = theCount > 0x7FFF ? 0x7FFF : theCount;
        register int bytes PS2_REG("$13");
        unsigned long long address;
        unsigned long long tag;

        packet[0] = 0x10000001ULL;
        packet[1] = 0x5000000100000000ULL;
        packet += 2;
        address = (unsigned long long)(int)(__SIZE_TYPE__)pixels << 32;
        tag = count | 0x8000;
        tag |= 1ULL << 59;
        packet[0] = tag;
        packet[1] = 0;
        packet += 2;
        address |= (unsigned long long)count;
        address |= 0x30000000ULL;
        bytes = count * 16;
        packet[0] = address;
        tag = count | 0x50000000;
        tag <<= 32;
        packet[1] = tag;
        pixels += bytes;
        theCount -= count;
        packet += 2;
    } while (theCount > 0);
    *thePacket = packet;
}

unsigned long long *i3dPackImageTransfer(unsigned long long *thePacket, unsigned long long theBitbltbuf,
                                  unsigned long long theTrxpos, unsigned long long theTrxreg,
                                  const void *thePixels, int theCount)
{
    if (theCount == 0) {
        return thePacket;
    }
    i3dWriteImageTransfer(&thePacket, theBitbltbuf, theTrxpos, theTrxreg, thePixels, theCount);
    return thePacket;
}

// Adds the packets that send an image of thePixels to video memory, at most
// 256 blocks per packet: BITBLTBUF, TRXPOS, TRXREG, TRXDIR, then the pixels.
unsigned long long *i3dPackClutTransfer(unsigned long long *thePacket, int theDest, int theCount,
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
    bpp = i3dGetPixelBpp(theFormat);
    destStep = ((i3dGetPageBpp(theFormat) << 8) + 0x7FF) >> 11;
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
unsigned long long *i3dPackVramCopy(unsigned long long *thePacket, unsigned int theSource,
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

extern long long i3dCalcLogSize(unsigned int);
extern struct Tm2Picture *i3dGetTm2PictureHeader(struct Tm2Header *, unsigned int);
extern int i3dGetTm2MipByteSize(const struct Tm2Picture *, unsigned int, int *, int *);
extern unsigned char *i3dGetTm2MipPixels(struct Tm2Picture *, int);
static inline long long signedBits(long long value)
{
    return value;
}

static inline unsigned long long unsignedBits(unsigned long long value)
{
    return value;
}

static inline void setPictureSize(struct I3dPicture *thePicture, const int *theWidth, const int *theHeight)
{
    thePicture->m_width = *theWidth;
    thePicture->m_height = *theHeight;
}

// BITBLTBUF (same source and destination) and TRXREG of a level.
static inline void setLevelTransfer(I3dPictureLevel *theLevel, int theFormat, int theWidth, int theHeight)
{
    unsigned long long buffer = theLevel->m_baseBlock;
    unsigned long long width;
    unsigned long long low;
    register unsigned long long format PS2_REG("$15");
    register int columns PS2_REG("$11") = theWidth;
    register int rows PS2_REG("$15");

    buffer &= 0x3FFF;
    format = (unsigned long long)(theFormat & 0x3F) << 56;
    low = (buffer << 32) | ((unsigned long long)(theFormat & 0x3F) << 24);
    buffer |= format;
    width = theLevel->m_bufferWidth;
    width &= 0x3F;
    buffer |= low;
    buffer |= (width << 16) | (width << 48);
    theLevel->m_bitbltbuf = buffer;
    rows = theHeight;
    rows &= 0xFFF;
    theLevel->m_trxreg = (columns & 0xFFF) | ((long long)rows << 32);
}

// MIPTBP1/2: base and width of three levels.
#define MIP_BASES(l) \
    ((signedBits((l)[0].m_baseBlock) & 0x3FFF) | ((signedBits((l)[0].m_bufferWidth) & 0x3F) << 14) | \
     ((signedBits((l)[1].m_baseBlock) & 0x3FFF) << 20) | ((signedBits((l)[1].m_bufferWidth) & 0x3F) << 34) | \
     ((signedBits((l)[2].m_baseBlock) & 0x3FFF) << 40) | ((signedBits((l)[2].m_bufferWidth) & 0x3F) << 54))

// Fills a picture from picture theIndex of a TM2 file: the pixels, buffer
// address and transfer registers of each level, TEX0, TEX1 and MIPTBP1/2.
// theFlag asks for 16-bit pixels in the PSMCT16S layout.
int i3dLoadPicture(struct I3dPicture *thePicture, struct Tm2Header *theFile,
                  unsigned int theIndex, unsigned char theFlag)
{
    int width;
    int height;
    int block = 0;
    int format;
    struct Tm2Picture *picture;
    unsigned int level;

    i3dPictureReleaseResource(thePicture);
    width = 0;
    height = 0;
    picture = i3dGetTm2PictureHeader(theFile, theIndex);
    i3dGetTm2MipByteSize(picture, 0, &width, &height);
    setPictureSize(thePicture, &width, &height);
    thePicture->m_levelCount = picture->MipMapTextures;

    if (picture->ImageType == 1) {
        format = theFlag ? 0xA : 2;
    } else if (picture->ImageType == 2) {
        format = 1;
    } else if (picture->ImageType == 3) {
        format = 0;
    } else if (picture->ImageType == 4) {
        format = 0x14;
    } else if (picture->ImageType == 5) {
        format = 0x13;
    } else {
        format = 0;
    }

    for (level = 0; level < thePicture->m_levelCount; ++level) {
        I3dPictureLevel *info;
        int levelWidth = 0;
        int levelHeight = 0;

        i3dGetTm2MipByteSize(picture, level, &levelWidth, &levelHeight);
        info = &thePicture->m_levels[level];
        {
            const int *columns = &levelWidth;
            const int *rows = &levelHeight;
            void *pixels = i3dGetTm2MipPixels(picture, level);
            int count = *columns * *rows;

            info->m_pixels = pixels;
            info->m_qwordCount = (unsigned int)(count * i3dGetPixelBpp(format) + 0x7F) >> 7;
            {
                int blockWidth = *columns;
                int blockHeight = *rows;

                info->m_baseBlock = block;
                block = i3dAdvanceVramBlock(block, blockWidth, blockHeight, format);
            }
        }
        if (format == 0x13 || format == 0x14) {
            info->m_bufferWidth = ((levelWidth + 0x7F) >> 7) * 2;
        } else {
            info->m_bufferWidth = (levelWidth + 0x3F) >> 6;
        }
        setLevelTransfer(info, format, levelWidth, levelHeight);
    }
    {
        unsigned int unused;

        for (unused = thePicture->m_levelCount; unused < 7; ++unused) {
            thePicture->m_levels[unused].m_pixels = 0;
            thePicture->m_levels[unused].m_qwordCount = 0;
            thePicture->m_levels[unused].m_baseBlock = 0;
            thePicture->m_levels[unused].m_bufferWidth = 0;
            thePicture->m_levels[unused].m_bitbltbuf = 0;
            thePicture->m_levels[unused].m_trxreg = 0;
        }
    }

    thePicture->m_resource.m_owner = &thePicture->m_resource;
    thePicture->m_resource.m_blockCount = (block + 0x1F) >> 5;
    {
        unsigned long long tex0 = (unsignedBits(thePicture->m_levels[0].m_baseBlock) & 0x3FFF) |
                                  (picture->GsTex0 & (3ULL << 35));
        long long rowBits = i3dCalcLogSize(height);
        long long columnBits = i3dCalcLogSize(width);
        unsigned long long rest = ((unsignedBits(thePicture->m_levels[0].m_bufferWidth) & 0x3F) << 14) |
                                  (picture->GsTex0 & (1ULL << 34));

        tex0 |= ((rowBits & 0xF) << 30) | ((columnBits & 0xF) << 26);
        tex0 |= rest;
        thePicture->m_tex0 = tex0;
    }
    thePicture->m_tex1 = picture->GsTex1;
    thePicture->m_tex2 = (long long)(format & 0x3F) << 20;
    thePicture->m_mipBasesLow = MIP_BASES(&thePicture->m_levels[1]);
    thePicture->m_mipBasesHigh = MIP_BASES(&thePicture->m_levels[4]);
    thePicture->m_unk10 = 1;
    thePicture->m_isVramResident = 0;
    return 0;
}

// Describes a picture whose pixels are already in GS memory: no pixels and no
// transfer registers, only TEX0, TEX1 and MIPTBP1/2 from theDesc.
int i3dPictureInitFromDesc(struct I3dPicture *thePicture, const I3dPictureDesc *theDesc)
{
    unsigned int level;

    i3dPictureReleaseResource(thePicture);
    thePicture->m_width = theDesc->m_width;
    thePicture->m_height = theDesc->m_height;
    thePicture->m_levelCount = theDesc->m_levelCount;
    for (level = 0; level < thePicture->m_levelCount; ++level) {
        I3dPictureLevel *info = &thePicture->m_levels[level];
        int width = theDesc->m_width >> level;

        info->m_baseBlock = theDesc->m_levelBase[level];
        if (theDesc->m_format == 0x13 || theDesc->m_format == 0x14) {
            info->m_bufferWidth = ((width + 0x7F) >> 7) * 2;
        } else {
            info->m_bufferWidth = (width + 0x3F) >> 6;
        }
        info->m_pixels = 0;
        info->m_qwordCount = 0;
        info->m_bitbltbuf = 0;
        info->m_trxreg = 0;
    }
    {
        unsigned int unused;

        for (unused = thePicture->m_levelCount; unused < 7; ++unused) {
            thePicture->m_levels[unused].m_pixels = 0;
            thePicture->m_levels[unused].m_qwordCount = 0;
            thePicture->m_levels[unused].m_baseBlock = 0;
            thePicture->m_levels[unused].m_bufferWidth = 0;
            thePicture->m_levels[unused].m_bitbltbuf = 0;
            thePicture->m_levels[unused].m_trxreg = 0;
        }
    }

    thePicture->m_resource.m_blockCount = 0;
    thePicture->m_resource.m_owner = &thePicture->m_resource;
    {
        unsigned long long tex0 = (unsignedBits(thePicture->m_levels[0].m_baseBlock) & 0x3FFF) |
                                  (((unsigned long long)theDesc->m_texFunction & 3) << 35);
        long long rowBits = i3dCalcLogSize(theDesc->m_height);
        long long columnBits = i3dCalcLogSize(theDesc->m_width);

        tex0 |= ((rowBits & 0xF) << 30) | ((columnBits & 0xF) << 26);
        thePicture->m_tex0 = tex0 |
        (((unsignedBits(thePicture->m_levels[0].m_bufferWidth) & 0x3F) << 14) |
                               (((unsigned long long)theDesc->m_hasAlpha & 1) << 34));
    }
    thePicture->m_tex1 = ((unsigned long long)theDesc->m_lodMethod & 1) |
        (((unsigned long long)theDesc->m_levelCount & 7) << 2) |
        (((unsigned long long)theDesc->m_magFilter & 1) << 5) |
        (((unsigned long long)theDesc->m_minFilter & 7) << 6) |
        (((unsigned long long)theDesc->m_mipAddress & 1) << 9) |
        (((unsigned long long)theDesc->m_lodL & 3) << 19) |
        (((unsigned long long)theDesc->m_lodK & 0xFFF) << 32);
    thePicture->m_tex2 = ((unsigned long long)theDesc->m_format & 0x3F) << 20;
    thePicture->m_mipBasesLow = MIP_BASES(&thePicture->m_levels[1]);
    thePicture->m_mipBasesHigh = MIP_BASES(&thePicture->m_levels[4]);
    thePicture->m_unk10 = 1;
    thePicture->m_isVramResident = 1;
    return 0;
}

int i3dPictureReleaseResource(struct I3dPicture *thePicture)
{
    return i3dTextureResourceEvictResource(&thePicture->m_resource);
}

extern unsigned char *i3dGetTm2ClutData(struct Tm2Picture *);
// Sets up the palette of a TM2 picture: its pixel format, its size in quads,
// its colors and the registers that name and send it (TEX2 and BITBLTBUF).
int i3dClutLoadTm2(I3dClut *theClut, struct Tm2Header *theFile, unsigned int theIndex,
                  unsigned char theFlag)
{
    struct Tm2Picture *picture;
    int imageType;
    int type;
    int clutType;
    int result;

    i3dClutReleaseResource(theClut);
    picture = i3dGetTm2PictureHeader(theFile, theIndex);
    result = 0xB;
    type = picture->ClutType;
    clutType = type & 0x1F;
    imageType = picture->ImageType;
    if (clutType != 0) {
        unsigned int size;
        // The pixel format of the palette, as the GS numbers them.
        unsigned short format;
        int savedFormat;
        int psm;

        if (clutType == 1) {
            format = theFlag ? 0xA : 2;
        } else {
            register signed char direct PS2_REG("$15");

            direct = clutType == 2;
            format = direct;
        }
        if (format == 1) {
            psm = 0;
            savedFormat = 1;
        } else {
            psm = format;
            savedFormat = format;
        }
        theClut->m_format = savedFormat;
        if (imageType == 4) {
            theClut->m_unk28 = (picture->ClutColors + 15) >> 4;
        } else if (imageType == 5) {
            theClut->m_unk28 = (picture->ClutColors + 255) >> 8;
        }
        size = picture->ClutColors;
        theClut->m_colorCount = size;
        theClut->m_pixels = (int)(__SIZE_TYPE__)i3dGetTm2ClutData(picture);
        size *= i3dGetPageBpp(psm);
        theClut->m_resource.m_blockCount = (size + 0x1FFF) >> 13;
        theClut->m_resource.m_owner = &theClut->m_resource;
        theClut->m_tex0Bits = ((unsigned long long)psm << 51) | 0x8000000001300000ULL;
        theClut->m_tex2Bits = (unsigned long long)psm << 51;
        theClut->m_unk10 = 2;
        theClut->m_isVramResident = 0;
        result = 0;
    }
    return result;
}

// Sets up the palette of a picture that the game makes itself.
int i3dClutInitFromDesc(I3dClut *theClut, const I3dClutDesc *theDesc)
{
    i3dClutReleaseResource(theClut);
    theClut->m_unk28 = theDesc->m_unk00;
    theClut->m_resource.m_blockCount = 0;
    theClut->m_resource.m_owner = &theClut->m_resource;
    theClut->m_colorCount = 0;
    theClut->m_pixels = 0;
    theClut->m_format = 0;
    theClut->m_tex0Bits = ((unsigned long long)theDesc->m_clutFormat << 51) | 0x8000000001300000ULL;
    theClut->m_tex2Bits = (unsigned long long)theDesc->m_clutFormat << 51;
    theClut->m_unk10 = 2;
    theClut->m_isVramResident = 1;
    return 0;
}

int i3dClutReleaseResource(I3dClut *theClut)
{
    return i3dTextureResourceEvictResource(&theClut->m_resource);
}

unsigned long long *i3dPicturePackUpload(const struct I3dPicture *thePicture, unsigned long long *thePacket,
                                  int theDestination)
{
    unsigned int level;

    for (level = 0; level < thePicture->m_levelCount; ++level) {
        const I3dPictureLevel *image = &thePicture->m_levels[level];

        thePacket = i3dPackImageTransfer(thePacket, ((unsigned long long)theDestination << 32) + image->m_bitbltbuf,
                                  0, image->m_trxreg, image->m_pixels, image->m_qwordCount);
    }
    return thePacket;
}

void *i3dClutPackUpload(I3dClut *theClut, void *thePacket, int theSize)
{
    return i3dPackClutTransfer((unsigned long long *)thePacket, theSize, theClut->m_colorCount,
                         theClut->m_format, theClut->m_pixels);
}

unsigned long long *i3dTextureResourcePackCopy(const I3dTextureResource *theResource, unsigned long long *thePacket,
                                  unsigned int theSource, unsigned int theDestination)
{
    register unsigned int count PS2_REG("$15") = theResource->m_blockCount;

    return i3dPackVramCopy(thePacket, theSource, theDestination, count);
}

void *i3dClutPackUploadAligned(I3dClut *theClut, void *thePacket, int theUnused, int theSize)
{
    return i3dClutPackUpload(theClut, thePacket, theSize);
}

void i3dPictureSetTexAlpha(void *thePicture, int theTcc)
{
    struct I3dPicture *picture = (struct I3dPicture *)thePicture;
    register unsigned long long tcc PS2_REG("$5") = (unsigned long long)theTcc << 34;

    picture->m_tex0 = (picture->m_tex0 & ~(1ULL << 34)) | tcc;
}

void i3dPictureSetTexFunc(void *thePicture, int theTfx)
{
    struct I3dPicture *picture = (struct I3dPicture *)thePicture;
    register unsigned long long tfx PS2_REG("$5") = (unsigned long long)theTfx << 35;

    picture->m_tex0 = (picture->m_tex0 & ~(3ULL << 35)) | tfx;
}

void i3dPictureSetMagFilter(struct I3dPicture *thePicture, unsigned long long theMagFilter)
{
    thePicture->m_tex1 = (thePicture->m_tex1 & ~(1ULL << 5)) | (theMagFilter << 5);
}

void i3dPictureSetMinFilter(struct I3dPicture *thePicture, unsigned long long theMinFilter)
{
    thePicture->m_tex1 = (thePicture->m_tex1 & ~(7ULL << 6)) | (theMinFilter << 6);
}

void i3dPictureSetLodShift(struct I3dPicture *thePicture, unsigned long long theLodShift)
{
    thePicture->m_tex1 = (thePicture->m_tex1 & ~(3ULL << 19)) | (theLodShift << 19);
}

void i3dPictureSetLodBias(struct I3dPicture *thePicture, unsigned long long theLodBias)
{
    thePicture->m_tex1 = (thePicture->m_tex1 & ~(0xFFFULL << 32)) | (theLodBias << 32);
}

int i3dPictureZeroFields(struct I3dPicture *thePicture)
{
    __builtin_memset(thePicture, 0, sizeof(*thePicture));
    i3dTextureResourceZeroFields(&thePicture->m_resource);
    thePicture->m_unk10 = 0;
    thePicture->m_isVramResident = 0;
    return 0;
}

int i3dPictureFreeResource(struct I3dPicture *thePicture)
{
    i3dPictureReleaseResource(thePicture);
    return 0;
}

int i3dClutZeroFields(I3dClut *theClut)
{
    __builtin_memset(theClut, 0, sizeof(*theClut));
    i3dTextureResourceZeroFields(&theClut->m_resource);
    theClut->m_unk10 = 0;
    theClut->m_isVramResident = 0;
    return 0;
}

int i3dClutFreeResource(I3dClut *theClut)
{
    i3dClutReleaseResource(theClut);
    return 0;
}

void i3dSwizzleByteBlocks(const unsigned char theSource[4][64], unsigned char theDestination[4][64])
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

void i3dSwizzleNibblePage(const unsigned char *theSource, unsigned int *theDestination)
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
                unsigned int pixel = i3dReadNibble(theSource, sourceIndex++);

                i3dWriteNibble((unsigned char *)scratch, rowIndex + column++, pixel);
            } while (column < 32);
            ++row;
        } while (row < 16);

        i3dSwizzleNibbleRows((const unsigned char (*)[64])scratch, (unsigned char (*)[64])(scratch + 64));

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

void i3dFogStateZeroFog(I3dFogState *theFog)
{
    i3dZeroVectorQuad(theFog->m_fogParams);
    theFog->m_unk18 = 0.0f;
    theFog->m_unk1C = 0.0f;
    theFog->m_fogColor = 0.0f;
    theFog->m_fogColorHigh = 0.0f;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302388);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dBuildFogState);

// NON_MATCHING: 28/94 differ, 10 edits
// The last four VIF words are stored by the SDK's inline assembly, which takes
// each from a register (with it, 2 edits); in C the zeros go into the stores.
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
        {
            // The game has the second word in a register of its own.
            register unsigned int mode PS2_REG("$12") = 0x0C008000;
            int code = (((unsigned int)p - (unsigned int)direct - 4) >> 4) << 16;

            code |= 0x60000000;
            code |= mode;
            *direct = code;
        }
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

int i3rRootRebuildPackets(I3rRoot *theRoot)
{
    I3rItem *rootItem = &theRoot->m_item;
    I3rItemData *packetData = i3rItemGetRootPacketSlotData(rootItem);
    I3rItemData *list = &rootItem->m_data[2];
    I3rQuadwordList *packetList = (I3rQuadwordList *)(__SIZE_TYPE__)packetData->m_unk0;
    u_long128 *packet = packetList->m_entries;
    unsigned int count = I3D_U24(list->m_typeAndCount);

    if (count != 0) {
        I3rItemEntry *item = list->m_entries;
        I3rItemEntry *end = item + count;

        do {
            if (i3rItemHasInitPrimaryGroups((I3rItem *)item)) {
                I3rItemData *groups = (I3rItemData *)i3rItemGetInitPrimaryGroups((I3rItem *)item)->m_entries;
                I3rItemEntry *group = groups->m_entries;
                I3rItemEntry *groupEnd = group + I3D_U24(groups->m_typeAndCount);

                do {
                    I3rItemData *entries = (I3rItemData *)(__SIZE_TYPE__)group->m_unk8;
                    I3rItemEntry *entry = entries->m_entries;
                    I3rItemEntry *entryEnd = entry + I3D_U24(entries->m_typeAndCount);

                    do {
                        packet = i3rItemEntryBuildItemPackets(entry, packet);
                    } while (++entry != entryEnd);
                } while (++group != groupEnd);
            }

            if (i3rItemHasInitSecondaryGroups((I3rItem *)item)) {
                I3rItemData *groups = (I3rItemData *)i3rItemGetInitSecondaryGroups((I3rItem *)item)->m_entries;
                ++groups;
                I3rItemEntry *group = groups->m_entries;
                I3rItemEntry *groupEnd = group + I3D_U24(groups->m_typeAndCount);

                do {
                    I3rItemData *entries = (I3rItemData *)(__SIZE_TYPE__)group->m_unk8;
                    I3rItemEntry *entry = entries->m_entries;
                    I3rItemEntry *entryEnd = entry + I3D_U24(entries->m_typeAndCount);

                    do {
                        packet = i3rItemEntryBuildItemPackets(entry, packet);
                    } while (++entry != entryEnd);
                } while (++group != groupEnd);
            }
        } while (++item != end);
    }
    return 0;
}

int i3rRootClearPackets(I3rRoot *theRoot)
{
    I3rItemData *itemData = i3rItemGetRootPacketSlotData(&theRoot->m_item);
    I3rQuadwordList *list = (I3rQuadwordList *)(__SIZE_TYPE__)itemData->m_unk0;
    u_long128 *entries = list->m_entries;
#ifdef TARGET_PS2
    const u_long128 zero = 0;
#else
    const u_long128 zero = {{0, 0, 0, 0}};
#endif
    unsigned int index;

    for (index = 0; index < list->m_count; ++index) {
        entries[index] = zero;
    }
    return 0;
}

// Gives every item of a model the index of its texture in theTex, by name; -1
// if it has no texture or the list does not have it.
int i3rRootAssignTextures(I3rRoot *theRoot, const struct tag_I3dTexInfo_s *theTex, int theNum)
{
    const I3rItemData *rootData = &theRoot->m_itemData;
    unsigned int groupCount = I3D_U24(((const I3rItemData *)rootData->m_entries)->m_typeAndCount);
    unsigned int textureCount = theNum;
    unsigned int groupIndex;

    for (groupIndex = 0; groupIndex < groupCount; ++groupIndex) {
        const I3rItemEntry *group =
            &((const I3rItemData *)rootData->m_entries)->m_entries[groupIndex];
        unsigned int entryCount =
            I3D_U24(((const I3rItemData *)(__SIZE_TYPE__)group->m_unk8)->m_typeAndCount);
        unsigned int entryIndex;

        for (entryIndex = 0; entryIndex < entryCount; ++entryIndex) {
            const I3rItemEntry *entry =
                &((const I3rItemData *)(__SIZE_TYPE__)group->m_unk8)->m_entries[entryIndex];
            I3rRenderItemEntryData *data = entry->m_renderData;
            const char *name = data->m_textureName;
            unsigned int assigned = -1;

            if (*(const unsigned char *)name != 0) {
                unsigned int textureIndex;

                for (textureIndex = 0; textureIndex < textureCount; ++textureIndex) {
                    if (theTex[textureIndex].pszTexName != 0 &&
                        __builtin_strcmp(name, theTex[textureIndex].pszTexName) == 0) {
                        assigned = textureIndex;
                        break;
                    }
                }
            }
            data->m_texIndex = assigned;
        }
    }
    return 0;
}

int i3rRootCopyLocalMatrices(const I3rRoot *theRoot, I3dMatrix *theOut)
{
    const I3rItemData *lists = theRoot->m_itemLists;
    unsigned int index = 0;
    const I3rRootInfo *info = theRoot->m_rootHeader;
    unsigned int count = I3D_U24(lists[3].m_typeAndCount);
    const I3dMatrix *matrices = (const I3dMatrix *)info->m_localMatrices;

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

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3rRootComposeModelMatrices);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_0030241C);

int i3rRootGetClipSphere(I3rRoot *theRoot, I3dVector theCenter, float *theRadius)
{
    const I3rRootInfo *info = theRoot->m_rootHeader;
    I3rClipSphere *center = (I3rClipSphere *)theCenter;

    *theRadius = info->m_clipSphere.m_vector[3];
    center->m_quadword = info->m_clipSphere.m_quadword;
    center->m_vector[3] = 1.0f;
    return 0;
}

int i3rRootAdvanceAnimationAt(I3rRoot *theRoot, int theIndex, float theAmount)
{
    const I3rItemData *list = theRoot->m_itemLists;
    register I3rAnimationEntry *entry PS2_REG("$15");
    register float *value PS2_REG("$15");

    entry = (I3rAnimationEntry *)list->m_entries + theIndex;
    value = entry->m_state;
    if (value != 0) {
        *value += theAmount;
    }
    return 0;
}

// Adds an amount to every value that the model's animation drives.
int i3rRootAdvanceAnimations(I3rRoot *theRoot, float theAmount)
{
    const I3rItem *item = &theRoot->m_item;
    unsigned int count = I3D_U24(item->m_data->m_typeAndCount);
    unsigned int index = 0;

    while (index < count) {
        const I3rAnimationEntry *entry = (const I3rAnimationEntry *)item->m_data->m_entries + index;
        float *value;

        ++index;
        value = entry->m_state;
        if (value != 0) {
            *value += theAmount;
        }
    }
    return 0;
}

int i3rRootTickAnimationStates(I3rRoot *theRoot)
{
    const I3rItem *item;
    register I3rItemData *list PS2_REG("$14");
    int count;
    register int index PS2_REG("$11");

    item = &theRoot->m_item;
    list = item->m_data;
    count = I3D_U24(list->m_typeAndCount);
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
            animation = (I3rAnimationState *)entry->m_state;
            ++index;
            active = animation->m_isActive;
            if (active != 0) {
                ++animation->m_tickCount;
            }
        } while (index < count);
    }
    return 0;
}

// Puts a map of the caller's in place of every map with the same number that the
// textures under theRoot use, and marks the animations of those textures as active.
int i3rRootBindStqMapEntity(I3rRoot *theRoot, I3rStqMapEntity *theEntity)
{
    I3rItemData *root = &theRoot->m_itemData;
    unsigned int id = theEntity->m_mapId;
    // The list of groups is read again for each group.
    int groupCount = I3D_U24(((I3rItemData *)*(I3rItemEntry *volatile *)&root->m_entries)->m_typeAndCount);
    int i;

    for (i = 0; i < groupCount; ++i) {
        I3rItemEntry *group = &((I3rItemData *)root->m_entries)->m_entries[i];
        int itemCount = I3D_U24(group->m_itemData->m_typeAndCount);
        int j;

        for (j = 0; j < itemCount; ++j) {
            I3rItemEntry *item = &group->m_itemData->m_entries[j];
            int mapCount = I3D_U24(item->m_itemData[3].m_typeAndCount);
            int k;

            for (k = 0; k < mapCount; ++k) {
                I3rItemEntry *entry = &item->m_itemData[3].m_entries[k];

                if (((I3rStqMapEntity *)(__SIZE_TYPE__)entry->m_unk0)->m_mapId == id) {
                    entry->m_unk0 = (int)(__SIZE_TYPE__)theEntity;
                    ((I3rAnimationState *)(__SIZE_TYPE__)group->m_unk0)->m_isActive = 1;
                }
            }
        }
    }
    return 0;
}

// The data of the item that the second list of a texture holds, or 0 when there is none.
void *i3rItemGetTextureRect(I3rItem *theTexture)
{
    void *result;

    if (!i3rItemHasTextureChildItem(theTexture)) {
        result = 0;
    } else {
        I3rItem *item = (I3rItem *)i3rItemGetTextureChildItem(theTexture);

        if (!i3rItemHasTexRectSlot(item)) {
            result = 0;
        } else {
            result = (void *)(__SIZE_TYPE__)i3rItemGetTexRectSlot(item)->m_unk0;
        }
    }
    return result;
}

void *i3rItemGetTextureDataOne(I3rItem *theTexture)
{
    I3rItem *item;

    if (!i3rItemHasTextureChildItem(theTexture)) {
        return 0;
    }
    item = (I3rItem *)i3rItemGetTextureChildItem(theTexture);
    if (!i3rItemHasTexImageSlot(item)) {
        return 0;
    }
    return (void *)(__SIZE_TYPE__)i3rItemGetTexImageSlot(item)->m_unk0;
}

void *i3rItemGetTextureDataTwo(I3rItem *theTexture)
{
    I3rItem *item;

    if (!i3rItemHasTextureChildItem(theTexture)) {
        return 0;
    }
    item = (I3rItem *)i3rItemGetTextureChildItem(theTexture);
    if (!i3rItemHasTexExtraSlot(item)) {
        return 0;
    }
    return (void *)(__SIZE_TYPE__)i3rItemGetTexExtraSlot(item)->m_unk0;
}

int i3rItemSetTextureRect(I3rItem *theTexture, float *theRect)
{
    I3rItem *item;

    if (!i3rItemHasTextureChildItem(theTexture)) {
        return 1;
    }
    item = (I3rItem *)i3rItemGetTextureChildItem(theTexture);
    if (!i3rItemHasTexRectSlot(item)) {
        return 1;
    }
    i3rItemGetTexRectSlot(item)->m_unk0 = (unsigned long)theRect;
    return 0;
}

int i3rItemSetTextureDataOne(I3rItem *theTexture, void *theData)
{
    I3rItem *item;

    if (!i3rItemHasTextureChildItem(theTexture)) {
        return 1;
    }
    item = (I3rItem *)i3rItemGetTextureChildItem(theTexture);
    if (!i3rItemHasTexImageSlot(item)) {
        return 1;
    }
    i3rItemGetTexImageSlot(item)->m_unk0 = (__SIZE_TYPE__)theData;
    return 0;
}

int i3rItemSetTextureDataTwo(I3rItem *theTexture, void *theData)
{
    I3rItem *item;

    if (!i3rItemHasTextureChildItem(theTexture)) {
        return 1;
    }
    item = (I3rItem *)i3rItemGetTextureChildItem(theTexture);
    if (!i3rItemHasTexExtraSlot(item)) {
        return 1;
    }
    i3rItemGetTexExtraSlot(item)->m_unk0 = (__SIZE_TYPE__)theData;
    return 0;
}

void i3dRenderDataClearLights(I3dRenderData *theData)
{
    i3dZeroVectorQuad((float *)&theData->m_ambientColor);
    theData->m_directLightCount = 0;
    theData->m_directLights = 0;
    theData->m_pointLightCount = 0;
    theData->m_pointLights = 0;
    theData->m_spotLightCount = 0;
    theData->m_spotLights = 0;
    theData->m_hemiLightCount = 0;
    theData->m_hemiLights = 0;
    theData->m_distLightCount = 0;
    theData->m_distLights = 0;
}

int i3dRenderDataSetDirectLights(I3dRenderData *theData, unsigned int theCount, const I3dVector (*theSource)[2])
{
    theData->m_directLightCount = theCount;
    if (theCount != 0) {
        I3dVector (*buffer)[2] = (I3dVector (*)[2])i3dDrawAllocTailQuadwords(theData->m_draw, theCount * 2);
        unsigned int index;

        for (index = 0; index < theCount; ++index) {
            I3dVector *target = buffer[index];
            const I3dVector *source = theSource[index];

            i3dVuNormalizeVector(target[0], source[0]);
            *(u_long128 *)target[1] = *(const u_long128 *)source[1];
        }
        theData->m_directLights = buffer;
    } else {
        theData->m_directLights = 0;
    }
    return 0;
}

int i3dRenderDataSetHemiLights(I3dRenderData *theData, unsigned int theCount, const I3dVector (*theSource)[3])
{
    theData->m_hemiLightCount = theCount;
    if (theCount != 0) {
        I3dVector (*buffer)[3] = (I3dVector (*)[3])i3dDrawAllocTailQuadwords(theData->m_draw, theCount * 3);
        unsigned int index;

        for (index = 0; index < theCount; ++index) {
            I3dVector *target = buffer[index];
            const I3dVector *source = theSource[index];

            i3dVuNormalizeVector(target[0], source[0]);
            *(u_long128 *)target[1] = *(const u_long128 *)source[1];
            *(u_long128 *)target[2] = *(const u_long128 *)source[2];
        }
        theData->m_hemiLights = buffer;
    } else {
        theData->m_hemiLights = 0;
    }
    return 0;
}

int i3dRenderDataSetDistLights(I3dRenderData *theData, unsigned int theCount, const void *theSource)
{
    theData->m_distLightCount = theCount;
    if (theCount != 0) {
        void *buffer = i3dDrawAllocTailQuadwords(theData->m_draw, theCount * 3);
        __builtin_memcpy(buffer, theSource, theCount * (3 * sizeof(u_long128)));
        theData->m_distLights = buffer;
    } else {
        theData->m_distLights = 0;
    }
    return 0;
}

int i3dRenderDataSetPointLights(I3dRenderData *theData, unsigned int theCount, const void *theSource)
{
    theData->m_pointLightCount = theCount;
    if (theCount != 0) {
        void *buffer = i3dDrawAllocTailQuadwords(theData->m_draw, theCount * 2);
        __builtin_memcpy(buffer, theSource, theCount * 2 * sizeof(u_long128));
        theData->m_pointLights = buffer;
    } else {
        theData->m_pointLights = 0;
    }
    return 0;
}

// Splat's D_003024B0 starts with i3rRootGetClipSphere's literal and its
// alignment padding; the rest is this read-only table.
extern const unsigned int D_003024B0_table[36] ALIGNED(8) = {
    0x20, 0x130, 0x130, 0x1E, 0x38, 0x38, 0x6, 0x18,
    0x8, 0x20, 0x20, 0x20, 0x20, 0x40, 0x40, 0x40,
    0x40, 0x20, 0x4D0, 0x3B0, 0x80, 0xA0, 0x8, 0x44,
    0x18, 0x20, 0x12168, 0x12168, 0x10, 0x18, 0x60, 0x400,
    0x400, 0x18, 0x20, 0x38,
};

// Copies a draw's spot lights, with what VU1 needs of their cones: the angles
// are kept between 0.001 and just under a quarter turn, and the inner one
// under 95% of the outer one.
int i3dRenderDataSetSpotLights(I3dRenderData *theData, unsigned int theCount, const void *theSource)
{
    const I3dSpotLightSource *source = (const I3dSpotLightSource *)theSource;

    theData->m_spotLightCount = theCount;
    if (theCount != 0) {
        I3dSpotLight *lights =
            (I3dSpotLight *)i3dDrawAllocTailQuadwords(theData->m_draw, theData->m_spotLightCount * 4);
        unsigned int i;

        for (i = 0; i < theCount; ++i) {
            const I3dSpotLightSource *in = &source[i];
            I3dSpotLight *out = &lights[i];
            float outerAngle;
            float innerAngle;
            float innerCos;
            float outerCos;

            out->m_position = in->m_position;
            i3dVuNormalizeVector(out->m_direction, in->m_direction);
            out->m_color = in->m_color;
            outerAngle = in->m_outerAngle;
            innerAngle = in->m_innerAngle;
            if (outerAngle > 1.569796324f) {
                outerAngle = 1.569796324f;
            }
            if (outerAngle < 0.001f) {
                outerAngle = 0.001f;
            }
            if (innerAngle > 1.569796324f) {
                innerAngle = 1.569796324f;
            }
            if (innerAngle < 0.001f) {
                innerAngle = 0.001f;
            }
            if (innerAngle > outerAngle * 0.95f) {
                innerAngle = outerAngle * 0.95f;
            }
            innerCos = __builtin_cosf(innerAngle);
            outerCos = __builtin_cosf(outerAngle);
            out->m_outerCos = outerCos;
            out->m_invAngleDiff = 1.0f / (innerCos - outerCos);
            out->m_outerCosSq = outerCos * outerCos;
            out->m_invOuterSin = 1.0f / __builtin_sinf(outerAngle);
        }
        theData->m_spotLights = lights;
    } else {
        theData->m_spotLights = 0;
    }
    return 0;
}

int i3dCopyQuadword(void *theOut, const void *theIn)
{
    *(u_long128 *)theOut = *(const u_long128 *)theIn;
    return 0;
}

// Clears what a draw call keeps of its data.
void i3dRenderDataInitZero(I3dRenderData *theData)
{
    volatile I3dRenderData *data = theData;

#ifdef TARGET_PS2
    data->m_ambientColor = i3dZeroQuadword;
#else
    theData->m_ambientColor = u_long128();
#endif
    data->m_draw = 0;
    data->m_directLightCount = 0;
    data->m_directLights = 0;
    data->m_pointLightCount = 0;
    data->m_pointLights = 0;
    data->m_spotLightCount = 0;
    data->m_spotLights = 0;
    data->m_hemiLightCount = 0;
    data->m_hemiLights = 0;
    data->m_distLightCount = 0;
    data->m_distLights = 0;
}

I3dRenderData *i3dDrawCreateLightState(I3dDraw *theDraw, const I3dRenderData *theLights)
{
    I3dRenderData *data = (I3dRenderData *)i3dDrawAllocTailQuadwords(theDraw, 4);

    i3dRenderDataInitZero(data);
    data->m_draw = theDraw;
    i3dCopyQuadword(data, theLights);
    if (theLights->m_directLights != 0) {
        i3dRenderDataSetDirectLights(data, theLights->m_directLightCount, (const I3dVector (*)[2])theLights->m_directLights);
    }
    if (theLights->m_pointLights != 0) {
        i3dRenderDataSetPointLights(data, theLights->m_pointLightCount, theLights->m_pointLights);
    }
    if (theLights->m_spotLights != 0) {
        i3dRenderDataSetSpotLights(data, theLights->m_spotLightCount, theLights->m_spotLights);
    }
    if (theLights->m_hemiLights != 0) {
        i3dRenderDataSetHemiLights(data, theLights->m_hemiLightCount, (const I3dVector (*)[3])theLights->m_hemiLights);
    }
    if (theLights->m_distLights != 0) {
        i3dRenderDataSetDistLights(data, theLights->m_distLightCount, theLights->m_distLights);
    }
    return data;
}

void i3dRenderNodeLinkAfter(I3dRenderNode *theNode, I3dRenderNode *theAnchor)
{
    I3dRenderNode *next = theAnchor->m_next;

    next->m_prev = theNode;
    theNode->m_next = next;
    theNode->m_prev = theAnchor;
    theAnchor->m_next = theNode;
}

void i3dRenderNodeMoveAfter(I3dRenderNode *theNode, I3dRenderNode *theAnchor)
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

unsigned long long *i3dRenderNodeGetPacketSlot(I3dRenderNode *theNode, unsigned int theIndex)
{
    unsigned long long **slots;

    ++theNode->m_texUseCounts[theIndex];
    __builtin_memcpy(&slots, &theNode->m_texPackets, sizeof(slots));
    return slots[theIndex];
}

int i3dRenderNodeInitUsedSlots(I3dRenderNode *theNode)
{
    register unsigned int i PS2_REG("$16") = 0;
    register I3dRenderNode *node PS2_REG("$17") = theNode;
    register unsigned int count PS2_REG("$18") = theNode->m_texCount;

    for (; i < count; ++i) {
        if (node->m_texUseCounts[i] != 0) {
            i3dWriteTexFlushPacket(node->m_texPackets[i]);
        }
    }
    return 0;
}

void i3dRenderNodeParamsClearNodeParams(I3dRenderNodeParams *theParams)
{
    theParams->m_depth = 0.0f;
    theParams->m_texIndices = 0;
    theParams->m_texCount = 0;
    theParams->m_sortMode = 0;
    theParams->m_sortOrder = 0;
    theParams->m_unk14 = 0;
}

// Makes the node of theKey: a copy of its parameters, and a packet of six
// quadwords for each key.
int i3dRenderNodeInitNode(I3dRenderNode *theNode, I3dRenderStage *theStage,
                  const I3dRenderNodeParams *theParams, unsigned int theKey)
{
    I3dDraw *draw = theStage->m_draw;
    unsigned int i;
    unsigned int *keys;

    theNode->m_hash = theKey;
    theNode->m_next = theNode;
    theNode->m_prev = theNode;
    theNode->m_packetState = i3dDrawCreatePacketState(draw, theParams->m_sortMode, theParams->m_sortOrder, theParams->m_unk14);
    theNode->m_unk18 = theStage;
    theNode->m_texPackets = 0;
    theNode->m_nextPending = 0;
    theNode->m_texIndices = 0;
    {
        unsigned int count = theParams->m_texCount;
        float depth = theParams->m_depth;
        unsigned int unk0C;
        unsigned int unk10;
        unsigned int unk14;

        theNode->m_texCount = count;
        unk0C = theParams->m_sortMode;
        unk10 = theParams->m_sortOrder;
        unk14 = theParams->m_unk14;
        theNode->m_depth = depth;
        theNode->m_sortMode = unk0C;
        theNode->m_sortOrder = unk10;
        theNode->m_unk34 = unk14;
    }
    if (theParams->m_texCount != 0) {
        keys = (unsigned int *)i3dDrawAllocTailQuadwords(draw, (theParams->m_texCount * 4 + 15) >> 4);
        theNode->m_texPackets = (unsigned long long **)i3dDrawAllocTailQuadwords(draw, (theParams->m_texCount * 4 + 15) >> 4);
        theNode->m_texUseCounts = (unsigned int *)i3dDrawAllocTailQuadwords(draw, (theParams->m_texCount * 4 + 15) >> 4);
        theNode->m_texIndices = keys;
        for (i = 0; i < theParams->m_texCount; ++i) {
            unsigned long long *packet;

            keys[i] = theParams->m_texIndices[i];
            packet = (unsigned long long *)i3dDrawAllocTailQuadwords(draw, 6);
            theNode->m_texPackets[i] = packet;
            theNode->m_texUseCounts[i] = 0;
        }
    }
    return 0;
}

unsigned long long *i3dPackDmaVifTag(unsigned long long *thePacket, unsigned short theCount,
                                  unsigned int theTag, unsigned int theAddress,
                                  unsigned int theVif0, unsigned int theVif1)
{
    thePacket[0] = ((unsigned long long)theAddress << 32) | (theTag << 24) | theCount;
    thePacket[1] = ((unsigned long long)theVif1 << 32) | theVif0;
    return thePacket + 2;
}

unsigned long long *i3dPackDmaDirectGif(unsigned long long *thePacket, unsigned short theCount,
                                  unsigned char theTag, const unsigned long long *theNextPacket)
{
    return i3dPackDmaVifTag(thePacket, theCount, theTag,
                         (unsigned int)(__SIZE_TYPE__)theNextPacket, 0x11000000, theCount | 0x50000000);
}

unsigned long long *i3dPackDmaRefGif(unsigned long long *thePacket, const unsigned long long *theNextPacket)
{
    return i3dPackDmaDirectGif(thePacket, 6, 0x30, theNextPacket);
}

unsigned long long *i3dPackRenderNodeSlot(unsigned long long *thePacket, I3dRenderNode *theNode,
                                  unsigned int theIndex)
{
    return i3dPackDmaRefGif(thePacket, i3dRenderNodeGetPacketSlot(theNode, theIndex));
}

// One GS register, with its value.
unsigned long long *i3dPackGsRegWrite(unsigned long long *thePacket, unsigned long long theRegister,
                                  unsigned long long theValue)
{
    thePacket[2] = 0x1000000000008001ULL;
    thePacket[3] = 0xE;
    thePacket[4] = theValue;
    thePacket[5] = theRegister;
    thePacket = i3dPackDmaDirectGif(thePacket, 2, 0x10, 0);
    return thePacket + 4;
}

// The DMA tag that calls the stage's view, when it has one.
unsigned long long *i3dPackViewDmaCall(unsigned long long *thePacket, const I3dRenderStage *theStage)
{
    const I3dViewState *view = theStage->m_viewState;
    I3dGsWord *packet = (I3dGsWord *)thePacket;

    if (view != 0) {
        packet[0].m_value = ((unsigned long long)view->m_dmaPacket << 32) | 0x50000000ULL;
        packet[1].m_value = 0;
        return thePacket + 2;
    }
    return thePacket;
}

unsigned long long *i3dPackFogDmaCall(unsigned long long *thePacket, const I3dRenderStage *theStage)
{
    const I3dFogState *fog = theStage->m_fogState;
    unsigned long long *next = thePacket + 2;

    if (fog != 0) {
        I3dGsWord *words = (I3dGsWord *)thePacket;
        unsigned long long address = (unsigned long long)fog->m_packet << 32;

        words[1].m_value = 0;
        words[0].m_value = address | 0x50000000ULL;
    } else {
        next = thePacket;
    }
    return next;
}

// Splat's D_00302554 starts with i3dRenderDataSetSpotLights's literal and its
// alignment padding; the rest is this read-only table.
extern const unsigned int D_00302554_table[86] ALIGNED(8) = {
    0x20, 0x130, 0x130, 0x1E, 0x38, 0x38, 0x6, 0x18,
    0x8, 0x20, 0x20, 0x20, 0x20, 0x40, 0x40, 0x40,
    0x40, 0x20, 0x4D0, 0x3B0, 0x80, 0xA0, 0x8, 0x44,
    0x18, 0x20, 0x12168, 0x12168, 0x10, 0x18, 0x60, 0x400,
    0x400, 0x18, 0x20, 0x38, 0x20, 0x130, 0x130, 0x1E,
    0x38, 0x38, 0x6, 0x18, 0x8, 0x20, 0x20, 0x20,
    0x20, 0x40, 0x40, 0x40, 0x40, 0x20, 0x4D0, 0x3B0,
    0x80, 0xA0, 0x8, 0x44, 0x18, 0x20, 0x12168, 0x12168,
    0x10, 0x18, 0x60, 0x400, 0x400, 0x18, 0x20, 0x38,
    0x0, 0x0, 0x40, 0x0, 0x50, 0x0, 0x150, 0x0,
    0x48, 0x0, 0x58, 0x0, 0x158, 0x0,
};

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003026B0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003026C0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003026D0);

unsigned long long *i3dPackAlphaBlendMode(unsigned long long *thePacket, unsigned int theMode)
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
        return i3dPackGsRegWrite(thePacket, 0x42, value);
    }
    return thePacket;
}

unsigned long long *i3dPackShadowPassState(unsigned long long *thePacket)
{
    unsigned long long *next = i3dPackAlphaBlendMode(thePacket, 0x10);

    return i3dPackGsRegWrite(next, 0x47, 0x5000DULL);
}

unsigned long long *i3dPackDummySpriteFlush(unsigned long long *thePacket)
{
    unsigned long long *packet;
    register unsigned long long tag PS2_REG("$15");
    register unsigned long long registers PS2_REG("$15");
    register unsigned long long primitive PS2_REG("$15");
    register unsigned long long vertex PS2_REG("$15");

    packet = i3dPackGsRegWrite(thePacket, 0x47, 0x32001ULL);
    packet = i3dPackDmaDirectGif(packet, 3, 0x10, 0);
    tag = 0x4400000000008001ULL;
    packet[3] = 0;
    packet[0] = tag;
    registers = 0xF550;
    packet[1] = registers;
    primitive = 6;
    packet[2] = primitive;
    vertex = 0xFFFFFFFFULL;
    packet[4] = vertex;
    return i3dPackGsRegWrite(packet + 6, 0x47, 0x50000ULL);
}

void i3dVecToGsFixed(int theOut[4], const I3dVector theIn)
{
    I3dVector vertex ALIGNED(16);

    func_00237438(vertex, theIn, D_002DB340);
    i3dVuAddVector(vertex, vertex, D_002DB330);
    func_00237610(theOut, vertex);
}

void i3dVecScaleToInt(int theOut[4], const I3dVector theIn, const I3dVector theScale)
{
    I3dVector scaled ALIGNED(16);

    func_00237450(scaled, theIn, theScale);
    func_00237600(theOut, scaled);
}

unsigned long long *i3dPackSpriteFlatVec(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theColor)
{
    thePacket[2] = 0x3023400000008001ULL;
    thePacket[3] = 0x551;
    i3dVecScaleToInt((int *)&thePacket[4], theColor, D_003026C0);
    i3dVecToGsFixed((int *)&thePacket[6], theVertex0);
    i3dVecToGsFixed((int *)&thePacket[8], theVertex1);
    return i3dPackDmaDirectGif(thePacket, 4, 0x10, 0) + 8;
}

// A sprite with its texture, in one color.
unsigned long long *i3dPackSpriteUvVec(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theUv0,
                                  const I3dVector theUv1, const I3dVector theColor)
{
    thePacket[2] = 0x50AB400000008001ULL;
    thePacket[3] = 0x53531;
    i3dVecScaleToInt((int *)&thePacket[4], theColor, D_003026B0);
    func_00237610((int *)&thePacket[6], theUv0);
    i3dVecToGsFixed((int *)&thePacket[8], theVertex0);
    func_00237610((int *)&thePacket[10], theUv1);
    i3dVecToGsFixed((int *)&thePacket[12], theVertex1);
    return i3dPackDmaDirectGif(thePacket, 6, 0x10, 0) + 12;
}

// A triangle in one color.
unsigned long long *i3dPackTriFlatVec(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theVertex2,
                                  const I3dVector theColor)
{
    thePacket[2] = 0x4021C00000008001ULL;
    thePacket[3] = 0x5551;
    i3dVecScaleToInt((int *)&thePacket[4], theColor, D_003026C0);
    i3dVecToGsFixed((int *)&thePacket[6], theVertex0);
    i3dVecToGsFixed((int *)&thePacket[8], theVertex1);
    i3dVecToGsFixed((int *)&thePacket[10], theVertex2);
    return i3dPackDmaDirectGif(thePacket, 5, 0x10, 0) + 10;
}

// A triangle with its texture, in one color.
unsigned long long *i3dPackTriUvVec(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theVertex2,
                                  const I3dVector theUv0, const I3dVector theUv1,
                                  const I3dVector theUv2, const I3dVector theColor)
{
    thePacket[2] = 0x70A9C00000008001ULL;
    thePacket[3] = 0x5353531;
    i3dVecScaleToInt((int *)&thePacket[4], theColor, D_003026B0);
    func_00237610((int *)&thePacket[6], theUv0);
    i3dVecToGsFixed((int *)&thePacket[8], theVertex0);
    func_00237610((int *)&thePacket[10], theUv1);
    i3dVecToGsFixed((int *)&thePacket[12], theVertex1);
    func_00237610((int *)&thePacket[14], theUv2);
    i3dVecToGsFixed((int *)&thePacket[16], theVertex2);
    return i3dPackDmaDirectGif(thePacket, 8, 0x10, 0) + 16;
}

// A shaded triangle.
unsigned long long *i3dPackTriGouraudVec(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theVertex2,
                                  const I3dVector theColor0, const I3dVector theColor1,
                                  const I3dVector theColor2)
{
    thePacket[2] = 0x6025C00000008001ULL;
    thePacket[3] = 0x515151;
    i3dVecScaleToInt((int *)&thePacket[4], theColor0, D_003026C0);
    i3dVecToGsFixed((int *)&thePacket[6], theVertex0);
    i3dVecScaleToInt((int *)&thePacket[8], theColor1, D_003026C0);
    i3dVecToGsFixed((int *)&thePacket[10], theVertex1);
    i3dVecScaleToInt((int *)&thePacket[12], theColor2, D_003026C0);
    i3dVecToGsFixed((int *)&thePacket[14], theVertex2);
    return i3dPackDmaDirectGif(thePacket, 7, 0x10, 0) + 14;
}

// A shaded triangle with its texture.
unsigned long long *i3dPackTriGouraudUvVec(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theVertex2,
                                  const I3dVector theUv0, const I3dVector theUv1, const I3dVector theUv2,
                                  const I3dVector theColor0, const I3dVector theColor1, const I3dVector theColor2)
{
    thePacket[2] = 0x90ADC00000008001ULL;
    thePacket[3] = 0x513513513ULL;
    func_00237610((int *)&thePacket[4], theUv0);
    i3dVecScaleToInt((int *)&thePacket[6], theColor0, D_003026B0);
    i3dVecToGsFixed((int *)&thePacket[8], theVertex0);
    func_00237610((int *)&thePacket[10], theUv1);
    i3dVecScaleToInt((int *)&thePacket[12], theColor1, D_003026B0);
    i3dVecToGsFixed((int *)&thePacket[14], theVertex1);
    func_00237610((int *)&thePacket[16], theUv2);
    i3dVecScaleToInt((int *)&thePacket[18], theColor2, D_003026B0);
    i3dVecToGsFixed((int *)&thePacket[20], theVertex2);
    return i3dPackDmaDirectGif(thePacket, 10, 0x10, 0) + 20;
}

unsigned long long *i3dPackLineFlatVec(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theColor)
{
    thePacket[2] = 0x3020C00000008001ULL;
    thePacket[3] = 0x551;
    i3dVecScaleToInt((int *)&thePacket[4], theColor, D_003026C0);
    i3dVecToGsFixed((int *)&thePacket[6], theVertex0);
    i3dVecToGsFixed((int *)&thePacket[8], theVertex1);
    return i3dPackDmaDirectGif(thePacket, 4, 0x10, 0) + 8;
}

// A line with its texture, in one color.
unsigned long long *i3dPackLineUvVec(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theUv0,
                                  const I3dVector theUv1, const I3dVector theColor)
{
    thePacket[2] = 0x50A8C00000008001ULL;
    thePacket[3] = 0x53531;
    i3dVecScaleToInt((int *)&thePacket[4], theColor, D_003026B0);
    func_00237610((int *)&thePacket[6], theUv0);
    i3dVecToGsFixed((int *)&thePacket[8], theVertex0);
    func_00237610((int *)&thePacket[10], theUv1);
    i3dVecToGsFixed((int *)&thePacket[12], theVertex1);
    return i3dPackDmaDirectGif(thePacket, 6, 0x10, 0) + 12;
}

// A shaded line.
unsigned long long *i3dPackLineGouraudVec(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theColor0,
                                  const I3dVector theColor1)
{
    thePacket[2] = 0x4024C00000008001ULL;
    thePacket[3] = 0x5151;
    i3dVecScaleToInt((int *)&thePacket[4], theColor0, D_003026C0);
    i3dVecToGsFixed((int *)&thePacket[6], theVertex0);
    i3dVecScaleToInt((int *)&thePacket[8], theColor1, D_003026C0);
    i3dVecToGsFixed((int *)&thePacket[10], theVertex1);
    return i3dPackDmaDirectGif(thePacket, 5, 0x10, 0) + 10;
}

// A line with its texture, shaded.
unsigned long long *i3dPackLineGouraudUvVec(unsigned long long *thePacket, const I3dVector theVertex0,
                                  const I3dVector theVertex1, const I3dVector theUv0,
                                  const I3dVector theUv1, const I3dVector theColor0,
                                  const I3dVector theColor1)
{
    thePacket[2] = 0x60ACC00000008001ULL;
    thePacket[3] = 0x513513;
    func_00237610((int *)&thePacket[4], theUv0);
    i3dVecScaleToInt((int *)&thePacket[6], theColor0, D_003026B0);
    i3dVecToGsFixed((int *)&thePacket[8], theVertex0);
    func_00237610((int *)&thePacket[10], theUv1);
    i3dVecScaleToInt((int *)&thePacket[12], theColor1, D_003026B0);
    i3dVecToGsFixed((int *)&thePacket[14], theVertex1);
    return i3dPackDmaDirectGif(thePacket, 7, 0x10, 0) + 14;
}

unsigned long long *i3dPackPointFlatVec(unsigned long long *thePacket, const I3dVector theVertex,
                                  const I3dVector theColor)
{
    thePacket[2] = 0x2020400000008001ULL;
    thePacket[3] = 0x51;
    i3dVecScaleToInt((int *)&thePacket[4], theColor, D_003026C0);
    i3dVecToGsFixed((int *)&thePacket[6], theVertex);
    return i3dPackDmaDirectGif(thePacket, 3, 0x10, 0) + 6;
}

unsigned long long *i3dPackPointTexVec(unsigned long long *thePacket, const I3dVector theVertex,
                                  const I3dVector theTexture, const I3dVector theColor)
{
    thePacket[2] = 0x30A8400000008001ULL;
    thePacket[3] = 0x513;
    i3dCopyPointQuad((float *)&thePacket[4], theTexture);
    i3dVecScaleToInt((int *)&thePacket[6], theColor, D_003026B0);
    i3dVecToGsFixed((int *)&thePacket[8], theVertex);
    return i3dPackDmaDirectGif(thePacket, 4, 0x10, 0) + 8;
}

void i3dSetViewportOffset(const float *theVector)
{
    i3dCopyPointQuad(D_002DB330, theVector);
}

void i3dSetViewportScale(const float *theVector)
{
    i3dCopyPointQuad(D_002DB340, theVector);
}

// A sprite (a rectangle) in one color.
unsigned long long *i3dPackSpriteFlatRaw(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theColor)
{
    thePacket[2] = 0x4400000000008001ULL;
    thePacket[3] = 0x5510;
    thePacket[4] = 0x46;
    thePacket[5] = theColor;
    thePacket[6] = theVertex0;
    thePacket[7] = theVertex1;
    thePacket = i3dPackDmaDirectGif(thePacket, 3, 0x10, 0);
    return thePacket + 6;
}

// A sprite with its texture, in one color.
unsigned long long *i3dPackSpriteUvRaw(unsigned long long *thePacket, unsigned long long theVertex0,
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
    thePacket = i3dPackDmaDirectGif(thePacket, 4, 0x10, 0);
    return thePacket + 8;
}

unsigned long long *i3dPackSpriteStRaw(unsigned long long *thePacket, unsigned long long theVertex0,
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
    return i3dPackDmaDirectGif(thePacket, 4, 0x10, 0) + 8;
}

// A triangle in one color.
unsigned long long *i3dPackTriFlatRaw(unsigned long long *thePacket, unsigned long long theVertex0,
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
    thePacket = i3dPackDmaDirectGif(thePacket, 4, 0x10, 0);
    return thePacket + 8;
}

unsigned long long *i3dPackTriUvRaw(unsigned long long *thePacket, unsigned long long theVertex0,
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
    return i3dPackDmaDirectGif(thePacket, 5, 0x10, 0) + 10;
}

unsigned long long *i3dPackTriStRaw(unsigned long long *thePacket, unsigned long long theVertex0,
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
    return i3dPackDmaDirectGif(thePacket, 5, 0x10, 0) + 10;
}

unsigned long long *i3dPackTriGouraudRaw(unsigned long long *thePacket, unsigned long long theVertex0,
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
    return i3dPackDmaDirectGif(thePacket, 5, 0x10, 0) + 10;
}

// A shaded triangle with its texture in texels.
unsigned long long *i3dWriteTexUvTriPacket(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theVertex2,
                                  unsigned long long theColor0, unsigned long long theColor1,
                                  unsigned long long theColor2, unsigned long long theUv0,
                                  unsigned long long theUv1, unsigned long long theUv2)
{
    thePacket[2] = 0xA400000000008001ULL;
    thePacket[3] = 0x5135135130ULL;
    thePacket[4] = 0x15B;
    thePacket[5] = theColor0;
    thePacket[6] = theUv0;
    thePacket[7] = theVertex0;
    thePacket[8] = theColor1;
    thePacket[9] = theUv1;
    thePacket[10] = theVertex1;
    thePacket[11] = theColor2;
    thePacket[12] = theUv2;
    thePacket[13] = theVertex2;
    thePacket = i3dPackDmaDirectGif(thePacket, 6, 0x10, 0);
    return thePacket + 12;
}

// A shaded triangle with its texture in S, T, Q.
unsigned long long *i3dWriteTexStTriPacket(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theVertex2,
                                  unsigned long long theSt0, unsigned long long theSt1,
                                  unsigned long long theSt2, unsigned long long theColor0,
                                  unsigned long long theColor1, unsigned long long theColor2)
{
    thePacket[2] = 0xA400000000008001ULL;
    thePacket[3] = 0x5125125120ULL;
    thePacket[4] = 0x5B;
    thePacket[5] = theSt0;
    thePacket[6] = theColor0;
    thePacket[7] = theVertex0;
    thePacket[8] = theSt1;
    thePacket[9] = theColor1;
    thePacket[10] = theVertex1;
    thePacket[11] = theSt2;
    thePacket[12] = theColor2;
    thePacket[13] = theVertex2;
    thePacket = i3dPackDmaDirectGif(thePacket, 6, 0x10, 0);
    return thePacket + 12;
}

unsigned long long *i3dWriteFlatLinePacket(unsigned long long *thePacket, unsigned long long theVertex0,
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
    return i3dPackDmaDirectGif(packet, 3, 0x10, 0) + 6;
}

unsigned long long *i3dWriteTexUvLinePacket(unsigned long long *thePacket, unsigned long long theVertex0,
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
    return i3dPackDmaDirectGif(thePacket, 4, 0x10, 0) + 8;
}

unsigned long long *i3dWriteTexStLinePacket(unsigned long long *thePacket, unsigned long long theVertex0,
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
    return i3dPackDmaDirectGif(thePacket, 4, 0x10, 0) + 8;
}

unsigned long long *i3dWriteGouraudLinePacket(unsigned long long *thePacket, unsigned long long theVertex0,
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
    return i3dPackDmaDirectGif(packet, 4, 0x10, 0) + 8;
}

unsigned long long *i3dWriteGouraudUvLinePacket(unsigned long long *thePacket, unsigned long long theVertex0,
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
    return i3dPackDmaDirectGif(thePacket, 5, 0x10, 0) + 10;
}

unsigned long long *i3dWriteGouraudStLinePacket(unsigned long long *thePacket, unsigned long long theVertex0,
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
    return i3dPackDmaDirectGif(thePacket, 5, 0x10, 0) + 10;
}

unsigned long long *i3dWritePointPacket(unsigned long long *thePacket,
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
    return i3dPackDmaDirectGif(thePacket, 3, 0x10, 0) + 6;
}

unsigned long long *i3dWriteTexUvPointPacket(unsigned long long *thePacket, unsigned long long theVertex,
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
    return i3dPackDmaDirectGif(packet, 3, 0x10, 0) + 6;
}

unsigned long long *i3dWriteTexStPointPacket(unsigned long long *thePacket, unsigned long long theVertex,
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
    return i3dPackDmaDirectGif(packet, 3, 0x10, 0) + 6;
}

// The RGBAQ register: a byte per channel, and Q's bits in the high word.
unsigned long long i3dPackRgbaqWord(int theRed, int theGreen, int theBlue, int theAlpha, float theQ)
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

unsigned long long i3dPackFloatPairWord(float low, float high)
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

unsigned long long i3dPackUvWord(unsigned long long low, int high)
{
    register unsigned long long lowBits PS2_REG("$4") = low;
    register unsigned long long packed PS2_REG("$5") = (unsigned long long)high;

    packed <<= 16;
    packed = lowBits | packed;
    return packed;
}

// A vertex as the GS takes it (XYZ2): 16 bits of x, 16 of y, 32 of z.
unsigned long long i3dPackXyzWord(int theX, int theY, int theZ)
{
    register unsigned long long z PS2_REG("$6") = (unsigned long long)theZ << 32;
    unsigned long long x = theX;
    register unsigned long long xyz PS2_REG("$5") = (unsigned long long)theY;

    xyz = (x | (xyz << 16)) | z;
    return xyz;
}

// The game has eight zero bytes after i3dWriteTexStTriPacket's constant before the
// table at D_003028B0.
extern const unsigned int D_003028A8_pad[2] ALIGNED(8) = { 0, 0 };

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003028B0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302970);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003029F0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003029F8);

// NON_MATCHING: 330/403 differ. By hand in part: its two copy loops hold `pref`, and
// ee-gcc 3.2 drops __builtin_prefetch, so the original had inline assembly there.
#ifdef NON_MATCHING
extern void i3dCopyColorQuad(I3dVector theOut, const I3dVector theIn);
extern void i3dCopyMatrixQuads(I3dMatrix theOut, const I3dMatrix theIn);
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
    i3dCopyColorQuad((float *)(cursor + 3), (theTexCoords != 0) ? D_003026B0 : D_003026C0);

    w[0x5C / 4] = 0;
    w[0x50 / 4] = 0x190;
    w[0x54 / 4] = 0x3D6;
    w[0x58 / 4] = 0x3D2;
    ((float *)cursor)[0x4C / 4] = 1.0f;
    ((float *)cursor)[0x48 / 4] = 1.0f;
    ((float *)cursor)[0x44 / 4] = 1.0f;
    ((float *)cursor)[0x40 / 4] = 1.0f;
    i3dCopyMatrixQuads((I3dVector *)(cursor + 6), *theMatrix);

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
void i3dWriteStripModeHeader(unsigned long long thePacket[2], unsigned char theMode)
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

extern const unsigned short D_003026D0[];
extern const u_long128 D_00302970[2][4];

// A DMA tag that sends theCount quadwords of theAddress and goes on.
static inline unsigned long long refTag(const void *theAddress, unsigned short theCount)
{
    unsigned long long tag = ((unsigned long long)(unsigned int)(__SIZE_TYPE__)theAddress << 32) | 0x30000000ULL;

    return tag | theCount;
}

// A DMA tag that sends the theCount quadwords after it and jumps to theNext.
static inline unsigned long long nextTag(const void *theNext, unsigned short theCount)
{
    unsigned long long tag = ((unsigned long long)(unsigned int)(__SIZE_TYPE__)theNext << 32) | 0x20000000ULL;

    return tag | theCount;
}

// The two VIF codes after a tag: theFirst, and an unpack of theCount elements.
static inline unsigned long long unpackCodes(unsigned int theFirst, unsigned int theCount, unsigned int theCode)
{
    return ((unsigned long long)((theCount << 16) | theCode) << 32) | theFirst;
}

// Two VIF codes, in the order the VIF reads them.
static inline unsigned long long vifCodes(unsigned int theFirst, unsigned int theSecond)
{
    return ((unsigned long long)theSecond << 32) | theFirst;
}

// Writes the packet that draws a group of theCount vertices from a copy of
// their data inside the packet itself: the matrix, the positions, the colors
// (when theMode asks for them), the normals and the flags. What is null is
// left for the caller to fill. Each array has room for 20 vertices.
void *i3dBuildFlatStripPacket(void *thePacket, const I3dMatrix *theMatrix, int theCount, unsigned char theMode,
                    const u_long128 *theColors, const u_long128 *theNormals,
                    const u_long128 *thePositions, const unsigned char *theFlags)
{
    unsigned long long *packet = (unsigned long long *)thePacket;
    I3dVifQuadword *quadwords = (I3dVifQuadword *)packet;
    unsigned long long *colorTag;
    unsigned long long *normalTag;
    unsigned long long *flagTag;
    unsigned long long *setupTag;

    i3dWriteStripModeHeader(packet, theMode);
    packet[2] = 0x10000004ULL;
    packet[3] = (0x6C048006ULL << 32) | (unsigned int)theCount;
    {
        I3dVector *matrix = (I3dVector *)(packet + 4);

        if (theMatrix != 0) {
            i3dCopyMatrixRowsCopy(matrix, *theMatrix);
        }
    }

    colorTag = packet + 54;
    {
        unsigned short positionCount = theCount + 1;
        unsigned int positionCode = ((unsigned int)theCount << 16) | 0x6C0001DC;

        packet[12] = nextTag(colorTag, positionCount);
        packet[13] = (unsigned long long)positionCode << 32;
    }
    if (thePositions != 0) {
        const I3dVifQuadword *positions = (const I3dVifQuadword *)thePositions;
        int i = theCount - 1;

        do {
            quadwords[7 + i] = positions[i];
            --i;
        } while (i >= 0);
    }

    if (theMode != 0) {
        normalTag = packet + 96;
        {
            unsigned short colorCount = theCount;
            unsigned int colorCode = ((unsigned int)theCount << 16) | 0x6C008028;

            packet[54] = nextTag(normalTag, colorCount);
            colorTag[1] = vifCodes(0x14000001, colorCode);
        }
        if (theColors != 0) {
            const I3dVifQuadword *colors = (const I3dVifQuadword *)theColors;
            int i = theCount - 1;

            do {
                quadwords[28 + i] = colors[i];
                --i;
            } while (i >= 0);
        }
    } else {
        normalTag = packet + 96;
        packet[54] = ((unsigned long long)(unsigned int)(__SIZE_TYPE__)normalTag << 32) | 0x20000000ULL;
        colorTag[1] = 0x14000001ULL;
    }

    flagTag = packet + 138;
    {
        unsigned long long codes = unpackCodes(0, theCount, 0x6C00803C);

        packet[96] = nextTag(flagTag, theCount);
        normalTag[1] = codes;
    }
    if (theNormals != 0) {
        const I3dVifQuadword *normals = (const I3dVifQuadword *)theNormals;
        int i = theCount - 1;

        do {
            quadwords[49 + i] = normals[i];
            --i;
        } while (i >= 0);
    }

    // The flags: 16 bits for 8 vertices by default, or theFlags, a byte each.
    if (theFlags == 0) {
        unsigned int groups = (unsigned int)(theCount + 7) >> 3;

        packet[138] = refTag(D_003026D0, groups);
        setupTag = packet + 150;
        flagTag[1] = unpackCodes(0, groups << 3, 0x66008050);
        packet[140] = ((unsigned long long)(unsigned int)(__SIZE_TYPE__)setupTag << 32) | 0x20000000ULL;
        packet[141] = 0;
    } else {
        unsigned int groups = (unsigned int)(theCount + 3) >> 2;

        setupTag = packet + 150;
        packet[138] = nextTag(setupTag, groups);
        flagTag[1] = unpackCodes(0, groups << 2, 0x65008050);
        i3dPackByteFlagsVec((unsigned int (*)[4])(packet + 140), theFlags, theCount);
    }

    {
        const u_long128 *setup = D_00302970[0];

        if (theMode != 0) {
            setup = D_00302970[1];
        }
        packet[150] = refTag(setup, 4);
    }
    setupTag[1] = 0x19068048000ULL;
    packet[152] = 0x60000000ULL;
    packet[153] = (0x14000001ULL << 32) | (unsigned int)theCount;
    return packet;
}

// A DMA tag to send (all but the last of a packet), its address and kind, with
// the two VIF codes after it.
static __inline__ void addDmaTag(unsigned long long *thePacket, unsigned int theKind,
                                 unsigned long long theAddress, unsigned int theCount,
                                 unsigned int theVif0, unsigned int theVif1)
{
    thePacket[0] = (theAddress << 32) | theKind | (theCount & 0xFFFF);
    thePacket[1] = ((unsigned long long)theVif1 << 32) | theVif0;
}

// Calls the packet at an address (DMA tag "call").
void *i3dWriteEndCallTag(void *thePacket, unsigned long long theAddress)
{
    unsigned long long *packet = (unsigned long long *)thePacket;

    addDmaTag(packet, 0x50000000, theAddress, 0, 0x01000101, 0x10000000);
    return packet + 2;
}

void i3dPackByteFlagsVec(unsigned int theOut[][4], const unsigned char *theFlags, unsigned int theCount)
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


// The packet that draws a group of vertices left where they are: DMA tags to
// the matrix, the positions, the colors, the normals and the strip flags, then
// the setup with or without colors and the tag that starts the VU1 program.
void *i3dBuildLitStripPacket(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                    const u_long128 *theColors, const u_long128 *theNormals,
                    const u_long128 *thePositions, const unsigned char *theFlags)
{
    unsigned long long *packet = (unsigned long long *)thePacket;
    unsigned int positionCode;
    unsigned short positionCount;
    unsigned long long *colorTag;
    unsigned long long *normalTag;
    unsigned long long *flagTag;

    i3dWriteStripModeHeader(packet, theColors != 0);
    packet[2] = refTag(theMatrix, 4);
    packet[3] = (0x6C048006ULL << 32) | (unsigned int)theCount;
    positionCount = theCount;
    positionCode = ((unsigned int)theCount << 16) | 0x6C0001DC;
    packet[4] = refTag(thePositions, positionCount);
    packet[5] = (unsigned long long)positionCode << 32;

    colorTag = packet + 6;
    if (theColors != 0) {
        normalTag = packet + 8;
        {
            unsigned long long codes = unpackCodes(0x14000001, theCount, 0x6C008028);

            packet[6] = refTag(theColors, theCount);
            colorTag[1] = codes;
        }
    } else {
        // No colors: a tag that only jumps to the next one.
        normalTag = packet + 8;
        packet[6] = ((unsigned long long)(int)(__SIZE_TYPE__)normalTag << 32) | 0x20000000ULL;
        colorTag[1] = 0x14000001ULL;
    }

    flagTag = packet + 10;
    {
        unsigned long long codes = unpackCodes(0, theCount, 0x6C00803C);

        packet[8] = refTag(theNormals, theCount);
        normalTag[1] = codes;
    }

    // The flags: 16 bits for 8 vertices by default, or theFlags, a byte each.
    if (theFlags == 0) {
        unsigned int groups = (unsigned int)(theCount + 7) >> 3;

        packet[10] = refTag(D_003026D0, groups);
        flagTag[1] = unpackCodes(0, groups << 3, 0x66008050);
    } else {
        unsigned int groups = (unsigned int)(theCount + 3) >> 2;

        packet[10] = refTag(theFlags, groups);
        flagTag[1] = unpackCodes(0, groups << 2, 0x65008050);
    }

    {
        const u_long128 *setup = D_00302970[0];

        if (theColors != 0) {
            setup = D_00302970[1];
        }
        packet[12] = refTag(setup, 4);
    }
    packet[13] = 0x19068048000ULL;
    packet[14] = 0x60000000ULL;
    packet[15] = (0x14000001ULL << 32) | (unsigned int)theCount;
    return packet;
}

// Like i3dBuildFlatStripPacket, a packet with a copy of what it draws (what is null is
// left for the caller to fill), but every vertex has the same normal: the
// VIF's row registers take it and a masked unpack writes it theCount times.
void *i3dBuildSharedNormalStripPacket(void *thePacket, const I3dMatrix *theMatrix, int theCount, unsigned char theMode,
                    const u_long128 *theColors, const u_long128 *theNormal,
                    const u_long128 *thePositions, const unsigned char *theFlags)
{
    unsigned long long *packet = (unsigned long long *)thePacket;
    I3dVifQuadword *quadwords = (I3dVifQuadword *)packet;
    unsigned long long *colorTag;
    unsigned long long *normalTag;
    unsigned long long *setupTag;

    i3dWriteStripModeHeader(packet, theMode);
    packet[2] = 0x10000004ULL;
    packet[3] = (0x6C048006ULL << 32) | (unsigned int)theCount;
    {
        I3dVector *matrix = (I3dVector *)(packet + 4);

        if (theMatrix != 0) {
            i3dCopyMatrixRowsCopy(matrix, *theMatrix);
        }
    }

    // Room for 20 vertices in each array.
    colorTag = packet + 54;
    {
        unsigned short positionCount = theCount + 1;
        unsigned int positionCode = ((unsigned int)theCount << 16) | 0x6C0001DC;

        packet[12] = nextTag(colorTag, positionCount);
        packet[13] = (unsigned long long)positionCode << 32;
    }
    if (thePositions != 0) {
        const I3dVifQuadword *positions = (const I3dVifQuadword *)thePositions;
        int i = theCount - 1;

        do {
            quadwords[7 + i] = positions[i];
            --i;
        } while (i >= 0);
    }

    if (theMode != 0) {
        normalTag = packet + 96;
        {
            unsigned long long codes = unpackCodes(0x14000001, theCount, 0x6C008028);

            packet[54] = nextTag(normalTag, theCount);
            colorTag[1] = codes;
        }
        if (theColors != 0) {
            const I3dVifQuadword *colors = (const I3dVifQuadword *)theColors;
            int i = theCount - 1;

            do {
                quadwords[28 + i] = colors[i];
                --i;
            } while (i >= 0);
        }
    } else {
        normalTag = packet + 96;
        packet[54] = ((unsigned long long)(unsigned int)(__SIZE_TYPE__)normalTag << 32) | 0x20000000ULL;
        colorTag[1] = 0x14000001ULL;
    }

    // STCYCL (theCount writes for each read) and STROW with the normal; then
    // STMASK (all from the row), the unpack and STCYCL back to normal.
    packet[96] = 0x10000002ULL;
    normalTag[1] = vifCodes((theCount << 8) | 0x01000000, 0x30000000);
    if (theNormal != 0) {
        quadwords[49] = *(const I3dVifQuadword *)theNormal;
    }
    quadwords[50].m_words[0] = 0x20000000;
    quadwords[50].m_words[1] = 0x55555555;
    quadwords[50].m_words[2] = (theCount << 16) | 0x7C00803C;
    quadwords[50].m_words[3] = 0x01000101;

    // The flags: 16 bits for 8 vertices by default, or theFlags, a byte each.
    if (theFlags == 0) {
        unsigned int groups = (unsigned int)(theCount + 7) >> 3;
        unsigned int code = (groups << 19) | 0x66008050;

        packet[102] = refTag(D_003026D0, groups);
        packet[103] = (unsigned long long)code << 32;
        setupTag = packet + 114;
        packet[104] = ((unsigned long long)(unsigned int)(__SIZE_TYPE__)setupTag << 32) | 0x20000000ULL;
        packet[105] = 0;
    } else {
        unsigned int groups = (unsigned int)(theCount + 3) >> 2;
        unsigned int code;

        setupTag = packet + 114;
        code = (groups << 18) | 0x65008050;
        packet[102] = nextTag(setupTag, groups);
        packet[103] = (unsigned long long)code << 32;
        i3dPackByteFlagsVec((unsigned int (*)[4])(packet + 104), theFlags, theCount);
    }

    {
        const u_long128 *setup = D_00302970[0];

        if (theMode != 0) {
            setup = D_00302970[1];
        }
        packet[114] = refTag(setup, 4);
    }
    setupTag[1] = 0x19068048000ULL;
    packet[116] = 0x60000000ULL;
    packet[117] = (0x14000001ULL << 32) | (unsigned int)theCount;
    return packet;
}

// Like i3dBuildLitStripPacket, but every vertex has the same normal: the VIF's row
// registers take it and a masked unpack writes it theCount times.
void *i3dBuildScaledStripPacket(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                    const u_long128 *theColors, const u_long128 *theNormal,
                    const u_long128 *thePositions, const unsigned char *theFlags)
{
    unsigned long long *packet = (unsigned long long *)thePacket;
    unsigned long long *colorTag;
    unsigned long long *normalTag;

    i3dWriteStripModeHeader(packet, theColors != 0);
    packet[2] = refTag(theMatrix, 4);
    packet[3] = (0x6C048006ULL << 32) | (unsigned int)theCount;
    {
        unsigned short positionCount = theCount;
        unsigned int positionCode = ((unsigned int)theCount << 16) | 0x6C0001DC;

        packet[4] = refTag(thePositions, positionCount);
        packet[5] = (unsigned long long)positionCode << 32;
    }

    colorTag = packet + 6;
    if (theColors != 0) {
        normalTag = packet + 8;
        {
            unsigned long long codes = unpackCodes(0x14000001, theCount, 0x6C008028);

            packet[6] = refTag(theColors, theCount);
            colorTag[1] = codes;
        }
    } else {
        // No colors: a tag that only jumps to the next one.
        normalTag = packet + 8;
        packet[6] = ((unsigned long long)(int)(__SIZE_TYPE__)normalTag << 32) | 0x20000000ULL;
        colorTag[1] = 0x14000001ULL;
    }

    // STCYCL (theCount writes for each read) and STROW with the normal; then
    // STMASK (all from the row), the unpack and STCYCL back to normal.
    packet[8] = 0x10000002ULL;
    normalTag[1] = vifCodes((theCount << 8) | 0x01000000, 0x30000000);
    {
        I3dVifQuadword *quadwords = (I3dVifQuadword *)packet;

        quadwords[5] = *(const I3dVifQuadword *)theNormal;
        quadwords[6].m_words[0] = 0x20000000;
        quadwords[6].m_words[1] = 0x55555555;
        quadwords[6].m_words[2] = (theCount << 16) | 0x7C00803C;
        quadwords[6].m_words[3] = 0x01000101;
    }

    // The flags: 16 bits for 8 vertices by default, or theFlags, a byte each.
    if (theFlags == 0) {
        unsigned int groups = (unsigned int)(theCount + 7) >> 3;

        packet[15] = unpackCodes(0, groups << 3, 0x66008050);
        packet[14] = refTag(D_003026D0, groups);
    } else {
        unsigned int groups = (unsigned int)(theCount + 3) >> 2;

        packet[15] = unpackCodes(0, groups << 2, 0x65008050);
        packet[14] = refTag(theFlags, groups);
    }

    {
        const u_long128 *setup = D_00302970[0];

        if (theColors != 0) {
            setup = D_00302970[1];
        }
        packet[16] = refTag(setup, 4);
    }
    packet[17] = 0x19068048000ULL;
    packet[18] = 0x60000000ULL;
    packet[19] = (0x14000001ULL << 32) | (unsigned int)theCount;
    return packet;
}

void *i3dBuildTexColorStripPacket(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                   const I3dVector *theTexCoords, const I3dVector *theNormals,
                   const I3dVector *thePositions, const unsigned char *theFlags)
{
    return func_0021C960(thePacket, theMatrix, theCount, theTexCoords,
                         0, theNormals, thePositions, theFlags);
}

void *i3dBuildGouraudStripPacket(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                   const I3dVector *theTexCoords, const I3dVector *theColor,
                   const I3dVector *thePositions, const unsigned char *theFlags)
{
    return func_0021C960(thePacket, theMatrix, theCount, theTexCoords,
                         theColor, 0, thePositions, theFlags);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021DB60);

extern unsigned int func_0021DB60(const I3dVector, const I3dVector);
extern void i3dLerpVector(I3dVector, const I3dVector, const I3dVector, float);
// Clips a line to the six planes of the view, moving the end that is outside
// (and, if asked, its other vectors) to the plane. 0: nothing is left.
int i3dClipSegmentPlanes(I3dVector *theFirst, I3dVector *theSecond, int theInterpolateFirst,
                  int theInterpolateSecond)
{
    register I3dVector *first PS2_REG("$19") = theFirst;
    register I3dVector *second PS2_REG("$18") = theSecond;
    register int interpolateFirst PS2_REG("$23") = theInterpolateFirst;
    register int interpolateSecond PS2_REG("$22") = theInterpolateSecond;
    int plane;

    for (plane = 5; plane >= 0; --plane) {
        float scale = 1.0f;
        int axis;
        register I3dVector *out PS2_REG("$17"); // the end to move
        unsigned int secondBit;
        register unsigned int firstBit PS2_REG("$15");
        register unsigned int flags PS2_REG("$2");
        unsigned int firstOutside;
        unsigned int secondOutside;

        if (!(plane & 1)) {
            scale = -1.0f;
        }
        axis = plane / 2;
        out = second;
        secondBit = 1U << plane;
        flags = func_0021DB60(first[0], second[0]);
        secondOutside = flags & secondBit;
        firstBit = 0x40U << plane;
        firstOutside = flags & firstBit;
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
            float firstSide = first[0][axis] + first[0][3] * scale;
            float secondSide = second[0][axis] + second[0][3] * scale;
            float weight = __builtin_fabsf(firstSide / (secondSide - firstSide));

            i3dLerpVector(out[0], second[0], first[0], weight);
            if (interpolateFirst) {
                i3dLerpVector(out[1], second[1], first[1], weight);
            }
            if (interpolateSecond) {
                i3dLerpVector(out[2], second[2], first[2], weight);
            }
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0021DD10);

extern I3dMatrix *i3dViewStateGetLocalToClipMatrix(I3dViewState *theView);
extern I3dMatrix *i3dViewStateGetViewProjMatrix(I3dViewState *theView);
extern I3dMatrix *i3dViewStateGetViewportMatrix(I3dViewState *theView);
extern void i3dTransformVector(I3dVector theOut, const I3dMatrix theMatrix, const I3dVector theIn);
extern void i3dProjectVertexFixed(int theOut[4], const I3dMatrix theMatrix, const I3dVector theVertex, int theMode);

// Draws a line through thePoints, but not the segments that theFlags hides:
// each is clipped and put on the screen by the CPU.
unsigned long long *i3dEmitClippedLineList(unsigned long long *thePacket, I3dRenderStage *theStage,
                                  const I3dMatrix *theMatrix, int theCount,
                                  const I3dVector theColor, const I3dVector *thePoints,
                                  const unsigned char *theFlags)
{
    I3dMatrix matrix ALIGNED(16);
    I3dVector p0[3] ALIGNED(16);
    I3dVector p1[3] ALIGNED(16);
    int screen0[4];
    int screen1[4];
    unsigned long long colorTag;
    I3dViewState *view;
    I3dMatrix *mat0;
    I3dMatrix *mat1;
    I3dMatrix *mat2;
    int i;

    colorTag = i3dPackRgbaqWord((int)(theColor[0] * 255.0f), (int)(theColor[1] * 255.0f),
                             (int)(theColor[2] * 255.0f), (int)(theColor[3] * 128.0f), 1.0f);
    view = i3dRenderStageGetViewState(theStage);
    mat0 = i3dViewStateGetLocalToClipMatrix(view);
    mat1 = i3dViewStateGetViewProjMatrix(view);
    mat2 = i3dViewStateGetViewportMatrix(view);
    if (theMatrix != 0) {
        i3dMultiplyMatrix(matrix, *mat0, (I3dVector *)theMatrix);
        i3dMultiplyMatrix(matrix, *mat1, matrix);
    } else {
        i3dMultiplyMatrix(matrix, *mat1, *mat0);
    }
    for (i = 0; i < theCount - 1; ++i) {
        i3dTransformVector(p0[0], matrix, thePoints[i]);
        i3dTransformVector(p1[0], matrix, thePoints[i + 1]);
        if (theFlags == 0 || theFlags[i + 1] == 0) {
            if (p0[0][3] < 0.0f && p1[0][3] < 0.0f) {
                continue;
            }
            if (i3dClipSegmentPlanes(p0, p1, 0, 0)) {
                unsigned long long v0;
                unsigned long long v1;

                i3dProjectVertexFixed(screen0, *mat2, p0[0], 0);
                i3dProjectVertexFixed(screen1, *mat2, p1[0], 0);
                v0 = i3dPackXyzWord(screen0[0], screen0[1], screen0[2]);
                v1 = i3dPackXyzWord(screen1[0], screen1[1], screen1[2]);
                thePacket = i3dWriteFlatLinePacket(thePacket, v0, v1, colorTag);
            }
        }
    }
    return thePacket;
}

unsigned long long *i3dWriteVuMatrixUnpack(unsigned long long *thePacket, const I3dMatrix theMatrix)
{
    unsigned long long *payload = i3dPackDmaVifTag(thePacket, 3, 0x10, 0, 0x10000000, 0x6C0303EE);

    i3dCopyMatrixRowsCopy((float (*)[4])payload, theMatrix);
    return payload + 6;
}

unsigned long long *i3dWriteVuVectorUnpack(unsigned long long *thePacket, const I3dVector theVector)
{
    unsigned long long *payload = i3dPackDmaVifTag(thePacket, 1, 0x10, 0, 0x10000000, 0x6C0103F1);

    i3dCopyPointQuad((float *)payload, theVector);
    return payload + 2;
}

unsigned long long *i3dEmitStageViewMatrix(unsigned long long *thePacket, I3dRenderStage *theStage)
{
    const I3dMatrix *matrix = (const I3dMatrix *)i3dViewStateGetInvViewMatrix(i3dRenderStageGetViewState(theStage));

    return i3dWriteVuMatrixUnpack(thePacket, *matrix);
}

unsigned long long *i3dEmitStageCombinedMatrix(unsigned long long *thePacket, I3dRenderStage *theStage,
                                  float theScaleX, float theScaleY)
{
    I3dMatrix matrix ALIGNED(16);
    const I3dMatrix *viewMatrix = (const I3dMatrix *)i3dViewStateGetInvViewMatrix(i3dRenderStageGetViewState(theStage));

    i3dCopyMatrixRowsCopy(matrix, *viewMatrix);
    i3dVuScaleVector(matrix[0], matrix[0], theScaleX);
    i3dVuScaleVector(matrix[1], matrix[1], theScaleY);
    return i3dWriteVuMatrixUnpack(thePacket, (const I3dVector *)matrix);
}

extern unsigned long long i3dRenderStageGetFogStateBits(I3dRenderStage *);
// The head of a model's packet: the stage's matrices and fog, then the VU's
// GIF tag (its primitive says whether there are texture and fog) and scale.
unsigned long long *i3dEmitStageStateUnpack(unsigned long long *thePacket, I3dRenderStage *theStage,
                                 int theMode)
{
    unsigned long long textured = (unsigned char)theMode;
    unsigned long long fog = i3dRenderStageGetFogStateBits(theStage) != 0;

    thePacket = i3dPackViewDmaCall(thePacket, theStage);
    if (fog) {
        thePacket = i3dPackFogDmaCall(thePacket, theStage);
    }
    thePacket = i3dPackDmaVifTag(thePacket, 2, 0x10, 0, 0x01000101, 0x6C0203F4);
    thePacket[0] = (((textured << 4) | (fog << 5) | 0x4D) << 47) | 0x4000400000008000ULL;
    thePacket[1] = 0x512A;
    *(u_long128 *)(thePacket + 2) = *(const u_long128 *)(textured ? &D_003026B0 : &D_003026C0);
    return thePacket + 4;
}

// The game has eight zero bytes after i3dEmitStageStateUnpack's constant before the
// table at D_00302A30.
extern const unsigned int D_00302A28_pad[2] ALIGNED(8) = { 0, 0 };

unsigned long long *i3dKeepPacketCursor(unsigned long long *thePacket)
{
    return thePacket;
}

// Two quadwords for the VU at 0x001, and the call of its program at 0x008.
unsigned long long *i3dWriteVuTwoVectors(unsigned long long *thePacket,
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

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302A30);

unsigned long long *i3dEmitWireSpherePacket(unsigned long long *thePacket, I3dRenderStage *theStage,
                                  const I3dMatrix theMatrix, const I3dVector theCenter, float theRadius)
{
    I3dVector points[10] ALIGNED(16);
    int axis;
    const I3dVector *color;

    i3dCopyVectorQuad(points[0], theCenter);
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

        thePacket = i3dEmitClippedLineList(thePacket, theStage, (const I3dMatrix *)theMatrix, 10, *color,
                                  (const I3dVector *)points, 0);
        ++color;
        ++axis;
    } while (axis < 3);

    return thePacket;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302A68);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302AA8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302AB8);

unsigned long long *i3dEmitWireBoxPacket(unsigned long long *thePacket, I3dRenderStage *theStage, const I3dMatrix theMatrix, const I3dVector theCenter, const I3dVector theHalfExtents, const I3dVector theColor)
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

    return i3dEmitClippedLineList(thePacket, theStage, (const I3dMatrix *)theMatrix, 16, theColor, (const I3dVector *)points, D_00302AA8);
}

extern void i3dCopyMatrixQuads(I3dMatrix, const I3dMatrix);
unsigned long long *i3dEmitUnitCubePacket(unsigned long long *thePacket, I3dRenderStage *theStage,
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
        i3dMultiplyMatrix(matrix, (I3dVector *)theWorldMatrix, (I3dVector *)theLocalMatrix);
    } else {
        i3dCopyMatrixQuads(matrix, theWorldMatrix);
    }
    return i3dEmitClippedLineList(thePacket, theStage, (const I3dMatrix *)matrix,
                         16, theColor, (const I3dVector *)points, D_00302AA8);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dIsInitialized);

I3dDmaEndTag *i3dWriteDmaEndTag(I3dDmaEndTag *thePacket, void *theContext)
{
    register I3dDmaEndTag *packet PS2_REG("$4") = thePacket;

    (*packet)[1] = 0;
    (*packet)[0] = 0x70000000ULL;
    return ++packet;
}

int i3dDrawSetVramPartition(I3dDraw *theDraw, int theX, unsigned int theY)
{
    unsigned int rows = (theY >> 4) + 1;
    unsigned int remaining = theY - rows;

    theDraw->m_texPageCount = remaining;
    theDraw->m_texBasePage = theX;
    theDraw->m_clutBlockCount = rows * 8;
    theDraw->m_clutBaseBlock = (theX + remaining) * 8;
    i3dTextureCacheSetBaseBlock(&theDraw->m_texCache, theX);
    i3dTextureCacheSetCapacityBlocks(&theDraw->m_texCache, theDraw->m_texPageCount);
    i3dTextureCacheSetBaseBlock(&theDraw->m_clutCache, theDraw->m_clutBaseBlock);
    i3dTextureCacheSetCapacityBlocks(&theDraw->m_clutCache, theDraw->m_clutBlockCount);
    return 0;
}

// Splat's D_00302AD0 starts with i3dEmitUnitCubePacket's 1.0f literal and its
// alignment padding; the rest is this read-only table.
extern const unsigned int D_00302AD0_table[38] ALIGNED(8) = {
    0x20, 0x130, 0x130, 0x1E, 0x38, 0x38, 0x6, 0x18, 0x8, 0x20,
    0x20, 0x20, 0x20, 0x40, 0x40, 0x40, 0x40, 0x20, 0x4D0, 0x3B0,
    0x80, 0xA0, 0x8, 0x44, 0x18, 0x20, 0x12168, 0x12168, 0x10, 0x18,
    0x60, 0x400, 0x400, 0x18, 0x20, 0x38, 0x0, 0x0
};

// Sends the textures and the palettes a draw needs to video memory: first those
// that move inside it, then those that come from the picture's data. Then the
// packet that waits for the transfer and sets the GS up again.
unsigned long long *i3dDrawBuildTextureUploads(I3dDraw *theDraw, unsigned long long *thePacket)
{
    I3dPacketCursor16 packet;
    I3dTextureCache *textures = &theDraw->m_texCache;
    I3dTextureCache *palettes;
    I3dTextureCacheNode *lastTexture = &textures->m_sentinel;
    I3dTextureCacheNode *lastPalette;
    I3dTextureCacheNode *moved;
    I3dTextureCacheNode *sent;
    I3dTextureCacheNode *movedPalette;
    I3dTextureCacheNode *sentPalette;

    {
        register unsigned long long *dma PS2_REG("$13") = thePacket;
        unsigned long long tag;

        thePacket += 1;
        PUT_PACKET(unsigned int, thePacket, 0x11000000);
        PUT_PACKET(unsigned int, thePacket, 0);
        tag = ((unsigned int)thePacket - (unsigned int)dma - 16) >> 4;
        tag |= 0x10000000;
        *dma = tag;
        ((I3dPointerWord *)&packet.p)->m_pointer = thePacket;
    }

    for (moved = (I3dTextureCacheNode *)((I3dPointerWord *)&textures->m_sentinel.m_links[5].m_next)->m_pointer; moved != lastTexture;
         moved = moved->m_links[5].m_next) {
        unsigned int destination = moved->m_vramBlock;
        unsigned int source = moved->m_prevVramBlock;
        I3dTextureResource *resource = moved->m_resource->m_owner;

        packet.p = i3dTextureResourcePackCopy(resource, (unsigned long long *)packet.p, source << 5,
                                 destination << 5);
    }
    for (sent = textures->m_sentinel.m_links[4].m_next; sent != lastTexture;
         sent = sent->m_links[4].m_next) {
        int destination = sent->m_vramBlock;
        const struct I3dPicture *picture = (const struct I3dPicture *)sent->m_resource->m_owner;

        packet.p = i3dPicturePackUpload(picture, (unsigned long long *)packet.p, destination << 5);
    }

    palettes = &theDraw->m_clutCache;
    lastPalette = &palettes->m_sentinel;
    for (movedPalette = palettes->m_sentinel.m_links[5].m_next; movedPalette != lastPalette;
         movedPalette = movedPalette->m_links[5].m_next) {
        int destination = movedPalette->m_vramBlock;
        int source = movedPalette->m_prevVramBlock;
        I3dClut *clut = (I3dClut *)movedPalette->m_resource->m_owner;

        packet.p = i3dClutPackUploadAligned(clut, packet.p, source << 2, destination << 2);
    }
    for (sentPalette = palettes->m_sentinel.m_links[4].m_next; sentPalette != lastPalette;
         sentPalette = sentPalette->m_links[4].m_next) {
        packet.p = i3dClutPackUpload((I3dClut *)sentPalette->m_resource->m_owner, packet.p, sentPalette->m_vramBlock << 2);
    }

    {
        unsigned long long *p = (unsigned long long *)packet.p;
        const unsigned long long one = 1ULL << 60;
        unsigned int regs = 1;

        {
            PACKET_ORDER unsigned long long *dma = p;
            PACKET_ORDER unsigned int *direct;
            unsigned long long *gif;
            unsigned int count;
            register unsigned int less PS2_REG("$13");
            unsigned int loops;
            unsigned long long tag;
            unsigned long long word;
            PACKET_ORDER unsigned long long *data;
            int bytes;
            int code;

            p += 1;
            PUT_PACKET(unsigned int, p, 0);
            direct = (unsigned int *)p;
            p = (unsigned long long *)((unsigned int *)p + 1);
            gif = p;
            p += 2;
            data = p;
            data[1] = 0x3F;
            data[0] = 0;
            p += 2;
            count = (unsigned int)p - (unsigned int)gif;
            less = count - 16;
            count = less >> 4;
            loops = count / regs;
            { const unsigned long long regsWord = 0xE; __builtin_memcpy(&gif[1], &regsWord, 8); }
            word = (long long)(int)loops;
            word |= one;
            word |= 0x8000;
            ((PACKET_ORDER unsigned long long *)gif)[0] = word;
            bytes = (unsigned int)p - (unsigned int)direct;
            code = bytes - 4;
            code >>= 4;
            code |= 0x50000000;
            *direct = code;
            tag = ((unsigned int)p - (unsigned int)dma - 16) >> 4;
            tag |= 0x10000000;
            *dma = tag;
        }
        {
            PACKET_ORDER unsigned long long *dma = p;
            PACKET_ORDER unsigned int *direct;
            unsigned long long *gif;
            register unsigned int count PS2_REG("$14");
            unsigned int less;
            unsigned int loops;
            unsigned long long tag;
            unsigned long long word;
            PACKET_ORDER unsigned long long *data;
            int bytes;
            int code;

            p += 1;
            PUT_PACKET(unsigned int, p, 0);
            direct = (unsigned int *)p;
            p = (unsigned long long *)((unsigned int *)p + 1);
            gif = p;
            p += 2;
            data = p;
            data[0] = 0x4000000445304000ULL;
            data[1] = 6;
            p += 2;
            count = (unsigned int)p - (unsigned int)gif;
            less = count - 16;
            count = less >> 4;
            loops = count / regs;
            { const unsigned long long regsWord = 0xE; __builtin_memcpy(&gif[1], &regsWord, 8); }
            word = (long long)(int)loops;
            word |= one;
            word |= 0x8000;
            ((PACKET_ORDER unsigned long long *)gif)[0] = word;
            bytes = (unsigned int)p - (unsigned int)direct;
            code = bytes - 4;
            code >>= 4;
            code |= 0x50000000;
            *direct = code;
            tag = ((unsigned int)p - (unsigned int)dma - 16) >> 4;
            tag |= 0x10000000;
            *dma = tag;
        }
        return p;
    }
}

int i3dDrawSendDmaChain(I3dDraw *theDraw)
{
    void *tag = i3dDrawGetDmaHead(theDraw);
    sceDmaChan *channel = sceDmaGetChan(SCE_DMA_VIF1);

    channel->chcr.TTE = 1;
    sceDmaSync(channel, 0, 0);
    if (tag != 0) {
        sceDmaSend(channel, tag);
    }
    return 0;
}

unsigned long long *i3dWriteMicroRefTag(unsigned long long *thePacket)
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
unsigned long long *i3dWriteVuStartupTag(unsigned long long *thePacket)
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

int i3dGetStructSize(int theType)
{
    int size = -1;

    if ((unsigned int)theType < sizeof(D_00302BA0) / sizeof(D_00302BA0[0])) {
        size = D_00302BA0[theType];
    }
    return size;
}

int i3dDrawSetEndCallback(I3dDraw *theDraw, I3dDrawEndCallback callback, void *context)
{
    theDraw->m_endCallback = callback;
    theDraw->m_endCallbackContext = context;
    return 0;
}

int i3dDrawSetTexTable(I3dDraw *theDraw, struct tag_I3dTexInfo_s *theInfo, int theNum)
{
    theDraw->m_texTable = theInfo;
    theDraw->m_texCount = theNum;
    return 0;
}

void *i3dDrawGetDmaHead(I3dDraw *theDraw)
{
    return theDraw->m_dmaTag;
}

// Bytes used past the start of the draw's buffer, never negative.
int i3dDrawGetRemainingBytes(const I3dDraw *theDraw)
{
    unsigned int end = (unsigned int)(__SIZE_TYPE__)theDraw->m_tailCursor;
    unsigned int start;
    int used;

    end = (end << 4) >> 4;
    start = theDraw->m_writeCursor;
    start = (start << 4) >> 4;
    used = end - start;
    if (used < 0) {
        used = 0;
    }
    return used;
}

int i3dDrawGetBytesToEnd(const I3dDraw *theDraw, unsigned int theAddress)
{
    register unsigned int end PS2_REG("$15") = (unsigned int)(__SIZE_TYPE__)theDraw->m_tailCursor;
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
int i3dDrawGetOverrunBytes(const I3dDraw *theDraw)
{
    unsigned int end = (unsigned int)(__SIZE_TYPE__)theDraw->m_tailCursor;
    unsigned int start;
    int used;

    end = (end << 4) >> 4;
    start = theDraw->m_writeCursor;
    start = (start << 4) >> 4;
    used = end - start;
    return used < 0 ? -used : 0;
}

void *i3dDrawAllocTailQuadwords(I3dDraw *theDraw, unsigned int theCount)
{
    unsigned char *end = theDraw->m_tailCursor - theCount * 16;

    end = (unsigned char *)((__SIZE_TYPE__)end & ~(__SIZE_TYPE__)15);
    theDraw->m_tailCursor = end;
    return end;
}

unsigned int i3dDrawAllocHeadQuadwords(I3dDraw *theDraw, unsigned int theCount)
{
    unsigned int start = theDraw->m_writeCursor;

    theDraw->m_writeCursor = (start + theCount * 16 + 15) & ~15U;
    return start;
}

unsigned int i3dDrawGetAlignedUncachedCursor(I3dDraw *theDraw)
{
    unsigned int start = i3dDrawGetWriteCursor(theDraw);
    unsigned int aligned = (start + 0x7FU) & ~0x7FU;

    return ((aligned << 4) >> 4) | I3D_SAME_VIEW;
}

int i3dDrawSetAlignedUncachedCursor(I3dDraw *theDraw, unsigned int theAddress)
{
    unsigned int aligned = (theAddress + 0x7FU) & ~0x7FU;

    return i3dDrawSetWriteCursor(theDraw, ((aligned << 4) >> 4) | I3D_UNCACHED);
}

unsigned int i3dDrawGetWriteCursor(I3dDraw *theDraw)
{
    return theDraw->m_writeCursor;
}

int i3dDrawSetWriteCursor(I3dDraw *theDraw, unsigned int theAddress)
{
    theDraw->m_writeCursor = theAddress;
    return 0;
}

int i3dStepTextureCaches(I3dTextureCache *theCaches)
{
    i3dTextureCacheResetCache(theCaches);
    ++theCaches;
    i3dTextureCacheResetCache(theCaches);
    return 0;
}

extern unsigned long long *i3dDrawBuildTextureUploads(I3dDraw *, unsigned long long *);
extern void i3dWriteTexRegsPacket(unsigned long long [12], struct I3dPicture *, I3dClut *, unsigned int);
int i3dDrawEmitNodeTextures(I3dDraw *theDraw, const I3dRenderNode *theNode)
{
    I3dPacketCursor *cursor = &((I3dPacketContext *)theDraw)->m_packetCursor;
    unsigned int addr = i3dDrawGetWriteCursor(theDraw);
    unsigned long long *packet = cursor->m_prevTag;
    register int physical PS2_REG("$15") = (addr << 4) >> 4;
    I3dRenderNode *node;

    packet[1] = 0;
    packet[0] = ((unsigned long long)physical << 32) | 0x20000000;
    addr = (unsigned int)(__SIZE_TYPE__)i3dDrawBuildTextureUploads(theDraw, (unsigned long long *)(__SIZE_TYPE__)addr);
    cursor->m_prevTag = (unsigned long long *)(__SIZE_TYPE__)addr;
    addr += 0x10;
    i3dDrawSetWriteCursor(theDraw, addr);

    node = theDraw->m_pendingTexNodes;
    while (node != 0) {
        unsigned int *indices = node->m_texIndices;
        unsigned int count = node->m_texCount;
        unsigned int i = 0;

        if (count != 0) {
            do {
                if (node->m_texUseCounts[i] != 0) {
                    unsigned int index = indices[i];
                    unsigned long long *pkt = node->m_texPackets[i];

                    if (index < theDraw->m_texCount) {
                        struct tag_I3dTexInfo_s *info = &theDraw->m_texTable[index];

                        i3dWriteTexRegsPacket(pkt, (struct I3dPicture *)info->pPicture,
                                      (I3dClut *)info->pUnk08, info->nUnk0C);
                    } else {
                        i3dWriteTexFlushPacket(pkt);
                    }
                }
                ++i;
            } while (i < count);
        }
        node = node->m_nextPending;
    }

    theDraw->m_pendingTexNodes = 0;
    {
        I3dPacketState *list;

        __builtin_memcpy(&list, &theNode->m_packetState, sizeof(list));
        i3dPacketContextBuildDmaChain((I3dPacketContext *)theDraw, list);
    }
    return 0;
}

extern int i3dTextureCacheFinishBatchTransfer(I3dTextureCache *);
extern int i3dTextureCacheCompactVram(I3dTextureCache *);
extern int i3dDrawRegisterRenderNode(I3dDraw *theDraw, I3dRenderNode *theNode);
extern int i3dPacketStateAppendPacketChain(I3dPacketState *theDestination, I3dPacketState *theSource);
extern I3dPacketList *i3dSortPacketChain(I3dPacketList *, int, int, unsigned int);
// Draws the nodes of a stage in order. Nodes that follow each other with the
// same depth and order are joined into one, until the textures do not fit.
int i3dRenderStageFlushTextureBatches(I3dRenderStage *theStage, int theUnk)
{
    I3dDraw *draw = theStage->m_draw;
    I3dPacketCommand *const none = 0;
    I3dPacketCommand *list;

    __builtin_memcpy(&theStage->m_tail->m_next, &none, 4);
    if (theStage->m_commandCount != 0) {
        I3dTextureCache *cache = &draw->m_clutCache;

        list = (I3dPacketCommand *)i3dSortPacketChain((I3dPacketList *)theStage->m_commandHead, 1, 0, theStage->m_commandCount);
        do {
            I3dRenderNode *first = (I3dRenderNode *)(__SIZE_TYPE__)list->m_unk08;

            if (first == 0) {
                i3dTextureCacheResetCache(&draw->m_texCache);
                i3dTextureCacheResetCache(cache);
                list = list->m_next;
                if (list == 0) {
                    break;
                }
            } else {
                float depth = first->m_depth;
                unsigned int order = first->m_sortMode;
                I3dRenderNode *node = first;

                i3dTextureCacheFinishBatchTransfer(&draw->m_texCache);
                i3dTextureCacheFinishBatchTransfer(cache);
                do {
                    if (node->m_packetState->m_byteCount != 0 && i3dDrawRegisterRenderNode(draw, node) == 0xF) {
                        if (first == node) {
                            // It does not fit even alone.
                            draw->m_texOverflow = 1;
                            i3dRenderNodeInitUsedSlots(first);
                        } else {
                            // Draw what is joined so far; go on from this one.
                            i3dTextureCacheCompactVram(&draw->m_texCache);
                            i3dTextureCacheCompactVram(cache);
                            i3dDrawEmitNodeTextures(draw, first);
                            first = node;
                            i3dTextureCacheFinishBatchTransfer(&draw->m_texCache);
                            i3dTextureCacheFinishBatchTransfer(cache);
                            continue;
                        }
                    }
                    if (first != node) {
                        i3dPacketStateAppendPacketChain(first->m_packetState, node->m_packetState);
                    }
                    list = list->m_next;
                    if (list == 0) {
                        break;
                    }
                    node = (I3dRenderNode *)(__SIZE_TYPE__)list->m_unk08;
                    if (node == 0) {
                        break;
                    }
                } while (depth == node->m_depth && order == node->m_sortMode);
                i3dTextureCacheCompactVram(&draw->m_texCache);
                i3dTextureCacheCompactVram(cache);
                i3dDrawEmitNodeTextures(draw, first);
            }
        } while (list != 0);
    }
    return 0;
}

int i3dDrawBeginFrame(I3dDraw *theDraw)
{
    register unsigned int index PS2_REG("$13") = theDraw->m_bufferIndex;
    register unsigned int size PS2_REG("$14") = theDraw->m_packetBufferSize;
    unsigned int nextIndex = index + 1;
    register unsigned int count PS2_REG("$12") = theDraw->m_bufferCount;
    unsigned int product = size * index;
    register unsigned int frame PS2_REG("$15") = theDraw->m_frameCount;
    register int hasNext PS2_REG("$9") = nextIndex < count;
    register unsigned int offset PS2_REG("$13");
    register unsigned int nextProduct PS2_REG("$14");
    register unsigned char *buffer PS2_REG("$11");
    register unsigned int start PS2_REG("$13");
    register unsigned int aligned PS2_REG("$15");

    theDraw->m_frameCount = frame + 1;
    offset = product / count;
    nextProduct = size * nextIndex;
    buffer = (unsigned char *)theDraw->m_packetBuffer;
    start = (unsigned int)(__SIZE_TYPE__)(buffer + offset);
    aligned = start + 0x7FU;
    theDraw->m_writeCursor = start;
    theDraw->m_tailCursor = buffer + nextProduct / count;
    theDraw->m_bufferIndex = nextIndex;
    aligned &= ~0x7FU;
    theDraw->m_writeCursor = ((aligned << 4) >> 4) | I3D_UNCACHED;
    if (!hasNext) {
        theDraw->m_bufferIndex = 0;
    }
    theDraw->m_dmaTag = 0;
    theDraw->m_rootPacketState = i3dDrawCreatePacketState(theDraw, 1, 1, 0);
    return 0;
}

int i3dDrawFinishFrame(I3dDraw *theDraw)
{
    theDraw->m_unk12130 = 0;
    theDraw->m_unk12134 = 0;
    theDraw->m_unk12138 = 0;
    theDraw->m_unk1213C = 0;
    i3dFlushDataCache();
    theDraw->m_texOverflow = 0;
    i3dDrawFinalizeDmaChain(theDraw);
    i3dFlushDataCache();
    return theDraw->m_texOverflow != 0 ? 9 : 0;
}

int i3dDrawSetSortBias(I3dDraw *theDraw, float value)
{
    theDraw->m_guardBandWeight = value;
    return 0;
}

I3dRenderStage *i3dDrawCreateStage(I3dDraw *theDraw, float theDepth)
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
    stage = (I3dRenderStage *)i3dDrawAllocTailQuadwords(theDraw, 0xE6);
    i3dRenderStageInitRenderStage(stage, theDraw);
    signBit = 0x80000000U;
    mask = (bits >> 31) | signBit;
    i3dPacketStateQueueChildState(theDraw->m_rootPacketState, bits ^ mask, stage->m_stagePacketState);
    return stage;
}

// The game has eight zero bytes after i3dDrawBuildTextureUploads's constant before the
// table at D_00302B80.
extern const unsigned int D_00302B78_pad[2] ALIGNED(8) = { 0, 0 };

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302B80);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302B90);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302BA0);

I3dPacketState *i3dDrawCreatePacketState(I3dDraw *theDraw, int theMode, int theArg2, int theArg3)
{
    I3dPacketState *state = (I3dPacketState *)i3dDrawAllocTailQuadwords(theDraw, 3);

    i3dPacketStateSetupPacketState(state, theDraw, theMode, theArg2, theArg3);
    return state;
}

int i3dDrawResetTextureCaches(I3dTextureCache *theCaches)
{
    i3dTextureCacheUnlinkAllCacheNodes(theCaches);
    ++theCaches;
    i3dTextureCacheUnlinkAllCacheNodes(theCaches);
    return 0;
}

extern int i3dTextureCacheInitCache(I3dTextureCache *, I3dTextureCacheNode *, unsigned int, I3dTextureCacheNode **);
int i3dDrawInitDraw(I3dDraw *theDraw, void *theBuffer, int theSize, int theCount)
{
    __builtin_memset(theDraw, 0, sizeof(*theDraw));
    i3dTextureCacheInitCache(&theDraw->m_texCache, theDraw->m_texCacheNodes, 0x200, theDraw->m_texCacheFreeNodes);
    i3dTextureCacheInitCache(&theDraw->m_clutCache, theDraw->m_clutCacheNodes, 0x200, theDraw->m_clutCacheFreeNodes);
    register float depth PS2_REG("$f0") = 0.35f;
    register I3dDrawEndCallback callback PS2_REG("$15") = i3dWriteDmaEndTag;
    theDraw->m_bufferCount = theCount;
    theDraw->m_packetBuffer = theBuffer;
    theDraw->m_packetBufferSize = theSize;
    theDraw->m_guardBandWeight = depth;
    theDraw->m_pendingTexNodes = 0;
    theDraw->m_endCallback = callback;
    return 0;
}

// Splat's D_00302C30 starts with i3dDrawInitDraw's 0.35f literal and its
// alignment padding; the rest is this read-only table.
extern const unsigned int D_00302C30_table[2] ALIGNED(8) = { 0x20, 0x130 };

int i3dDrawRegisterRenderNode(I3dDraw *theDraw, I3dRenderNode *theNode)
{
    struct {
        I3dTextureResource *pictures[0x200];
        I3dTextureResource *cluts[0x200];
    } pending;
    unsigned int pictureCount = 0;
    unsigned int index = 0;
    register int hasTextures PS2_REG("$18") = 0;
    register unsigned int clutCount PS2_REG("$19") = 0;
    unsigned int count = theNode->m_texCount;
    const unsigned int *textureIndices = theNode->m_texIndices;
    register int result PS2_REG("$14");

    if (count != 0) {
        const unsigned int *uses = theNode->m_texUseCounts;
        I3dTextureResource **cluts = pending.cluts;
        I3dTextureResource **pictures = pending.pictures;

        do {
            if (uses[index] != 0) {
                unsigned int textureIndex = textureIndices[index];

                if (textureIndex < theDraw->m_texCount) {
                    struct tag_I3dTexInfo_s *texture = &theDraw->m_texTable[textureIndex];
                    struct I3dPicture *picture = (struct I3dPicture *)texture->pPicture;
                    I3dClut *clut = (I3dClut *)texture->pUnk08;

                    if (picture != 0) {
                        hasTextures = 1;
                        if (picture->m_isVramResident == 0) {
                            if (pictureCount >= 0x200) {
                                result = 0xF;
                                goto done;
                            }
                            *pictures++ = &picture->m_resource;
                            ++pictureCount;
                        }
                    }
                    if (clut != 0) {
                        if (clut->m_isVramResident == 0) {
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
        int status = i3dTextureCacheAcquireResources(&theDraw->m_texCache, pending.pictures, pictureCount);

        result = 0xF;
        if (status == 0xF) {
            goto done;
        }
    }
    if (clutCount != 0) {
        int status = i3dTextureCacheAcquireResources(&theDraw->m_clutCache, pending.cluts, clutCount);

        result = 0xF;
        if (status == 0xF) {
            goto done;
        }
    }
    if (hasTextures) {
        theNode->m_nextPending = theDraw->m_pendingTexNodes;
        theDraw->m_pendingTexNodes = theNode;
    }
    result = 0;
done:
    return result;

full:
    result = 0xF;
    goto done;
}

void i3dRenderNodeParamsClearParams(I3dRenderNodeParams *theParams)
{
    theParams->m_depth = 0.0f;
    theParams->m_texIndices = 0;
    theParams->m_texCount = 0;
    theParams->m_sortMode = 0;
    theParams->m_sortOrder = 0;
    theParams->m_unk14 = 0;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00302C40);

extern void i3dDmaBufferInitFromRef(I3dDmaBuffer *theBuf, const I3dDmaBufferRef *theRef);
extern int i3dDmaBufferPatchVifUnpackAddr(const I3dDmaBuffer *theBuffer, unsigned int theDestination, unsigned char theFlag);
extern unsigned long long *i3dDmaBufferWriteDmaUnpackTag(const I3dDmaBuffer *theBuf, unsigned long long *thePacket, unsigned int theDest, unsigned char theFlag);
extern const unsigned int D_00302C40[][12];

// Takes the data of a strip (texture coordinates or colours), if it has any.
static inline void loadStripBuffer(I3dDmaBuffer *theBuf, const I3rItemData *theData, unsigned int theDest)
{
    if (I3D_U24(theData->m_typeAndCount) != 0) {
        const I3dDmaBufferRef *ref = (const I3dDmaBufferRef *)theData->m_entries;

        i3dDmaBufferInitFromRef(theBuf, ref);
        if (ref->m_isPatchable >= 0) {
            i3dDmaBufferPatchVifUnpackAddr(theBuf, theDest, 1);
        }
    } else {
        theBuf->m_bufferAddr = 0;
    }
}

// Builds in memory the packets that draw an item which is not animated: for
// each entry, one with its vertices (positions and normals) and one for each
// group of strips; leaves their addresses in the entry's link. Returns the end
// of what it wrote.
u_long128 *i3rItemEntryBuildItemPackets(const I3rItemEntry *theItem, u_long128 *thePacket)
{
    I3dDmaBuffer positions; /* then, the texture coordinates of a strip */
    I3dDmaBuffer normals;
    I3dDmaBuffer colors;
    unsigned long long *out = (unsigned long long *)thePacket;
    unsigned long long *next;
    const I3rItemData *entries = theItem->m_itemData;
    const I3rItemEntry *entry = entries->m_entries;
    const I3rItemEntry *end = entry + I3D_U24(entries->m_typeAndCount);

    do {
        I3rRenderItemLink *link = entry->m_renderLink;
        I3dAddressWord *addresses;
        unsigned long long *packet;
        const I3rItemData *groups;
        register const I3rItemEntry *group PS2_REG("$20");
        const I3rItemEntry *groupEnd;

        {
            const I3dDmaBufferRef *ref = (const I3dDmaBufferRef *)entry->m_itemData[4].m_entries;

            i3dDmaBufferInitFromRef(&positions, ref);
            if (ref->m_isPatchable >= 0) {
                i3dDmaBufferPatchVifUnpackAddr(&positions, 0x1DC, 0);
            }
        }
        {
            const I3rItemData *data = &entry->m_itemData[2];

            if (I3D_U24(data->m_typeAndCount) != 0) {
                const I3dDmaBufferRef *ref = (const I3dDmaBufferRef *)data->m_entries;

                i3dDmaBufferInitFromRef(&normals, ref);
                if (ref->m_isPatchable >= 0) {
                    i3dDmaBufferPatchVifUnpackAddr(&normals, 0x22C, 0);
                }
            } else {
                normals.m_bufferAddr = 0;
            }
        }
        {
            unsigned int aligned = ((unsigned int)(__SIZE_TYPE__)out + 0xF) & ~0xF;

            link->m_vertexPacket = (aligned << 4) >> 4;
            packet = i3dDmaBufferWriteDmaUnpackTag(&positions, (unsigned long long *)(__SIZE_TYPE__)aligned, 0x1DC, 0);
            packet = i3dDmaBufferWriteDmaUnpackTag(&normals, packet, 0x22C, 0);
        }
        {
            I3dGsWord *words = (I3dGsWord *)packet;

            words[1].m_value = 0;
            words[0].m_value = 0x60000000ULL;
        }
        packet += 2;
        out = packet;

        addresses = (I3dAddressWord *)(__SIZE_TYPE__)link->m_stripPackets;
        groups = entry->m_itemData;
        group = groups->m_entries;
        groupEnd = group + I3D_U24(groups->m_typeAndCount);
        do {
            const I3rItemEntry *strip;
            const I3rItemEntry *stripEnd;
            unsigned long long *packet;

            packet = (unsigned long long *)(__SIZE_TYPE__)(((unsigned int)(__SIZE_TYPE__)out + 0xF) & ~0xF);
            addresses->m_word = ((unsigned int)(__SIZE_TYPE__)packet << 4) >> 4;
            strip = group->m_itemData->m_entries;
            stripEnd = strip + I3D_U24(group->m_itemData->m_typeAndCount);
            do {
                const I3dStripInfo *info;
                int count;
                I3dGsWord *words;

                loadStripBuffer(&positions, &strip->m_itemData[0], 0x17);
                loadStripBuffer(&colors, &strip->m_itemData[1], 0x2B);
                info = (const I3dStripInfo *)(__SIZE_TYPE__)strip->m_unk0;
                count = info->m_count;
                words = (I3dGsWord *)packet;
                {
                    unsigned long long tag;
                    unsigned long long codes;

                    codes = (unsigned int)((count << 18) | 0x65008003);
                    tag = (unsigned long long)info->m_packet << 32;
                    tag |= 0x30000000ULL;
                    codes <<= 32;
                    tag |= count;
                    codes |= 0x01000101;
                    words[0].m_value = tag;
                    words[1].m_value = codes;
                }
                packet += 2;
                packet = i3dDmaBufferWriteDmaUnpackTag(&positions, packet, 0x17, 1);
                packet = i3dDmaBufferWriteDmaUnpackTag(&colors, packet, 0x2B, 1);
                words = (I3dGsWord *)packet;
                {
                    unsigned long long tag =
                        ((unsigned long long)(unsigned int)(__SIZE_TYPE__)&D_00302C40[info->m_kind] << 32) |
                        0x30000000ULL;

                    tag |= 3;
                    words[0].m_value = tag;
                }
                words[1].m_value = 0x6C02800001000101ULL;
                packet += 2;
                ++strip;
            } while (strip != stripEnd);
            {
                I3dGsWord *words = (I3dGsWord *)packet;

                words[1].m_value = 0;
                words[0].m_value = 0x60000000ULL;
            }
            next = packet + 2;
            out = next;
            ++group;
            ++addresses;
        } while (group != groupEnd);
        ++entry;
    } while (entry != end);
    return (u_long128 *)next;
}

// Splat's D_00303030 starts with the code word of i3rItemEntryBuildItemPackets's strips; the
// rest is the library's read-only table.
extern const unsigned int D_00303038_table[36] ALIGNED(8) = {
    0x20, 0x130, 0x130, 0x1E, 0x38, 0x38, 0x6, 0x18, 0x8, 0x20,
    0x20, 0x20, 0x20, 0x40, 0x40, 0x40, 0x40, 0x20, 0x4D0, 0x3B0,
    0x80, 0xA0, 0x8, 0x44, 0x18, 0x20, 0x12168, 0x12168, 0x10, 0x18,
    0x60, 0x400, 0x400, 0x18, 0x20, 0x38
};

extern int i3dViewStateClassifyBox(I3dViewState *, I3dMatrix);
extern int i3dRenderStageDrawModel(I3dRenderStage *, const I3rItem *, int, I3dRenderItemContext *);
extern int i3dRenderStageDrawItemImmediate(I3dRenderStage *, const I3rItem *, int, I3dRenderItemContext *);
extern void i3rItemEvalBlendWeights(I3rItem *, const I3rBlendControl *, I3dRenderItemContext *);
// Draws the parts of a model: culls it by its bounds when it has no matrices of
// its own, then for each visible part sets its matrix and draws its buffers.
int i3dRenderStageDrawRoot(I3dRenderStage *theStage, I3rRoot *theRoot, const I3dMatrix *theMatrices,
                  I3dMatrix theWorldMatrix, const I3rBlendControl *theBlendControl)
{
    I3dRenderItemContext context;
    register I3dRenderStage *stage PS2_REG("$22") = theStage;
    register const I3dMatrix *matrices PS2_REG("$23") = theMatrices;
    I3rItem *item = &theRoot->m_item;
    const I3rRootInfo *info = theRoot->m_rootHeader;
    I3dViewState *view = stage->m_viewState;
    int mode = 2;
    int rendered;
    const I3rItemData *list;
    unsigned int count;

    if (matrices == 0) {
        I3dMatrix matrix;
        I3dVector unused[5];  // only its room in the frame is left

        (void)unused;
        i3dMultiplyMatrix(matrix, theWorldMatrix, (I3dVector *)(__SIZE_TYPE__)item->m_data[4].m_unk0);
        mode = i3dViewStateClassifyBox(view, matrix);
        if (mode == 0) {
            return 0xD;
        }
    }

    rendered = 0;
    if (matrices == 0) {
        matrices = info->m_invBindMatrices;
    }
    context.m_worldMatrix.m_pointer = (void *)theWorldMatrix;
    list = &item->m_data[3];
    context.m_unk98 = (I3dMatrix *)matrices;
    context.m_blendControl = theBlendControl;
    context.m_rootItem = item;
    count = I3D_U24(list->m_typeAndCount);
    if (count != 0) {
        const I3rItemEntry *entry = list->m_entries;
        const I3rItemEntry *end = entry + count;
        register int index PS2_REG("$20") = 0;

        do {
            const I3rRenderItemAdjustment *adj =
                (const I3rRenderItemAdjustment *)entry->m_itemData->m_unk0;

            if (adj == 0 || adj->m_isVisible != 0) {
                const I3rItemData *subList;
                unsigned int subCount;

                context.m_adjustment = adj;
                subList = entry->m_itemData + 1;
                subCount = I3D_U24(subList->m_typeAndCount);
                if (subCount != 0) {
                    const I3rDmaBufferItem *subEntry = (const I3rDmaBufferItem *)subList->m_entries;
                    const I3rDmaBufferItem *subEnd = subEntry + subCount;
                    register int offset PS2_REG("$6");  // of the part's matrix

                    offset = index << 6;
                    i3dMultiplyMatrix(context.m_partWorldMatrix, theWorldMatrix,
                                  (I3dVector *)((const char *)matrices + offset));
                    do {
                        const I3dDmaBufferDesc *desc = subEntry->m_item.m_dmaBuffer;

                        if (desc->m_unk08 != 0) {
                            const I3rItemEntry *entries = (const I3rItemEntry *)
                                ((I3dPointerWord *)&item->m_data[2].m_entries)->m_pointer;
                            const I3rItemEntry *entry2 = entries + (short)desc->m_unk04;

                            context.m_boneDesc = (unsigned int)(__SIZE_TYPE__)desc;
                            i3rItemEvalBlendWeights((I3rItem *)subEntry, theBlendControl, &context);
                            if (entry2->m_itemData[1].m_unk0 != 0) {
                                if (i3dRenderStageDrawModel(stage, (const I3rItem *)&entry2->m_itemData[1],
                                                  mode, &context) != 0) {
                                    rendered = 1;
                                }
                            }
                            if (entry2->m_itemData[0].m_unk0 != 0) {
                                if (i3dRenderStageDrawItemImmediate(stage, (const I3rItem *)&entry2->m_itemData[0],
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

    sceDmaSync((sceDmaChan *)EE_REGISTER(0x1000D000), 0, 0);
    if (rendered != 0) {
        return 0;
    }
    return 0xD;
}

extern int i3dViewStateClassifyBox(I3dViewState *, I3dMatrix);
extern void i3dTransposeMatrix(I3dMatrix, const I3dMatrix);
extern void i3dRenderStageDrawModelEntries(I3dRenderStage *, const I3rItemEntry *, const I3rItemEntry *,
                          I3dMatrix, int, int, I3dRenderItemContext *);
// Sets the matrices of a model (world, normal, and their product for the VU)
// and draws each group of its list; 0 when the camera does not see it.
int i3dRenderStageDrawModel(I3dRenderStage *theStage, const I3rItem *theItem, int theMode,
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
        i3dMultiplyMatrix(localMatrix, theContext->m_partWorldMatrix, unkMatrix);
        mode = i3dViewStateClassifyBox(theStage->m_viewState, localMatrix);
        if (mode == 0) {
            return 0;
        }
    }

    info = *(const u_long128 *)theItem->m_info;
    __builtin_memcpy(&theContext->m_materialColor, &info, sizeof(info));
    aligned = (i3dDrawGetWriteCursor(((volatile I3dRenderStage *)theStage)->m_draw) + 0xFU) & ~0xFU;
    theContext->m_unk90 = (aligned << 4) >> 4;
    words = (unsigned int *)i3dPackDmaVifTag((unsigned long long *)(__SIZE_TYPE__)aligned, 0x11, 0x60, 0,
                                          0x01000101, 0x6C108000);
    words[0] = 0x190;
    words[1] = 0x3E1;
    words[2] = 0x3D2;
    i3dNormalizeVector(normalMatrix[0], theContext->m_partWorldMatrix[0]);
    i3dNormalizeVector(normalMatrix[1], theContext->m_partWorldMatrix[1]);
    i3dNormalizeVector(normalMatrix[2], theContext->m_partWorldMatrix[2]);
    i3dCopyMatrixQuads((I3dVector *)(words + 4), (const I3dVector *)theContext->m_partWorldMatrix);
    i3dInvertAffineMatrix((I3dVector *)(words + 20), (const I3dVector *)theContext->m_partWorldMatrix);
    {
        u_long128 *dst = (u_long128 *)(words + 36);
        u_long128 row0 = *(u_long128 *)normalMatrix[0];
        u_long128 row1 = *(u_long128 *)normalMatrix[1];
        u_long128 row2 = *(u_long128 *)normalMatrix[2];

        dst[0] = row0;
        dst[1] = row1;
        dst[2] = row2;
    }
    i3dTransposeMatrix((I3dVector *)(words + 48), (const I3dVector *)normalMatrix);
    words[64] = 0x14000008;
    words[65] = 0;
    words[66] = 0;
    words[67] = 0;
    words += 68;
    __builtin_memcpy(&draw, &theStage->m_draw, sizeof(draw));
    i3dDrawSetWriteCursor(draw, (unsigned int)(__SIZE_TYPE__)words);

    list = theItem->m_data + 1;
    entry = list->m_entries;
    end = entry + I3D_U24(list->m_typeAndCount);
    do {
        const I3rItemData *sub = entry->m_itemData;
        const I3rItemEntry *subBegin = sub->m_entries;

        i3dRenderStageDrawModelEntries(theStage, subBegin, subBegin + I3D_U24(sub->m_typeAndCount), unkMatrix, mode,
                      *(const unsigned char *)entry->m_renderData, theContext);
        ++entry;
    } while (entry != end);

    return mode;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dRenderStageDrawItemImmediate);

extern float i3dAnimatedValueEvalScalar(const I3dAnimatedValue *, float);
extern unsigned int i3rItemGetBlendChannelCount(I3rItem *);
extern I3rItemEntry *i3rItemGetBlendChannelsBegin(I3rItem *);
extern I3rItemEntry *i3rItemGetBlendChannelsEnd(I3rItem *);
extern float i3dAnimatedValueEvalScalar(const I3dAnimatedValue *theValue, float theTime);
void i3rItemEvalBlendWeights(I3rItem *theItem, const I3rBlendControl *theControl,
                   I3dRenderItemContext *theContext)
{
    float times[5];

    if (i3rItemGetBlendChannelCount(theItem) != 0) {
        const I3dAnimatedValue *begin;
        const I3dAnimatedValue *end;
        unsigned int mask = 0;
        const float *time;
        unsigned int channel;

        begin = (const I3dAnimatedValue *)i3rItemGetBlendChannelsBegin(theItem);
        end = (const I3dAnimatedValue *)i3rItemGetBlendChannelsEnd(theItem);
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
                    float w = i3dAnimatedValueEvalScalar(value++, t);
                    if (w != 0.0f) {
                        I3dBlendState *blend = &theContext->m_blendState;
                        blend->m_channels[channel].m_weights[count].m_weight = w;
                        blend->m_channels[channel].m_weights[count++].m_index = index;
                    }
                    ++index;
                } while (value != end);
            } else {
                const I3dAnimatedValue *value = begin;

                do {
                    float w = *(const float *)value++->m_constant;
                    if (w != 0.0f) {
                        I3dBlendState *blend = &theContext->m_blendState;
                        blend->m_channels[channel].m_weights[count].m_weight = w;
                        blend->m_channels[channel].m_weights[count++].m_index = index;
                    }
                    ++index;
                } while (value != end);
            }
            __builtin_memcpy(&theContext->m_blendState.m_channels[channel].m_count, &count, sizeof(count));
        }
    }
}

extern I3dRenderCacheEntry *i3dRenderStageAcquireBatch(I3dRenderStage *, const I3rItemEntry *, const I3rRenderItemAdjustment *);
extern void i3rItemEntryDrawBlendedStrips(const I3rItemEntry *, I3dPacketState *, const I3rItemEntry *, unsigned int, unsigned int *, unsigned int, unsigned int, unsigned int, int, int, unsigned char, I3dRenderStage *, I3dRenderItemContext *);

extern I3rItemData *i3rItemGetBoundsSlot(I3rItem *);
extern void i3rItemDrawClippedUnsorted(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, const I3rRenderItemBounds *, I3dRenderStage *, I3dRenderItemContext *);
extern void i3rItemDrawInsideSorted(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, I3dRenderStage *, I3dRenderItemContext *);
extern void i3rItemDrawClippedSorted(I3rItem *, I3dPacketState *, unsigned int, int, const unsigned int *, const signed char *, unsigned int, const I3rRenderItemBounds *, I3dRenderStage *, I3dRenderItemContext *);
// Draws the items of a model one by one. theMode says how the model lies in
// the view: 2 crosses its edge, so each item with bounds of its own is tested
// again (0 is out of view and skipped); 1 is wholly inside.
void i3dRenderStageDrawModelEntries(I3dRenderStage *theStage, const I3rItemEntry *theItem,
                   const I3rItemEntry *theEnd, I3dMatrix theMatrix,
                   int theMode, int theFlags,
                   I3dRenderItemContext *theContext)
{
    I3dMatrix localMatrix ALIGNED(16);
    const I3rItemEntry *item;
    I3dRenderItemContext *context = theContext;
    register unsigned char use PS2_REG("$14") = 0;
    unsigned char enabled;

    if (theFlags & 3) {
        if (context->m_blendControl != 0) {
            use = 1;
        }
    }
    enabled = use;
    item = theItem;
    for (;;) {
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
        int mode = theMode;
        I3dVector *bounds = (I3dVector *)theMatrix;

        if (mode == 2) {
            I3dVector *own = (I3dVector *)i3rItemGetBoundsSlot((I3rItem *)item)->m_bounds;

            if (bounds != own) {
                for (;;) {  // one pass: keeps the copy before the call's arguments
                    bounds = own;
                    break;
                }
                i3dMultiplyMatrix(localMatrix, context->m_partWorldMatrix, own);
                mode = i3dViewStateClassifyBox(theStage->m_viewState, localMatrix);
                if (mode == 0) {
                    ++item;
                    if (item == theEnd) {
                        break;
                    }
                    continue;
                }
            }
        }
        link = item->m_renderLink;
        entry = &context->m_rootItem->m_data->m_entries[link->m_entryIndex];
        cached = i3dRenderStageAcquireBatch(theStage, entry, context->m_adjustment);
        packetState = cached->m_packetState;
        listCount = entry->m_itemData->m_typeAndCount;
        linkValue = link->m_stripIndices;
        count = I3D_U24(listCount);
        address = context->m_address;
        size = cached->m_startOffsetWord;
        indices = cached->m_packetOffsets;

        if (!enabled) {
            if (cached->m_isSorted == 0) {
                if (mode == 1) {
                    const unsigned long long zero = 0;
                    const I3rItemEntry *subEnd;
                    const I3dVector *ctxVec = (const I3dVector *)&context->m_materialColor;
                    I3rItemEntry *subEntry = i3rItemGetPartsBegin((I3rItem *)item);
                    unsigned long long *packet;

                    subEnd = i3rItemGetPartsEnd((I3rItem *)item);
                    packet = i3dPacketStateBeginRawDmaPair(packetState, 0, 0, size);
                    {
                        register unsigned long long addressTag PS2_REG("$15") = (unsigned long long)address << 32;

                        packet[1] = zero;
                        addressTag |= 0x50000000ULL;
                        packet[0] = addressTag;
                        packet += 2;
                    }
                    do {
                        const I3rRenderItemLink *subLink = subEntry->m_renderLink;
                        unsigned long long linkTag = (unsigned long long)subLink->m_vertexPacket << 32;

                        subEntry++;
                        __builtin_memcpy(&packet[1], &zero, sizeof(zero));
                        linkTag |= 0x50000000ULL;
                        packet[0] = linkTag;
                        packet += 2;
                        packet = i3dWriteModelDrawCall(packet, *ctxVec, 0, subLink->m_drawMode);
                        packet = i3dWriteStripCallList(packet, (const signed char *)(__SIZE_TYPE__)linkValue,
                                               indices, (const unsigned int *)(__SIZE_TYPE__)subLink->m_stripPackets,
                                               count);
                    } while (subEntry != subEnd);
                    i3dPacketStateFinishRawDmaPair(packetState, packet);
                } else {
                    i3rItemDrawClippedUnsorted((I3rItem *)item, packetState, size, address, indices,
                                  (const signed char *)(__SIZE_TYPE__)linkValue, count,
                                  (const I3rRenderItemBounds *)bounds, theStage, context);
                }
            } else if (mode == 1) {
                i3rItemDrawInsideSorted((I3rItem *)item, packetState, size, address, indices,
                              (const signed char *)(__SIZE_TYPE__)linkValue, count, theStage, context);
            } else {
                i3rItemDrawClippedSorted((I3rItem *)item, packetState, size, address, indices,
                              (const signed char *)(__SIZE_TYPE__)linkValue, count,
                              (const I3rRenderItemBounds *)bounds, theStage, context);
            }
        } else {
            i3rItemEntryDrawBlendedStrips(item, packetState, (const I3rItemEntry *)(__SIZE_TYPE__)size, address,
                          indices, linkValue, count, (unsigned int)(__SIZE_TYPE__)bounds, mode,
                          theFlags, cached->m_isSorted != 0, theStage, context);
        }

        ++item;
        if (item == theEnd) {
            break;
        }
    }
}

extern void i3rItemEntryDrawBoneBatchUnsorted(const I3rItemEntry *, I3dPacketState *, const I3rItemEntry *, unsigned int, unsigned int *, unsigned int, unsigned int, unsigned char, I3dDraw *, I3dRenderItemContext *);
extern void i3rItemEntryDrawBoneBatchSorted(const I3rItemEntry *, I3dPacketState *, const I3rItemEntry *, unsigned int, unsigned int *, unsigned int, unsigned int, unsigned char, I3dRenderStage *, I3dRenderItemContext *);
void i3dRenderStageDrawSkinnedUnsorted(I3dRenderStage *theStage, const I3rItemEntry *theItem,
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
        if (context->m_blendControl != 0) {
            useContext = 1;
        }
    }

    contextEnabled = useContext;
    item = first;
    do {
        register const I3rRenderItemLink *link PS2_REG("$17") = item->m_renderLink;
        register const I3rItemEntry *entry PS2_REG("$16") = &context->m_rootItem->m_data->m_entries[link->m_entryIndex];
        I3dRenderCacheEntry *cached = i3dRenderStageAcquireBatch(stage, entry, context->m_adjustment);
        register unsigned int listCount PS2_REG("$15") = entry->m_itemData->m_typeAndCount;
        register unsigned int linkValue PS2_REG("$17") = link->m_stripIndices;
        register I3dPacketState *packet PS2_REG("$14") = cached->m_packetState;
        register const I3rItemEntry *end PS2_REG("$12") = cached->m_startOffset;
        register unsigned int count PS2_REG("$16") = I3D_U24(listCount);
        register unsigned int *indices PS2_REG("$3") = cached->m_packetOffsets;
        register unsigned int address PS2_REG("$13") = context->m_unk90;

        if (!contextEnabled) {
            if (cached->m_isSorted == 0) {
                unsigned char modeTwo = theMode == 2;
                i3rItemEntryDrawBoneBatchUnsorted(item, packet, end, address, indices, linkValue, count,
                              modeTwo, stage->m_draw, context);
            } else {
                i3rItemEntryDrawBoneBatchSorted(item, packet, end, address, indices, linkValue, count,
                              theMode == 2, stage, context);
            }
        } else {
            i3rItemEntryDrawBlendedStrips(item, packet, end, address, indices, linkValue, count, 0,
                          theMode, theFlags, cached->m_isSorted != 0, stage, context);
        }
        ++item;
    } while (item != limit);
}

void i3dRenderStageDrawSkinnedSorted(I3dRenderStage *theStage, const I3rItemEntry *theItem,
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
        if (context->m_blendControl != 0) {
            useContext = 1;
        }
    }

    contextEnabled = useContext;
    item = first;
    do {
        register const I3rRenderItemLink *link PS2_REG("$17") = item->m_renderLink;
        register const I3rItemEntry *entry PS2_REG("$16") = &context->m_rootItem->m_data->m_entries[link->m_entryIndex];
        I3dRenderCacheEntry *cached = i3dRenderStageAcquireBatch(stage, entry, context->m_adjustment);
        register unsigned int linkValue PS2_REG("$23") = link->m_stripIndices;
        I3dPacketState *packetState = cached->m_packetState;
        register unsigned int address PS2_REG("$19") = context->m_unk90;
        register unsigned int listCount PS2_REG("$15") = entry->m_itemData->m_typeAndCount;
        register unsigned int size PS2_REG("$16") = (unsigned int)cached->m_startOffset;
        unsigned int count = I3D_U24(listCount);
        register unsigned int *indices PS2_REG("$21") = cached->m_packetOffsets;

        if (!contextEnabled) {
            if (cached->m_isSorted == 0) {
                if (theMode == 1) {
                    const unsigned long long zero = 0;
                    const I3rItemEntry *subEnd;
                    const I3dVector *ctxVec = (const I3dVector *)&context->m_materialColor;
                    I3rItemEntry *subEntry = i3rItemGetPartsBegin((I3rItem *)item);
                    unsigned long long *packet;

                    subEnd = i3rItemGetPartsEnd((I3rItem *)item);
                    packet = i3dPacketStateBeginRawDmaPair(packetState, 0, 0, size);
                    {
                        register unsigned long long addressTag PS2_REG("$15") = (unsigned long long)address << 32;

                        packet[1] = zero;
                        addressTag |= 0x50000000ULL;
                        packet[0] = addressTag;
                        packet += 2;
                    }
                    do {
                        const I3rRenderItemLink *subLink = subEntry->m_renderLink;
                        unsigned long long linkTag = (unsigned long long)subLink->m_vertexPacket << 32;

                        subEntry++;
                        __builtin_memcpy(&packet[1], &zero, sizeof(zero));
                        linkTag |= 0x50000000ULL;
                        packet[0] = linkTag;
                        packet += 2;
                        packet = i3dWriteModelDrawCall(packet, *ctxVec, 0, subLink->m_drawMode);
                        packet = i3dWriteStripCallList(packet, (const signed char *)(__SIZE_TYPE__)linkValue,
                                               indices, (const unsigned int *)(__SIZE_TYPE__)subLink->m_stripPackets,
                                               count);
                    } while (subEntry != subEnd);
                    i3dPacketStateFinishRawDmaPair(packetState, packet);
                } else {
                    i3rItemDrawShiftedUnsorted((I3rItem *)item, packetState, size, address, indices,
                                  (const signed char *)(__SIZE_TYPE__)linkValue, count, stage, context);
                }
            } else if (theMode == 1) {
                i3rItemDrawShiftedInsideSorted((I3rItem *)item, packetState, size, address, indices,
                              (const signed char *)(__SIZE_TYPE__)linkValue, count, stage, context);
            } else {
                i3rItemDrawShiftedClippedSorted((I3rItem *)item, packetState, size, address, indices,
                              (const signed char *)(__SIZE_TYPE__)linkValue, count, stage, context);
            }
        } else {
            i3rItemEntryDrawBlendedStrips(item, packetState, (const I3rItemEntry *)(__SIZE_TYPE__)size, address,
                          indices, linkValue, count, 0, theMode, theFlags,
                          cached->m_isSorted != 0, stage, context);
        }
        ++item;
    } while (item != limit);
}

// Adds the packet with the words a draw needs in VU1 memory, theValue among
// them, and the VIF codes that follow. Later functions have it expanded in
// them; the ones before i3dWriteModelDrawCall call it.
static inline unsigned long long *addDrawWords(unsigned long long *thePacket, const I3dVector theValue,
                                               unsigned char theFlag, unsigned int theMode)
{
    I3dVifQuadword *quads = (I3dVifQuadword *)i3dPackDmaVifTag(thePacket, 4, 0x10, 0,
                                                            0x01000101, 0x6C038000);
    unsigned int *words = quads[0].m_words;

    quads[0].m_words[0] = 0x190;
    quads[0].m_words[1] = 0x3F4;
    quads[0].m_words[2] = 0x3F2;
    i3dCopyVectorQuad((float *)&words[4], theValue);
    quads[2].m_words[0] = 0;
    quads[2].m_words[1] = theFlag ? 0x8000 : 0;
    quads[2].m_words[3] = theMode;
    quads[2].m_words[2] = 0;
    quads[3].m_words[0] = 0x60028003;
    quads[3].m_words[1] = 0x15;
    quads[3].m_words[2] = 0;
    quads[3].m_words[3] = 0x14000001;
    quads += 4;
    return (unsigned long long *)quads;
}

unsigned long long *i3dWriteModelDrawCall(unsigned long long *thePacket, const I3dVector theValue,
                                  unsigned char theFlag, unsigned int theMode)
{
    return addDrawWords(thePacket, theValue, theFlag, theMode);
}

// Adds a DMA tag that calls the packet at theAddress; theCall is the tag's id.
static inline unsigned long long *addCallTag(unsigned long long *packet, unsigned int theAddress,
                                             unsigned long long theCall)
{
    I3dGsWord *words = (I3dGsWord *)packet;
    unsigned long long address = (unsigned long long)theAddress << 32;

    words[0].m_value = address | theCall;
    words[1].m_value = 0;
    return packet + 2;
}

// The key that sorts a draw by its depth: the bits of the number, turned so
// that they compare as an unsigned integer.
static inline unsigned int depthKey(float theDepth)
{
    int bits = *(int *)&theDepth;

    bits ^= (bits >> 31) | 0x80000000;
    return bits;
}

// Adds, for each index that is not -1, a call to a packet of theAddresses and
// another to the packet of theIndexedAddresses it picks.
static inline unsigned long long *addCalls(unsigned long long *packet, const signed char *theIndices,
                                           const unsigned int *theAddresses,
                                           const unsigned int *theIndexedAddresses,
                                           unsigned int theCount)
{
    unsigned int i;

    for (i = 0; i < theCount; ++i) {
        int index = theIndices[i];

        if (index != -1) {
            packet = addCallTag(packet, theAddresses[i], 0x50000000ULL);
            packet = addCallTag(packet, theIndexedAddresses[index], 0x50000000ULL);
        }
    }
    return packet;
}

unsigned long long *i3dWriteStripCallList(unsigned long long *thePacket, const signed char *theIndices,
                                  const unsigned int *theAddresses, const unsigned int *theIndexedAddresses,
                                  unsigned int theCount)
{
    return addCalls(thePacket, theIndices, theAddresses, theIndexedAddresses, theCount);
}

extern void i3dDmaBufferInitFromRef(I3dDmaBuffer *theBuf, const I3dDmaBufferRef *theRef);
extern I3dVector *i3dDmaBufferBlendMorphTargets(I3dDmaBuffer *theBuf, I3dVector *theOut, const I3rDmaBufferItem *theItems, unsigned int theCount, const I3dAnimationWeight *theWeights, unsigned int theWeightCount, unsigned int theFlags, float theTime);
extern unsigned int i3dSkinWithBones(I3dDmaBuffer *theBuf1, I3dDmaBuffer *theBuf2, unsigned long long *theOut, const I3rItemEntry *theStart, const I3rItemEntry *theEnd, I3dMatrix *theMat, unsigned int theArg6, unsigned int theArg7);
extern void i3dComputeVertexCenter(I3dDmaBuffer *theBuf, I3dVector theOut);
extern unsigned long long *i3dDmaBufferWriteDmaUnpackTag(const I3dDmaBuffer *theBuf, unsigned long long *thePacket, unsigned int theDest, unsigned char theFlag);
extern int i3dViewStateClassifyBox(I3dViewState *theView, I3dMatrix theMat);
extern float i3dViewStateComputeDepth(const I3dViewState *theView, const I3dVector thePos);
extern void i3dTransformVector(I3dVector theOut, const I3dMatrix theMat, const I3dVector theIn);
extern unsigned long long *i3dPacketStateBeginRawPacket(I3dPacketState *theState, unsigned int theKey);
extern int i3dPacketStateFinishRawPacket(I3dPacketState *theState, unsigned char *thePacketEnd);
extern const unsigned int D_00302C40[][12];

// Draws the entries of an item, up to 16 at a time: leaves out those that the
// view does not see, blends their positions, normals, texture coordinates and
// colours when the item is animated, and then adds the packets of each part,
// sorted by depth (theFlag) or all in one.
void i3rItemEntryDrawBlendedStrips(const I3rItemEntry *theItem, I3dPacketState *thePacket,
                   const I3rItemEntry *theEnd, unsigned int theAddress,
                   unsigned int *theIndices, unsigned int theLinkValue,
                   const unsigned int theCount, unsigned int theBounds,
                   int theMode, int theFlags, unsigned char theFlag,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    I3dBatchPart parts[16];
    I3dDmaBuffer positions;
    I3dDmaBuffer normals;
    I3rItemEntry *entry;
    I3rItemEntry *end;
    unsigned int blendMask = 0;
    const I3rBlendControl *blend;
    I3dMatrix *matrices;
    unsigned int normalMode;
    unsigned int positionMode;
    I3dMatrix *itemMatrix;
    I3dDraw *draw;
    I3dViewState *view;
    unsigned int kind;
    const I3dVector *color;

    entry = i3rItemGetPartsBegin((I3rItem *)theItem);
    end = i3rItemGetPartsEnd((I3rItem *)theItem);
    blend = (const I3rBlendControl *)theContext->m_blendControl;
    if (blend != 0) {
        blendMask = blend->m_mask;
    }
    if (!theFlag) {
        unsigned long long *packet = i3dPacketStateBeginRawDmaPair(thePacket, 0, 0, (unsigned int)(__SIZE_TYPE__)theEnd);
        packet = addCallTag(packet, theAddress, 0x50000000ULL);
        i3dPacketStateFinishRawDmaPair(thePacket, packet);
    }

    normalMode = 0;
    matrices = theContext->m_partMatrices;
    draw = theStage->m_draw;
    itemMatrix = &theContext->m_itemMatrix;
    positionMode = theContext->m_boneDescWords->m_word[0];
    view = (I3dViewState *)((const I3dPointerWord *)&theStage->m_viewState)->m_pointer;
    kind = theFlags & 0xC;
    if (kind == 4) {
        normalMode = theContext->m_bindMatrixWords->m_word[0];
    }

    do {
        I3dBatchPart *part = parts;
        unsigned int out = i3dDrawGetWriteCursor(draw);
        int remaining = end - entry;
        I3rItemEntry *batchEnd = entry + ((unsigned int)remaining < 17U ? remaining : 16);

        do {
            int mode = theMode;
            const I3rRenderItemBounds *bounds = (const I3rRenderItemBounds *)(__SIZE_TYPE__)theBounds;

            // Mode 2 asks to test each entry on its own against the view: 0
            // is out of it, 2 needs clipping.
            if (mode == 2) {
                if (!(blendMask & 1)) {
                    I3dMatrix localMatrix ALIGNED(16);
                    const I3rRenderItemBounds *own;

                    switch (kind) {
                    case 0:
                        own = entry->m_itemData[3].m_bounds;
                        if (bounds != own) {
                            bounds = own;
                            i3dMultiplyMatrix(localMatrix, (I3dVector *)theContext->m_partWorldMatrix, (I3dVector *)own);
                            mode = i3dViewStateClassifyBox(view, localMatrix);
                        }
                        break;
                    case 4:
                        break;
                    case 12:
                        own = entry->m_itemData[3].m_bounds;
                        bounds = own;
                        i3dMultiplyMatrix(localMatrix, *itemMatrix, (I3dVector *)bounds);
                        mode = i3dViewStateClassifyBox(view, localMatrix);
                        break;
                    }
                }
            }
            if (mode == 0) {
                ++entry;
                if (entry == end) {
                    break;
                }
                continue;
            }

            part->m_flag = mode == 2;
            if ((blendMask & 7) || kind == 4) {
                unsigned long long *next;

                if (blendMask & 1) {
                    const I3rItemData *data = &entry->m_itemData[4];

                    out = (unsigned int)(__SIZE_TYPE__)i3dDmaBufferBlendMorphTargets(
                        &positions, (I3dVector *)(__SIZE_TYPE__)out,
                        (const I3rDmaBufferItem *)data->m_entries, I3D_U24(data->m_typeAndCount),
                        theContext->m_blendState.m_channels[0].m_weights, theContext->m_blendState.m_channels[0].m_count,
                        theFlags, blend->m_times[0]);
                } else {
                    i3dDmaBufferInitFromRef(&positions, (const I3dDmaBufferRef *)entry->m_itemData[4].m_entries);
                }
                {
                    const I3rItemData *data = &entry->m_itemData[2];
                    unsigned int count = I3D_U24(data->m_typeAndCount);

                    if (count != 0) {
                        if (blendMask & 2) {
                            out = (unsigned int)(__SIZE_TYPE__)i3dDmaBufferBlendMorphTargets(
                                &normals, (I3dVector *)(__SIZE_TYPE__)out,
                                (const I3rDmaBufferItem *)data->m_entries, count,
                                theContext->m_blendState.m_channels[1].m_weights,
                                theContext->m_blendState.m_channels[1].m_count, theFlags, blend->m_times[1]);
                        } else {
                            i3dDmaBufferInitFromRef(&normals, (const I3dDmaBufferRef *)data->m_entries);
                        }
                    } else {
                        normals.m_bufferAddr = 0;
                    }
                }
                if (kind == 4) {
                    const I3rItemData *data = &entry->m_itemData[5];

                    out = i3dSkinWithBones(&positions, &normals, (unsigned long long *)(__SIZE_TYPE__)out,
                                        data->m_entries, data->m_entries + I3D_U24(data->m_typeAndCount),
                                        matrices, normalMode, positionMode);
                }
                {
                    unsigned int aligned = (out + 0xF) & ~0xF;

                    part->m_vertexPacket = (aligned << 4) >> 4;
                    next = i3dDmaBufferWriteDmaUnpackTag(&positions, (unsigned long long *)(__SIZE_TYPE__)aligned, 0x1DC, 0);
                    next = i3dDmaBufferWriteDmaUnpackTag(&normals, next, 0x22C, 0);
                }
                next[1] = 0;
                next[0] = 0x60000000ULL;
                next += 2;
                out = (unsigned int)(__SIZE_TYPE__)next;
            } else {
                part->m_vertexPacket = entry->m_renderLink->m_vertexPacket;
            }

            if (theFlag) {
                I3dVector position ALIGNED(16);

                switch (kind) {
                case 0:
                    i3dTransformVector(position, theContext->m_partWorldMatrix, entry->m_itemData[3].m_bounds->m_center);
                    break;
                case 4: {
                    I3dVector center ALIGNED(16);

                    i3dComputeVertexCenter(&positions, center);
                    i3dTransformVector(position, (const float (*)[4])theContext->m_unk94, center);
                    break;
                }
                case 12:
                    i3dTransformVector(position, *itemMatrix, entry->m_itemData[3].m_bounds->m_center);
                    break;
                }
                part->m_depth = i3dViewStateComputeDepth(view, position);
            }

            part->m_mode = entry->m_renderLink->m_drawMode;
            if (blendMask & 0x18) {
                I3dDmaBuffer texCoords[80];
                I3dDmaBuffer colors[80];
                I3dAddressWord *addresses;
                const I3rItemEntry *group;
                const I3rItemEntry *groupEnd;
                const I3rItemData *groups;
                unsigned int groupCount;
                unsigned int base;

                // A table with the address of each group's packet, and then
                // the packets.
                base = ((((out + 0x7F) & ~0x7F) << 4) >> 4) | I3D_SAME_VIEW;
                part->m_addresses = base;
                groups = entry->m_itemData;
                groupCount = I3D_U24(groups->m_typeAndCount);
                group = groups->m_entries;
                groupEnd = group + groupCount;
                out = ((((base + groupCount * 4 + 0x7F) & ~0x7F) << 4) >> 4) | I3D_UNCACHED;
                addresses = (I3dAddressWord *)(__SIZE_TYPE__)base;
                do {
                    unsigned long long *packet;
                    {
                        I3dDmaBuffer *texCoord = texCoords;
                        I3dDmaBuffer *color = colors;
                        const I3rItemEntry *strip = group->m_itemData->m_entries;
                        const I3rItemEntry *stripEnd = strip + I3D_U24(group->m_itemData->m_typeAndCount);
                        do {
                            const I3rItemData *data = &strip->m_itemData[0];
                            unsigned int count = I3D_U24(data->m_typeAndCount);

                            if (count != 0) {
                                if (blendMask & 8) {
                                    out = (unsigned int)(__SIZE_TYPE__)i3dDmaBufferBlendMorphTargets(
                                        texCoord, (I3dVector *)(__SIZE_TYPE__)out,
                                        (const I3rDmaBufferItem *)data->m_entries, count,
                                        theContext->m_blendState.m_channels[3].m_weights, theContext->m_blendState.m_channels[3].m_count,
                                        theFlags, blend->m_times[3]);
                                } else {
                                    i3dDmaBufferInitFromRef(texCoord, (const I3dDmaBufferRef *)data->m_entries);
                                }
                            } else {
                                texCoord->m_bufferAddr = 0;
                            }
                            data = &strip->m_itemData[1];
                            count = I3D_U24(data->m_typeAndCount);
                            if (count != 0) {
                                if (blendMask & 0x10) {
                                    out = (unsigned int)(__SIZE_TYPE__)i3dDmaBufferBlendMorphTargets(
                                        color, (I3dVector *)(__SIZE_TYPE__)out,
                                        (const I3rDmaBufferItem *)data->m_entries, count,
                                        theContext->m_blendState.m_channels[4].m_weights, theContext->m_blendState.m_channels[4].m_count,
                                        theFlags, blend->m_times[4]);
                                } else {
                                    i3dDmaBufferInitFromRef(color, (const I3dDmaBufferRef *)data->m_entries);
                                }
                            } else {
                                color->m_bufferAddr = 0;
                            }
                            ++strip;
                            ++texCoord;
                            ++color;
                        } while (strip != stripEnd);
                    }
                    packet = (unsigned long long *)(__SIZE_TYPE__)((out + 0xF) & ~0xF);
                    addresses->m_word = ((unsigned int)(__SIZE_TYPE__)packet << 4) >> 4;
                    {
                        I3dDmaBuffer *texCoord = texCoords;
                        I3dDmaBuffer *color = colors;
                        const I3rItemEntry *strip = group->m_itemData->m_entries;
                        const I3rItemEntry *stripEnd = strip + I3D_U24(group->m_itemData->m_typeAndCount);
                        unsigned int kindSize = 0x30; /* sizeof(D_00302C40[0]) */

                        // Each strip: its own packet, the texture coordinates
                        // and colours, and the three quadwords of its kind.
                        do {
                            const I3dStripInfo *info = (const I3dStripInfo *)(__SIZE_TYPE__)strip->m_unk0;
                            int count = info->m_count;
                            I3dGsWord *words = (I3dGsWord *)packet;

                            {
                                unsigned long long tag;
                                unsigned long long codes;

                                codes = (unsigned int)((count << 18) | 0x65008003);
                                tag = (unsigned long long)info->m_packet << 32;
                                tag |= 0x30000000ULL;
                                codes <<= 32;
                                tag |= count;
                                codes |= 0x01000101;
                                words[0].m_value = tag;
                                words[1].m_value = codes;
                            }
                            packet += 2;
                            packet = i3dDmaBufferWriteDmaUnpackTag(color, i3dDmaBufferWriteDmaUnpackTag(texCoord, packet, 0x17, 1), 0x2B, 1);
                            words = (I3dGsWord *)packet;
                            {
                                unsigned long long tag =
                                    ((unsigned long long)((unsigned int)(__SIZE_TYPE__)D_00302C40 +
                                                          info->m_kind * kindSize) << 32) | 0x30000000ULL;

                                tag |= 3;
                                words[0].m_value = tag;
                            }
                            words[1].m_value = 0x6C02800001000101ULL;
                            packet += 2;
                            ++strip;
                            ++texCoord;
                            ++color;
                        } while (strip != stripEnd);
                    }
                    {
                        I3dGsWord *words = (I3dGsWord *)packet;

                        words[1].m_value = 0;
                        words[0].m_value = 0x60000000ULL;
                    }
                    packet += 2;
                    out = (unsigned int)(__SIZE_TYPE__)packet;
                    ++group;
                    ++addresses;
                } while (group != groupEnd);
            } else {
                part->m_addresses = entry->m_renderLink->m_stripPackets;
            }
            ++entry;
            ++part;
        } while (entry != batchEnd);

        color = (const I3dVector *)&theContext->m_materialColor;
        i3dDrawSetWriteCursor(draw, out);
        if (theFlag) {
            const I3dBatchPart *current;

            for (current = parts; current != part; ++current) {
                unsigned long long *packet = i3dPacketStateBeginRawDmaPair(thePacket, depthKey(current->m_depth), 0,
                                                           (unsigned int)(__SIZE_TYPE__)theEnd);
                {
                    I3dGsWord *words = (I3dGsWord *)packet;

                    words[0].m_value = ((unsigned long long)theAddress << 32) | 0x50000000ULL;
                    words[1].m_value = 0;
                    words += 2;
                    packet = (unsigned long long *)words;
                }
                packet = addCallTag(packet, current->m_vertexPacket, 0x50000000ULL);
                packet = i3dWriteModelDrawCall(packet, *color, current->m_flag != 0, current->m_mode);
                packet = i3dWriteStripCallList(packet, (const signed char *)(__SIZE_TYPE__)theLinkValue, theIndices,
                                       (const unsigned int *)(__SIZE_TYPE__)current->m_addresses, theCount);
                i3dPacketStateFinishRawDmaPair(thePacket, packet);
            }
        } else {
            const I3dBatchPart *current;
            unsigned long long *packet = i3dPacketStateBeginRawPacket(thePacket, 0);

            for (current = parts; current != part; ++current) {
                packet = addCallTag(packet, current->m_vertexPacket, 0x50000000ULL);
                packet = addDrawWords(packet, *color, current->m_flag != 0, current->m_mode);
                packet = i3dWriteStripCallList(packet, (const signed char *)(__SIZE_TYPE__)theLinkValue, theIndices,
                                       (const unsigned int *)(__SIZE_TYPE__)current->m_addresses, theCount);
            }
            i3dPacketStateFinishRawPacket(thePacket, (unsigned char *)packet);
        }
    } while (entry != end);
}

// Splat's D_003030C8 starts with the code word of i3rItemEntryDrawBlendedStrips's strips; the
// rest is the library's read-only table, twice.
extern const unsigned int D_003030D0_table[72] ALIGNED(8) = {
    0x20, 0x130, 0x130, 0x1E, 0x38, 0x38, 0x6, 0x18, 0x8, 0x20,
    0x20, 0x20, 0x20, 0x40, 0x40, 0x40, 0x40, 0x20, 0x4D0, 0x3B0,
    0x80, 0xA0, 0x8, 0x44, 0x18, 0x20, 0x12168, 0x12168, 0x10, 0x18,
    0x60, 0x400, 0x400, 0x18, 0x20, 0x38,
    0x20, 0x130, 0x130, 0x1E, 0x38, 0x38, 0x6, 0x18, 0x8, 0x20,
    0x20, 0x20, 0x20, 0x40, 0x40, 0x40, 0x40, 0x20, 0x4D0, 0x3B0,
    0x80, 0xA0, 0x8, 0x44, 0x18, 0x20, 0x12168, 0x12168, 0x10, 0x18,
    0x60, 0x400, 0x400, 0x18, 0x20, 0x38
};

static inline unsigned long long *addCallTag2(unsigned long long *packet, unsigned int theAddress, unsigned long long theCall)
{
    I3dGsWord *words = (I3dGsWord *)packet;
    unsigned long long address = (unsigned long long)theAddress << 32;

    words[0].m_value = address | theCall;
    words[1].m_value = 0;
    return packet + 2;
}
extern int i3dPacketStateFinishRawDmaPair(I3dPacketState *, unsigned long long *);
void i3rItemDrawClippedUnsorted(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
                   int theAddress, const unsigned int *theAddresses,
                   const signed char *theIndices, unsigned int theCount,
                   const I3rRenderItemBounds *theBounds,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    I3dMatrix localMatrix ALIGNED(16);
    const I3rItemEntry *entry = i3rItemGetPartsBegin(theItem);
    const I3rItemEntry *end = i3rItemGetPartsEnd(theItem);
    const I3dVector *color = (const I3dVector *)&theContext->m_materialColor;
    unsigned long long *packet = i3dPacketStateBeginRawDmaPair(thePacket, 0, 0, theSize);
    I3dViewState *view = theStage->m_viewState;

    for (;;) {
        const I3rRenderItemBounds *bounds = entry->m_itemData[3].m_bounds;
        const I3rRenderItemLink *link;
        int vis = 2;

        if (theBounds != bounds) {
            i3dMultiplyMatrix(localMatrix, (I3dVector *)theContext->m_partWorldMatrix, (I3dVector *)bounds);
            vis = i3dViewStateClassifyBox(view, localMatrix);
            if (vis == 0) {
                if (++entry == end) { break; } continue;
            }
        }
        if (theAddress != 0) {
            I3dGsWord *words = (I3dGsWord *)packet;
            unsigned long long address = (unsigned long long)theAddress << 32;

            theAddress = 0;
            words[1].m_value = 0;
            words[0].m_value = address | 0x50000000ULL;
            packet += 2;
        }
        link = entry->m_renderLink;
        {
            I3dGsWord *words = (I3dGsWord *)packet;
            unsigned long long address = (unsigned long long)link->m_vertexPacket << 32;

            words[1].m_value = 0;
            words[0].m_value = address | 0x50000000ULL;
            packet += 2;
        }
        packet = addDrawWords(packet, *color, vis == 2, link->m_drawMode);
        packet = addCalls(packet, theIndices, theAddresses,
                          (const unsigned int *)(__SIZE_TYPE__)link->m_stripPackets, theCount);
    if (++entry == end) { break; } }
    i3dPacketStateFinishRawDmaPair(thePacket, packet);
}

extern float i3dViewStateComputeDepth(const I3dViewState *theView, const I3dVector thePos);

// Draws every part of an item wholly in view, each in a packet of its own
// sorted by the depth of its centre.
void i3rItemDrawInsideSorted(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
                   int theAddress, const unsigned int *theAddresses,
                   const signed char *theIndices, unsigned int theCount,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    const I3rItemEntry *entry;
    const I3rItemEntry *end;
    const I3dVector *color;
    register I3dViewState *view PS2_REG("$23");
    I3dViewState *stageView;
    long long address;
    unsigned long long tag;
    unsigned long long call;

    address = theAddress;
    entry = i3rItemGetPartsBegin(theItem);
    color = (const I3dVector *)&theContext->m_materialColor;
    end = i3rItemGetPartsEnd(theItem);
    __builtin_memcpy(&stageView, &theStage->m_viewState, sizeof(stageView));
    call = 0x50000000ULL;
    view = stageView;
    tag = (address << 32) | call;
    do {
        I3dVector pos;
        unsigned int key;
        const I3rRenderItemLink *link;
        unsigned long long *packet;

        i3dTransformVector(pos, theContext->m_partWorldMatrix, entry->m_itemData[3].m_bounds->m_center);
        key = depthKey(i3dViewStateComputeDepth(view, pos));
        packet = i3dPacketStateBeginRawDmaPair(thePacket, key, 0, theSize);
        ((I3dGsWord *)packet)[0].m_value = tag;
        ((I3dGsWord *)packet)[1].m_value = 0;
        packet += 2;
        link = entry->m_renderLink;
        packet = addCallTag(packet, link->m_vertexPacket, call);
        packet = addDrawWords(packet, *color, 0, link->m_drawMode);
        packet = addCalls(packet, theIndices, theAddresses,
                          (const unsigned int *)(__SIZE_TYPE__)link->m_stripPackets, theCount);
        i3dPacketStateFinishRawDmaPair(thePacket, packet);
    } while (++entry != end);
}

// Draws the parts of an item that are in view, each in a packet of its own
// sorted by the depth of its centre (translucent parts of a clipped model).
void i3rItemDrawClippedSorted(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
                   int theAddress, const unsigned int *theAddresses,
                   const signed char *theIndices, unsigned int theCount,
                   const I3rRenderItemBounds *theBounds,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    I3dMatrix localMatrix ALIGNED(16);
    I3dVector pos;
    const I3rItemEntry *entry;
    const I3rItemEntry *end;
    const I3dVector *color;
    I3dViewState *view;
    register I3rItem *item PS2_REG("$16");
    long long address;
    unsigned long long tag;
    unsigned long long call;

    address = theAddress;
    item = theItem;
    theItem = 0;
    {
        I3rItem *first = item;

        entry = i3rItemGetPartsBegin(first);
        theItem = first;
    }
    color = (const I3dVector *)&theContext->m_materialColor;
    end = i3rItemGetPartsEnd(theItem);
    __builtin_memcpy(&view, &theStage->m_viewState, sizeof(view));
    call = 0x50000000ULL;
    tag = (address << 32) | call;
    for (;;) {
        const I3rRenderItemBounds *bounds = entry->m_itemData[3].m_bounds;
        const I3rRenderItemLink *link;
        unsigned long long *packet;
        unsigned int key;
        int vis = 2;

        if (theBounds != bounds) {
            i3dMultiplyMatrix(localMatrix, (I3dVector *)theContext->m_partWorldMatrix, (I3dVector *)bounds);
            vis = i3dViewStateClassifyBox(view, localMatrix);
            if (vis == 0) {
                if (++entry == end) {
                    break;
                }
                continue;
            }
            key = depthKey(i3dViewStateComputeDepth(view, localMatrix[3]));
        } else {
            i3dTransformVector(pos, theContext->m_partWorldMatrix, bounds->m_center);
            key = depthKey(i3dViewStateComputeDepth(view, pos));
        }

        packet = i3dPacketStateBeginRawDmaPair(thePacket, key, 0, theSize);
        ((I3dGsWord *)packet)[0].m_value = tag;
        ((I3dGsWord *)packet)[1].m_value = 0;
        packet += 2;
        link = entry->m_renderLink;
        packet = addCallTag(packet, link->m_vertexPacket, call);
        packet = addDrawWords(packet, *color, vis == 2, link->m_drawMode);
        packet = addCalls(packet, theIndices, theAddresses,
                          (const unsigned int *)(__SIZE_TYPE__)link->m_stripPackets, theCount);
        i3dPacketStateFinishRawDmaPair(thePacket, packet);
        if (++entry == end) {
            break;
        }
    }
}

extern void i3dDmaBufferInitFromRef(I3dDmaBuffer *, const I3dDmaBufferRef *);
extern unsigned int i3dSkinWithBones(I3dDmaBuffer *, I3dDmaBuffer *, unsigned long long *, const I3rItemEntry *, const I3rItemEntry *, I3dMatrix *, unsigned int, unsigned int);
extern unsigned int i3dSkinWithMatrices(I3dDmaBuffer *, I3dDmaBuffer *, unsigned long long *, const I3rItemEntry *, const I3rItemEntry *, void *, void *);
extern unsigned long long *i3dDmaBufferWriteDmaUnpackTag(const I3dDmaBuffer *, unsigned long long *, unsigned int, unsigned char);
extern unsigned long long *i3dPacketStateBeginRawPacket(I3dPacketState *, unsigned int);
extern int i3dPacketStateFinishRawPacket(I3dPacketState *, unsigned char *);
// Draws the parts of a model whose vertices are computed here (skinned or
// blended), up to 16 at a time: first the packet with the vertices of each
// one, into the draw's memory; then the tags and VIF codes that draw them.
void i3rItemEntryDrawBoneBatchUnsorted(const I3rItemEntry *theItem, I3dPacketState *thePacket,
                   const I3rItemEntry *theEnd, unsigned int theAddress,
                   unsigned int *theIndices, unsigned int theLinkValue,
                   const unsigned int theCount, unsigned char theFlag,
                   I3dDraw *theDraw, I3dRenderItemContext *theContext)
{
    I3dBatchPart parts[16];
    I3dDmaBuffer positions;
    I3dDmaBuffer normals;
    I3rItemEntry *entry;
    I3rItemEntry *end;
    I3dMatrix *matrices;
    unsigned int normalMode;
    unsigned int positionMode;
    int hasBlend;
    const I3dVector *color;
    long long address = (int)theAddress;

    entry = i3rItemGetPartsBegin((I3rItem *)theItem);
    end = i3rItemGetPartsEnd((I3rItem *)theItem);
    {
        unsigned long long *packet = i3dPacketStateBeginRawDmaPair(thePacket, 0, 0, (unsigned int)(__SIZE_TYPE__)theEnd);
        I3dGsWord *words = (I3dGsWord *)packet;

        words[1].m_value = 0;
        words[0].m_value = (address << 32) | 0x50000000ULL;
        packet += 2;
        i3dPacketStateFinishRawDmaPair(thePacket, packet);
    }
    matrices = theContext->m_partMatrices;
    normalMode = theContext->m_bindMatrixWords->m_word[0];
    positionMode = theContext->m_boneDescWords->m_word[0];
    hasBlend = theContext->m_hasBlend != 0;

    do {
        I3dBatchPart *part = parts;
        unsigned int out = i3dDrawGetWriteCursor(theDraw);
        int remaining = end - entry;
        I3rItemEntry *batchEnd = entry + ((unsigned int)remaining < 17U ? remaining : 16);
        unsigned long long *next;

        do {
            const I3rItemData *data;
            const I3rRenderItemLink *link;

            i3dDmaBufferInitFromRef(&positions, (const I3dDmaBufferRef *)entry->m_itemData[4].m_entries);
            i3dDmaBufferInitFromRef(&normals, (const I3dDmaBufferRef *)entry->m_itemData[2].m_entries);
            if (hasBlend) {
                data = &entry->m_itemData[5];
                out = i3dSkinWithMatrices(&positions, &normals, (unsigned long long *)(__SIZE_TYPE__)out,
                                    data->m_entries, data->m_entries + I3D_U24(data->m_typeAndCount),
                                    theContext->m_skinPosMatrices, theContext->m_skinNormMatrices);
            } else {
                data = &entry->m_itemData[5];
                out = i3dSkinWithBones(&positions, &normals, (unsigned long long *)(__SIZE_TYPE__)out,
                                    data->m_entries, data->m_entries + I3D_U24(data->m_typeAndCount),
                                    matrices, normalMode, positionMode);
            }
            out = (out + 0xF) & ~0xF;
            part->m_vertexPacket = (out << 4) >> 4;
            next = i3dDmaBufferWriteDmaUnpackTag(&normals, i3dDmaBufferWriteDmaUnpackTag(&positions, (unsigned long long *)(__SIZE_TYPE__)out,
                                                         0x1DC, 0), 0x22C, 0);
            next[1] = 0;
            next[0] = 0x60000000ULL;
            next += 2;
            out = (unsigned int)(__SIZE_TYPE__)next;
            link = entry->m_renderLink;
            ++entry;
            part->m_mode = link->m_drawMode;
            part->m_addresses = link->m_stripPackets;
            part->m_flag = theFlag;
            ++part;
        } while (entry != batchEnd);
        color = (const I3dVector *)&theContext->m_materialColor;

        i3dDrawSetWriteCursor(theDraw, (unsigned int)(__SIZE_TYPE__)next);
        {
            const I3dBatchPart *current;
            unsigned long long *packet = i3dPacketStateBeginRawPacket(thePacket, 0);

            for (current = parts; current != part; ++current) {
                packet = addCallTag(packet, current->m_vertexPacket, 0x50000000ULL);
                packet = addDrawWords(packet, *color, current->m_flag != 0, current->m_mode);
                packet = i3dWriteStripCallList(packet, (const signed char *)(__SIZE_TYPE__)theLinkValue, theIndices,
                                       (const unsigned int *)(__SIZE_TYPE__)current->m_addresses, theCount);
            }
            i3dPacketStateFinishRawPacket(thePacket, (unsigned char *)packet);
        }
    } while (entry != end);
}

// NON_MATCHING: 6 edits: the loads of theStage and theContext and the shift of theAddress come before the saved registers, not after (in the game the load of theStage weighs one cycle more)
#ifdef NON_MATCHING
void i3rItemEntryDrawBoneBatchSorted(const I3rItemEntry *theItem, I3dPacketState *thePacket,
                   const I3rItemEntry *theEnd, unsigned int theAddress,
                   unsigned int *theIndices, unsigned int theLinkValue,
                   unsigned int theCount, unsigned char theFlag,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    I3dBatchPart parts[16];
    I3dDmaBuffer positions;
    I3dDmaBuffer normals;
    I3dVector position ALIGNED(16);
    I3rItemEntry *entry;
    I3rItemEntry *end;
    I3dMatrix *matrices;
    unsigned int normalMode;
    unsigned int positionMode;
    I3dDraw *draw;
    I3dViewState *view;
    const I3dVector *color;

    entry = i3rItemGetPartsBegin((I3rItem *)theItem);
    end = i3rItemGetPartsEnd((I3rItem *)theItem);
    normalMode = theContext->m_bindMatrixWords->m_word[0];
    positionMode = theContext->m_boneDescWords->m_word[0];
    matrices = theContext->m_partMatrices;
    draw = theStage->m_draw;
    view = (I3dViewState *)((const I3dPointerWord *)&theStage->m_viewState)->m_pointer;

    do {
        I3dBatchPart *part = parts;
        unsigned long long *next;
        unsigned int out = i3dDrawGetWriteCursor(draw);
        int remaining = end - entry;
        I3rItemEntry *batchEnd = entry + ((unsigned int)remaining < 17U ? remaining : 16);

        do {
            i3dDmaBufferInitFromRef(&positions, (const I3dDmaBufferRef *)entry->m_itemData[4].m_entries);
            i3dDmaBufferInitFromRef(&normals, (const I3dDmaBufferRef *)entry->m_itemData[2].m_entries);
            {
                const I3rItemData *data = &entry->m_itemData[5];

                out = i3dSkinWithBones(&positions, &normals, (unsigned long long *)(__SIZE_TYPE__)out,
                                    data->m_entries, data->m_entries + I3D_U24(data->m_typeAndCount),
                                    matrices, normalMode, positionMode);
            }
            i3dComputeVertexCenter(&positions, position);
            i3dTransformVector(position, (const float (*)[4])theContext->m_unk94, position);
            part->m_depth = i3dViewStateComputeDepth(view, position);
            out = (out + 0xF) & ~0xF;
            part->m_vertexPacket = (out << 4) >> 4;
            next = i3dDmaBufferWriteDmaUnpackTag(&normals, i3dDmaBufferWriteDmaUnpackTag(&positions, (unsigned long long *)(__SIZE_TYPE__)out, 0x1DC, 0), 0x22C, 0);
            next[1] = 0;
            next[0] = 0x60000000ULL;
            next += 2;
            out = (unsigned int)(__SIZE_TYPE__)next;
            {
                const I3rRenderItemLink *link = entry->m_renderLink;

                part->m_mode = link->m_drawMode;
                part->m_addresses = link->m_stripPackets;
            }
            part->m_flag = theFlag;
            ++entry;
            ++part;
        } while (entry != batchEnd);
        color = (const I3dVector *)&theContext->m_materialColor;
        i3dDrawSetWriteCursor(draw, (unsigned int)(__SIZE_TYPE__)next);
        {
            const I3dBatchPart *current;

            for (current = parts; current != part; ++current) {
                unsigned long long *packet = i3dPacketStateBeginRawDmaPair(thePacket, depthKey(current->m_depth), 0,
                                                           (unsigned int)(__SIZE_TYPE__)theEnd);
                {
                    I3dGsWord *words = (I3dGsWord *)packet;

                    words[0].m_value = ((unsigned long long)theAddress << 32) | 0x50000000ULL;
                    words[1].m_value = 0;
                    words += 2;
                    packet = (unsigned long long *)words;
                }

                packet = addCallTag(packet, current->m_vertexPacket, 0x50000000ULL);
                packet = i3dWriteModelDrawCall(packet, *color, current->m_flag != 0, current->m_mode);
                packet = i3dWriteStripCallList(packet, (const signed char *)(__SIZE_TYPE__)theLinkValue, theIndices,
                                       (const unsigned int *)(__SIZE_TYPE__)current->m_addresses, theCount);
                i3dPacketStateFinishRawDmaPair(thePacket, packet);
            }
        }
    } while (entry != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3rItemEntryDrawBoneBatchSorted);
#endif

void i3rItemDrawShiftedUnsorted(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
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

    ctxVec = (const I3dVector *)&theContext->m_materialColor;
    entry = i3rItemGetPartsBegin(theItem);
    ctxMat = (const I3dVector *)&theContext->m_itemMatrix;
    end = i3rItemGetPartsEnd(theItem);
    packet = i3dPacketStateBeginRawDmaPair(thePacket, 0, 0, theSize);
    view = theStage->m_viewState;

    do {
        int vis;

        i3dMultiplyMatrix(localMatrix, (I3dVector *)ctxMat, (I3dVector *)entry->m_itemData[3].m_bounds->m_axes);
        vis = i3dViewStateClassifyBox(view, localMatrix);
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
            linkTag = ((unsigned long long)link->m_vertexPacket << 32) | 0x50000000ULL;
            __builtin_memcpy(&packet[1], &zero, sizeof(zero));
            packet[0] = linkTag;
            mode = link->m_drawMode;
            packet += 2;
            visFlag <<= 15;
            words = (unsigned int *)i3dPackDmaVifTag(packet, 4, 0x10, 0, 0x01000101, 0x6C038000);
            command = 0x190;
            __builtin_memcpy(&words[0], &command, sizeof(command));
            command = 0x3F4;
            __builtin_memcpy(&words[1], &command, sizeof(command));
            command = 0x3F2;
            __builtin_memcpy(&words[2], &command, sizeof(command));
            i3dCopyVectorQuad((float *)&words[4], *ctxVec);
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
            indexedAddresses = (const unsigned int *)(__SIZE_TYPE__)link->m_stripPackets;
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
    i3dPacketStateFinishRawDmaPair(thePacket, packet);
}

extern float i3dViewStateComputeDepth(const I3dViewState *theView, const I3dVector thePos);
// The visible parts of a model with its own depth each: one packet per part in
// the sorted list, which calls the textures (theAddress), the part's data and
// the chosen vertex buffers with DMA tags.
void i3rItemDrawShiftedInsideSorted(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
                   int theAddress, const unsigned int *theAddresses,
                   const signed char *theIndices, unsigned int theCount,
                   I3dRenderStage *theStage, I3dRenderItemContext *theContext)
{
    const I3rItemEntry *entry = i3rItemGetPartsBegin(theItem);
    const I3rItemEntry *end = i3rItemGetPartsEnd(theItem);
    I3dViewState *view = (I3dViewState *)((const I3dPointerWord *)&theStage->m_viewState)->m_pointer;
    const I3dVector *color = (const I3dVector *)&theContext->m_materialColor;
    const I3dVector *matrix = (const I3dVector *)&theContext->m_itemMatrix;

    do {
        I3dVector position;
        unsigned long long *packet;
        const I3rRenderItemLink *link;

        i3dTransformVector(position, matrix, entry->m_itemData[3].m_bounds->m_center);
        packet = i3dPacketStateBeginRawDmaPair(thePacket, depthKey(i3dViewStateComputeDepth(view, position)), 0, theSize);
        packet = addCallTag(packet, theAddress, 0x50000000ULL);
        link = entry->m_renderLink;
        packet = addCallTag(packet, link->m_vertexPacket, 0x50000000ULL);
        packet = addDrawWords(packet, *color, 0, link->m_drawMode);
        packet = addCalls(packet, theIndices, theAddresses,
                          (const unsigned int *)(__SIZE_TYPE__)link->m_stripPackets, theCount);
        i3dPacketStateFinishRawDmaPair(thePacket, packet);
    } while (++entry != end);
}

void i3rItemDrawShiftedClippedSorted(I3rItem *theItem, I3dPacketState *thePacket, unsigned int theSize,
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

        entry = i3rItemGetPartsBegin(first);
        theItem = first;
    }
    ctxVec = (const I3dVector *)&theContext->m_materialColor;
    ctxMat = (const I3dVector *)&theContext->m_itemMatrix;
    end = i3rItemGetPartsEnd(theItem);
    __builtin_memcpy(&view, &theStage->m_viewState, sizeof(view));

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

        i3dMultiplyMatrix(localMatrix, (I3dVector *)ctxMat, (I3dVector *)entry->m_itemData[3].m_bounds->m_axes);
        vis = i3dViewStateClassifyBox(view, localMatrix);
        if (vis == 0) {
            if (++entry == end) {
                return;
            }
            continue;
        }
        depth = i3dViewStateComputeDepth(view, localMatrix[3]);
        bits = *(int *)&depth;
        visFlag = (vis == 2);
        visFlag <<= 15;
        addressTag = (address << 32) | 0x50000000LL;
        packet = i3dPacketStateBeginRawDmaPair(thePacket, bits ^ ((bits >> 31) | 0x80000000U), 0, theSize);
        __builtin_memcpy(&packet[0], &addressTag, sizeof(addressTag));
        __builtin_memcpy(&packet[1], &zero, sizeof(zero));
        packet += 2;
        link = entry->m_renderLink;
        linkTag = ((unsigned long long)link->m_vertexPacket << 32) | 0x50000000ULL;
        __builtin_memcpy(&packet[1], &zero, sizeof(zero));
        packet[0] = linkTag;
        mode = link->m_drawMode;
        packet += 2;
        words = (unsigned int *)i3dPackDmaVifTag(packet, 4, 0x10, 0, 0x01000101, 0x6C038000);
        command = 0x190;
        __builtin_memcpy(&words[0], &command, sizeof(command));
        command = 0x3F4;
        __builtin_memcpy(&words[1], &command, sizeof(command));
        command = 0x3F2;
        __builtin_memcpy(&words[2], &command, sizeof(command));
        i3dCopyVectorQuad((float *)&words[4], *ctxVec);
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
        indexedAddresses = (const unsigned int *)(__SIZE_TYPE__)link->m_stripPackets;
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
        i3dPacketStateFinishRawDmaPair(thePacket, packet);
        if (++entry == end) {
            return;
        }
    }
}

unsigned long long *i3dWriteDebugStageSetup(unsigned long long *thePacket, const I3dRenderStage *theStage)
{
    unsigned long long *next = i3dPackViewDmaCall(thePacket, theStage);
    next = i3dPackFogDmaCall(next, theStage);
    return i3dPackAlphaBlendMode(next, 2);
}

int i3dRenderStageDrawDebugLine(I3dRenderStage *theStage, const I3dVector theStart,
                  const I3dVector theEnd, const I3dVector theColor)
{
    unsigned long long *packet;
    I3dVector points[2] ALIGNED(16);

    i3dRenderStageSetRenderNode(theStage, i3dRenderStageGetOwnRenderNode(theStage));
    packet = (unsigned long long *)(__SIZE_TYPE__)i3dRenderStageOpenRawKeyedColorPacket(theStage, 0);
    packet = i3dWriteDebugStageSetup(packet, theStage);
    i3dCopyVectorQuad(points[0], theStart);
    i3dCopyVectorQuad(points[1], theEnd);
    packet = i3dEmitClippedLineList(packet, theStage, i3dGetUnitMatrixPtr(), 2, theColor,
                            (const I3dVector *)points, 0);
    i3dRenderStageCloseRawColorPacket(theStage, packet);
    return 0;
}

int i3dRenderStageDrawDebugSphere(I3dRenderStage *theStage, const I3dMatrix theMatrix,
                  const I3dVector theVector, float theRadius)
{
    unsigned long long *packet;

    i3dRenderStageSetRenderNode(theStage, i3dRenderStageGetOwnRenderNode(theStage));
    packet = (unsigned long long *)(__SIZE_TYPE__)i3dRenderStageOpenRawKeyedColorPacket(theStage, 0);
    packet = i3dWriteDebugStageSetup(packet, theStage);
    packet = i3dEmitWireSpherePacket(packet, theStage, theMatrix, theVector, theRadius);
    i3dRenderStageCloseRawColorPacket(theStage, packet);
    return 0;
}

int i3dRenderStageDrawDebugBox(I3dRenderStage *theStage, const I3dMatrix theMatrix,
                  const I3dVector theCenter, const I3dVector theHalfExtents, const I3dVector theColor)
{
    unsigned long long *packet;

    i3dRenderStageSetRenderNode(theStage, i3dRenderStageGetOwnRenderNode(theStage));
    packet = (unsigned long long *)(__SIZE_TYPE__)i3dRenderStageOpenRawKeyedColorPacket(theStage, 0);
    packet = i3dWriteDebugStageSetup(packet, theStage);
    packet = i3dEmitWireBoxPacket(packet, theStage, theMatrix, theCenter, theHalfExtents, theColor);
    i3dRenderStageCloseRawColorPacket(theStage, packet);
    return 0;
}

int i3dRenderStageDrawDebugCube(I3dRenderStage *theStage, const I3dMatrix theLocalMatrix,
                  const I3dMatrix theWorldMatrix, const I3dVector theColor)
{
    unsigned long long *packet;

    i3dRenderStageSetRenderNode(theStage, i3dRenderStageGetOwnRenderNode(theStage));
    packet = (unsigned long long *)(__SIZE_TYPE__)i3dRenderStageOpenRawKeyedColorPacket(theStage, 0);
    packet = i3dWriteDebugStageSetup(packet, theStage);
    packet = i3dEmitUnitCubePacket(packet, theStage, theLocalMatrix, theWorldMatrix, theColor);
    i3dRenderStageCloseRawColorPacket(theStage, packet);
    return 0;
}

int i3dRenderStageSetRenderNode(I3dRenderStage *theStage, I3dRenderNode *theNode)
{
    theStage->m_activeNode = theNode;
    __builtin_memcpy(&theStage->m_activePacketState, &theNode->m_packetState, sizeof(theStage->m_activePacketState));
    return 0;
}

int i3dRenderStageSetLightState(I3dRenderStage *theStage, I3dLightState *theLight)
{
    theStage->m_lightState = theLight;
    return 0;
}

int i3dRenderStageSetFogState(I3dRenderStage *theStage, I3dFogState *theFog)
{
    theStage->m_fogState = theFog;
    return 0;
}

int i3dRenderStageSetViewState(I3dRenderStage *theStage, I3dViewState *theView)
{
    theStage->m_viewState = theView;
    return 0;
}

I3dRenderNode *i3dRenderStageGetOwnRenderNode(I3dRenderStage *theStage)
{
    return theStage->m_ownNode;
}

I3dRenderNode *i3dRenderStageGetActiveRenderNode(I3dRenderStage *theStage)
{
    return theStage->m_activeNode;
}

I3dLightState *i3dRenderStageGetLightState(I3dRenderStage *theStage)
{
    return theStage->m_lightState;
}

// The stage's fog as a number, 0 for none: its caller compares 64 bits.
unsigned long long i3dRenderStageGetFogStateBits(I3dRenderStage *theStage)
{
    return (__PTRDIFF_TYPE__)theStage->m_fogState;
}

I3dViewState *i3dRenderStageGetViewState(I3dRenderStage *theStage)
{
    return theStage->m_viewState;
}

unsigned int i3dRenderStageOpenSortedColorPacket(I3dRenderStage *theStage, float theDepth)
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
    return i3dPacketStateBeginAlignedDmaCall(theStage->m_activePacketState, sortKey ^ mask, 0);
}

unsigned int i3dRenderStageOpenKeyedColorPacket(I3dRenderStage *theStage, unsigned int theSortKey)
{
    return i3dPacketStateBeginAlignedDmaCall(theStage->m_activePacketState, theSortKey, 0);
}

int i3dRenderStageCloseColorPacket(I3dRenderStage *theStage, void *thePacketEnd)
{
    return i3dPacketStateFinishAlignedDmaCall(theStage->m_activePacketState, thePacketEnd);
}

unsigned int i3dRenderStageOpenRawDepthColorPacket(I3dRenderStage *theStage, float theDepth)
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
    return i3dPacketStateBeginRawDmaCall(theStage->m_activePacketState, sortKey ^ mask, 0);
}

unsigned int i3dRenderStageOpenRawKeyedColorPacket(I3dRenderStage *theStage, unsigned int theSortKey)
{
    return i3dPacketStateBeginRawDmaCall(theStage->m_activePacketState, theSortKey, 0);
}

int i3dRenderStageCloseRawColorPacket(I3dRenderStage *theStage, void *thePacketEnd)
{
    return i3dPacketStateFinishRawDmaCall(theStage->m_activePacketState, thePacketEnd);
}

unsigned int i3dRenderStageOpenStagePacket(I3dRenderStage *theStage)
{
    return i3dPacketStateBeginAlignedDmaCall(theStage->m_stagePacketState, 0, 0);
}

int i3dRenderStageCloseStagePacket(I3dRenderStage *theStage, void *thePacketEnd)
{
    return i3dPacketStateFinishAlignedDmaCall(theStage->m_stagePacketState, thePacketEnd);
}

unsigned int i3dRenderStageOpenRawStagePacket(I3dRenderStage *theStage)
{
    return i3dPacketStateBeginRawDmaCall(theStage->m_stagePacketState, 0, 0);
}

int i3dRenderStageCloseRawStagePacket(I3dRenderStage *theStage, void *thePacketEnd)
{
    return i3dPacketStateFinishRawDmaCall(theStage->m_stagePacketState, thePacketEnd);
}

unsigned int i3dRenderStageOpenFrontPacket(I3dRenderStage *theStage)
{
    return i3dPacketStateBeginAlignedDmaCall(theStage->m_stagePacketState, 2, 0);
}

int i3dRenderStageCloseFrontPacket(I3dRenderStage *theStage, void *thePacketEnd)
{
    return i3dPacketStateFinishAlignedDmaCall(theStage->m_stagePacketState, thePacketEnd);
}

unsigned int i3dRenderStageOpenRawFrontPacket(I3dRenderStage *theStage)
{
    return i3dPacketStateBeginRawDmaCall(theStage->m_stagePacketState, 2, 0);
}

int i3dRenderStageCloseRawFrontPacket(I3dRenderStage *theStage, void *thePacketEnd)
{
    return i3dPacketStateFinishRawDmaCall(theStage->m_stagePacketState, thePacketEnd);
}

int i3dRenderStageSetUserSlotFirst(I3dRenderStage *theStage, int theIndex, unsigned long long theValue)
{
    theStage->m_gsRegDefaults[theIndex].m_defaultBits = theValue;
    return 0;
}

int i3dRenderStageSetUserSlotSecond(I3dRenderStage *theStage, int theIndex, unsigned long long theValue)
{
    theStage->m_gsRegDefaults[theIndex].m_maskBits = theValue;
    return 0;
}

unsigned long long i3dRenderStageGetUserSlotFirst(const I3dRenderStage *theStage, int theIndex)
{
    return theStage->m_gsRegDefaults[theIndex].m_defaultBits;
}

unsigned long long i3dRenderStageGetUserSlotSecond(const I3dRenderStage *theStage, int theIndex)
{
    return theStage->m_gsRegDefaults[theIndex].m_maskBits;
}

I3dRenderNode *i3dRenderStageAcquireItemNode(I3dRenderStage *theStage, const I3rItem *theItem,
                              const I3rRenderItemAdjustment *theAdjustment)
{
    I3dRenderNodeParams params;
    unsigned int indices[16] ALIGNED(16);
    unsigned int count = 0;
    const I3rItemData *list = theItem->m_data;
    unsigned int size = I3D_U24(list->m_typeAndCount);
    const I3rRenderItemInfo *info = theItem->m_info;

    if (size != 0) {
        const I3rItemEntry *entry = list->m_entries;
        const I3rItemEntry *end = entry + size;
        do {
            const I3rRenderItemEntryData *data = entry->m_renderData;
            unsigned int index = data->m_texIndex;
            ++entry;
            if (index != (unsigned int)-1) {
                indices[count++] = index;
            }
        } while (entry != end);
    }

    float base = info->m_sortDepth;
    const unsigned int *indexList = indices;
    __builtin_memcpy(&params.m_texIndices, &indexList, sizeof(indexList));
    __builtin_memcpy(&params.m_texCount, &count, sizeof(count));
    params.m_depth = base;
    params.m_sortMode = info->m_sortMode;
    params.m_sortOrder = info->m_sortOrder;
    params.m_unk14 = info->m_unk04;
    if (theAdjustment != 0) {
        params.m_depth = base + theAdjustment->m_depthBias;
    }
    return i3dRenderStageReserveRenderNode(theStage, &params);
}

static __inline__ int sameKeys(const I3dRenderNode *theNode, const float *theDepth,
                                const unsigned int *theKeys, unsigned int theCount,
                                unsigned int theArg0C, unsigned int theArg10, unsigned int theArg14)
{
    const unsigned int *keys;
    unsigned int i;

    if (theNode->m_depth != *theDepth || theNode->m_texCount != theCount || theNode->m_sortMode != theArg0C
        || theNode->m_sortOrder != theArg10 || theNode->m_unk34 != theArg14) {
        return 0;
    }
    keys = theNode->m_texIndices;
    for (i = 0; i < theCount; i++) {
        if (keys[i] != theKeys[i]) {
            return 0;
        }
    }
    return 1;
}

// Finds the stage's node for theParams (a hash table, most recent first) or
// makes one, and queues it with its depth as the sort key.
I3dRenderNode *i3dRenderStageReserveRenderNode(I3dRenderStage *theStage, const I3dRenderNodeParams *theParams)
{
    unsigned int count = theParams->m_texCount;
    unsigned int depth = *(const unsigned int *)&theParams->m_depth;
    unsigned int arg10 = theParams->m_sortOrder;
    unsigned int arg0C = theParams->m_sortMode;
    unsigned int arg14 = theParams->m_unk14;
    const unsigned int *keys = theParams->m_texIndices;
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
            if (hash == node->m_hash
                && (unsigned char)sameKeys(node, &theParams->m_depth, keys, count, arg0C, arg10, arg14)) {
                if (node != first) {
                    i3dRenderNodeMoveAfter(node, first);
                    theStage->m_nodes[index] = node;
                }
                result = node;
                return result;
            }
            node = node->m_next;
        } while (node != first);
    }

    node = (I3dRenderNode *)i3dDrawAllocTailQuadwords(theStage->m_draw, 4);
    i3dRenderNodeInitNode(node, theStage, theParams, hash);
    if (first) {
        i3dRenderNodeLinkAfter(node, first);
    }
    theStage->m_nodes[index] = node;

    command = (I3dPacketCommand *)i3dDrawAllocTailQuadwords(theStage->m_draw, 1);
    result = node;
    key = *(const int *)&theParams->m_depth;
    /* the list is volatile, as in appendCommand() */
    stage->m_tail->m_next = (I3dPacketCommand *)command;
    command->m_unk08 = (unsigned int)(__SIZE_TYPE__)node;
    stage->m_tail = (I3dPacketCommand *)command;
    command->m_sortKey = key ^ ((key >> 31) | 0x80000000);
    theStage->m_commandCount++;
    return result;
}

// A new stage inside theStage, drawn at theDepth.
I3dRenderStage *i3dRenderStageCreateChildStage(I3dRenderStage *theStage, float theDepth)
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
    if (theStage->m_childPacketState == 0) {
        theStage->m_childPacketState = i3dDrawCreatePacketState(theStage->m_draw, 1, 1, 0);
        i3dPacketStateQueueChildState(theStage->m_stagePacketState, 3, theStage->m_childPacketState);
    }
    stage = (I3dRenderStage *)i3dDrawAllocTailQuadwords(theStage->m_draw, 0xE6);
    i3dRenderStageInitRenderStage(stage, theStage->m_draw);
    bits = key.i;
    signBit = 0x80000000U;
    mask = (bits >> 31) | signBit;
    i3dPacketStateQueueChildState(theStage->m_childPacketState, bits ^ mask, stage->m_stagePacketState);
    return stage;
}

// Adds an end mark to a stage, sorted at theDepth: a command without a node.
// The bits of the depth are flipped so that they compare as an unsigned int.
int i3dRenderStageInsertDepthMarker(I3dRenderStage *theStage, float theDepth)
{
    I3dPacketCommand *command = (I3dPacketCommand *)i3dDrawAllocTailQuadwords(theStage->m_draw, 1);
    unsigned int key = *(const int *)&theDepth;

    key ^= ((int)key >> 31) | 0x80000000U;
    command->m_unk08 = 0;
    theStage->m_tail->m_next = command;
    command->m_sortKey = key;
    theStage->m_tail = command;
    ++theStage->m_commandCount;
    return 0;
}

int i3dRenderStageInitRenderStage(I3dRenderStage *theStage, I3dDraw *theDraw)
{
    I3dRenderNodeParams params;
    I3dPacketState *packets = i3dDrawCreatePacketState(theDraw, 1, 1, 0);
    I3dRenderNode *node;
    unsigned int index;

    i3dPacketStateResetPacketLinks((I3dPacketState *)theStage);
    theStage->m_commandCount = 0;
    for (index = 0; index < 256; ++index) {
        theStage->m_nodes[index] = 0;
    }
    for (index = 0; index < 256; ++index) {
        theStage->m_batches[index].m_first = 0;
    }
    theStage->m_draw = theDraw;
    theStage->m_stagePacketState = packets;
    theStage->m_childPacketState = 0;
    theStage->m_activeNode = 0;
    theStage->m_lightState = 0;
    theStage->m_fogState = 0;
    theStage->m_viewState = 0;
    for (index = 0; index < 0x62; ++index) {
        theStage->m_gsRegDefaults[index].m_defaultBits = 0;
        theStage->m_gsRegDefaults[index].m_maskBits = 0;
    }

    i3dPacketStateQueueStageCallback(packets, 1, i3dRenderStageFlushTextureBatches, theStage, 0);
    i3dRenderNodeParamsClearNodeParams(&params);
    params.m_depth = 0.0f;
    params.m_texIndices = 0;
    params.m_texCount = 0;
    params.m_sortMode = 0;
    params.m_sortOrder = 0;
    params.m_unk14 = 0;
    node = i3dRenderStageReserveRenderNode(theStage, &params);
    __builtin_memcpy(&theStage->m_ownNode, &node, sizeof(node));
    theStage->m_activeNode = theStage->m_ownNode;
    __builtin_memcpy(&theStage->m_activePacketState, &theStage->m_activeNode->m_packetState, sizeof(theStage->m_activePacketState));
    return 0;
}

void i3dPacketStateResetPacketLinks(I3dPacketState *theState)
{
    theState->m_unk00 = 0;
    theState->m_head = 0;
    theState->m_unk08 = 0;
    theState->m_tail = (I3dPacketCommand *)theState;
}

/* Makes a command the last of the state's list and counts it. The game stores
   the tail before it loads the count in all twelve functions that queue a
   command, which this compiler only does for volatile accesses. */
static __inline__ void appendCommand(volatile I3dPacketState *theState, I3dPacketCommand *theCommand)
{
    theState->m_tail = theCommand;
    ++theState->m_commandCount;
}

// Opens a packet: takes an entry from the end of the frame's buffer, appends
// it to the list under its sort key and returns where its data starts, the
// next address aligned to a cache line pair.
unsigned long long *i3dPacketStateBeginAlignedPacket(I3dPacketState *theState, unsigned int theSortKey)
{
    I3dDraw *draw = theState->m_draw;
    I3dPacketEntry *entry = (I3dPacketEntry *)draw->m_tailCursor;
    I3dPacketCommand *tail;
    unsigned int start;

    --entry;
    draw->m_tailCursor = (unsigned char *)entry;
    theState->m_openEntry = entry;
    tail = theState->m_tail;
    start = draw->m_writeCursor;
    entry->m_sortKey = theSortKey;
    tail->m_next = (I3dPacketCommand *)entry;
    *(I3dPacketEntry **)&theState->m_tail = entry;
    start += 0x7F;
    start &= ~0x7FU;
    start <<= 4;
    start >>= 4;
    I3D_WHOLE(start);
    entry->m_packetStart = start;
    ++theState->m_commandCount;
    return (unsigned long long *)(__SIZE_TYPE__)start;
}

int i3dPacketStateFinishAlignedPacket(I3dPacketState *theState, unsigned char *thePacketEnd)
{
    I3dPacketEntry *entry = theState->m_openEntry;
    unsigned int end = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    unsigned int aligned = (end + 0x8F) & ~0x7Fu;
    register unsigned int segment PS2_REG("$14") = I3D_UNCACHED;
    unsigned int address = ((aligned << 4) >> 4) | segment;
    register I3dDraw *buffer PS2_REG("$14");

    theState->m_byteCount += end - entry->m_packetStart;
    __builtin_memcpy(&entry->m_packetEnd, &end, sizeof(end));
    buffer = theState->m_draw;
    buffer->m_writeCursor = address;
    return 0;
}

unsigned long long *i3dPacketStateBeginRawPacket(I3dPacketState *theState, unsigned int theSortKey)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_draw;
    register unsigned char *end PS2_REG("$14") = draw->m_tailCursor;
    unsigned char *newEnd;
    I3dPacketEntry *entry;
    I3dPacketCommand *command;
    register I3dPacketCommand *tail PS2_REG("$12");
    unsigned int start;

    end -= sizeof(*entry);
    newEnd = end;
    entry = (I3dPacketEntry *)end;
    command = (I3dPacketCommand *)entry;
    __builtin_memcpy(&draw->m_tailCursor, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_openEntry, &entry, sizeof(entry));
    tail = theState->m_tail;
    start = draw->m_writeCursor;
    __builtin_memcpy(&entry->m_sortKey, &theSortKey, sizeof(theSortKey));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    __builtin_memcpy(&entry->m_packetStart, &start, sizeof(start));
    appendCommand(theState, command);
    return (unsigned long long *)(__SIZE_TYPE__)start;
}

int i3dPacketStateFinishRawPacket(I3dPacketState *theState, unsigned char *thePacketEnd)
{
    volatile I3dPacketState *state = theState;
    volatile I3dPacketEntry *entry = state->m_openEntry;
    I3dDraw *draw;
    unsigned int used = state->m_byteCount;

    used += (unsigned int)(__SIZE_TYPE__)thePacketEnd - entry->m_packetStart;
    state->m_byteCount = used;
    entry->m_packetEnd = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    draw = state->m_draw;
    thePacketEnd += 0x10;
    draw->m_writeCursor = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    return 0;
}

unsigned int i3dPacketStateBeginAlignedDmaPair(I3dPacketState *theState, unsigned int theSortKey,
                                  unsigned int theSlot, unsigned int theTag)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_draw;
    register unsigned char *end PS2_REG("$14") = draw->m_tailCursor;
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
    __builtin_memcpy(&draw->m_tailCursor, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_openEntry, &lastEntry, sizeof(lastEntry));
    address = draw->m_writeCursor;
    address += 0x7F;
    __builtin_memcpy(&entry->m_cacheIndex, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&entry->m_tagAddress, &theTag, sizeof(theTag));
    callback = i3dExecCachedDmaPair;
    mask = ~0x7FU;
    command = &entry->m_command;
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    address &= mask;
    command->m_callback = callback;
    address <<= 4;
    address >>= 4;
    I3D_WHOLE(address);
    dmaAddress = (const void *)(__SIZE_TYPE__)address;
    __builtin_memcpy(&entry->m_packetStart, &dmaAddress, sizeof(dmaAddress));
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    tail = theState->m_tail;
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
    return address;
}

int i3dPacketStateFinishAlignedDmaPair(I3dPacketState *theState, unsigned char *thePacketEnd)
{
    I3dPacketExtendedEntry *entry = (I3dPacketExtendedEntry *)theState->m_openEntry;
    unsigned int end = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    unsigned int aligned = (end + 0x8F) & ~0x7Fu;
    register unsigned int segment PS2_REG("$14") = I3D_UNCACHED;
    unsigned int address = ((aligned << 4) >> 4) | segment;
    register I3dDraw *buffer PS2_REG("$14");

    theState->m_byteCount += end - entry->m_packetStart;
    __builtin_memcpy(&entry->m_packetEnd, &end, sizeof(end));
    buffer = theState->m_draw;
    buffer->m_writeCursor = address;
    return 0;
}

unsigned long long *i3dPacketStateBeginRawDmaPair(I3dPacketState *theState, unsigned int theSortKey,
                                  unsigned int theSlot, unsigned int theTag)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_draw;
    register unsigned char *end PS2_REG("$14") = draw->m_tailCursor;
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
    __builtin_memcpy(&draw->m_tailCursor, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_openEntry, &lastEntry, sizeof(lastEntry));
    start = (unsigned long long *)(__SIZE_TYPE__)draw->m_writeCursor;
    dmaAddress = start;
    callback = i3dExecCachedDmaPair;
    __builtin_memcpy(&entry->m_cacheIndex, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&entry->m_tagAddress, &theTag, sizeof(theTag));
    __builtin_memcpy(&entry->m_packetStart, &dmaAddress, sizeof(dmaAddress));
    entry->m_command.m_callback = callback;
    command = &entry->m_command;
    tail = theState->m_tail;
    command->m_sortKey = theSortKey;
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
    return start;
}

int i3dPacketStateFinishRawDmaPair(I3dPacketState *theState, unsigned long long *thePacketEnd)
{
    volatile I3dPacketState *state = theState;
    volatile I3dPacketDmaPair *entry = (I3dPacketDmaPair *)state->m_openEntry;
    I3dDraw *draw;
    unsigned int used = state->m_byteCount;

    used += (unsigned int)(__SIZE_TYPE__)thePacketEnd - (unsigned int)(__SIZE_TYPE__)entry->m_packetStart;
    state->m_byteCount = used;
    entry->m_packetEnd = thePacketEnd;
    draw = state->m_draw;
    thePacketEnd += 2;
    draw->m_writeCursor = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    return 0;
}

unsigned int i3dPacketStateBeginAlignedDmaCall(I3dPacketState *theState, unsigned int theSortKey, unsigned int theSlot)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_draw;
    register unsigned int mask PS2_REG("$14") = ~0x7FU;
    register unsigned char *end PS2_REG("$13") = draw->m_tailCursor;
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
    __builtin_memcpy(&draw->m_tailCursor, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_openEntry, &lastEntry, sizeof(lastEntry));
    address = *(unsigned int *)&draw->m_writeCursor + 0x7F;
    __builtin_memcpy(&entry->m_cacheIndex, &theSlot, sizeof(theSlot));
    address &= mask;
    command = &entry->m_command;
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    address <<= 4;
    callback = i3dExecDirectDmaCall;
    address >>= 4;
    I3D_WHOLE(address);
    command->m_callback = callback;
    dmaAddress = (const void *)(__SIZE_TYPE__)address;
    __builtin_memcpy(&entry->m_packetStart, &dmaAddress, sizeof(dmaAddress));
    tail = theState->m_tail;
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
    return address;
}

int i3dPacketStateFinishAlignedDmaCall(I3dPacketState *theState, void *thePacketEnd)
{
    register I3dPacketDmaCall *entry PS2_REG("$13") = (I3dPacketDmaCall *)theState->m_openEntry;
    unsigned long long *packetEnd = (unsigned long long *)thePacketEnd;
    unsigned int end = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    register unsigned int aligned PS2_REG("$15") = end + 0x8F;
    register unsigned int mask PS2_REG("$14") = ~0x7FU;
    register int result PS2_REG("$2") = 0;
    register unsigned int start PS2_REG("$12");
    register I3dDraw *draw PS2_REG("$11");
    register unsigned int segment PS2_REG("$14");
    register unsigned int used PS2_REG("$13");

    __builtin_memcpy(&entry->m_packetEnd, &packetEnd, sizeof(packetEnd));
    aligned &= mask;
    start = (unsigned int)(__SIZE_TYPE__)entry->m_packetStart;
    draw = theState->m_draw;
    segment = I3D_UNCACHED;
    used = theState->m_byteCount;
    used += end - start;
    theState->m_byteCount = used;
    draw->m_writeCursor = ((aligned << 4) >> 4) | segment;
    return result;
}

unsigned int i3dPacketStateBeginRawDmaCall(I3dPacketState *theState, unsigned int theSortKey, unsigned int theSlot)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_draw;
    register unsigned char *end PS2_REG("$14") = draw->m_tailCursor;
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
    __builtin_memcpy(&draw->m_tailCursor, &newEnd, sizeof(newEnd));
    __builtin_memcpy(&theState->m_openEntry, &lastEntry, sizeof(lastEntry));
    start = draw->m_writeCursor;
    dmaAddress = (const void *)(__SIZE_TYPE__)start;
    callback = i3dExecDirectDmaCall;
    __builtin_memcpy(&entry->m_cacheIndex, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&entry->m_packetStart, &dmaAddress, sizeof(dmaAddress));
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

int i3dPacketStateFinishRawDmaCall(I3dPacketState *theState, void *thePacketEnd)
{
    register I3dPacketDmaCall *entry PS2_REG("$13") = (I3dPacketDmaCall *)theState->m_openEntry;
    unsigned long long *packetEnd = (unsigned long long *)thePacketEnd;
    register unsigned int start PS2_REG("$15");
    unsigned int length;
    register unsigned int used PS2_REG("$14");
    register I3dDraw *draw PS2_REG("$13");

    __builtin_memcpy(&entry->m_packetEnd, &packetEnd, sizeof(packetEnd));
    start = (unsigned int)(__SIZE_TYPE__)entry->m_packetStart;
    used = theState->m_byteCount;
    length = (unsigned int)(__SIZE_TYPE__)thePacketEnd - start;
    draw = theState->m_draw;
    used += length;
    thePacketEnd = (unsigned long long *)thePacketEnd + 2;
    theState->m_byteCount = used;
    draw->m_writeCursor = (unsigned int)(__SIZE_TYPE__)thePacketEnd;
    return 0;
}

int i3dPacketStateAppendPacketChain(I3dPacketState *theDestination, I3dPacketState *theSource)
{
    register unsigned int sourceCount PS2_REG("$15") = theSource->m_commandCount;

    if (sourceCount != 0) {
        I3dPacketCommand *sourceHead;
        register I3dPacketCommand *first PS2_REG("$15") = (sourceHead = theSource->m_head);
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
        count = theDestination->m_commandCount;
        addedCount = theSource->m_commandCount;
        used = theDestination->m_byteCount;
        addedBytes = theSource->m_byteCount;
        count += addedCount;
        theDestination->m_commandCount = count;
        used += addedBytes;
        theSource->m_head = 0;
        theDestination->m_byteCount = used;
        theSource->m_tail = (I3dPacketCommand *)theSource;
        theSource->m_commandCount = 0;
        theSource->m_byteCount = 0;
    }
    return 0;
}

void i3dRadixBucketForward(I3dPacketBucket *theBuckets, I3dPacketCommand *theCommand, unsigned int theShift)
{
    while (theCommand != 0) {
        I3dPacketBucket *bucket = &theBuckets[(theCommand->m_sortKey >> theShift) & 0xFF];
        I3dPacketCommand *tail = bucket->m_tail;

        bucket->m_tail = theCommand;
        tail->m_next = theCommand;
        theCommand = theCommand->m_next;
    }
}

void i3dRadixBucketReverse(I3dPacketBucket *theBuckets, I3dPacketCommand *theCommand, unsigned int theShift)
{
    while (theCommand != 0) {
        I3dPacketBucket *bucket = &theBuckets[(~theCommand->m_sortKey >> theShift) & 0xFF];
        I3dPacketCommand *tail = bucket->m_tail;

        bucket->m_tail = theCommand;
        tail->m_next = theCommand;
        theCommand = theCommand->m_next;
    }
}

I3dPacketList *i3dRadixSortPackets(I3dPacketList *theList, int theMode)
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

        dst = (I3dPacketBucket *)(SCRATCHPAD + ((i & 1) << 13));
        end = dst + 256;
        src = (I3dPacketBucket *)(SCRATCHPAD + ((~i & 1) << 13));
        for (p = dst; p < end; p++) {
            p->m_head = 0;
            p->m_tail = (I3dPacketCommand *)p;
        }
        switch (theMode) {
        case 1:
            if (i == 0) {
                i3dRadixBucketForward(dst, (I3dPacketCommand *)theList, 0);
            } else {
                I3dPacketBucket *s;

                for (s = src; s < src + 256; s++) {
                    if (s->m_head != 0) {
                        s->m_tail->m_next = 0;
                        i3dRadixBucketForward(dst, s->m_head, i * 8);
                    }
                }
            }
            break;
        case 2:
            if (i == 0) {
                i3dRadixBucketReverse(dst, (I3dPacketCommand *)theList, 0);
            } else {
                I3dPacketBucket *s;

                for (s = src; s < src + 256; s++) {
                    if (s->m_head != 0) {
                        s->m_tail->m_next = 0;
                        i3dRadixBucketReverse(dst, s->m_head, i * 8);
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

/* An entry of the table a packet list is sorted in, on the scratchpad. */
typedef struct I3dPacketSortEntry {
    union { unsigned int m_sortKey; };
    union { I3dPacketCommand *m_command; };
} I3dPacketSortEntry;

// Sorts a list of packets by their keys, ascending (1) or descending (2), with
// a bubble sort that goes up and down; any other mode keeps the order.
I3dPacketList *i3dBubbleSortPackets(I3dPacketList *theList, int theMode)
{
    I3dPacketCommand *command = (I3dPacketCommand *)theList;
    I3dPacketSortEntry *entries;
    I3dPacketSortEntry *low;
    I3dPacketSortEntry *high;
    I3dPacketSortEntry *last; /* The last entry that a pass exchanged. */
    I3dPacketCommand *first;
    int count;
    int i;

    if (command->m_next == 0) {
        return theList;
    }
    entries = (I3dPacketSortEntry *)SCRATCHPAD;
    {
        int n = 0;

        while (command != 0) {
            entries[n].m_sortKey = command->m_sortKey;
            entries[n].m_command = command;
            ++n;
            command = command->m_next;
        }
        count = n;
    }
    low = entries;
    high = &entries[count - 1];
    switch (theMode) {
    case 1: {
        I3dPacketSortEntry *entry;

        for (;;) {
            last = 0;
            entry = low;
            if (entry < high) {
                do {
                    if (entry[0].m_sortKey > entry[1].m_sortKey) {
                        I3dPacketSortEntry saved = entry[0];

                        entry[0] = entry[1];
                        entry[1] = saved;
                        last = entry;
                    }
                    ++entry;
                } while (entry < high);
            }
            high = last;
            if (high == 0) {
                break;
            }
            last = 0;
            entry = high;
            if (low < entry) {
                do {
                    I3dPacketSortEntry *previous = entry - 1;

                    if (entry->m_sortKey < previous->m_sortKey) {
                        I3dPacketSortEntry saved = *entry;

                        *entry = *previous;
                        *previous = saved;
                        last = entry;
                    }
                    entry = previous;
                } while (low < entry);
            }
            low = last;
            if (low == 0) {
                break;
            }
        }
        break;
    }
    case 2: {
        I3dPacketSortEntry *entry;

        for (;;) {
            last = 0;
            entry = low;
            if (entry < high) {
                do {
                    if (entry[0].m_sortKey < entry[1].m_sortKey) {
                        I3dPacketSortEntry saved = entry[0];

                        entry[0] = entry[1];
                        entry[1] = saved;
                        last = entry;
                    }
                    ++entry;
                } while (entry < high);
            }
            high = last;
            if (high == 0) {
                break;
            }
            last = 0;
            entry = high;
            if (low < entry) {
                do {
                    I3dPacketSortEntry *previous = entry - 1;

                    if (entry->m_sortKey > previous->m_sortKey) {
                        I3dPacketSortEntry saved = *entry;

                        *entry = *previous;
                        *previous = saved;
                        last = entry;
                    }
                    entry = previous;
                } while (low < entry);
            }
            low = last;
            if (low == 0) {
                break;
            }
        }
        break;
    }
    }
    first = entries[0].m_command;
    for (i = 0; i <= count - 2; ++i) {
        entries[i].m_command->m_next = entries[i + 1].m_command;
    }
    entries[count - 1].m_command->m_next = 0;
    return (I3dPacketList *)first;
}

// The first entry of D_003031F0: the packets stay in the order they came in.
I3dPacketList *i3dKeepPacketListOrder(I3dPacketList *theList, int theMode, int theUnk, unsigned int theCount)
{
    return theList;
}

I3dPacketList *i3dDispatchPacketSort(I3dPacketList *theList, int theMode, int theUnk, unsigned int theCount)
{
    return i3dSortPacketChain(theList, theMode, theUnk, theCount);
}

int i3dPacketStateCommitSortedPackets(I3dPacketState *theState)
{
    if (theState->m_commandCount != 0) {
        I3dPacketCommand *const next = 0;
        I3dPacketList *list;

        __builtin_memcpy(&theState->m_tail->m_next, &next, sizeof(next));
        list = D_003031F0[theState->m_sortMode]((I3dPacketList *)theState->m_head,
                                            theState->m_sortOrder, theState->m_unk1C,
                                            theState->m_commandCount);
        theState->m_head = (I3dPacketCommand *)list;
    }
    return 0;
}

I3dPacketList *i3dSortPacketChain(I3dPacketList *theList, int theMode, int theUnk, unsigned int theCount)
{
    I3dPacketList *result;

    if (theCount < 32) {
        result = i3dBubbleSortPackets(theList, theMode);
    } else {
        result = i3dRadixSortPackets(theList, theMode);
    }
    return result;
}

int i3dPacketStateSetupPacketState(I3dPacketState *theState, I3dDraw *theDraw, int theMode,
                  int theArg2, int theArg3)
{
    i3dPacketStateResetPacketLinks(theState);
    theState->m_draw = theDraw;
    theState->m_sortMode = theMode;
    theState->m_sortOrder = theArg2;
    theState->m_unk1C = theArg3;
    theState->m_openEntry = 0;
    theState->m_commandCount = 0;
    theState->m_byteCount = 0;
    return 0;
}

int i3dExecChildStateCommand(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketCall *call = (I3dPacketCall *)theCommand;

    i3dPacketContextBuildDmaChain(theContext, call->m_childState);
    return 0;
}

int i3dStopCommandHandler(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    return 1;
}

int i3dExecSlotJumpCommand(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketCursor *cursor = &theContext->m_packetCursor;
    I3dPacketDmaPair *call = (I3dPacketDmaPair *)theCommand;
    unsigned int slot = call->m_cacheIndex;
    unsigned int tag = call->m_tagAddress;

    if (tag != cursor->m_cachedTags[slot]) {
        /* one variable for the free space, before and after the tag */
        unsigned long long *packet;
        unsigned long long *next;
        unsigned long long *previous;
        register int physical PS2_REG("$15");
        register unsigned long long flag PS2_REG("$14");

        cursor->m_cachedTags[slot] = tag;
        packet = (unsigned long long *)(__SIZE_TYPE__)i3dDrawGetWriteCursor((I3dDraw *)theContext);
        physical = (int)((unsigned int)(__SIZE_TYPE__)packet << 4);
        previous = cursor->m_prevTag;
        physical = (int)((unsigned int)physical >> 4);
        previous[1] = 0;
        flag = 0x20000000;
        previous[0] = ((unsigned long long)physical << 32) | flag;
        packet[0] = ((unsigned long long)(int)tag << 32) | 0x50000000;
        packet[1] = 0;
        next = packet + 2;
        packet = next;
        packet += 2;
        i3dDrawSetWriteCursor((I3dDraw *)theContext, (unsigned int)(__SIZE_TYPE__)packet);
        cursor->m_prevTag = next;
    }
    return 0;
}

// A packet that needs a texture in a slot: when the slot holds another one the
// chain goes through the upload (m_unk14) first, then to the packet (m_unk18).
int i3dExecCachedDmaPair(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketCursor *cursor = &theContext->m_packetCursor;
    I3dPacketDmaPair *call = (I3dPacketDmaPair *)theCommand;
    unsigned int slot = call->m_cacheIndex;
    unsigned int tag = call->m_tagAddress;
    unsigned long long *previous = cursor->m_prevTag;
    unsigned int address;

    if (tag != cursor->m_cachedTags[slot]) {
        unsigned long long *packet;
        register unsigned long long *next PS2_REG("$12");
        register int physical PS2_REG("$15");
        register int target PS2_REG("$14");
        register unsigned long long flag PS2_REG("$11");
        register unsigned long long link PS2_REG("$15");

        cursor->m_cachedTags[slot] = tag;
        packet = (unsigned long long *)(__SIZE_TYPE__)i3dDrawGetWriteCursor((I3dDraw *)theContext);
        physical = ((unsigned int)(__SIZE_TYPE__)packet << 4) >> 4;
        previous[1] = 0;
        flag = 0x20000000;
        previous[0] = ((unsigned long long)physical << 32) | flag;
        packet[0] = ((unsigned long long)(int)tag << 32) | 0x50000000;
        packet[1] = 0;
        next = packet;
        next += 2;
        address = (unsigned int)(__SIZE_TYPE__)call->m_packetStart;
        target = (address << 4) >> 4;
        next[1] = 0;
        link = (unsigned long long)target << 32;
        link |= flag;
        next[0] = link;
        previous = call->m_packetEnd;
        i3dDrawSetWriteCursor((I3dDraw *)theContext, (unsigned int)(__SIZE_TYPE__)(next + 2));
    } else {
        register int target PS2_REG("$14") = (unsigned int)(__SIZE_TYPE__)call->m_packetStart;
        register unsigned int shifted PS2_REG("$15");
        register int physical PS2_REG("$14");

        previous[1] = 0;
        shifted = target;
        shifted <<= 4;
        physical = shifted;
        physical = (unsigned int)physical >> 4;
        previous[0] = ((unsigned long long)physical << 32) | 0x20000000;
        previous = call->m_packetEnd;
    }
    cursor->m_prevTag = previous;
    return 0;
}

// Forgets the texture of a slot, so the next command sends it again.
int i3dClearCursorSlot(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketDmaPair *call = (I3dPacketDmaPair *)theCommand;
    I3dPacketCursor *cursor = &theContext->m_packetCursor;

    cursor->m_cachedTags[call->m_cacheIndex] = 0;
    return 0;
}

int i3dExecDirectDmaCall(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketCursor *cursor = &theContext->m_packetCursor;
    volatile I3dPacketDmaCall *call = (I3dPacketDmaCall *)theCommand;
    volatile unsigned long long *tag;
    register int physical PS2_REG("$14");
    register unsigned long long value PS2_REG("$15");
    register unsigned long long *end PS2_REG("$13");
    /* the cursor moved by the slot's words: its first slot is the call's */
    I3dPacketCursor *slot = (I3dPacketCursor *)(call->m_cacheIndex * sizeof(cursor->m_cachedTags[0]) + (__SIZE_TYPE__)cursor);

    tag = cursor->m_prevTag;
    *(volatile unsigned int *)slot->m_cachedTags = 0;
    physical = ((unsigned int)(__SIZE_TYPE__)call->m_packetStart << 4) >> 4;
    tag[1] = 0;
    value = (unsigned long long)physical << 32;
    value |= 0x20000000;
    tag[0] = value;
    end = call->m_packetEnd;
    cursor->m_prevTag = end;
    return 0;
}

int i3dExecPrintCommand(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketPrint *print = (I3dPacketPrint *)theCommand;

    i3dPrintf(print->m_format);
    return 0;
}

int i3dExecCallbackCommand(I3dPacketContext *theContext, I3dPacketCommand *theCommand)
{
    I3dPacketCallback *callback = (I3dPacketCallback *)theCommand;

    return callback->m_func(callback->m_stage, callback->m_param) != 0;
}

int i3dPacketContextBuildDmaChain(I3dPacketContext *theContext, I3dPacketState *theState)
{
    I3dPacketCursor *cursor = &theContext->m_packetCursor;
    register int single PS2_REG("$14") = 1;
    I3dPacketCommand *command;
    int done;

    if (theState->m_sortOrder == single) {
        i3dPacketStateQueueStopMarker(theState, (unsigned int)-1);
    } else {
        i3dPacketStateQueueStopMarker(theState, 0);
    }
    i3dPacketStateCommitSortedPackets(theState);
    command = theState->m_head;

    do {
        unsigned int address = command->m_unk08;
        unsigned long long *packet = cursor->m_prevTag;

        if (address != 0) {
            do {
                const I3dPacketEntry *entry = (const I3dPacketEntry *)command;
                register int physical PS2_REG("$15") = (address << 4) >> 4;

                packet[1] = 0;
                packet[0] = ((unsigned long long)physical << 32) | 0x20000000;
                packet = (unsigned long long *)(__SIZE_TYPE__)entry->m_packetEnd;
                command = command->m_next;
                address = command->m_unk08;
            } while (address != 0);
        }
        __builtin_memcpy(&cursor->m_prevTag, &packet, sizeof(packet));
        done = command->m_callback(theContext, command);
        command = command->m_next;
    } while (done == 0);
    return 0;
}

// Starts the drawing of a frame's packets: writes the first DMA tag, forgets
// the textures of the slots, adds the packets of the stages and links the end
// of the chain, which the game's callback writes.
int i3dDrawFinalizeDmaChain(I3dDraw *theDraw)
{
    I3dPacketCursor *cursor = &((I3dPacketContext *)theDraw)->m_packetCursor;
    unsigned int address = i3dDrawGetWriteCursor(theDraw);
    unsigned int i;

    theDraw->m_dmaTag = (void *)(__SIZE_TYPE__)((address << 4) >> 4);
    address = (unsigned int)(__SIZE_TYPE__)i3dPackShadowPassState((unsigned long long *)(__SIZE_TYPE__)address);
    cursor->m_prevTag = (unsigned long long *)(__SIZE_TYPE__)address;
    address += 16;
    i3dDrawSetWriteCursor(theDraw, address);
    for (i = 0; i < 4; ++i) {
        cursor->m_cachedTags[i] = 0;
    }
    i3dPacketContextBuildDmaChain((I3dPacketContext *)theDraw, theDraw->m_rootPacketState);
    address = i3dDrawGetWriteCursor(theDraw);
    {
        unsigned long long *previous = cursor->m_prevTag;
        register int physical PS2_REG("$15");
        register unsigned long long flag PS2_REG("$14");

        physical = (address << 4) >> 4;
        previous[1] = 0;
        flag = 0x20000000;
        previous[0] = ((unsigned long long)physical << 32) | flag;
    }
    i3dDrawSetWriteCursor(theDraw, (unsigned int)(__SIZE_TYPE__)theDraw->m_endCallback(
                               (I3dDmaEndTag *)(__SIZE_TYPE__)address, theDraw->m_endCallbackContext));
    return 0;
}

void i3dPacketStateQueueChildState(I3dPacketState *theState, unsigned int theSortKey, I3dPacketState *thePacket)
{
    I3dDraw *buffer = theState->m_draw;
    I3dPacketCall *call = (I3dPacketCall *)buffer->m_tailCursor;
    unsigned char *cursor;
    I3dPacketCommand *command;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *) = i3dExecChildStateCommand;
    const unsigned int emptyPacket = 0;
    register I3dPacketCommand *tail PS2_REG("$15");

    --call;
    cursor = (unsigned char *)call;
    command = &call->m_command;
    __builtin_memcpy(&buffer->m_tailCursor, &cursor, sizeof(cursor));
    __builtin_memcpy(&call->m_childState, &thePacket, sizeof(thePacket));
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_unk08, &emptyPacket, sizeof(emptyPacket));
    tail = theState->m_tail;
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

void i3dPacketStateQueueStopMarker(I3dPacketState *theState, unsigned int theSortKey)
{
    register I3dDraw *draw PS2_REG("$13") = theState->m_draw;
    register int (*handler)(I3dPacketContext *, I3dPacketCommand *) PS2_REG("$15") = i3dStopCommandHandler;
    register unsigned char *end PS2_REG("$14") = draw->m_tailCursor;
    unsigned char *newEnd;
    I3dPacketCommand *command;
    register I3dPacketCommand *tail PS2_REG("$15");
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    const unsigned int zero = 0;

    end -= sizeof(*command);
    newEnd = end;
    command = (I3dPacketCommand *)end;
    __builtin_memcpy(&draw->m_tailCursor, &newEnd, sizeof(newEnd));
    callback = handler;
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    tail = theState->m_tail;
    __builtin_memcpy(&command->m_unk08, &zero, sizeof(zero));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

extern int i3dExecSlotJumpCommand(I3dPacketContext *, I3dPacketCommand *);
void i3dPacketStateQueueDirectDmaCall(I3dPacketState *theState, unsigned int theSortKey,
                   unsigned int theSlot, const void *theDmaAddress)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_draw;
    register unsigned char *end PS2_REG("$14") = draw->m_tailCursor;
    I3dPacketDmaCall *call;
    I3dPacketCommand *command;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    register I3dPacketCommand *tail PS2_REG("$15");
    const unsigned int zero = 0;

    end -= sizeof(*call);
    draw->m_tailCursor = end;
    call = (I3dPacketDmaCall *)end;
    callback = i3dExecSlotJumpCommand;
    __builtin_memcpy(&call->m_cacheIndex, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&call->m_packetStart, &theDmaAddress, sizeof(theDmaAddress));
    __builtin_memcpy(&call->m_command.m_callback, &callback, sizeof(callback));
    command = &call->m_command;
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    tail = theState->m_tail;
    __builtin_memcpy(&command->m_unk08, &zero, sizeof(zero));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

void i3dPacketStateQueueCachedDmaPair(I3dPacketState *theState, unsigned int theSortKey,
                   unsigned int theSlot, unsigned int theTag,
                   const void *theDmaAddress, unsigned long long *thePacketEnd)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_draw;
    register unsigned char *end PS2_REG("$14") = draw->m_tailCursor;
    I3dPacketDmaPair *call;
    I3dPacketCommand *command;
    register I3dPacketCommand *tail PS2_REG("$15");
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    const unsigned int zero = 0;

    end -= sizeof(*call);
    draw->m_tailCursor = end;
    call = (I3dPacketDmaPair *)end;
    command = &call->m_command;
    callback = i3dExecCachedDmaPair;
    __builtin_memcpy(&call->m_cacheIndex, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&call->m_tagAddress, &theTag, sizeof(theTag));
    __builtin_memcpy(&call->m_packetStart, &theDmaAddress, sizeof(theDmaAddress));
    __builtin_memcpy(&call->m_packetEnd, &thePacketEnd, sizeof(thePacketEnd));
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    tail = theState->m_tail;
    __builtin_memcpy(&command->m_unk08, &zero, sizeof(zero));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

extern int i3dClearCursorSlot(I3dPacketContext *, I3dPacketCommand *);
void i3dPacketStateQueueClearSlot(I3dPacketState *theState, unsigned int theSortKey, unsigned int theSlot)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_draw;
    register unsigned char *end PS2_REG("$14") = draw->m_tailCursor;
    I3dPacketDmaPair *entry;
    I3dPacketCommand *command;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    register I3dPacketCommand *tail PS2_REG("$15");
    const unsigned int empty = 0;

    end -= sizeof(*entry);
    draw->m_tailCursor = end;
    entry = (I3dPacketDmaPair *)end;
    command = &entry->m_command;
    callback = i3dClearCursorSlot;
    __builtin_memcpy(&entry->m_cacheIndex, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    tail = theState->m_tail;
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

void i3dPacketStateQueueBoundedDmaCall(I3dPacketState *theState, unsigned int theSortKey,
                   unsigned int theSlot, const void *theDmaAddress,
                   unsigned long long *thePacketEnd)
{
    register I3dDraw *buffer PS2_REG("$15") = theState->m_draw;
    register unsigned char *end PS2_REG("$14") = buffer->m_tailCursor;
    I3dPacketDmaCall *call;
    I3dPacketCommand *command;
    const unsigned int empty = 0;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    register I3dPacketCommand *tail PS2_REG("$15");

    end -= sizeof(*call);
    buffer->m_tailCursor = end;
    call = (I3dPacketDmaCall *)end;
    callback = i3dExecDirectDmaCall;
    __builtin_memcpy(&call->m_cacheIndex, &theSlot, sizeof(theSlot));
    __builtin_memcpy(&call->m_packetStart, &theDmaAddress, sizeof(theDmaAddress));
    __builtin_memcpy(&call->m_packetEnd, &thePacketEnd, sizeof(thePacketEnd));
    __builtin_memcpy(&call->m_command.m_callback, &callback, sizeof(callback));
    command = &call->m_command;
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    tail = theState->m_tail;
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

// Adds a packet that prints a text: its copy and the command go at the end of
// the frame's buffer. The pointers are stored with the types that keep the
// library's order of the stores.
void i3dPacketStateQueuePrintString(I3dPacketState *theState, unsigned int theSortKey, const char *theFormat)
{
    register I3dPacketState *state PS2_REG("$17") = theState;
    unsigned int text = (unsigned int)strlen(theFormat);
    register unsigned int end PS2_REG("$18");
    I3dPacketPrint *print;
    I3dDraw *draw;

    text += 16;
    text &= ~15U;
    draw = state->m_draw;
    end = (unsigned int)(__SIZE_TYPE__)draw->m_tailCursor;
    text = end - text;
    print = (I3dPacketPrint *)(__SIZE_TYPE__)text;
    --print;
    draw->m_tailCursor = (unsigned char *)print;
    strcpy((char *)(__SIZE_TYPE__)text, theFormat);
    *(I3dPacketCommand **)&print->m_format = (I3dPacketCommand *)(__SIZE_TYPE__)text;
    ((I3dPacketPrint *)(__SIZE_TYPE__)text)[-1].m_command.m_sortKey = theSortKey;
    *(I3dPacketCommand **)&print->m_command.m_callback = (I3dPacketCommand *)i3dExecPrintCommand;
    print->m_command.m_unk08 = 0;
    *(I3dPacketPrint **)&state->m_tail->m_next = print;
    state->m_tail = &print->m_command;
    ++state->m_commandCount;
}

void i3dPacketStateQueueStageCallback(I3dPacketState *theState, unsigned int theSortKey,
                   int (*theCallback)(I3dRenderStage *, int), I3dRenderStage *theStage, int theArg)
{
    register I3dDraw *draw PS2_REG("$15") = theState->m_draw;
    register unsigned char *end PS2_REG("$14") = draw->m_tailCursor;
    I3dPacketCallback *entry;
    I3dPacketCommand *command;
    int (*callback)(I3dPacketContext *, I3dPacketCommand *);
    register I3dPacketCommand *tail PS2_REG("$15");
    const unsigned int empty = 0;

    end -= sizeof(*entry);
    draw->m_tailCursor = end;
    entry = (I3dPacketCallback *)end;
    command = &entry->m_command;
    callback = i3dExecCallbackCommand;
    __builtin_memcpy(&entry->m_func, &theCallback, sizeof(theCallback));
    __builtin_memcpy(&entry->m_stage, &theStage, sizeof(theStage));
    __builtin_memcpy(&entry->m_param, &theArg, sizeof(theArg));
    __builtin_memcpy(&command->m_callback, &callback, sizeof(callback));
    __builtin_memcpy(&command->m_sortKey, &theSortKey, sizeof(theSortKey));
    tail = theState->m_tail;
    __builtin_memcpy(&command->m_unk08, &empty, sizeof(empty));
    __builtin_memcpy(&tail->m_next, &command, sizeof(command));
    appendCommand(theState, command);
}

void i3dWriteTexRegsPacket(unsigned long long thePacket[12], struct I3dPicture *thePicture,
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
        packet[6].m_value = thePicture->m_tex2;
        packet[8].m_value = thePicture->m_mipBasesLow;
        packet[10].m_value = thePicture->m_mipBasesHigh;
        if (thePicture->m_isVramResident == 0) {
            I3dTextureCacheNode *node = thePicture->m_resource.m_cacheNode;

            if (node != 0) {
                tbp = node->m_vramBlock << 5;
            }
        }
    }

    if (theClut != 0) {
        unsigned long long tex2;
        int psm;
        int cpsm;
        int psmBpp;
        int cpsmBpp;

        packet[2].m_value |= theClut->m_tex0Bits;
        packet[6].m_value |= theClut->m_tex2Bits;
        if (theClut->m_isVramResident == 0) {
            I3dTextureCacheNode *node = theClut->m_resource.m_cacheNode;

            if (node != 0) {
                cbp = node->m_vramBlock * 4;
            }
        }
        tex2 = packet[6].m_value;
        psm = (int)((tex2 >> 20) & 0x3F);
        cpsm = (int)((tex2 >> 51) & 0xF);
        psmBpp = i3dGetPageBpp(psm);
        cpsmBpp = i3dGetPageBpp(cpsm);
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

void i3dWriteTexFlushPacket(unsigned long long thePacket[12])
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

int i3dGetTm2FileKind(const struct Tm2Header *theFile)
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

struct Tm2Picture *i3dGetTm2PictureHeader(struct Tm2Header *theFile, unsigned int theIndex)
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

int i3dHasNoTm2Mipmaps(const struct Tm2Picture *thePicture)
{
    return thePicture->MipMapTextures == 0;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003031F0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_0030336C);

int i3dGetTm2MipByteSize(const struct Tm2Picture *thePicture, unsigned int theLevel,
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

unsigned char *i3dGetTm2MipPixels(struct Tm2Picture *thePicture, int theLevel)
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

int i3dGetTm2ClutRowCount(const struct Tm2Picture *thePicture)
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

unsigned char *i3dGetTm2ClutData(struct Tm2Picture *thePicture)
{
    unsigned char *clut = 0;

    if (thePicture->ClutColors != 0) {
        clut = (unsigned char *)thePicture + thePicture->HeaderSize + thePicture->ImageSize;
    }
    return clut;
}

// The index of the last time not after theTime (-1: before the first), by
// halves.
int i3dSearchKeyTimes(const float *theTimes, int theCount, float theTime)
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
float i3dScalarCurveEvalScalarCurve(const I3dScalarCurve *theCurve, float theTime)
{
    unsigned short count = theCurve->m_count;
    const float *times = theCurve->m_keyTimes;
    const float *segment;
    int index;
    int last;

    if (count == 0 || (index = i3dSearchKeyTimes(times, count, theTime)) < 0) {
        return theCurve->m_preConst;
    }
    last = count - 1;
    if (index >= last) {
        return theCurve->m_postConst;
    }
    segment = theCurve->m_segments[index];
    return segment[0] * theTime + segment[1];
}

float i3dAnimatedValueEvalScalar(const I3dAnimatedValue *theValue, float theTime)
{
    const I3dScalarCurve *curve = (const I3dScalarCurve *)theValue->m_curveRef->m_curve;

    if (curve != 0) {
        return i3dScalarCurveEvalScalarCurve(curve, theTime);
    }
    return *(const float *)theValue->m_constant;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00225148);

void i3dAnimatedValueEvalVector(const I3dAnimatedValue *theValue, I3dVector theOut, float theTime)
{
    const I3dVectorCurve *curve = (const I3dVectorCurve *)theValue->m_curveRef->m_curve;

    if (curve == 0) {
        i3dCopyVectorQuad(theOut, (const float *)theValue->m_constant);
        return;
    }
    func_00225148(curve, theOut, theTime);
}

void i3rItemSampleCurveArray(const I3rItem *theItem, I3dVector *theOut, float theTime)
{
    const I3rItemData *list = theItem->m_data;
    const I3rItemEntry *entry = list->m_entries;
    const I3rItemEntry *end = entry + I3D_U24(list->m_typeAndCount);

    do {
        const I3dVectorCurve *curve = (const I3dVectorCurve *)(__SIZE_TYPE__)entry->m_unk0;
        float *out = *theOut;

        ++entry;
        ++theOut;
        func_00225148(curve, out, theTime);
    } while (entry != end);
}

void i3rItemAddWeightedCurveArray(const I3rItem *theItem, I3dVector *theOut, float theTime, float theWeight)
{
    const I3rItemData *list = theItem->m_data;
    const I3rItemEntry *entry = list->m_entries;
    const I3rItemEntry *end = entry + I3D_U24(list->m_typeAndCount);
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

void i3dAddScaledVectors(I3dVector *theOut, const I3dVector *theIn, unsigned int theCount,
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

void i3dDmaBufferInitFromRef(I3dDmaBuffer *theBuffer, const I3dDmaBufferRef *theRef)
{
    const I3dDmaBufferDesc *desc = theRef->m_desc;
    unsigned int value;

    if (desc == 0) {
        theBuffer->m_bufferAddr = 0;
        return;
    }

    value = desc->m_unk00;
    __builtin_memcpy(&theBuffer->m_bufferAddr, &value, sizeof(value));
    value = desc->m_unk04;
    __builtin_memcpy(&theBuffer->m_qwordCount, &value, sizeof(value));
    theBuffer->m_vertexCount = desc->m_elementCount;
    theBuffer->m_packetMode = desc->m_unk08;
    theBuffer->m_isDynamic = 0;
}

extern void func_00225378(u_long128 *, unsigned int);

// The vertices of an item to draw: the ones of the model (0), those of its
// animation at theTime (1) or a blend of several items by weight (2, with 1
// for animated ones). What it has to compute goes to theOut; returns its end.
I3dVector *i3dDmaBufferBlendMorphTargets(I3dDmaBuffer *theBuffer, I3dVector *theOut,
                        const I3rDmaBufferItem *theItems, unsigned int theItemCount,
                        const I3dAnimationWeight *theWeights, unsigned int theWeightCount,
                        unsigned int theFlags, float theTime)
{
    if (!(theFlags & 2)) {
        const I3dDmaBufferDesc *desc = theItems->m_item.m_dmaBuffer;

        if (!(theFlags & 1) || I3D_U24(theItems->m_item.m_data->m_typeAndCount) == 0) {
            theBuffer->m_bufferAddr = desc->m_unk00;
            theBuffer->m_qwordCount = desc->m_unk04;
            theBuffer->m_vertexCount = desc->m_elementCount;
            theBuffer->m_packetMode = desc->m_unk08;
            theBuffer->m_isDynamic = 0;
        } else {
            unsigned int count = desc->m_elementCount;
            I3dVector *start = theOut;

            theOut += count;
            i3rItemSampleCurveArray(&theItems->m_item, start, theTime);
            theBuffer->m_bufferAddr = (unsigned int)(__SIZE_TYPE__)start;
            theBuffer->m_qwordCount = count;
            theBuffer->m_vertexCount = count;
            theBuffer->m_packetMode = 0;
            theBuffer->m_isDynamic = 1;
        }
    } else {
        unsigned int count = theItems->m_item.m_dmaBuffer->m_elementCount;
        const I3dAnimationWeight *weight = theWeights;
        const I3dAnimationWeight *end;
        int animated = theFlags & 1;
        I3dVector *start = theOut;

        theOut += count;
        theBuffer->m_bufferAddr = (unsigned int)(__SIZE_TYPE__)start;
        theBuffer->m_qwordCount = count;
        theBuffer->m_vertexCount = count;
        theBuffer->m_packetMode = 0;
        theBuffer->m_isDynamic = 1;
        func_00225378((u_long128 *)start, count);
        end = weight + theWeightCount;
        do {
            float amount = weight->m_weight;
            const I3rItem *item = &theItems[weight->m_index].m_item;

            if (!animated) {
                i3dAddScaledVectors(start, (const I3dVector *)(__SIZE_TYPE__)item->m_dmaBuffer->m_unk00, count,
                              amount);
            } else {
                i3rItemAddWeightedCurveArray(item, start, theTime, amount);
            }
            ++weight;
        } while (weight < end);
    }
    i3dFlushDataCache();
    return theOut;
}

unsigned int i3dDmaBufferBindVertexScratch(I3dDmaBuffer *theBuffer, unsigned int theAddress)
{
    unsigned int end = theAddress;

    if (theBuffer->m_isDynamic == 0) {
        register unsigned int count PS2_REG("$15") = theBuffer->m_vertexCount;
        register unsigned int initialized PS2_REG("$13") = 1;

        theBuffer->m_isDynamic = initialized;
        theBuffer->m_bufferAddr = theAddress;
        theBuffer->m_packetMode = 0;
        theBuffer->m_qwordCount = count;
        end = theAddress + count * 16;
    }
    return end;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dSkinWithBones);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dSkinWithMatrices);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dBuildIndexedSkinMatrices);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003033C8);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303420);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dComputeVertexCenter);

// Moves the data a VIF packet unpacks to theDestination in VU1's memory, and
// marks it for the double buffer if theFlag. Only the first unpack is given
// the address itself; the others keep theirs, relative to it.
int i3dDmaBufferPatchVifUnpackAddr(const I3dDmaBuffer *theBuffer, unsigned int theDestination, unsigned char theFlag)
{
    if (theBuffer->m_bufferAddr != 0 && theBuffer->m_packetMode != 0 && theBuffer->m_packetMode == 1) {
        unsigned int *cursor = (unsigned int *)(__SIZE_TYPE__)theBuffer->m_bufferAddr;
        unsigned int *end = cursor + theBuffer->m_qwordCount * 4;
        unsigned int payload = 1;
        int first = 1;

        while (cursor < end) {
            unsigned int word = *cursor;
            unsigned int command = word >> 24;

            if ((command & 0x60) == 0x60) {
                if (first) {
                    first = 0;
                    *cursor = (word & 0xFFFF4000U) | theDestination;
                } else {
                    *cursor = (word & 0xFFFF7FFFU) + theDestination;
                }
                if (theFlag) {
                    *cursor |= 0x8000;
                }
                if (!payload) {
                    ++cursor;
                } else {
                    unsigned int format = ((const I3dVifCode *)cursor)->m_command;
                    unsigned int count = ((const I3dVifCode *)cursor)->m_count;

                    switch (format & 0xF) {
                    case 12:
                        cursor += count * 4 + 1;
                        break;
                    case 4:
                        cursor += count * 2 + 1;
                        break;
                    case 0:
                        cursor += count + 1;
                        break;
                    case 5:
                        cursor += count + 1;
                        break;
                    case 8:
                        cursor += count * 3 + 1;
                        break;
                    }
                }
            } else if (command == 1) {
                payload = word & 0xFF;
                ++cursor;
            } else if (word == 0x20000000) {
                cursor += 2;
            } else if (word == 0x30000000) {
                cursor += 5;
            } else {
                if (word == 0) {
                    ++cursor;
                }
            }
        }
    }
    return 0;
}

// Adds the DMA tag that sends a buffer to VU1, unpacking it at theDestination
// (0x6C008000: relative to the current double buffer), or as it is when the
// buffer already holds its VIF codes. Returns the end of the packet.
unsigned long long *i3dDmaBufferWriteDmaUnpackTag(const I3dDmaBuffer *theBuffer, unsigned long long *thePacket,
                                  unsigned int theDestination, unsigned char theFlag)
{
    register unsigned int address PS2_REG("$14") = theBuffer->m_bufferAddr;

    if (address != 0) {
        switch (theBuffer->m_packetMode) {
        case 0: {
            register unsigned int shifted PS2_REG("$15");
            register int physical PS2_REG("$13");
            unsigned long long count;
            unsigned long long tag;
            unsigned long long vif;
            int unpack;

            shifted = address;
            shifted <<= 4;
            physical = shifted;
            physical = (unsigned int)physical >> 4;
            count = (unsigned short)theBuffer->m_qwordCount;
            if (theFlag) {
                unpack = theDestination | (theBuffer->m_qwordCount << 16) | 0x6C008000;
            } else {
                unpack = theDestination | (theBuffer->m_qwordCount << 16) | 0x6C000000;
            }
            tag = ((unsigned long long)physical << 32) | 0x30000000;
            tag |= count;
            vif = ((unsigned long long)unpack << 32) | 0x01000101;
            thePacket[0] = tag;
            thePacket[1] = vif;
            thePacket += 2;
            break;
        }
        case 1: {
            register int physical PS2_REG("$15");
            unsigned long long count;
            unsigned long long tag;
            register unsigned long long vif PS2_REG("$14");

            physical = (address << 4) >> 4;
            count = (unsigned short)theBuffer->m_qwordCount;
            tag = ((unsigned long long)physical << 32) | 0x30000000;
            tag |= count;
            vif = 0x01000101;
            thePacket[0] = tag;
            thePacket[1] = vif;
            thePacket += 2;
            break;
        }
        }
    }
    return thePacket;
}

void i3dBuildFrustumPlaneMatrix(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theTopLeft,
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

    i3dCrossVector(normals[0], theTopLeft, topRight);
    i3dCrossVector(normals[1], topRight, bottomRight);
    i3dCrossVector(normals[2], bottomRight, theBottomLeft);
    normal = normals;
    i3dCrossVector(normals[3], theBottomLeft, theTopLeft);

    do {
        float z;

        i3dNormalizeVector(*normal, *normal);
        --remaining;
        matrix[0][column] = (*normal)[0];
        matrix[1][column] = (*normal)[1];
        z = (*normal)[2];
        matrix[3][column] = 0.0f;
        ++normal;
        matrix[2][column] = z;
        ++column;
    } while (remaining >= 0);

    i3dMultiplyMatrix(theOut, matrix, theIn);
}

I3dMatrix *i3dViewStateGetLocalToClipMatrix(I3dViewState *theView)
{
    return &theView->m_viewMatrix;
}

I3dMatrix *i3dViewStateGetViewProjMatrix(I3dViewState *theView)
{
    return &theView->m_projMatrix;
}

I3dMatrix *i3dViewStateGetViewportMatrix(I3dViewState *theView)
{
    return &theView->m_viewportMatrix;
}

I3dMatrix *i3dViewStateGetInvViewMatrix(I3dViewState *theView)
{
    return &theView->m_invViewMatrix;
}

float i3dLerpFloat(float theStart, float theEnd, float theWeight)
{
    return theStart + (theEnd - theStart) * theWeight;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303520);

void i3dLerpSpanEndpoints(float *theFirst, float *theSecond, float theFirstPoint,
                   float theStart, float theEnd, float theSecondPoint,
                   float theStartValue, float theEndValue)
{
    float theScale = 1.0f / (theEnd - theStart);

    *theFirst = ((theFirstPoint - theStart) * theEndValue
                 + (theEnd - theFirstPoint) * theStartValue) * theScale;
    *theSecond = ((theSecondPoint - theStart) * theEndValue
                  + (theEnd - theSecondPoint) * theStartValue) * theScale;
}

void i3dViewBoundsClampMinHalfSpan(I3dViewBounds *theBounds)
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

void i3dViewBoundsClampMinViewSpan(I3dViewBounds *theBounds)
{
    float minSpan = theBounds->m_zNear * 0.0001f;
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

void i3dBuildOrthoRemapMatrix(const I3dVector theSourceMax, const I3dVector theSourceMin,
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

void i3dBuildPerspRemapMatrix(const I3dVector theSourceMax, const I3dVector theSourceMin,
                   const I3dVector theClippedMax, const I3dVector theClippedMin,
                   const I3dVector theTargetMax, const I3dVector theTargetMin,
                   I3dMatrix theFull, I3dMatrix theClipped)
{
    if (theFull != 0) {
        float invX = 1.0f / (theSourceMax[0] - theSourceMin[0]);
        float invY = 1.0f / (theSourceMax[1] - theSourceMin[1]);
        float invZ = 1.0f / (theSourceMax[2] - theSourceMin[2]);
        register float targetMaxZ PS2_REG("$f8") = theClippedMax[2];
        float scaleX = theSourceMax[2] * (theClippedMax[0] - theClippedMin[0]) * invX;
        float offsetX = (theSourceMax[0] * theClippedMin[0] - theSourceMin[0] * theClippedMax[0]) * invX;
        float scaleY = theSourceMax[2] * (theClippedMax[1] - theClippedMin[1]) * invY;
        float offsetY = (theSourceMax[1] * theClippedMin[1] - theSourceMin[1] * theClippedMax[1]) * invY;
        float offsetZ = theSourceMax[2] * theSourceMin[2] * (theClippedMin[2] - targetMaxZ) * invZ;
        float scaleZ = (targetMaxZ * theSourceMax[2] - theClippedMin[2] * theSourceMin[2]) * invZ;

        theFull[2][3] = 1.0f;
        theFull[0][1] = 0.0f;
        theFull[0][2] = 0.0f;
        theFull[0][3] = 0.0f;
        theFull[1][0] = 0.0f;
        theFull[1][2] = 0.0f;
        theFull[1][3] = 0.0f;
        theFull[3][0] = 0.0f;
        theFull[3][1] = 0.0f;
        theFull[3][3] = 0.0f;
        theFull[2][0] = offsetX;
        theFull[0][0] = scaleX;
        theFull[2][1] = offsetY;
        theFull[1][1] = scaleY;
        theFull[2][2] = scaleZ;
        theFull[3][2] = offsetZ;
    }
    if (theClipped != 0) {
        I3dVector max ALIGNED(16);
        I3dVector min ALIGNED(16);
        float inset;

        i3dCopyVectorQuad(max, theTargetMax);
        i3dCopyVectorQuad(min, theTargetMin);
        inset = (max[2] - min[2]) * (1.0f / 4096.0f);
        max[2] -= inset;
        min[2] += inset;
        i3dBuildOrthoRemapMatrix(theClippedMax, theClippedMin, max, min, theClipped);
    }
}

void i3dBuildDualOrthoRemap(const I3dVector theSourceMax, const I3dVector theSourceMin,
                   const I3dVector theClippedMax, const I3dVector theClippedMin,
                   const I3dVector theTargetMax, const I3dVector theTargetMin,
                   I3dMatrix theFull, I3dMatrix theClipped)
{
    if (theFull != 0) {
        i3dBuildOrthoRemapMatrix(theSourceMax, theSourceMin, theClippedMax, theClippedMin, theFull);
    }
    if (theClipped != 0) {
        I3dVector max ALIGNED(16);
        I3dVector min ALIGNED(16);
        float inset;

        i3dCopyVectorQuad(max, theTargetMax);
        i3dCopyVectorQuad(min, theTargetMin);
        inset = (max[2] - min[2]) * (1.0f / 4096.0f);
        max[2] -= inset;
        min[2] += inset;
        i3dBuildOrthoRemapMatrix(theClippedMax, theClippedMin, max, min, theClipped);
    }
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dViewStateClassifyBox);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dViewStateClassifyIndexedBounds);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00226AD8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dViewStateComputeDepth);

// NON_MATCHING: 2 edits: before the fifth i3dLerpFloat the game loads viewBounds.m_unk00
// ahead of the two argument moves; here the scheduler breaks that tie the other way
#ifdef NON_MATCHING
extern void i3dBuildPerspRemapMatrix(const I3dVector, const I3dVector, const I3dVector,
                          const I3dVector, const I3dVector, const I3dVector,
                          I3dMatrix, I3dMatrix);
extern void i3dBuildFrustumPlaneMatrix(I3dMatrix, I3dMatrix, const I3dVector,
                          const I3dVector, const I3dVector, const I3dVector);
extern void i3dExtractMatrixScaleAndPos(I3dVector [2], const I3dMatrix);
extern void i3dNegateVector(I3dVector, const I3dVector);
I3dViewState *i3dDrawBuildPerspectiveView(I3dDraw *theDraw, const I3dViewParams *theParams, const I3dMatrix *theMatrix)
{
    I3dViewState *view = (I3dViewState *)i3dDrawAllocTailQuadwords(theDraw, 0x40);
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

    i3dCopyMatrixQuads(view->m_viewMatrix, *theMatrix);
    __builtin_memcpy(&screenBounds, &theParams->m_screen, sizeof(screenBounds));
    screenBounds.m_zNear *= 0.0625f;
    screenBounds.m_zFar *= 0.0625f;

    __builtin_memcpy(&viewBounds, theParams, 0x18);

    origScreen = screenBounds;
    i3dViewBoundsClampMinHalfSpan(&screenBounds);
    i3dViewBoundsClampMinViewSpan(&viewBounds);

    i3dLerpSpanEndpoints(&left, &right, 64.0f,
                  screenBounds.m_minX + screenBounds.m_offsetX,
                  screenBounds.m_maxX + screenBounds.m_offsetX,
                  4031.9375f, viewBounds.m_minX, viewBounds.m_maxX);
    i3dLerpSpanEndpoints(&top, &bottom, 64.0f,
                  screenBounds.m_minY + screenBounds.m_offsetY,
                  screenBounds.m_maxY + screenBounds.m_offsetY,
                  4031.9375f, viewBounds.m_minY, viewBounds.m_maxY);

    {
        float spanX = screenBounds.m_maxX - screenBounds.m_minX;
        float spanY = screenBounds.m_maxY - screenBounds.m_minY;

        work1[3][0] = spanX / (spanX + 2.0f);
        work1[2][0] = -work1[3][0];
        work1[3][1] = spanY / (spanY + 2.0f);
        work1[2][1] = -work1[3][1];
        work1[2][2] = -1.0f;
        work1[3][2] = 1.0f;
        work1[0][0] = left;
        work1[1][0] = right;
        work1[0][1] = top;
        work1[1][1] = bottom;
        work1[0][2] = viewBounds.m_zNear;
        work1[1][2] = viewBounds.m_zFar;
        work2[0][0] = 64.0f;
        work2[1][0] = 4031.9375f;
        work2[0][1] = 64.0f;
        work2[1][1] = 4031.9375f;
        work2[0][2] = screenBounds.m_zNear;
        work2[1][2] = screenBounds.m_zFar;
        i3dBuildPerspRemapMatrix(work1[0], work1[1], work1[2], work1[3],
                      work2[0], work2[1], view->m_viewToFullClipMatrix, view->m_fullClipToScreenMatrix);
        i3dMultiplyMatrix(view->m_fullClipMatrix, view->m_viewToFullClipMatrix, (I3dVector *)*theMatrix);

        {
            float offX = screenBounds.m_offsetX;
            float offY = screenBounds.m_offsetY;

            work1[0][0] = viewBounds.m_minX;
            work1[1][0] = viewBounds.m_maxX;
            work1[0][1] = viewBounds.m_minY;
            work1[1][1] = viewBounds.m_maxY;
            work1[0][2] = viewBounds.m_zNear;
            work1[1][2] = viewBounds.m_zFar;
            work2[0][0] = screenBounds.m_minX + offX;
            work2[1][0] = screenBounds.m_maxX + offX;
            work2[0][1] = screenBounds.m_minY + offY;
            work2[1][1] = screenBounds.m_maxY + offY;
            work2[0][2] = screenBounds.m_zNear;
            work2[1][2] = screenBounds.m_zFar;
            i3dBuildPerspRemapMatrix(work1[0], work1[1], work1[2], work1[3],
                          work2[0], work2[1], view->m_projMatrix, view->m_viewportMatrix);
            i3dMultiplyMatrix(view->m_viewProjMatrix, view->m_projMatrix, (I3dVector *)*theMatrix);
        }

        {
            float weight = theDraw->m_guardBandWeight;
            work1[0][0] = i3dLerpFloat(viewBounds.m_minX, left, weight);
            work1[1][0] = i3dLerpFloat(viewBounds.m_maxX, right, weight);
            work1[0][1] = i3dLerpFloat(viewBounds.m_minY, top, weight);
            work1[1][1] = i3dLerpFloat(viewBounds.m_maxY, bottom, weight);
            work1[0][2] = viewBounds.m_zNear;
            work1[1][2] = viewBounds.m_zFar;
            { float offX = screenBounds.m_offsetX;
            work2[0][0] = i3dLerpFloat(screenBounds.m_minX + offX, 64.0f, weight);
            work2[1][0] = i3dLerpFloat(screenBounds.m_maxX + offX, 4031.9375f, weight);
            } { float offY = screenBounds.m_offsetY;
            work2[0][1] = i3dLerpFloat(screenBounds.m_minY + offY, 64.0f, weight);
            work2[1][1] = i3dLerpFloat(screenBounds.m_maxY + offY, 4031.9375f, weight);
            }
            work2[0][2] = screenBounds.m_zNear;
            work2[1][2] = screenBounds.m_zFar;
            i3dBuildPerspRemapMatrix(work1[0], work1[1], work1[2], work1[3],
                          work2[0], work2[1], view->m_viewToGuardClipMatrix, view->m_clipToScreenMatrix);
            i3dExtractMatrixScaleAndPos((I3dVector *)view->m_screenScale, view->m_clipToScreenMatrix);
            i3dMultiplyMatrix(view->m_worldToGuardClipMatrix, view->m_viewToGuardClipMatrix, (I3dVector *)*theMatrix);
            i3dMultiplyMatrix(view->m_worldToScreenMatrix, view->m_clipToScreenMatrix, view->m_worldToGuardClipMatrix);
        }
    }

    work1[0][0] = viewBounds.m_minX;
    work1[0][1] = viewBounds.m_minY;
    work1[0][2] = viewBounds.m_zNear;
    work1[1][0] = viewBounds.m_minX;
    work1[1][1] = viewBounds.m_maxY;
    work1[1][2] = viewBounds.m_zNear;
    work1[2][0] = viewBounds.m_maxX;
    work1[2][1] = viewBounds.m_minY;
    work1[2][2] = viewBounds.m_zNear;
    work1[3][0] = viewBounds.m_maxX;
    work1[3][1] = viewBounds.m_maxY;
    work1[3][2] = viewBounds.m_zNear;
    i3dBuildFrustumPlaneMatrix(view->m_guardFrustumMatrix, (I3dVector *)*theMatrix,
                  work1[0], work1[1], work1[2], work1[3]);

    work2[0][0] = left;
    work2[0][1] = top;
    work2[0][2] = viewBounds.m_zNear;
    work2[1][0] = left;
    work2[1][1] = bottom;
    work2[1][2] = viewBounds.m_zNear;
    work2[2][0] = right;
    work2[2][1] = top;
    work2[2][2] = viewBounds.m_zNear;
    work2[3][0] = right;
    work2[3][1] = bottom;
    work2[3][2] = viewBounds.m_zNear;
    i3dBuildFrustumPlaneMatrix(view->m_viewFrustumMatrix, (I3dVector *)*theMatrix,
                  work2[0], work2[1], work2[2], work2[3]);

    {
        float zFar = viewBounds.m_zFar;
        float zNear = viewBounds.m_zNear;
        float zSpan;

        i3dZeroVectorQuad(zMat[0]);
        i3dZeroVectorQuad(zMat[1]);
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
        i3dMultiplyMatrix(view->m_depthPlaneMatrix, zMat, (I3dVector *)*theMatrix);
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
        view->m_scissorReg = x0y1 | y0x1;
    }

    i3dInvertAffineMatrix(view->m_invViewMatrix, *theMatrix);
    i3dNormalizeVector((float *)&view->m_viewDir, view->m_invViewMatrix[2]);
    i3dNegateVector((float *)&view->m_viewDir, (const float *)&view->m_viewDir);

    {
        unsigned int addr = i3dDrawGetWriteCursor(theDraw);
        I3dVifQuadword *qw;

        view->m_dmaPacket = (addr << 4) >> 4;
        qw = (I3dVifQuadword *)i3dPackDmaVifTag(
            i3dPackDmaVifTag((unsigned long long *)(__SIZE_TYPE__)addr, 0xA, 0x30,
                          (unsigned int)(__SIZE_TYPE__)view, 0x01000101, 0x6C0A8006),
            7, 0x60, 0, 0, 0x6C068000);
        qw[0].m_words[0] = 0x11;
        qw[0].m_words[1] = 2;
        qw[1].m_dwords[0] = 0x1000000000008001ULL;
        qw[1].m_dwords[1] = 0xE;
        qw[2].m_dwords[0] = view->m_scissorReg;
        qw[2].m_dwords[1] = 0x40;
        qw[3].m_words[1] = 0x3FA;
        qw[3].m_words[2] = 0x3F9;
        qw[3].m_words[0] = 0x190;
        i3dCopyVectorQuad((float *)&qw[4], (const float *)&view->m_viewDir);
        qw[5].m_words[0] = 0x190;
        qw[5].m_words[1] = 0x3EC;
        qw[5].m_words[2] = 0x3E2;
        qw[6].m_words[0] = 0x60028010;
        qw[6].m_words[1] = 0xA;
        qw[6].m_words[2] = 0;
        qw[6].m_words[3] = 0x14000001;
        qw += 7;
        i3dDrawSetWriteCursor(theDraw, (unsigned int)(__SIZE_TYPE__)qw);
    }

    return view;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dDrawBuildPerspectiveView);
#endif

// NON_MATCHING: 2 edits, the same tie as in i3dDrawBuildPerspectiveView
#ifdef NON_MATCHING
extern void i3dExtractMatrixScaleAndPos(I3dVector [2], const I3dMatrix);
extern void i3dNegateVector(I3dVector, const I3dVector);
I3dViewState *i3dDrawBuildOrthoView(I3dDraw *theDraw, const I3dViewParams *theParams, const I3dMatrix *theMatrix)
{
    I3dViewState *view = (I3dViewState *)i3dDrawAllocTailQuadwords(theDraw, 0x40);
    I3dViewBounds origScreen;
    I3dViewBounds screenBounds;
    I3dViewBounds viewBounds;
    I3dMatrix work1 ALIGNED(16);
    I3dVector work2[2] ALIGNED(16);
    float left;
    float right;
    float top;
    float bottom;

    i3dCopyMatrixQuads(view->m_viewMatrix, *theMatrix);
    __builtin_memcpy(&screenBounds, &theParams->m_screen, sizeof(screenBounds));
    screenBounds.m_zNear *= 0.0625f;
    screenBounds.m_zFar *= 0.0625f;

    __builtin_memcpy(&viewBounds, theParams, 0x18);

    origScreen = screenBounds;
    i3dViewBoundsClampMinHalfSpan(&screenBounds);
    func_00226530(&viewBounds);

    i3dLerpSpanEndpoints(&left, &right, 64.0f,
                  screenBounds.m_minX + screenBounds.m_offsetX,
                  screenBounds.m_maxX + screenBounds.m_offsetX,
                  4031.9375f, viewBounds.m_minX, viewBounds.m_maxX);
    i3dLerpSpanEndpoints(&top, &bottom, 64.0f,
                  screenBounds.m_minY + screenBounds.m_offsetY,
                  screenBounds.m_maxY + screenBounds.m_offsetY,
                  4031.9375f, viewBounds.m_minY, viewBounds.m_maxY);

    {
        float spanX = screenBounds.m_maxX - screenBounds.m_minX;
        float spanY = screenBounds.m_maxY - screenBounds.m_minY;

        work1[3][0] = spanX / (spanX + 2.0f);
        work1[2][0] = -work1[3][0];
        work1[3][1] = spanY / (spanY + 2.0f);
        work1[2][1] = -work1[3][1];
        work1[2][2] = -1.0f;
        work1[3][2] = 1.0f;
        work1[0][0] = left;
        work1[1][0] = right;
        work1[0][1] = top;
        work1[1][1] = bottom;
        work1[0][2] = viewBounds.m_zNear;
        work1[1][2] = viewBounds.m_zFar;
        work2[0][0] = 64.0f;
        work2[1][0] = 4031.9375f;
        work2[0][1] = 64.0f;
        work2[1][1] = 4031.9375f;
        work2[0][2] = screenBounds.m_zNear;
        work2[1][2] = screenBounds.m_zFar;
        i3dBuildDualOrthoRemap(work1[0], work1[1], work1[2], work1[3],
                      work2[0], work2[1], view->m_viewToFullClipMatrix, view->m_fullClipToScreenMatrix);
        i3dMultiplyMatrix(view->m_fullClipMatrix, view->m_viewToFullClipMatrix, (I3dVector *)*theMatrix);

        {
            float offX = screenBounds.m_offsetX;
            float offY = screenBounds.m_offsetY;

            work1[0][0] = viewBounds.m_minX;
            work1[1][0] = viewBounds.m_maxX;
            work1[0][1] = viewBounds.m_minY;
            work1[1][1] = viewBounds.m_maxY;
            work1[0][2] = viewBounds.m_zNear;
            work1[1][2] = viewBounds.m_zFar;
            work2[0][0] = screenBounds.m_minX + offX;
            work2[1][0] = screenBounds.m_maxX + offX;
            work2[0][1] = screenBounds.m_minY + offY;
            work2[1][1] = screenBounds.m_maxY + offY;
            work2[0][2] = screenBounds.m_zNear;
            work2[1][2] = screenBounds.m_zFar;
            i3dBuildDualOrthoRemap(work1[0], work1[1], work1[2], work1[3],
                          work2[0], work2[1], view->m_projMatrix, view->m_viewportMatrix);
            i3dMultiplyMatrix(view->m_viewProjMatrix, view->m_projMatrix, (I3dVector *)*theMatrix);
        }

        {
            float weight = theDraw->m_guardBandWeight;
            work1[0][0] = i3dLerpFloat(viewBounds.m_minX, left, weight);
            work1[1][0] = i3dLerpFloat(viewBounds.m_maxX, right, weight);
            work1[0][1] = i3dLerpFloat(viewBounds.m_minY, top, weight);
            work1[1][1] = i3dLerpFloat(viewBounds.m_maxY, bottom, weight);
            work1[0][2] = viewBounds.m_zNear;
            work1[1][2] = viewBounds.m_zFar;
            { float offX = screenBounds.m_offsetX;
            work2[0][0] = i3dLerpFloat(screenBounds.m_minX + offX, 64.0f, weight);
            work2[1][0] = i3dLerpFloat(screenBounds.m_maxX + offX, 4031.9375f, weight);
            } { float offY = screenBounds.m_offsetY;
            work2[0][1] = i3dLerpFloat(screenBounds.m_minY + offY, 64.0f, weight);
            work2[1][1] = i3dLerpFloat(screenBounds.m_maxY + offY, 4031.9375f, weight);
            }
            work2[0][2] = screenBounds.m_zNear;
            work2[1][2] = screenBounds.m_zFar;
            i3dBuildDualOrthoRemap(work1[0], work1[1], work1[2], work1[3],
                          work2[0], work2[1], view->m_viewToGuardClipMatrix, view->m_clipToScreenMatrix);
            i3dExtractMatrixScaleAndPos((I3dVector *)view->m_screenScale, view->m_clipToScreenMatrix);
            i3dMultiplyMatrix(view->m_worldToGuardClipMatrix, view->m_viewToGuardClipMatrix, (I3dVector *)*theMatrix);
            i3dMultiplyMatrix(view->m_worldToScreenMatrix, view->m_clipToScreenMatrix, view->m_worldToGuardClipMatrix);
        }
    }

    {
        float zFar = viewBounds.m_zFar;
        float zNear = viewBounds.m_zNear;
        float zSpan;

        i3dZeroVectorQuad(work1[0]);
        i3dZeroVectorQuad(work1[1]);
        zSpan = zFar - zNear;
        work1[3][3] = 1.0f;
        work1[2][0] = 1.0f;
        work1[2][1] = -1.0f;
        work1[2][2] = 1.0f / zSpan;
        work1[3][1] = zFar;
        work1[2][3] = 0.0f;
        zNear = -zNear;
        work1[3][0] = zNear;
        work1[3][2] = zNear / zSpan;
        i3dMultiplyMatrix(view->m_depthPlaneMatrix, work1, (I3dVector *)*theMatrix);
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
        view->m_scissorReg = x0y1 | y0x1;
    }

    i3dInvertAffineMatrix(view->m_invViewMatrix, *theMatrix);
    i3dNormalizeVector((float *)&view->m_viewDir, view->m_invViewMatrix[2]);
    i3dNegateVector((float *)&view->m_viewDir, (const float *)&view->m_viewDir);

    {
        unsigned int addr = i3dDrawGetWriteCursor(theDraw);
        I3dVifQuadword *qw;

        view->m_dmaPacket = (addr << 4) >> 4;
        qw = (I3dVifQuadword *)i3dPackDmaVifTag(
            i3dPackDmaVifTag((unsigned long long *)(__SIZE_TYPE__)addr, 0xA, 0x30,
                          (unsigned int)(__SIZE_TYPE__)view, 0x01000101, 0x6C0A8006),
            7, 0x60, 0, 0, 0x6C068000);
        qw[0].m_words[0] = 0x11;
        qw[0].m_words[1] = 2;
        qw[1].m_dwords[0] = 0x1000000000008001ULL;
        qw[1].m_dwords[1] = 0xE;
        qw[2].m_dwords[0] = view->m_scissorReg;
        qw[2].m_dwords[1] = 0x40;
        qw[3].m_words[1] = 0x3FA;
        qw[3].m_words[2] = 0x3F9;
        qw[3].m_words[0] = 0x190;
        i3dCopyVectorQuad((float *)&qw[4], (const float *)&view->m_viewDir);
        qw[5].m_words[0] = 0x190;
        qw[5].m_words[1] = 0x3EC;
        qw[5].m_words[2] = 0x3E2;
        qw[6].m_words[0] = 0x60028010;
        qw[6].m_words[1] = 0xA;
        qw[6].m_words[2] = 0;
        qw[6].m_words[3] = 0x14000001;
        qw += 7;
        i3dDrawSetWriteCursor(theDraw, (unsigned int)(__SIZE_TYPE__)qw);
    }

    return view;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dDrawBuildOrthoView);
#endif

void i3dTextureCacheNodeUnlinkRing(I3dTextureCacheNode *theNode, int theList)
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

void i3dTextureCacheNodeInsertAfterAnchor(I3dTextureCacheNode *theNode, int theList, I3dTextureCacheNode *theAnchor)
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

void i3dTextureCacheNodeMoveAfter(I3dTextureCacheNode *theNode, int theList, I3dTextureCacheNode *theAnchor)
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

void i3dTextureCacheNodeBindResource(I3dTextureCacheNode *theNode, I3dTextureResource *theResource)
{
    theNode->m_resource = theResource;
    theNode->m_stateBits = (theNode->m_stateBits & ~1U) | 0x10;
    i3dTextureResourceSetCacheNode(theResource, theNode);
}

void i3dTextureCacheNodeUnbindResource(I3dTextureCacheNode *theNode)
{
    I3dTextureResource *resource = theNode->m_resource;

    theNode->m_stateBits = (theNode->m_stateBits & ~0x10U) | 1;
    if (resource != 0) {
        i3dTextureResourceSetCacheNode(resource, 0);
        theNode->m_resource = 0;
    }
}

int i3dTextureCacheNodeInitNode(I3dTextureCacheNode *theNode)
{
    unsigned int index = 0;
    I3dTextureCacheLink *link = theNode->m_links;

    do {
        link->m_next = theNode;
        ++index;
        link->m_prev = theNode;
        ++link;
    } while (index < sizeof(theNode->m_links) / sizeof(*link));

    theNode->m_stateBits = 1;
    theNode->m_vramBlock = 0;
    theNode->m_blockCount = 0;
    theNode->m_prevVramBlock = 0;
    theNode->m_resource = 0;
    return 0;
}

int i3dTextureCacheNodeUnlinkAllRings(I3dTextureCacheNode *theNode)
{
    unsigned int index;

    for (index = 0; index < sizeof(theNode->m_links) / sizeof(theNode->m_links[0]); ++index) {
        i3dTextureCacheNodeUnlinkRing(theNode, index);
    }
    return 0;
}

void i3dTextureResourceSetCacheNode(I3dTextureResource *theResource, I3dTextureCacheNode *theNode)
{
    theResource->m_cacheNode = theNode;
}

int i3dTextureResourceEvictResource(I3dTextureResource *theResource)
{
    I3dTextureCacheNode *node = theResource->m_cacheNode;

    if (node != 0) {
        i3dTextureCacheNodeUnbindResource(node);
    }
    return 0;
}

int i3dTextureResourceZeroFields(I3dTextureResource *theResource)
{
    theResource->m_owner = 0;
    theResource->m_blockCount = 0;
    theResource->m_cacheNode = 0;
    theResource->m_acquireStamp = 0;
    return 0;
}

int i3dTextureResourceEvictAndReturnZero(I3dTextureResource *theResource)
{
    i3dTextureResourceEvictResource(theResource);
    return 0;
}

I3dTextureCacheNode *i3dTextureCacheAllocCacheNode(I3dTextureCache *theCache, int theSize, I3dTextureCacheNode *theAnchor)
{
    unsigned int index = theCache->m_freeNodeCount - 1;
    I3dTextureCacheNode **entries = theCache->m_freeNodes;
    I3dTextureCacheNode *node;

    theCache->m_freeNodeCount = index;
    __builtin_memcpy(&node, &entries[index], sizeof(node));
    i3dTextureCacheNodeInitNode(node);
    node->m_blockCount = theSize;
    i3dTextureCacheNodeInsertAfterAnchor(node, 0, theAnchor);
    i3dTextureCacheNodeInsertAfterAnchor(node, 1, theCache->m_sentinel.m_links[1].m_prev);
    return node;
}

int i3dTextureCacheFreeCacheNode(I3dTextureCache *theCache, I3dTextureCacheNode *theNode)
{
    unsigned int index;
    I3dTextureCacheNode **entries;

    i3dTextureCacheNodeUnbindResource(theNode);
    i3dTextureCacheNodeUnlinkAllRings(theNode);
    index = theCache->m_freeNodeCount;
    entries = theCache->m_freeNodes;
    __builtin_memcpy(&entries[index], &theNode, sizeof(theNode));
    ++theCache->m_freeNodeCount;
    return 0;
}

void i3dTextureCacheMarkEvictCandidate(I3dTextureCache *theCache, I3dTextureCacheNode *theNode)
{
    theNode->m_stateBits |= 0x1000U;
    i3dTextureCacheNodeInsertAfterAnchor(theNode, 3, &theCache->m_sentinel);
}

void i3dTextureCacheLockNode(I3dTextureCache *theCache, I3dTextureCacheNode *theNode)
{
    theNode->m_stateBits |= 0x100U;
    i3dTextureCacheNodeInsertAfterAnchor(theNode, 2, &theCache->m_sentinel);
    theCache->m_lockedBlocks += theNode->m_blockCount;
}

int i3dTextureCacheClearEvictList(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *node = theCache->m_sentinel.m_links[3].m_next;
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;

    if (node != sentinel) {
        do {
            I3dTextureCacheNode *next = node->m_links[3].m_next;

            node->m_stateBits &= ~0x1000u;
            i3dTextureCacheNodeUnlinkRing(node, 3);
            node = next;
        } while (node != sentinel);
    }
    return 0;
}

int i3dTextureCacheUnlockAllNodes(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *node = theCache->m_sentinel.m_links[2].m_next;
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;

    if (node != sentinel) {
        do {
            I3dTextureCacheNode *next = node->m_links[2].m_next;

            node->m_stateBits &= ~0x100u;
            i3dTextureCacheNodeUnlinkRing(node, 2);
            theCache->m_lockedBlocks -= node->m_blockCount;
            node = next;
        } while (node != sentinel);
    }
    return 0;
}

int i3dTextureCacheClearUploadList(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *node = theCache->m_sentinel.m_links[4].m_next;
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;

    if (node != sentinel) {
        do {
            I3dTextureCacheNode *next = node->m_links[4].m_next;

            node->m_stateBits &= ~0x10000u;
            i3dTextureCacheNodeUnlinkRing(node, 4);
            node = next;
        } while (node != sentinel);
    }
    return 0;
}

int i3dTextureCacheClearMoveList(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *node = theCache->m_sentinel.m_links[5].m_next;
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;

    if (node != sentinel) {
        do {
            I3dTextureCacheNode *next = node->m_links[5].m_next;

            node->m_stateBits &= ~0x100000u;
            i3dTextureCacheNodeUnlinkRing(node, 5);
            node = next;
        } while (node != sentinel);
    }
    return 0;
}

int i3dTextureCachePlaceResourceInNode(I3dTextureCache *theCache, I3dTextureCacheNode *theNode,
                  I3dTextureResource *theResource)
{
    register int result PS2_REG("$13") = 0xF;
    unsigned int resourceSize = theResource->m_blockCount;
    unsigned int nodeSize = theNode->m_blockCount;

    if (nodeSize < resourceSize) {
        goto done;
    }
    if (resourceSize < nodeSize) {
        I3dTextureCacheNode *remainder = i3dTextureCacheAllocCacheNode(theCache, nodeSize - resourceSize, theNode);

        result = 1;
        if (remainder == 0) {
            goto done;
        }
        theNode->m_blockCount = resourceSize;
    }
    i3dTextureCacheNodeBindResource(theNode, theResource);
    theNode->m_stateBits |= 0x10000;
    i3dTextureCacheNodeInsertAfterAnchor(theNode, 4, &theCache->m_sentinel);
    result = 0;
done:
    return result;
}

I3dTextureCacheNode *i3dTextureCacheCoalesceRange(I3dTextureCache *theCache, I3dTextureCacheNode *theAnchor,
                                  I3dTextureCacheNode *theEnd)
{
    I3dTextureCacheNode *node = theAnchor->m_links[0].m_next;

    if (node != theEnd) {
        do {
            unsigned int size = node->m_blockCount;
            I3dTextureCacheNode *next = node->m_links[0].m_next;

            theAnchor->m_blockCount += size;
            i3dTextureCacheFreeCacheNode(theCache, node);
            node = next;
        } while (node != theEnd);
    }
    i3dTextureCacheNodeUnbindResource(theAnchor);
    i3dTextureCacheNodeMoveAfter(theAnchor, 1, theCache->m_sentinel.m_links[1].m_prev);
    return theAnchor;
}

I3dTextureCacheNode *i3dTextureCacheCoalesceEvictList(I3dTextureCache *theCache, I3dTextureCacheNode *theNode)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    unsigned int size = 0;
    I3dTextureCacheNode *node = sentinel->m_links[3].m_next;

    if (node != sentinel) {
        do {
            unsigned int nodeSize = node->m_blockCount;
            I3dTextureCacheNode *next = node->m_links[3].m_next;

            size += nodeSize;
            i3dTextureCacheFreeCacheNode(theCache, node);
            node = next;
        } while (node != sentinel);
    }
    return i3dTextureCacheAllocCacheNode(theCache, size, theNode);
}

I3dTextureCacheNode *i3dTextureCacheEvictByLru(I3dTextureCache *theCache, unsigned int theSize,
                                  I3dTextureCacheNode *theAnchor)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    I3dTextureCacheNode *node;
    unsigned int size = 0;
    int enough = 0;

    i3dTextureCacheClearEvictList(theCache);
    node = sentinel->m_links[1].m_prev;
    if (sentinel != node) {
        do {
            int flags = node->m_stateBits;
            I3dTextureCacheNode *previous = node->m_links[1].m_prev;
            unsigned char locked = (flags >> 8) & 1;

            if (!locked && (flags & 1)) {
                i3dTextureCacheMarkEvictCandidate(theCache, node);
                size += node->m_blockCount;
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
                int flags = node->m_stateBits;
                I3dTextureCacheNode *previous = node->m_links[1].m_prev;
                unsigned char locked = (flags >> 8) & 1;

                if (!locked && !(flags & 1)) {
                    i3dTextureCacheMarkEvictCandidate(theCache, node);
                    size += node->m_blockCount;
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
        return i3dTextureCacheCoalesceEvictList(theCache, theAnchor);
    }
    return 0;
}

int i3dTextureCacheCanMergeEvictSpan(I3dTextureCache *theCache, I3dTextureCacheNode *theNode, unsigned int theSize)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    unsigned int size = 0;
    I3dTextureCacheNode *node = theNode;
    register unsigned char available PS2_REG("$15");

    if (theNode != sentinel) {
        available = ((int)theNode->m_stateBits >> 12) & 1;
        if (available) {
            do {
                size += node->m_blockCount;
                if (size >= theSize) {
                    return 1;
                }
                node = node->m_links[0].m_next;
                if (node == sentinel) {
                    break;
                }
                available = ((int)node->m_stateBits >> 12) & 1;
            } while (available);
        }
    }
    theNode = theNode->m_links[0].m_prev;
    if (theNode != sentinel) {
        available = ((int)theNode->m_stateBits >> 12) & 1;
        if (available) {
            do {
                size += theNode->m_blockCount;
                if (size >= theSize) {
                    return 1;
                }
                theNode = theNode->m_links[0].m_prev;
                if (theNode == sentinel) {
                    break;
                }
                available = ((int)theNode->m_stateBits >> 12) & 1;
            } while (available);
        }
    }
    return 0;
}

static __inline__ int i3dTextureCacheNodeIsFree(const I3dTextureCacheNode *theNode)
{
    unsigned char isFree = ((int)theNode->m_stateBits >> 12) & 1;

    return isFree;
}

// Finds the run of free nodes around theNode with room for theSize that throws
// away the fewest textures: [*theFirst, *theEnd), or null when there is none.
void i3dTextureCacheFindLowestCostSpan(I3dTextureCache *theCache, I3dTextureCacheNode *theNode, unsigned int theSize,
                  I3dTextureCacheNode **theFirst, I3dTextureCacheNode **theEnd)
{
    I3dTextureCacheNode *end;
    unsigned int cost;
    unsigned int total;
    unsigned int best;
    I3dTextureCacheNode *previous;

    *theFirst = 0;
    *theEnd = 0;
    previous = theNode->m_links[0].m_prev;
    while (previous != &theCache->m_sentinel && i3dTextureCacheNodeIsFree(previous)) {
        theNode = previous;
        previous = previous->m_links[0].m_prev;
    }
    end = theNode;
    best = 0x7FFFFFFF;
    cost = 0;
    total = 0;
    while (i3dTextureCacheNodeIsFree(theNode)) {
        unsigned int size;

        while (i3dTextureCacheNodeIsFree(end) && total < theSize) {
            size = end->m_blockCount;
            if (!(end->m_stateBits & 1)) {
                cost += size;
            }
            total += size;
            end = end->m_links[0].m_next;
        }
        if (total < theSize) {
            return;
        }
        if (cost < best) {
            *theFirst = theNode;
            *theEnd = end;
            best = cost;
        }
        size = theNode->m_blockCount;
        if (!(theNode->m_stateBits & 1)) {
            cost -= size;
        }
        total -= size;
        theNode = theNode->m_links[0].m_next;
    }
}

I3dTextureCacheNode *i3dTextureCacheAllocResourceBlock(I3dTextureCache *theCache, I3dTextureResource *theResource)
{
    unsigned int size = 0;
    register I3dTextureCacheNode *node PS2_REG("$13") = theCache->m_sentinel.m_links[1].m_prev;
    register unsigned int required PS2_REG("$10") = theResource->m_blockCount;
    register I3dTextureCacheNode *first PS2_REG("$11") = node;
    I3dTextureCacheNode *anchor = 0;
    I3dTextureCacheNode *sentinel;
    register I3dTextureCacheNode *result PS2_REG("$16");
    I3dTextureCacheNode *allocated;
    register unsigned int nodeSize PS2_REG("$14");

search:
    {
        register unsigned char occupied PS2_REG("$15") = ((int)node->m_stateBits >> 8) & 1;

        if (occupied) {
            goto reset;
        }
    }
    nodeSize = node->m_blockCount;
    size += nodeSize;
    anchor = anchor ? anchor : node;
    if (size < required) {
        goto advance;
    }
    result = i3dTextureCacheCoalesceRange(theCache, anchor, node->m_links[0].m_next);

allocate:
    allocated = 0;
    if (result != 0) {
        i3dTextureCacheMergeFreeNeighbors(theCache, result);
        if (i3dTextureCachePlaceResourceInNode(theCache, result, theResource) != 0) {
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
    result = i3dTextureCacheEvictByLru(theCache, required, sentinel);
    goto allocate;

reset:
    size = 0;
    anchor = 0;
    goto advance;
}

int i3dTextureCacheFinishBatchTransfer(I3dTextureCache *theCache)
{
    i3dTextureCacheClearUploadList(theCache);
    i3dTextureCacheClearMoveList(theCache);
    i3dTextureCacheUnlockAllNodes(theCache);
    return 0;
}

extern void i3dTextureCacheNodeMoveAfter(I3dTextureCacheNode *, int, I3dTextureCacheNode *);
extern void i3dTextureCacheLockNode(I3dTextureCache *, I3dTextureCacheNode *);
extern int i3dTextureCacheClearEvictList(I3dTextureCache *);
extern I3dTextureCacheNode *i3dTextureCacheAllocResourceBlock(I3dTextureCache *, I3dTextureResource *);
// Makes room for a list of textures and marks them as used: 0, or 0xF when they
// do not fit in the cache.
int i3dTextureCacheAcquireResources(I3dTextureCache *theCache, I3dTextureResource **theResources, unsigned int theCount)
{
    unsigned int size = theCache->m_lockedBlocks;
    unsigned int stamp = theCache->m_acquireStamp;
    unsigned int i = 0;
    unsigned int j;
    unsigned int k;

    ++stamp;
    theCache->m_acquireStamp = stamp;

    for (; i < theCount; ++i) {
        I3dTextureResource *res = theResources[i];
        I3dTextureCacheNode *node = res->m_cacheNode;
        unsigned char occupied = 0;

        if (node != 0) {
            occupied = ((int)node->m_stateBits >> 8) & 1;
        }
        if (!occupied && res->m_acquireStamp != stamp) {
            res->m_acquireStamp = stamp;
            size += res->m_blockCount;
        }
    }

    if ((unsigned int)theCache->m_capacityBlocks < size) {
        return 0xF;
    }

    i3dTextureCacheClearEvictList(theCache);

    for (j = 0; j < theCount; ++j) {
        I3dTextureResource *res = theResources[j];
        I3dTextureCacheNode *node = res->m_cacheNode;

        theCache->m_requestedBlocks += res->m_blockCount;
        if (node != 0) {
            unsigned char occupied = ((int)node->m_stateBits >> 8) & 1;

            if (!occupied) {
                i3dTextureCacheLockNode(theCache, node);
                i3dTextureCacheNodeMoveAfter(node, 1, &theCache->m_sentinel);
            }
        }
    }

    for (k = 0; k < theCount; ++k) {
        I3dTextureResource *res = theResources[k];
        I3dTextureCacheNode *node = res->m_cacheNode;
        I3dTextureCacheNode *made;

        if (node != 0) {
            continue;
        }
        made = i3dTextureCacheAllocResourceBlock(theCache, res);
        i3dTextureResourceSetCacheNode(res, made);
        i3dTextureCacheLockNode(theCache, made);
        i3dTextureCacheNodeMoveAfter(made, 1, &theCache->m_sentinel);
    }

    return 0;
}

int i3dTextureCacheCompactVram(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    I3dTextureCacheNode *node = sentinel->m_links[0].m_next;
    unsigned int address = theCache->m_baseBlock;

    if (sentinel != node) {
        do {
            int flags = node->m_stateBits;
            unsigned int newAddress = address;
            unsigned int oldAddress = node->m_vramBlock;
            unsigned int size = node->m_blockCount;
            unsigned char used = (flags >> 16) & 1;

            node->m_vramBlock = address;
            node->m_prevVramBlock = oldAddress;
            address += size;
            if (used) {
                theCache->m_uploadedBlocks += size;
            } else if (!(flags & 1) && newAddress != oldAddress) {
                theCache->m_movedBlocks += size;
                node->m_stateBits |= 0x100000;
                if (newAddress < oldAddress) {
                    i3dTextureCacheNodeInsertAfterAnchor(node, 5, theCache->m_sentinel.m_links[5].m_prev);
                } else {
                    i3dTextureCacheNodeInsertAfterAnchor(node, 5, sentinel);
                }
            }
            node = node->m_links[0].m_next;
        } while (sentinel != node);
    }
    return 0;
}

I3dTextureCacheNode *i3dTextureCacheAllocFullCapacityNode(I3dTextureCache *theCache)
{
    return i3dTextureCacheAllocCacheNode(theCache, theCache->m_capacityBlocks, &theCache->m_sentinel);
}

int i3dTextureCacheSetBaseBlock(I3dTextureCache *theCache, int value)
{
    theCache->m_baseBlock = value;
    return i3dTextureCacheResetCache(theCache);
}

int i3dTextureCacheSetCapacityBlocks(I3dTextureCache *theCache, int value)
{
    theCache->m_capacityBlocks = value;
    return i3dTextureCacheResetCache(theCache);
}

int i3dTextureCacheResetCache(I3dTextureCache *theCache)
{
    I3dTextureCacheNode *sentinel;
    I3dTextureCacheNode *node;

    i3dTextureCacheUnlockAllNodes(theCache);
    sentinel = &theCache->m_sentinel;
    node = sentinel->m_links[0].m_next;
    if (sentinel != node) {
        do {
            I3dTextureCacheNode *next = node->m_links[0].m_next;

            i3dTextureCacheFreeCacheNode(theCache, node);
            node = next;
        } while (sentinel != node);
    }
    i3dTextureCacheAllocFullCapacityNode(theCache);
    return 0;
}

int i3dTextureCacheClearTransferStats(I3dTextureCache *theCache)
{
    theCache->m_requestedBlocks = 0;
    theCache->m_uploadedBlocks = 0;
    theCache->m_movedBlocks = 0;
    return 0;
}

// Empties a texture cache and gives it its nodes and its list of them.
int i3dTextureCacheInitCache(I3dTextureCache *theCache, I3dTextureCacheNode *theNodes,
                  unsigned int theCount, I3dTextureCacheNode **theEntries)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    unsigned int index;

    theCache->m_baseBlock = 0;
    theCache->m_capacityBlocks = 0;
    theCache->m_lockedBlocks = 0;
    theCache->m_acquireStamp = 0;
    theCache->m_nodes = theNodes;
    theCache->m_nodeCount = theCount;
    i3dTextureCacheNodeInitNode(sentinel);
    sentinel->m_stateBits |= 0x01000000;
    theCache->m_freeNodes = theEntries;
    theCache->m_freeNodeCount = theCount;
    theCache->m_requestedBlocks = 0;
    theCache->m_uploadedBlocks = 0;
    theCache->m_movedBlocks = 0;
    for (index = 0; index < theCount; ++index) {
        i3dTextureCacheNodeInitNode(&theNodes[index]);
        theEntries[index] = &theNodes[index];
    }
    i3dTextureCacheAllocFullCapacityNode(theCache);
    return 0;
}

int i3dTextureCacheUnlinkAllCacheNodes(I3dTextureCache *theCache)
{
    unsigned int index;

    for (index = 0; index < theCache->m_nodeCount; ++index) {
        i3dTextureCacheNodeUnlinkAllRings(&theCache->m_nodes[index]);
    }
    i3dTextureCacheNodeUnlinkAllRings(&theCache->m_sentinel);
    return 0;
}

int i3dTextureCacheMergeFreeNeighbors(I3dTextureCache *theCache, I3dTextureCacheNode *theNode)
{
    I3dTextureCacheNode *sentinel = &theCache->m_sentinel;
    unsigned int size = theNode->m_blockCount;
    I3dTextureCacheNode *node = theNode->m_links[0].m_next;

    if (node != sentinel) {
        do {
            I3dTextureCacheNode *next = node->m_links[0].m_next;
            if (!(node->m_stateBits & 1)) {
                break;
            }
            size += node->m_blockCount;
            i3dTextureCacheFreeCacheNode(theCache, node);
            node = next;
        } while (node != sentinel);
    }

    node = theNode->m_links[0].m_prev;
    if (node != sentinel) {
        do {
            I3dTextureCacheNode *prev = node->m_links[0].m_prev;
            if (!(node->m_stateBits & 1)) {
                break;
            }
            size += node->m_blockCount;
            i3dTextureCacheFreeCacheNode(theCache, node);
            node = prev;
        } while (node != sentinel);
    }

    theNode->m_blockCount = size;
    return 0;
}

void i3dClearVectorPair(I3dVector theVectors[2])
{
    i3dClearVectorZero(theVectors[1]);
    i3dClearVectorZero(theVectors[0]);
}

void i3dExtractMatrixScaleAndPos(I3dVector theOut[2], const I3dMatrix theMatrix)
{
    const I3dVectorFields *matrix = (const I3dVectorFields *)theMatrix;
    I3dVectorFields *scale = (I3dVectorFields *)theOut[0];
    float x = matrix[0].m_x;
    float y = matrix[1].m_y;
    float z = matrix[2].m_z;

    scale->m_x = x;
    scale->m_y = y;
    scale->m_z = z;
    scale->m_w = 0.0f;
    i3dCopyPointQuad(theOut[1], theMatrix[3]);
}

int i3dConvertAlphaFailMode(unsigned int theType)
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

void i3dRenderListZeroFields(I3dRenderList *theList)
{
    theList->m_unk00 = 0;
    theList->m_unk04 = 0;
    theList->m_unk08 = 0;
    theList->m_unk0C = 0;
    theList->m_unk10 = 0;
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303600);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_0030366C);

extern unsigned long long *i3dWriteViewFogVuPacket(unsigned long long *, const I3dViewState *,
                                         const I3dFogState *);
extern unsigned long long *i3dWriteMaterialPacket(unsigned long long *, I3dRenderStage *, const I3rItemEntry *,
                                         const I3dFogState *, const I3dLightState *, int, int);
extern unsigned long long *i3dWriteLightingPacket(unsigned long long *, const I3rRenderItemEntryData *,
                                         const I3dViewState *, const I3dLightState *);
extern unsigned long long *i3dWriteTextureMapsPacket(unsigned long long *, const I3rItemEntry *,
                                         const I3dViewState *, unsigned char *);
extern unsigned long long *i3dWriteEntryAdjustPacket(unsigned long long *, const I3rItemEntry *, const I3dFogState *,
                                         const I3rRenderItemAdjustment *, int, unsigned char, float);
// Two words for VU1's memory, then the VIF code that starts the program at 1
// (MSCAL). The DMA reads it from where it lies, which must be a multiple of 16:
// on the PS2 it is one by its place in the file.
#ifdef TARGET_PS2
extern const unsigned long long D_003037C0[2] = {0x0A, 0x14000001};
#else
extern const unsigned long long D_003037C0[2] __attribute__((aligned(16))) = {0x0A, 0x14000001};
#endif
// Builds the packets that draw an item: the view and the fog once, then for
// each entry its texture, its material, its lights and its vertices.
void i3dRenderBatchBuildBatchPackets(I3dRenderBatch *theBatch, I3dRenderStage *theStage,
                   const I3rRenderItemAdjustment *theAdjustment)
{
    I3dDraw *draw = theStage->m_draw;
    const I3dViewState *view = theBatch->m_view;
    const I3dFogState *fog = theBatch->m_fog;
    const I3dLightState *light = theBatch->m_light;
    I3rItem *item = theBatch->m_item;
    unsigned int i;
    unsigned int texIndex = 0;
    unsigned int count;
    unsigned long long *packet = (unsigned long long *)(__SIZE_TYPE__)i3dDrawGetWriteCursor(draw);

    theBatch->m_startOffset = ((unsigned int)(__SIZE_TYPE__)packet << 4) >> 4;
    packet = i3dWriteViewFogVuPacket(packet, view, fog);
    count = I3D_U24(item->m_data->m_typeAndCount);
    for (i = 0; i < count; ++i) {
        const I3rItemEntry *entry = &item->m_data->m_entries[i];
        const I3rRenderItemEntryData *renderData = entry->m_renderData;
        unsigned char flag = 0;
        int hasTexture = 0;

        theBatch->m_packetOffsets[i].m_word = ((unsigned int)(__SIZE_TYPE__)packet << 4) >> 4;
        if (renderData->m_texIndex >= 0) {
            packet = i3dPackDmaVifTag(packet, 6, 0x30,
                                   (unsigned int)(__SIZE_TYPE__)i3dRenderNodeGetPacketSlot(theBatch->m_node, texIndex),
                                   0x01000101, 0x6C068001);
            ++texIndex;
            packet = i3dPackDmaVifTag(packet, 0, 0x10, 0, 0x64018000, 0x11);
            packet = i3dPackDmaVifTag(packet, 1, 0x30, (unsigned int)(__SIZE_TYPE__)D_003037C0, 6,
                                   0x60028007);
            hasTexture = 1;
        }
        packet = i3dWriteMaterialPacket(packet, theStage, entry, fog, light, hasTexture, i != 0);
        packet = i3dWriteLightingPacket(packet, renderData, view, light);
        packet = i3dWriteTextureMapsPacket(packet, entry, view, &flag);
        packet = i3dWriteEntryAdjustPacket(packet, entry, fog, theAdjustment, hasTexture, flag, 0.0f);
    }
    i3dDrawSetWriteCursor(draw, (unsigned int)(__SIZE_TYPE__)packet);
}

void i3dRenderNodeLinkAfterNode(I3dRenderNode *theNode, I3dRenderNode *theAnchor)
{
    I3dRenderNode *next = theAnchor->m_next;

    next->m_prev = theNode;
    theNode->m_next = next;
    theNode->m_prev = theAnchor;
    theAnchor->m_next = theNode;
}

void i3dRenderNodeMoveAfterNode(I3dRenderNode *theNode, I3dRenderNode *theAnchor)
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

// Fills theKey and returns its hash.
static __inline__ unsigned int makeBatchKey(I3dRenderBatchKey *theKey, const I3dLightState *theLight,
                                            const I3dViewState *theView, const I3dFogState *theFog,
                                            const I3rItemEntry *theItem, const I3rRenderItemInfo *theInfo)
{
    unsigned int hash;
    unsigned int sum = (unsigned int)(__SIZE_TYPE__)theLight + (unsigned int)(__SIZE_TYPE__)theItem;
    unsigned int other = (unsigned int)(__SIZE_TYPE__)theFog + (unsigned int)(__SIZE_TYPE__)theView;

    theKey->m_view = theView;
    theKey->m_light = theLight;
    theKey->m_fog = theFog;
    theKey->m_item = theItem;
    theKey->m_unk10 = theInfo->m_unk08;
    sum += other;
    hash = sum + theKey->m_unk10;
    hash += hash >> 16;
    hash += hash >> 8;
    return hash;
}

static __inline__ unsigned char isBatchOf(const I3dRenderBatch *theBatch, const I3dRenderBatchKey *theKey)
{
    if (theBatch->m_item == (const I3rItem *)theKey->m_item && theBatch->m_unk34 == theKey->m_unk10
        && theBatch->m_light == theKey->m_light && theBatch->m_fog == theKey->m_fog
        && theBatch->m_view == theKey->m_view) {
        return 1;
    }
    return 0;
}

// Finds the packets already built for an item with the stage's light, view and
// fog, or builds them. An adjusted item is built each time.
I3dRenderCacheEntry *i3dRenderStageAcquireBatch(I3dRenderStage *theStage, const I3rItemEntry *theItem,
                                   const I3rRenderItemAdjustment *theAdjustment)
{
    I3dRenderBatch *first = 0;
    unsigned int hash = 0;
    int useCache = 1;
    const I3rRenderItemInfo *info = (const I3rRenderItemInfo *)theItem->m_renderData;
    unsigned int index = 0;
    I3dDraw *draw;
    I3dRenderBatch *batch;

    if (theAdjustment != 0 && (theAdjustment->m_hasColorAdjust != 0 || theAdjustment->m_depthBias != 0.0f)) {
        useCache = 0;
    }
    if (useCache) {
        I3dRenderBatchKey key;

        hash = makeBatchKey(&key, theStage->m_lightState, theStage->m_viewState, theStage->m_fogState, theItem, info);
        index = hash & 0xFF;
        first = theStage->m_batches[index].m_first;
        if (first != 0) {
            I3dRenderBatch *hit = first;
            unsigned int wanted = hash;

            do {
                if (wanted == hit->m_hash && isBatchOf(hit, &key)) {
                    if (hit != first) {
                        i3dRenderNodeMoveAfterNode((I3dRenderNode *)hit, (I3dRenderNode *)first);
                        theStage->m_batches[index].m_first = hit;
                    }
                    return (I3dRenderCacheEntry *)hit;
                }
                hit = hit->m_next;
            } while (hit != first);
        }
    }

    draw = theStage->m_draw;
    batch = (I3dRenderBatch *)i3dDrawAllocTailQuadwords(draw, 4);
    batch->m_hash = hash;
    batch->m_next = batch;
    batch->m_prev = batch;
    batch->m_node = i3dRenderStageAcquireItemNode(theStage, (const I3rItem *)theItem, theAdjustment);
    batch->m_packetState = batch->m_node->m_packetState;
    batch->m_isSorted = info->m_sortMode != 0;
    batch->m_count = I3D_U24(theItem->m_itemData->m_typeAndCount);
    batch->m_packetOffsets = (I3dPacketOffset *)i3dDrawAllocTailQuadwords(draw, (batch->m_count * 4 + 0xF) >> 4);
    {
        I3dViewState *view = theStage->m_viewState;
        I3dFogState *fog = theStage->m_fogState;
        I3dLightState *light = theStage->m_lightState;

        batch->m_view = view;
        batch->m_fog = fog;
        batch->m_light = light;
    }
    batch->m_item = (I3rItem *)theItem;
    batch->m_unk34 = info->m_unk08;
    i3dRenderBatchBuildBatchPackets(batch, theStage, theAdjustment);
    if (useCache) {
        if (first != 0) {
            i3dRenderNodeLinkAfterNode((I3dRenderNode *)batch, (I3dRenderNode *)first);
        }
        theStage->m_batches[index].m_first = batch;
    }
    return (I3dRenderCacheEntry *)batch;
}

// NON_MATCHING: 104/109 differ, 5 relocs differ, 70 edits
#ifdef NON_MATCHING
unsigned long long *i3dWriteViewFogVuPacket(unsigned long long *thePacket, const I3dViewState *theView,
                                  const I3dFogState *theFog)
{
    unsigned long long *cursor = thePacket;
    int qwc;

    thePacket[2] = 0x0000000200000011ULL;
    thePacket[4] = 0x1000000000008001ULL;
    thePacket[5] = 0xE;
    thePacket[6] = theView->m_scissorReg;
    thePacket[7] = 0x40;
    if (theFog != 0) {
        thePacket[8] = *(const unsigned long long *)&theFog->m_fogColor;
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
        *(u_long128 *)(cursor + 2) = *(const u_long128 *)theFog->m_fogParams;
        cursor += 4;
    } else {
        ((unsigned int *)cursor)[0] = 0x190;
        ((unsigned int *)cursor)[1] = 0x3FA;
        ((unsigned int *)cursor)[2] = 0x3F9;
        cursor += 2;
    }
    *(u_long128 *)cursor = theView->m_viewDir;
    {
        unsigned int *words = (unsigned int *)(cursor + 2);
        ((unsigned int *)cursor)[4] = 0x190;
        words[1] = 0x3EC;
        words[2] = 0x3E2;
    }
    i3dCopyMatrixQuads((I3dVector *)(cursor + 4), theView->m_worldToScreenMatrix);
    i3dCopyMatrixQuads((I3dVector *)(cursor + 12), theView->m_worldToGuardClipMatrix);
    i3dCopyPointQuad((float *)(cursor + 20), theView->m_screenScale);
    i3dCopyPointQuad((float *)(cursor + 22), theView->m_screenOffset);
    cursor += 24;
    qwc = (int)(cursor - thePacket) >> 1;
    ((unsigned int *)cursor)[2] = 0;
    ((unsigned int *)cursor)[0] = (qwc - 1) | 0x60028000;
    ((unsigned int *)cursor)[3] = 0x14000001;
    ((unsigned int *)cursor)[1] = 0xA;
    {
        unsigned int vif1 = ((qwc - 1) << 16) | 0x6C008000;
        i3dPackDmaVifTag(thePacket, qwc & 0xFFFF, 0x60, 0, 0x01000101, vif1);
    }
    cursor += 2;
    return cursor;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dWriteViewFogVuPacket);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dWriteMaterialPacket);

// The packets of the lights that reach an item: directional ones four at a
// time (directions by rows, then colours), points, spots and two kinds more.
// NON_MATCHING: 4/318 differ, 4 edits
// The game clears the directions and the colours with the SDK's inline
// assembly (sq $0 through the pointer itself); the compiler turns the first
// store of each group in C into one from thePacket.
#ifdef NON_MATCHING
unsigned long long *i3dWriteLightingPacket(unsigned long long *thePacket,
                                  const I3rRenderItemEntryData *theRenderData,
                                  const I3dViewState *theView,
                                  const I3dLightState *theLight)
{
    unsigned int mode = theRenderData->m_lightingMode;

    if (mode != 0) {
        unsigned long long *start = thePacket;
        unsigned int count = theLight->m_directLightCount;
        if (count != 0) {
            unsigned int i = 0;

            do {
                unsigned int rem = count - i;
                float (*dirs)[4] = (float (*)[4])(((I3dVifQuadword *)thePacket) + 2);
                u_long128 *cols;

                ((I3dVifQuadword *)thePacket)->m_words[3] = 0x6C088000;
                cols = (u_long128 *)(((I3dVifQuadword *)thePacket) + 5);
                if (rem >= 5) {
                    rem = 4;
                } else {
#ifdef TARGET_PS2
                    ((PACKET_ORDER u_long128 *)dirs)[0] = i3dZeroQuadword;
                    ((PACKET_ORDER u_long128 *)dirs)[1] = i3dZeroQuadword;
                    ((PACKET_ORDER u_long128 *)dirs)[2] = i3dZeroQuadword;
                    ((PACKET_ORDER u_long128 *)cols)[0] = i3dZeroQuadword;
                    ((PACKET_ORDER u_long128 *)cols)[1] = i3dZeroQuadword;
                    ((PACKET_ORDER u_long128 *)cols)[2] = i3dZeroQuadword;
                    ((PACKET_ORDER u_long128 *)cols)[3] = i3dZeroQuadword;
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

                    ((I3dVifQuadword *)thePacket)[1].m_words[0] = 0x39;
                    do {
                        const I3rClipSphere *src = theLight->m_directLights[i];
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
                    const float *viewVec = (const float *)&theView->m_viewDir;

                    ((I3dVifQuadword *)thePacket)[1].m_words[0] = 0x66;
                    do {
                        I3dVector tmp;
                        const I3rClipSphere *src = theLight->m_directLights[i];

                        ++j;
                        i3dAddVector(tmp, src[0].m_vector, viewVec);
                        ++i;
                        i3dNormalizeVector(tmp, tmp);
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
                    unsigned long long *next = thePacket + 18;

                    ((unsigned int *)next)[0] = 0x14000008;
                    ((unsigned int *)next)[1] = 0;
                    ((unsigned int *)next)[2] = 0;
                    thePacket = next;
                }
            } while (i < count);
        }

        count = theLight->m_pointLightCount;
        if (count != 0) {
            unsigned int i = 0;

            do {
                unsigned int end = i + 4;
                unsigned int qwc;

                if (count < end) {
                    end = count;
                }
                qwc = (end - i) * 3;
                ((I3dVifQuadword *)thePacket)->m_words[3] = (qwc << 16) | 0x6C008000;
                thePacket += 2;
                do {
                    const u_long128 *src = theLight->m_pointLights[i];
                    switch (mode) {
                    case 1:
                        ((I3dVifQuadword *)thePacket)->m_words[0] = 0xC8;
                        ((I3dVifQuadword *)thePacket)[1] = ((const I3dVifQuadword *)src)[0];
                        ((I3dVifQuadword *)thePacket)[2] = ((const I3dVifQuadword *)src)[1];
                        break;
                    case 2:
                        ((I3dVifQuadword *)thePacket)->m_words[0] = 0x108;
                        ((I3dVifQuadword *)thePacket)[1] = ((const I3dVifQuadword *)src)[0];
                        ((I3dVifQuadword *)thePacket)[2] = ((const I3dVifQuadword *)src)[1];
                        break;
                    }
                    ++i;
                    thePacket += 6;
                } while (i < end);
                ((I3dVifQuadword *)thePacket)->m_words[1] = 0;
                ((I3dVifQuadword *)thePacket)->m_words[0] = qwc | 0x60018000;
                ((I3dVifQuadword *)thePacket)->m_words[2] = 0x14000001;
            } while (i < count);
        }

        count = theLight->m_spotLightCount;
        if (count != 0) {
            unsigned int i = 0;

            do {
                unsigned int end = i + 4;
                unsigned int qwc;

                if (count < end) {
                    end = count;
                }
                qwc = (end - i) * 5;
                ((I3dVifQuadword *)thePacket)->m_words[3] = (qwc << 16) | 0x6C008000;
                thePacket += 2;
                do {
                    const I3dSpotLight *src = &theLight->m_spotLights[i];
                    switch (mode) {
                    case 1:
                        ((I3dVifQuadword *)thePacket)->m_words[0] = 0x19A;
                        ((I3dVifQuadword *)thePacket)[1] = *(const I3dVifQuadword *)&src->m_position;
                        ((I3dVifQuadword *)thePacket)[2] = *(const I3dVifQuadword *)&src->m_color;
                        ((I3dVifQuadword *)thePacket)[3] = *(const I3dVifQuadword *)src->m_direction;
                        ((I3dVifQuadword *)thePacket)[4] = *(const I3dVifQuadword *)&src->m_outerCos;
                        break;
                    case 2:
                        ((I3dVifQuadword *)thePacket)->m_words[0] = 0x212;
                        ((I3dVifQuadword *)thePacket)[1] = *(const I3dVifQuadword *)&src->m_position;
                        ((I3dVifQuadword *)thePacket)[2] = *(const I3dVifQuadword *)&src->m_color;
                        ((I3dVifQuadword *)thePacket)[3] = *(const I3dVifQuadword *)src->m_direction;
                        ((I3dVifQuadword *)thePacket)[4] = *(const I3dVifQuadword *)&src->m_outerCos;
                        break;
                    }
                    ++i;
                    thePacket += 10;
                } while (i < end);
                ((I3dVifQuadword *)thePacket)->m_words[1] = 0;
                ((I3dVifQuadword *)thePacket)->m_words[0] = qwc | 0x60018000;
                ((I3dVifQuadword *)thePacket)->m_words[2] = 0x14000001;
            } while (i < count);
        }

        count = theLight->m_hemiLightCount;
        if (count != 0) {
            unsigned int i = 0;

            do {
                unsigned int end = i + 4;
                unsigned int qwc;

                if (count < end) {
                    end = count;
                }
                qwc = (end - i) * 4;
                ((I3dVifQuadword *)thePacket)->m_words[3] = (qwc << 16) | 0x6C008000;
                thePacket += 2;
                do {
                    const u_long128 *src = theLight->m_hemiLights[i];
                    ++i;
                    ((I3dVifQuadword *)thePacket)->m_words[0] = 0x2BC;
                    ((I3dVifQuadword *)thePacket)[1] = *(const I3dVifQuadword *)&src[0];
                    ((I3dVifQuadword *)thePacket)[2] = *(const I3dVifQuadword *)&src[1];
                    ((I3dVifQuadword *)thePacket)[3] = *(const I3dVifQuadword *)&src[2];
                    thePacket += 8;
                } while (i < end);
                ((I3dVifQuadword *)thePacket)->m_words[1] = 0;
                ((I3dVifQuadword *)thePacket)->m_words[0] = qwc | 0x60018000;
                ((I3dVifQuadword *)thePacket)->m_words[2] = 0x14000001;
            } while (i < count);
        }

        count = theLight->m_distLightCount;
        if (count != 0) {
            unsigned int i = 0;

            do {
                unsigned int end = i + 4;
                unsigned int qwc;

                if (count < end) {
                    end = count;
                }
                qwc = (end - i) * 4;
                ((I3dVifQuadword *)thePacket)->m_words[3] = (qwc << 16) | 0x6C008000;
                thePacket += 2;
                do {
                    const u_long128 *src = theLight->m_distLights[i];
                    ++i;
                    ((I3dVifQuadword *)thePacket)->m_words[0] = 0x2E4;
                    ((I3dVifQuadword *)thePacket)[1] = *(const I3dVifQuadword *)&src[0];
                    ((I3dVifQuadword *)thePacket)[2] = *(const I3dVifQuadword *)&src[1];
                    ((I3dVifQuadword *)thePacket)[3] = *(const I3dVifQuadword *)&src[2];
                    thePacket += 8;
                } while (i < end);
                ((I3dVifQuadword *)thePacket)->m_words[1] = 0;
                ((I3dVifQuadword *)thePacket)->m_words[0] = qwc | 0x60018000;
                ((I3dVifQuadword *)thePacket)->m_words[2] = 0x14000001;
            } while (i < count);
        }

        ((I3dVifQuadword *)thePacket)->m_words[3] = 0;
        i3dPackDmaVifTag(start, (unsigned short)((u_long128 *)thePacket - (u_long128 *)start), 0x10, 0, 0x01000101,
                      ((const int *)start)[3]);
        thePacket += 2;
    }

    return thePacket;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dWriteLightingPacket);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dWriteTextureMapsPacket);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003037D0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003037E0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003037F0);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303800);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_003038D0);

extern void i3dMultiplyVectorLanes(I3dVector, const I3dVector, const I3dVector);

// Writes the values an item gives the VU program (blending, color, texture
// matrix) and the GIF tag of its vertices.
unsigned long long *i3dWriteEntryAdjustPacket(unsigned long long *thePacket, const I3rItemEntry *theEntry,
                                  const I3dFogState *theFog,
                                  const I3rRenderItemAdjustment *theAdjustment,
                                  int theHasTexture, unsigned char theFlag, float theTime)
{
    const I3rRenderItemInfo *info = (const I3rRenderItemInfo *)theEntry->m_renderData;
    unsigned int mode = info->m_vuDrawMode;
    unsigned long long *start = thePacket;
    I3rItemData *itemData;
    I3rItemData *secondData;
    I3dVector vec0;
    I3dVector vec1;
    int qwc;
    int count;
    unsigned int tagFlags;

    thePacket += 2;

    // How the item is drawn, for the VU program: nothing, or one word or two.
    switch (mode) {
    case 0:
        break;
    case 1:
        thePacket[0] = 0xBF80000000000168ULL;
        goto advance;
    case 2:
        thePacket[0] = 0x3F80000000000168ULL;
        goto advance;
    case 3:
        ((I3dVifQuadword *)thePacket)->m_words[0] = 0x690;
    advance:
        thePacket += 2;
        break;
    }

    // Its color: a factor and an addend, animated or those of the adjustment.
    itemData = theEntry->m_itemData;
    if (itemData[0].m_unk0 != 0) {
        i3dAnimatedValueEvalVector((const I3dAnimatedValue *)itemData[0].m_entries + 1, vec0, theTime);
        i3dAnimatedValueEvalVector((const I3dAnimatedValue *)itemData[0].m_entries, vec1, theTime);
        if (theAdjustment != 0 && theAdjustment->m_hasColorAdjust != 0) {
            i3dMultiplyVectorLanes(vec0, vec0, theAdjustment->m_colorScale);
            i3dMultiplyVectorLanes(vec1, vec1, theAdjustment->m_colorScale);
            i3dAddVector(vec1, vec1, theAdjustment->m_colorAdd);
        }
        ((I3dVifQuadword *)thePacket)->m_words[0] = 0xB6;
        *(u_long128 *)(thePacket + 2) = *(const u_long128 *)vec0;
        *(u_long128 *)(thePacket + 4) = *(const u_long128 *)vec1;
        thePacket += 6;
    } else if (theAdjustment != 0 && theAdjustment->m_hasColorAdjust != 0) {
        ((I3dVifQuadword *)thePacket)->m_words[0] = 0xB6;
        *(u_long128 *)(thePacket + 2) = *(const u_long128 *)theAdjustment->m_colorScale;
        *(u_long128 *)(thePacket + 4) = *(const u_long128 *)theAdjustment->m_colorAdd;
        thePacket += 6;
    }

    // Its texture matrix: animated angle, scale and offset, around the center.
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

        i3dAnimatedValueEvalVector((const I3dAnimatedValue *)secondData->m_entries + 2, vec0, theTime);
        i3dAnimatedValueEvalVector((const I3dAnimatedValue *)secondData->m_entries + 1, vec1, theTime);
        i3dAnimatedValueEvalVector((const I3dAnimatedValue *)secondData->m_entries, vec2, theTime);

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

        i3dMultiplyMatrix(outMat, rot, scale);
        i3dMultiplyMatrix(outMat, outMat, trans);

        {
            I3dVifQuadword *rows = (I3dVifQuadword *)(thePacket + 2);
            const I3dVifQuadword *source = (const I3dVifQuadword *)outMat;

            ((I3dVifQuadword *)thePacket)->m_words[0] = 0x389;
            rows[0] = source[0];
            rows[1] = source[1];
            rows[2] = source[2];
            rows[3] = source[3];
            thePacket += 10;
        }
    }

    qwc = (int)((const unsigned char *)thePacket - (const unsigned char *)start) >> 4;
    count = qwc - 1;
    i3dPackDmaVifTag(start, qwc, 0x60, 0, 0x01000101, count != 0 ? (count << 16) | 0x6C0001CA : 0);

    tagFlags = 0x40224000;
    if (mode != 3) {
        tagFlags = 0x40264000;
    }
    if (theHasTexture != 0) {
        tagFlags |= 0x80000;
    }
    if (theFog != 0) {
        tagFlags |= 0x100000;
    }
    // A block left with break: the game's compiler moves nothing past it.
    for (;;) {
        I3dVifQuadword *tag = (I3dVifQuadword *)thePacket;

        tag->m_words[0] = (count + 0x1CA) | 0x60030000;
        tag->m_words[1] = (theFlag != 0) ? 0x3DE : 0x3DC;
        tag->m_words[2] = tagFlags;
        tag->m_words[3] = 0;
        thePacket += 2;
        break;
    }
    return thePacket;
}

// Adds the TEST register (alpha test, destination alpha, depth test) that the
// settings ask for, or nothing when they are the usual ones.
extern int i3dConvertAlphaFailMode(unsigned int);
extern unsigned char D_002DB350[];
unsigned long long *i3dWriteGsTestRegister(unsigned long long *thePacket, const I3rRenderItemInfo *theInfo)
{
    int afail = 0;
    int dirty = 0;
    int aref = 0;
    int atst = 1;
    int ate = 0;
    int ztst = 2;
    int datm = 0;
    int date = 0;

    if (theInfo->m_gsNeverAfail != 0) {
        ate = 1;
        afail = i3dConvertAlphaFailMode(theInfo->m_gsNeverAfail);
        atst = 0;
        dirty = 1;
    } else if (theInfo->m_gsAtst != 0) {
        ate = 1;
        atst = D_002DB350[theInfo->m_gsAtst];
        aref = (int)(theInfo->m_gsAref * 128.0f);
        if (aref < 0) {
            aref = 0;
        }
        if (aref >= 0x100) {
            aref = 0xFF;
        }
        afail = i3dConvertAlphaFailMode(theInfo->m_gsAfail);
        dirty = 1;
    }

    switch (theInfo->m_gsDateMode) {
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

    switch (theInfo->m_gsZtst) {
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

unsigned long long *i3dWriteGsAlphaRegister(unsigned long long *thePacket, const I3rRenderItemInfo *theInfo)
{
    unsigned int mode = theInfo->m_blendMode;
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

void i3rItemPointerListPackOffsets(I3rItemPointerList *theList)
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

// The game's switch table for i3dWriteGsAlphaRegister is followed by eight zero bytes
// before D_003039D0 (two unused table words; splat includes them in jtbl_00303938).
extern const unsigned int jtbl_00303938_pad[2] ALIGNED(8) = { 0, 0 };

void i3rItemPointerListUnpackPointers(I3rItemPointerList *theList)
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

unsigned int i3rItemGetPartCount(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *i3rItemGetPartEntryAt(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *i3rItemGetPartsBegin(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *i3rItemGetPartsEnd(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

unsigned int func_0022A800(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_typeAndCount); }

I3rItemEntry *func_0022A818(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

I3rItemEntry *func_0022A830(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022A840(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

I3rItemData *i3rItemGetBoundsSlot(I3rItem *theItem) { return &theItem->m_data[2]; }

int func_0022A870(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

void func_0022A880(void) {
}

void func_0022A888(void) {
}

I3rItemData *i3rItemGetTexRectSlot(I3rItem *theItem) { return theItem->m_data; }

int i3rItemHasTexRectSlot(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *i3rItemGetTexImageSlot(I3rItem *theItem) { return &theItem->m_data[1]; }

int i3rItemHasTexImageSlot(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

I3rItemData *i3rItemGetTexExtraSlot(I3rItem *theItem) { return &theItem->m_data[2]; }

int i3rItemHasTexExtraSlot(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

void func_0022A8E8(void) {
}

void func_0022A8F0(void) {
}

I3rItemData *func_0022A8F8(I3rItem *theItem) { return theItem->m_data; }

int func_0022A900(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

void i3rItemOffsetPairPackOffsets(I3rItemOffsetPair *theData)
{
    if (theData->m_unk14 != 0) {
        theData->m_unk14 -= (__SIZE_TYPE__)theData;
    }
    if (theData->m_unk18 != 0) {
        theData->m_unk18 -= (__SIZE_TYPE__)theData;
    }
}

void i3rItemOffsetPairUnpackPointers(I3rItemOffsetPair *theData)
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

I3rItemData *i3rItemGetTextureChildItem(I3rItem *theItem) { return &theItem->m_data[1]; }

int i3rItemHasTextureChildItem(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

I3rItemData *func_0022A998(I3rItem *theItem) { return &theItem->m_data[2]; }

int func_0022A9A8(I3rItem *theItem) { return theItem->m_data[2].m_unk0 != 0; }

unsigned int func_0022A9B8(I3rItem *theItem) { return I3D_U24(theItem->m_data[3].m_typeAndCount); }

I3rItemEntry *func_0022A9D0(I3rItem *theItem, int theN) { return &theItem->m_data[3].m_entries[theN]; }

I3rItemEntry *func_0022A9E8(I3rItem *theItem) { return theItem->m_data[3].m_entries; }

I3rItemEntry *func_0022A9F8(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[3];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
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

unsigned int i3rItemGetBlendChannelCount(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022AA60(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *i3rItemGetBlendChannelsBegin(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *i3rItemGetBlendChannelsEnd(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

void func_0022AAA8(void) {
}

void func_0022AAB0(void) {
}

unsigned int i3rItemGetMaterialTexCount(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *i3rItemGetMaterialTexEntry(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022AAE8(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022AAF8(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

void i3rItemPointerArrayPackPointerArray(I3rItemPointerArray *theArray)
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

void i3rItemPointerArrayUnpackPointerArray(I3rItemPointerArray *theArray)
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

I3rItemData *i3rItemGetInitPrimaryGroups(I3rItem *theItem) { return theItem->m_data; }

int i3rItemHasInitPrimaryGroups(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

I3rItemData *i3rItemGetInitSecondaryGroups(I3rItem *theItem) { return &theItem->m_data[1]; }

int i3rItemHasInitSecondaryGroups(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022ABF8(void) {
}

void func_0022AC00(void) {
}

I3rItemData *i3rItemGetNodeUserData(I3rItem *theItem) { return theItem->m_data; }

int func_0022AC10(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

unsigned int func_0022AC20(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_typeAndCount); }

I3rItemEntry *func_0022AC38(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

int func_0022AC50(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[1], theName);
}

int func_0022AC70(I3rItem *theItem, int theN) { return theItem->m_data[1].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022AC88(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[1];
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022ACC8(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[1], theName) != -1;
}

I3rItemEntry *func_0022ACF0(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022AD00(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

void i3rRootInfoPackRootInfo(I3rRootInfo *theInfo)
{
    register unsigned int count PS2_REG("$9");
    register unsigned int i PS2_REG("$10");
    register const char **names PS2_REG("$11");
    register const char **namesOffset PS2_REG("$15");

    if (theInfo->m_localMatrices != 0) {
        theInfo->m_localMatrices = (I3dMatrix *)((__SIZE_TYPE__)theInfo->m_localMatrices - (__SIZE_TYPE__)theInfo);
    }
    if (theInfo->m_invBindMatrices != 0) {
        theInfo->m_invBindMatrices = (I3dMatrix *)((__SIZE_TYPE__)theInfo->m_invBindMatrices - (__SIZE_TYPE__)theInfo);
    }

    count = theInfo->m_texCount;
    i = 0;
    if (count != 0) {
        names = theInfo->m_texNames;
        do {
            register const char **name PS2_REG("$13") = &names[i];

            ++i;
            if (*name != 0) {
                const char *offset = (const char *)((__SIZE_TYPE__)*name - (__SIZE_TYPE__)theInfo);
                __builtin_memcpy(name, &offset, sizeof(offset));
                names = theInfo->m_texNames;
            }
        } while (i < count);
    } else {
        const char **emptyNames;
        __builtin_memcpy(&emptyNames, &theInfo->m_texNames, sizeof(emptyNames));
        names = emptyNames;
    }
    namesOffset = (const char **)((__SIZE_TYPE__)names - (__SIZE_TYPE__)theInfo);
    if (names != 0) {
        theInfo->m_texNames = namesOffset;
    }

    {
        register unsigned int i PS2_REG("$11") = 0;
        register const char **names PS2_REG("$10");

        count = theInfo->m_nodeCount;
        if (count != 0) {
            names = theInfo->m_nodeNames;
            do {
                register const char **name PS2_REG("$13") = &names[i];

                ++i;
                if (*name != 0) {
                    const char *offset = (const char *)((__SIZE_TYPE__)*name - (__SIZE_TYPE__)theInfo);
                    __builtin_memcpy(name, &offset, sizeof(offset));
                    names = theInfo->m_nodeNames;
                }
            } while (i < count);
        } else {
            const char **emptyNames;
            __builtin_memcpy(&emptyNames, &theInfo->m_nodeNames, sizeof(emptyNames));
            names = emptyNames;
        }

        if (theInfo->m_nodeIds != 0) {
            theInfo->m_nodeIds = (const unsigned short *)((__SIZE_TYPE__)theInfo->m_nodeIds - (__SIZE_TYPE__)theInfo);
        }
        namesOffset = (const char **)((__SIZE_TYPE__)names - (__SIZE_TYPE__)theInfo);
        if (names != 0) {
            theInfo->m_nodeNames = namesOffset;
        }
    }
}

void i3rRootInfoUnpackRootInfo(I3rRootInfo *theInfo)
{
    register unsigned int count PS2_REG("$10");
    register unsigned int i PS2_REG("$11");

    if (theInfo->m_localMatrices != 0) {
        theInfo->m_localMatrices = (I3dMatrix *)((__SIZE_TYPE__)theInfo->m_localMatrices + (__SIZE_TYPE__)theInfo);
    }
    if (theInfo->m_invBindMatrices != 0) {
        theInfo->m_invBindMatrices = (I3dMatrix *)((__SIZE_TYPE__)theInfo->m_invBindMatrices + (__SIZE_TYPE__)theInfo);
    }
    if (theInfo->m_texNames != 0) {
        theInfo->m_texNames = (const char **)((__SIZE_TYPE__)theInfo->m_texNames + (__SIZE_TYPE__)theInfo);
    }
    count = theInfo->m_texCount;
    for (i = 0; i < count; ++i) {
        register const char **name PS2_REG("$14") = theInfo->m_texNames;
        name += i;
        if (*name != 0) {
            *name = (const char *)((__SIZE_TYPE__)*name + (__SIZE_TYPE__)theInfo);
        }
    }

    if (theInfo->m_nodeIds != 0) {
        theInfo->m_nodeIds = (const unsigned short *)((__SIZE_TYPE__)theInfo->m_nodeIds + (__SIZE_TYPE__)theInfo);
    }
    if (theInfo->m_nodeNames != 0) {
        theInfo->m_nodeNames = (const char **)((__SIZE_TYPE__)theInfo->m_nodeNames + (__SIZE_TYPE__)theInfo);
    }
    count = theInfo->m_nodeCount;
    for (i = 0; i < count; ++i) {
        register const char **name PS2_REG("$14") = theInfo->m_nodeNames;
        name += i;
        if (*name != 0) {
            *name = (const char *)((__SIZE_TYPE__)*name + (__SIZE_TYPE__)theInfo);
        }
    }
}

unsigned int i3rItemGetRootMaterialCount(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *i3rItemGetRootMaterialAt(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

int func_0022AEF0(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(theItem->m_data, theName);
}

int i3dGetMaterialName(I3rItem *theItem, int theN) { return theItem->m_data[0].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022AF20(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = theItem->m_data;
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022AF58(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(theItem->m_data, theName) != -1;
}

I3rItemEntry *func_0022AF80(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022AF90(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

I3rItemData *func_0022AFB0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022AFC0(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

unsigned int func_0022AFD0(I3rItem *theItem) { return I3D_U24(theItem->m_data[2].m_typeAndCount); }

I3rItemEntry *func_0022AFE8(I3rItem *theItem, int theN) { return &theItem->m_data[2].m_entries[theN]; }

int func_0022B000(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[2], theName);
}

int func_0022B020(I3rItem *theItem, int theN) { return theItem->m_data[2].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022B038(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[2];
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022B078(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[2], theName) != -1;
}

I3rItemEntry *func_0022B0A0(I3rItem *theItem) { return theItem->m_data[2].m_entries; }

I3rItemEntry *func_0022B0B0(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[2];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

unsigned int i3rItemGetModelNodeCount(I3rItem *theItem) { return I3D_U24(theItem->m_data[3].m_typeAndCount); }

I3rItemEntry *i3rItemGetModelNodeAt(I3rItem *theItem, int theN) { return &theItem->m_data[3].m_entries[theN]; }

I3rItemEntry *func_0022B100(I3rItem *theItem) { return theItem->m_data[3].m_entries; }

I3rItemEntry *func_0022B110(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[3];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

I3rItemData *func_0022B130(I3rItem *theItem) { return &theItem->m_data[4]; }

int func_0022B140(I3rItem *theItem) { return theItem->m_data[4].m_unk0 != 0; }

I3rItemData *func_0022B150(I3rItem *theItem) { return &theItem->m_data[5]; }

int func_0022B160(I3rItem *theItem) { return theItem->m_data[5].m_unk0 != 0; }

I3rItemData *i3rItemGetRootPacketSlotData(I3rItem *theItem) { return &theItem->m_data[6]; }

int func_0022B180(I3rItem *theItem) { return theItem->m_data[6].m_unk0 != 0; }

I3rItemData *func_0022B190(I3rItem *theItem) { return &theItem->m_data[7]; }

int func_0022B1A0(I3rItem *theItem) { return theItem->m_data[7].m_unk0 != 0; }

int i3dFindStringInArray(const char *const *theNames, unsigned int theCount, const char *theName)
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

    if (comparison != 0 || (theRoot->m_itemType & 0x7F) != 'R') {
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

int i3rRootSetPackedState(I3rRoot *theRoot, int theMode)
{
    register int result PS2_REG("$13");
    I3rItemData *data;

    if (I3rRoot__CheckIdString(theRoot) != 0) {
        result = 3;
    } else if (theRoot->m_version != 0x100001) {
        result = 4;
    } else if (theRoot->m_isUnpacked == theMode) {
        result = 0;
    } else {
        switch (theMode) {
        case 0:
            i3rRootClearPackets(theRoot);
            data = &theRoot->m_itemData;
            i3rItemDataPackItemTree(data, data);
            theRoot->m_isUnpacked = 0;
            goto success;
        case 1:
            data = &theRoot->m_itemData;
            result = i3rItemDataUnpackItemTree(data, data);
            if (result != 0) {
                break;
            }
            theRoot->m_isUnpacked = theMode;
            i3rRootRebuildPackets(theRoot);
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

int i3rRootUnpackRoot(I3rRoot *theRoot)
{
    i3rRootSetPackedState(theRoot, 1);
    return 0;
}

int i3rRootPackRoot(I3rRoot *theRoot)
{
    i3rRootSetPackedState(theRoot, 0);
    return 0;
}

int i3rRootGetRootNodeCount(I3rRoot *theRoot)
{
    return I3D_U24(theRoot->m_itemLists[3].m_typeAndCount);
}

const char *i3rRootGetRootNodeNameById(const I3rRoot *theRoot, int theId)
{
    const I3rRootInfo *info = theRoot->m_rootHeader;
    const unsigned short *ids;
    unsigned int count = info->m_nodeCount;
    unsigned int index = 0;

    if (index < count) {
        ids = info->m_nodeIds;
        do {
            if (*ids++ == theId) {
                return info->m_nodeNames[index];
            }
        } while (++index < count);
    }
    return 0;
}

int i3rRootGetNodeIndexByName(const I3rRoot *theRoot, const char *theName)
{
    const I3rRootInfo *info = theRoot->m_rootHeader;
    int index = i3dFindStringInArray(info->m_nodeNames, info->m_nodeCount, theName);
    int id = -1;

    if (index >= 0) {
        id = info->m_nodeIds[index];
    }
    return id;
}

int i3rRootGetRootTexCount(I3rRoot *theRoot)
{
    return theRoot->m_rootHeader->m_texCount;
}

const char *i3rRootGetRootTexName(I3rRoot *theRoot, int theTex)
{
    return theRoot->m_rootHeader->m_texNames[theTex];
}

int i3rRootFindRootTexIndex(const I3rRoot *theRoot, const char *theName)
{
    const I3rRootInfo *info = theRoot->m_rootHeader;

    return i3dFindStringInArray(info->m_texNames, info->m_texCount, theName);
}

int i3rRootGetBindMatrixCount(I3rRoot *theRoot)
{
    return theRoot->m_rootHeader->m_bindMatrixCount;
}

I3dMatrix *i3rRootGetBindMatrixAt(I3rRoot *theRoot, int theNode)
{
    return &theRoot->m_rootHeader->m_localMatrices[theNode];
}

I3dMatrix *i3rRootGetInvBindMatrixAt(I3rRoot *theRoot, int theNode)
{
    return &theRoot->m_rootHeader->m_invBindMatrices[theNode];
}

int i3dCheckMotionHeader(const void *theData)
{
    return __builtin_memcmp(theData, "I3D_I3M", sizeof("I3D_I3M")) != 0 ? 3 : 0;
}

void i3dRelocateWordOffset(unsigned int *theOffset, const void *theBase)
{
    if (*theOffset != 0) {
        *theOffset += (__SIZE_TYPE__)theBase;
    }
}

int i3mRootCheckVersion(const I3mRoot *theRoot)
{
    return theRoot->m_version == 0x20001;
}

int i3mRootUnpackMotion(I3mRoot *theRoot)
{
    register int status PS2_REG("$14") = i3dCheckMotionHeader(theRoot);

    int versionOk;

    if (status != 0) {
        goto done;
    }
    versionOk = i3mRootCheckVersion(theRoot);
    status = 4;
    if (versionOk == 0) {
        goto done;
    }
    status = 0;
    if (theRoot->m_isPacked != 0) {
        unsigned short count = theRoot->m_nodeCount;
        I3mNode *node;
        register I3mNode *nodes PS2_REG("$4");
        unsigned int offset;

        i3dRelocateWordOffset((unsigned int *)&theRoot->m_nodes, theRoot);
        i3dRelocateWordOffset(&theRoot->m_vectorTable, theRoot);
        i3dRelocateWordOffset((unsigned int *)&theRoot->m_timeTable, theRoot);
        i3dRelocateWordOffset(&theRoot->m_packedTable, theRoot);

        if (count != 0) {
            unsigned int remaining = count;

            offset = 0;
            do {
                nodes = theRoot->m_nodes;
                remaining--;
                node = (I3mNode *)((unsigned char *)nodes + offset);
                i3dRelocateWordOffset((unsigned int *)&node->m_name, theRoot);
                nodes = theRoot->m_nodes;
                node = (I3mNode *)((unsigned char *)nodes + offset);
                offset += sizeof(*node);
                i3dRelocateWordOffset((unsigned int *)&node->m_keyframes, theRoot);
            } while (remaining != 0);
        }

        theRoot->m_isPacked = 0;
        status = 0;
    }

done:
    return status;
}

int i3mRootPackMotion(I3mRoot *theRoot)
{
    register int status PS2_REG("$13") = i3dCheckMotionHeader(theRoot);
    int versionOk;

    if (status != 0) {
        goto done;
    }
    versionOk = i3mRootCheckVersion(theRoot);
    status = 4;
    if (versionOk == 0) {
        goto done;
    }
    status = 0;
    if (theRoot->m_isPacked != 1) {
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
                i3dRelocateWordOffset((unsigned int *)&node->m_name, base);
                nodes = theRoot->m_nodes;
                node = (I3mNode *)((unsigned char *)nodes + offset);
                offset += sizeof(*node);
                i3dRelocateWordOffset((unsigned int *)&node->m_keyframes, base);
            } while (index < count);
        } else {
            base = (const void *)(-(__SIZE_TYPE__)theRoot);
        }
        i3dRelocateWordOffset(&theRoot->m_vectorTable, base);
        i3dRelocateWordOffset((unsigned int *)&theRoot->m_timeTable, base);
        i3dRelocateWordOffset(&theRoot->m_packedTable, base);
        i3dRelocateWordOffset((unsigned int *)&theRoot->m_nodes, base);

        theRoot->m_isPacked = 1;
        status = 0;
    }

done:
    return status;
}

int i3mRootGetMotionNodeCount(const I3mRoot *theRoot)
{
    int status = i3dCheckMotionHeader(theRoot);
    int count = -1;

    if (status == 0) {
        count = theRoot->m_nodeCount;
    }
    return count;
}

const char *i3mRootGetMotionNodeName(const I3mRoot *theRoot, unsigned short theIndex)
{
    int status = i3dCheckMotionHeader(theRoot);
    register const char *name PS2_REG("$4") = 0;

    if (status == 0 && theIndex < theRoot->m_nodeCount) {
        register const I3mNode *nodes PS2_REG("$15") = theRoot->m_nodes;

        name = nodes[theIndex].m_name;
    }
    return name;
}

int i3mRootFindMotionNodeByName(void *theRoot, const char *theName)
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

I3mNode *i3mRootGetMotionNodePtr(const I3mRoot *theRoot, unsigned short theIndex)
{
    int status = i3dCheckMotionHeader(theRoot);
    I3mNode *node = 0;

    if (status == 0 && theIndex < theRoot->m_nodeCount) {
        I3mNode *nodes = theRoot->m_nodes;
        register __SIZE_TYPE__ stride PS2_REG("$14") = sizeof(*nodes);

        node = (I3mNode *)((unsigned char *)nodes + theIndex * stride);
    }
    return node;
}

unsigned int i3mRootGetNodeKeyCount(const I3mRoot *theRoot, unsigned short theIndex)
{
    int status = i3dCheckMotionHeader(theRoot);
    register unsigned int value PS2_REG("$4") = 0xFFFF;

    if (status == 0 && theIndex < theRoot->m_nodeCount) {
        register const I3mNode *nodes PS2_REG("$15") = theRoot->m_nodes;

        value = nodes[theIndex].m_keyCount;
    }
    return value;
}

float i3mRootGetNodeKeyframeSample(const I3mRoot *theRoot, unsigned short theNode, unsigned short theKeyframe)
{
    int status = i3dCheckMotionHeader(theRoot);
    float value = 0.0f;

    if (status == 0 && theNode < theRoot->m_nodeCount) {
        __SIZE_TYPE__ nodeOffset = theNode * sizeof(*theRoot->m_nodes);
        const I3mNode *node = (const I3mNode *)(nodeOffset + (__SIZE_TYPE__)theRoot->m_nodes);

        if (theKeyframe < node->m_keyCount) {
            unsigned int index = (unsigned int)theRoot->m_keyStride * theKeyframe;
            value = theRoot->m_timeTable[node->m_keyframes[index]];
        }
    }
    return value;
}

unsigned int i3mRootExtractNodeSamples(const I3mRoot *theRoot, float *theValues, unsigned int theIndex)
{
    register const I3mRoot *root PS2_REG("$16") = theRoot;
    unsigned int index = (unsigned short)theIndex;
    register float *values PS2_REG("$18") = theValues;
    int status = i3dCheckMotionHeader(root);
    register unsigned int result PS2_REG("$14") = 0xFFFF;

    if (status == 0 && index < root->m_nodeCount) {
        __SIZE_TYPE__ offset = index * sizeof(*root->m_nodes);
        const I3mNode *nodes = root->m_nodes;
        register unsigned short stride PS2_REG("$13") = root->m_keyStride;
        const I3mNode *node = (const I3mNode *)(offset + (__SIZE_TYPE__)nodes);
        register unsigned short frames PS2_REG("$15") = node->m_keyCount;
        const unsigned short *key = node->m_keyframes;

        if (frames != 0) {
            unsigned int step = stride * sizeof(*key);
            float *out = values;
            register int count PS2_REG("$13") = frames;
            do {
                const float *samples;
                __SIZE_TYPE__ valueOffset = *key * sizeof(*root->m_timeTable);
                --count;
                __builtin_memcpy(&samples, &root->m_timeTable, sizeof(samples));
                key = (const unsigned short *)((const char *)key + step);
                *out = *(const float *)(valueOffset + (__SIZE_TYPE__)samples);
                ++out;
            } while (count != 0);
        }
        result = index;
    }
    return result;
}

int i3dCheckColliHeader(const void *theData)
{
    return __builtin_memcmp(theData, "I3D_I3C", sizeof("I3D_I3C")) != 0 ? 3 : 0;
}

void i3cTreeNodeUnpackTree(I3cTreeNode *theNode, unsigned int theBase)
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
            i3cTreeNodeUnpackTree(&children[index], theBase);
        }
    }
}

// Turns the offsets of a collision tree back from addresses, children first.
void i3cTreeNodePackTree(I3cTreeNode *theNode, unsigned int theBase)
{
    int count = theNode->m_countAndFlags;
    unsigned int offset;

    if (count != 0 && !(count & 0x8000)) {
        I3cTreeNode *child = (I3cTreeNode *)(__SIZE_TYPE__)theNode->m_dataOffset;
        int index;

        for (index = 0; index < count; ++index) {
            i3cTreeNodePackTree(&child[index], theBase);
        }
    }
    offset = theNode->m_dataOffset;
    if (offset >= theBase) {
        int delta = -(int)theBase;

        if (offset == 0xFFFFFFFFU) {
            theNode->m_dataOffset = 0;
            offset = 0;
        }
        if (offset != 0) {
            theNode->m_dataOffset = offset + delta;
        }
    }
}

int i3cRootUnpack(I3cRoot *theRoot)
{
    if (theRoot->m_isPacked != 0) {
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

                entryCount = node->m_entryCount;
                fixupU32((unsigned int *)&node->m_name, base);
                fixupU32((unsigned int *)&node->m_entries, base);

                if (entryCount != 0) {
                    int entryRem = entryCount;
                    unsigned int entryIndex = 0;

                    do {
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_entries))[entryIndex].m_bvhRoot, base);
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_entries))[entryIndex].m_triAttrs, base);
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_entries))[entryIndex].m_vertices, base);

                        --entryRem;
                        i3cTreeNodeUnpackTree(((I3cNodeEntry *)(*(unsigned int *)&node->m_entries))[entryIndex].m_bvhRoot, base);
                        ++entryIndex;
                    } while (entryRem != 0);
                }

                --i;
                ++nodeIndex;
            } while (i != 0);
        }

        groupCount = theRoot->m_groupCount;
        fixupU32((unsigned int *)&theRoot->m_groupNames, base);

        for (i = 0; i < (int)groupCount; ++i) {
            fixupU32(&((unsigned int *)(*(unsigned int *)&theRoot->m_groupNames))[i], base);
        }

        theRoot->m_isPacked = 0;
    }

    return 0;
}

int i3cRootPackColli(I3cRoot *theRoot)
{
    if (theRoot->m_isPacked != 1) {
        unsigned short groupCount = theRoot->m_groupCount;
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
                unsigned short entryCount = node->m_entryCount;

                if (entryCount != 0) {
                    int entryRem = entryCount;
                    unsigned int entryIndex = 0;

                    do {
                        i3cTreeNodePackTree(((I3cNodeEntry *)(*(unsigned int *)&node->m_entries))[entryIndex].m_bvhRoot,
                                      (unsigned int)(__SIZE_TYPE__)theRoot);
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_entries))[entryIndex].m_vertices,
                                 -(unsigned int)(__SIZE_TYPE__)theRoot);
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_entries))[entryIndex].m_triAttrs,
                                 -(unsigned int)(__SIZE_TYPE__)theRoot);
                        fixupU32((unsigned int *)&((I3cNodeEntry *)(*(unsigned int *)&node->m_entries))[entryIndex].m_bvhRoot,
                                 -(unsigned int)(__SIZE_TYPE__)theRoot);

                        --entryRem;
                        ++entryIndex;
                    } while (entryRem != 0);
                }

                fixupU32((unsigned int *)&node->m_entries, -(unsigned int)(__SIZE_TYPE__)theRoot);
                if (node->m_name == (const char *)-1) {
                    node->m_name = 0;
                }
                fixupNonNullU32((unsigned int *)&node->m_name, -(unsigned int)(__SIZE_TYPE__)theRoot);

                --i;
                nodeOffset += sizeof(I3cNode);
            } while (i != 0);
        }

        fixupU32((unsigned int *)&theRoot->m_nodes, -(unsigned int)(__SIZE_TYPE__)theRoot);
        theRoot->m_isPacked = 1;
    }

    return 0;
}

int i3cRootGetColliNodeCount(void *theColli)
{
    const I3cRoot *root = (const I3cRoot *)theColli;
    return root->m_nodeCount;
}

const char *i3cRootGetColliNodeName(void *theColli, unsigned short theNode)
{
    const I3cRoot *root = (const I3cRoot *)theColli;
    const char *name = 0;

    if (theNode < root->m_nodeCount) {
        name = root->m_nodes[theNode].m_name;
    }
    return name;
}

int i3cRootGetColliGroupCount(void *theColli)
{
    const I3cRoot *root = (const I3cRoot *)theColli;
    return root->m_groupCount;
}

const char *i3cRootGetColliGroupName(void *theColli, unsigned short theGroup)
{
    const I3cRoot *root = (const I3cRoot *)theColli;
    const char *name = 0;

    if (theGroup < root->m_groupCount) {
        name = root->m_groupNames[theGroup];
    }
    return name;
}

int i3cRootFindColliNodeByName(const I3cRoot *theRoot, const char *theName)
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

int i3cRootFindColliGroupByName(const I3cRoot *theRoot, const char *theName)
{
    int count = theRoot->m_groupCount;
    int index;

    for (index = 0; index < count; ++index) {
        if (__builtin_strcmp(theName, theRoot->m_groupNames[index]) == 0) {
            return index;
        }
    }
    return -1;
}

unsigned short i3cRootGetColliNodeTag(const I3cRoot *theRoot, unsigned short theNode)
{
    unsigned short value = 0xFFFF;

    if (theNode < theRoot->m_nodeCount) {
        value = theRoot->m_nodes[theNode].m_unk06;
    }
    return value;
}

unsigned short i3cRootSetColliNodeTag(I3cRoot *theRoot, unsigned short theNode, unsigned short theValue)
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

int i3cRootIsColliEnabled(const I3cRoot *theRoot)
{
    return theRoot->m_twoSided == 1;
}

int i3cRootSetColliEnabled(I3cRoot *theRoot, unsigned char enabled)
{
    unsigned char previous = theRoot->m_twoSided;

    theRoot->m_twoSided = enabled != 0;
    return previous == 1;
}

static __inline__ const char *i3dEntryName(const I3rItemEntry *theEntry)
{
    return theEntry->m_name;
}

// The index of the entry called theName (the entries are in the order of
// their names), or -1.
int i3rItemDataBinarySearchName(I3rItemData *theList, const char *theName)
{
    const I3rItemEntry *entries = theList->m_entries;
    int count = I3D_U24(theList->m_typeAndCount);

    if (count != 0) {
        register int low PS2_REG("$17");
        int high;

        low = 0;
        high = count - 1;
        do {
            int middle = low + ((high - low) >> 1);
            int order = __builtin_strcmp(theName, i3dEntryName(&entries[middle]));

            if (order < 0) {
                high = middle - 1;
            } else if (order > 0) {
                low = middle;
                ++low;
            } else {
                return middle;
            }
        } while (low <= high);
    }
    return -1;
}

int i3dIsSupportedItemType(unsigned int theType)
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

extern void (*D_002DB360[90])(void *);
static inline void toOffset(int *theAddress, const void *theBase)
{
    if (*theAddress) {
        *theAddress = *theAddress - (int)(__SIZE_TYPE__)theBase;
    }
}

static inline void entriesToOffset(I3rItemEntry **theEntries, const void *theBase)
{
    if (*theEntries) {
        *theEntries = (I3rItemEntry *)((__SIZE_TYPE__)*theEntries - (__SIZE_TYPE__)theBase);
    }
}

// The opposite of i3rItemDataUnpackItemTree: undoes what the item's type set up, does the
// same with every item of its list, and turns its three addresses back into
// offsets from theBase.
int i3rItemDataPackItemTree(I3rItemData *theData, const void *theBase)
{
    unsigned int header = theData->m_typeAndCount;
    I3rItemEntry *entries = theData->m_entries;
    int data = theData->m_unk0;
    int extra = theData->m_unkC;
    unsigned int type = (header >> 24) & 0x7F;
    int skipFixup = 0;
    unsigned int count;
    unsigned int i;

    if ((int)header < 0) {
        skipFixup = 1;
    }
    count = I3D_U24(header);
    if (!i3dIsSupportedItemType(type)) {
        return 4;
    }

    if (data && !skipFixup) {
        if (type >= 90) {
            return 3;
        }
        D_002DB360[type]((void *)(__SIZE_TYPE__)data);
    }

    for (i = 0; i < count; ++i) {
        int result = i3rItemDataPackItemTree((I3rItemData *)&entries[i], theBase);
        if (result) {
            return result;
        }
    }

    toOffset(&data, theBase);
    entriesToOffset(&entries, theBase);
    toOffset(&extra, theBase);
    theData->m_unk0 = data;
    theData->m_entries = entries;
    theData->m_unkC = extra;
    return 0;
}

int i3rItemDataUnpackItemTree(I3rItemData *theData, const void *theBase)
{
    unsigned int header = theData->m_typeAndCount;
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

    if (!i3dIsSupportedItemType(type)) {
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
        int result = i3rItemDataUnpackItemTree((I3rItemData *)&entries[i], theBase);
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

void i3rItemFixupDataPackOffsets(I3rItemFixupData *theData)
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

void i3rItemFixupDataUnpackPointers(I3rItemFixupData *theData)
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

unsigned int func_0022C688(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022C6A0(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022C6B8(I3rItem *theItem) { return theItem->m_data->m_entries; }

I3rItemEntry *func_0022C6C8(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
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

unsigned int func_0022C810(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022C828(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

int func_0022C840(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(theItem->m_data, theName);
}

int func_0022C858(I3rItem *theItem, int theN) { return theItem->m_data[0].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022C870(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = theItem->m_data;
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022C8A8(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(theItem->m_data, theName) != -1;
}

I3rItemEntry *func_0022C8D0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022C8E0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

unsigned int func_0022C900(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_typeAndCount); }

I3rItemEntry *func_0022C918(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

int func_0022C930(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[1], theName);
}

int func_0022C950(I3rItem *theItem, int theN) { return theItem->m_data[1].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022C968(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[1];
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022C9A8(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[1], theName) != -1;
}

I3rItemEntry *func_0022C9D0(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022C9E0(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

void func_0022CA00(void) {
}

void func_0022CA08(void) {
}

unsigned int func_0022CA10(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022CA28(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022CA40(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022CA50(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

void func_0022CA70(void) {
}

void func_0022CA78(void) {
}

unsigned int func_0022CA80(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022CA98(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022CAB0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022CAC0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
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

unsigned int func_0022CB40(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022CB58(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022CB70(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022CB80(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

unsigned int func_0022CBA0(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_typeAndCount); }

I3rItemEntry *func_0022CBB8(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

int func_0022CBD0(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[1], theName);
}

int func_0022CBF0(I3rItem *theItem, int theN) { return theItem->m_data[1].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022CC08(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[1];
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022CC48(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[1], theName) != -1;
}

I3rItemEntry *func_0022CC70(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022CC80(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

unsigned int func_0022CCA0(I3rItem *theItem) { return I3D_U24(theItem->m_data[2].m_typeAndCount); }

I3rItemEntry *func_0022CCB8(I3rItem *theItem, int theN) { return &theItem->m_data[2].m_entries[theN]; }

int func_0022CCD0(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[2], theName);
}

int func_0022CCF0(I3rItem *theItem, int theN) { return theItem->m_data[2].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022CD08(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[2];
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022CD48(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[2], theName) != -1;
}

I3rItemEntry *func_0022CD70(I3rItem *theItem) { return theItem->m_data[2].m_entries; }

I3rItemEntry *func_0022CD80(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[2];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

I3rItemData *func_0022CDA0(I3rItem *theItem) { return &theItem->m_data[3]; }

int func_0022CDB0(I3rItem *theItem) { return theItem->m_data[3].m_unk0 != 0; }

unsigned int func_0022CDC0(I3rItem *theItem) { return I3D_U24(theItem->m_data[4].m_typeAndCount); }

I3rItemEntry *func_0022CDD8(I3rItem *theItem, int theN) { return &theItem->m_data[4].m_entries[theN]; }

int func_0022CDF0(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[4], theName);
}

int func_0022CE10(I3rItem *theItem, int theN) { return theItem->m_data[4].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022CE28(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[4];
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022CE68(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[4], theName) != -1;
}

I3rItemEntry *func_0022CE90(I3rItem *theItem) { return theItem->m_data[4].m_entries; }

I3rItemEntry *func_0022CEA0(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[4];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

unsigned int func_0022CEC0(I3rItem *theItem) { return I3D_U24(theItem->m_data[5].m_typeAndCount); }

I3rItemEntry *func_0022CED8(I3rItem *theItem, int theN) { return &theItem->m_data[5].m_entries[theN]; }

I3rItemEntry *func_0022CEF0(I3rItem *theItem) { return theItem->m_data[5].m_entries; }

I3rItemEntry *func_0022CF00(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[5];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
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

unsigned int func_0022CF50(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022CF68(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022CF80(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022CF90(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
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

unsigned int func_0022D150(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022D168(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D180(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D190(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

void func_0022D1B0(void) {
}

void func_0022D1B8(void) {
}

unsigned int func_0022D1C0(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022D1D8(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D1F0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D200(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

void func_0022D220(void) {
}

void func_0022D228(void) {
}

void func_0022D230(void) {
}

void func_0022D238(void) {
}

void i3rItemPointerBlockPackBlock(I3rItemPointerBlock *theBlock)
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

void i3rItemPointerBlockUnpackBlock(I3rItemPointerBlock *theBlock)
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

unsigned int func_0022D328(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022D340(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D358(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D368(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

void func_0022D388(void) {
}

void func_0022D390(void) {
}

I3rItemData *func_0022D398(I3rItem *theItem) { return theItem->m_data; }

int func_0022D3A0(I3rItem *theItem) { return theItem->m_data[0].m_unk0 != 0; }

unsigned int func_0022D3B0(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_typeAndCount); }

I3rItemEntry *func_0022D3C8(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

I3rItemEntry *func_0022D3E0(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022D3F0(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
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

unsigned int func_0022D4A0(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022D4B8(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D4D0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D4E0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

I3rItemData *func_0022D500(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022D510(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022D520(I3rItemData *theData)
{
    if (theData->m_typeAndCount != 0) {
        theData->m_typeAndCount = theData->m_typeAndCount - (__SIZE_TYPE__)theData;
    }
}

void func_0022D538(I3rItemData *theData)
{
    if (theData->m_typeAndCount != 0) {
        theData->m_typeAndCount = theData->m_typeAndCount + (__SIZE_TYPE__)theData;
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

unsigned int func_0022D580(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022D598(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D5B0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D5C0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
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

unsigned int func_0022D620(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022D638(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D650(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D660(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

I3rItemData *func_0022D680(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022D690(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022D6A0(void) {
}

void func_0022D6A8(void) {
}

void i3rItemPointerTablePackTableEntries(I3rItemPointerTable *theTable)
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

void i3rItemPointerTableUnpackTableEntries(I3rItemPointerTable *theTable)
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

unsigned int func_0022D828(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022D840(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D858(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D868(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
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

unsigned int func_0022D990(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022D9A8(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022D9C0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022D9D0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

I3rItemData *func_0022D9F0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022DA00(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022DA10(void) {
}

void func_0022DA18(void) {
}

unsigned int func_0022DA20(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022DA38(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022DA50(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022DA60(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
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

unsigned int func_0022DE40(I3rItem *theItem) { return I3D_U24(theItem->m_data[15].m_typeAndCount); }

I3rItemEntry *func_0022DE58(I3rItem *theItem, int theN) { return &theItem->m_data[15].m_entries[theN]; }

I3rItemEntry *func_0022DE70(I3rItem *theItem) { return theItem->m_data[15].m_entries; }

I3rItemEntry *func_0022DE80(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[15];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

I3rItemData *func_0022DEA0(I3rItem *theItem) { return &theItem->m_data[16]; }

int func_0022DEB0(I3rItem *theItem) { return theItem->m_data[16].m_unk0 != 0; }

void i3rItemPointerTablePackDualTableEntries(I3rItemPointerTable *theTable)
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

void i3rItemPointerTableUnpackDualTableEntries(I3rItemPointerTable *theTable)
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

unsigned int func_0022DFF0(I3rItem *theItem) { return I3D_U24(theItem->m_data[1].m_typeAndCount); }

I3rItemEntry *func_0022E008(I3rItem *theItem, int theN) { return &theItem->m_data[1].m_entries[theN]; }

int func_0022E020(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[1], theName);
}

int func_0022E040(I3rItem *theItem, int theN) { return theItem->m_data[1].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022E058(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[1];
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022E098(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[1], theName) != -1;
}

I3rItemEntry *func_0022E0C0(I3rItem *theItem) { return theItem->m_data[1].m_entries; }

I3rItemEntry *func_0022E0D0(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[1];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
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

unsigned int func_0022E120(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022E138(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022E150(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E160(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

void i3rItemPointerTablePackAltTableEntries(I3rItemPointerTable *theTable)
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

void i3rItemPointerTableUnpackAltTableEntries(I3rItemPointerTable *theTable)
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

unsigned int func_0022E240(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022E258(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022E270(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E280(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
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

unsigned int func_0022E2D0(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022E2E8(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

int func_0022E300(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(theItem->m_data, theName);
}

int func_0022E318(I3rItem *theItem, int theN) { return theItem->m_data[0].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022E330(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = theItem->m_data;
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022E368(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(theItem->m_data, theName) != -1;
}

I3rItemEntry *func_0022E390(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E3A0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

I3rItemData *func_0022E3C0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022E3D0(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022E3E0(void) {
}

void func_0022E3E8(void) {
}

unsigned int func_0022E3F0(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022E408(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022E420(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E430(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

I3rItemData *func_0022E450(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022E460(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022E470(void) {
}

void func_0022E478(void) {
}

unsigned int func_0022E480(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022E498(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

I3rItemEntry *func_0022E4B0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E4C0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

I3rItemData *func_0022E4E0(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022E4F0(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

void func_0022E500(void) {
}

void func_0022E508(void) {
}

unsigned int func_0022E510(I3rItem *theItem) { return I3D_U24(theItem->m_data->m_typeAndCount); }

I3rItemEntry *func_0022E528(I3rItem *theItem, int theN) { return &theItem->m_data->m_entries[theN]; }

int func_0022E540(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(theItem->m_data, theName);
}

int func_0022E558(I3rItem *theItem, int theN) { return theItem->m_data[0].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022E570(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = theItem->m_data;
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022E5A8(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(theItem->m_data, theName) != -1;
}

I3rItemEntry *func_0022E5D0(I3rItem *theItem) { return theItem->m_data[0].m_entries; }

I3rItemEntry *func_0022E5E0(I3rItem *theItem)
{
    I3rItemData *data = theItem->m_data;
    return &data->m_entries[I3D_U24(data->m_typeAndCount)];
}

I3rItemData *func_0022E600(I3rItem *theItem) { return &theItem->m_data[1]; }

int func_0022E610(I3rItem *theItem) { return theItem->m_data[1].m_unk0 != 0; }

unsigned int func_0022E620(I3rItem *theItem) { return I3D_U24(theItem->m_data[2].m_typeAndCount); }

I3rItemEntry *func_0022E638(I3rItem *theItem, int theN) { return &theItem->m_data[2].m_entries[theN]; }

int func_0022E650(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[2], theName);
}

int func_0022E670(I3rItem *theItem, int theN) { return theItem->m_data[2].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022E688(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[2];
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022E6C8(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[2], theName) != -1;
}

I3rItemEntry *func_0022E6F0(I3rItem *theItem) { return theItem->m_data[2].m_entries; }

I3rItemEntry *func_0022E700(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[2];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

unsigned int func_0022E720(I3rItem *theItem) { return I3D_U24(theItem->m_data[3].m_typeAndCount); }

I3rItemEntry *func_0022E738(I3rItem *theItem, int theN) { return &theItem->m_data[3].m_entries[theN]; }

int func_0022E750(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[3], theName);
}

int func_0022E770(I3rItem *theItem, int theN) { return theItem->m_data[3].m_entries[theN].m_unkC; }

I3rItemEntry *func_0022E788(I3rItem *theItem, const char *theName)
{
    I3rItemData *list = &theItem->m_data[3];
    int index = i3rItemDataBinarySearchName(list, theName);
    return &list->m_entries[index];
}

int func_0022E7C8(I3rItem *theItem, const char *theName)
{
    return i3rItemDataBinarySearchName(&theItem->m_data[3], theName) != -1;
}

I3rItemEntry *func_0022E7F0(I3rItem *theItem) { return theItem->m_data[3].m_entries; }

I3rItemEntry *func_0022E800(I3rItem *theItem)
{
    I3rItemData *list = &theItem->m_data[3];
    return &list->m_entries[I3D_U24(list->m_typeAndCount)];
}

I3rItemData *func_0022E820(I3rItem *theItem) { return &theItem->m_data[4]; }

int func_0022E830(I3rItem *theItem) { return theItem->m_data[4].m_unk0 != 0; }

// The posture of a node half way between two animations, each at its own time.
void i3dBlendNodeKeyframes(I3dVector (*theOut)[3], const I3mRoot *theFirst, const I3mNode *theNodeA,
                  const I3mRoot *theSecond, const I3mNode *theNodeB, int theFlags,
                  float theTimeA, float theTimeB, float theRate)
{
    I3dVector sample[3];
    I3mKeyframePair selected;
    I3mKeyframePair keys;
    int sampledA;
    int sampledB;

    keys.m_first = i3mNodeFindKeyframeAtTime(theNodeA, theFirst->m_timeTable, theTimeA);
    keys.m_second = i3mNodeFindKeyframeAtTime(theNodeB, theSecond->m_timeTable, theTimeB);
    selected = keys;
    sampledA = i3dSampleKeyframeAtTime(selected.m_first, theOut, theFlags, theFirst, theTimeA);
    sampledB = i3dSampleKeyframeAtTime(selected.m_second, &sample, theFlags, theSecond, theTimeB);
    if (sampledA) {
        if (sampledB) {
            func_0022F610(theOut, theOut, &sample, theRate);
        }
    } else if (sampledB) {
        *(u_long128 *)(*theOut)[0] = *(const u_long128 *)sample[0];
        *(u_long128 *)(*theOut)[1] = *(const u_long128 *)sample[1];
        *(u_long128 *)(*theOut)[2] = *(const u_long128 *)sample[2];
    }
}

float i3mRootGetMotionFrameCount(void *theRoot)
{
    const I3mRoot *root = (const I3mRoot *)theRoot;
    return root->m_duration;
}

void i3mRootSamplePosture(void *theRoot, I3dVector (*theOut)[3], int theFlags, float theTime)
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
            keyframe = i3mNodeFindKeyframeAtTime(&root->m_nodes[index++], root->m_timeTable, theTime);
            i3dSampleKeyframeAtTime(keyframe, posture, theFlags, root, theTime);
            ++posture;
        } while (remaining != 0);
    }
}

void i3mRootSamplePosturePerNodeTimes(void *theRoot, I3dVector (*theOut)[3], const float *theTimes, int theFlags)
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
            keyframe = i3mNodeFindKeyframeAtTime(&root->m_nodes[index++], root->m_timeTable, *time);
            i3dSampleKeyframeAtTime(keyframe, posture, theFlags, root, *time);
            ++posture;
            ++time;
        } while (remaining != 0);
    }
}

void i3dBlendPostures(void *theFirst, I3dVector (*theOut)[3], void *theSecond, int theFlags,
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
            i3dBlendNodeKeyframes(posture, first, nodeA, second, nodeB, theFlags, theTimeA, theTimeB, theRate);
            --remaining;
            ++posture;
        } while (remaining != 0);
    }
}

// Blends two animations at one time each, with a rate for every node.
void i3dBlendPosturesPerNodeRates(void *theFirst, I3dVector (*theOut)[3], void *theSecond,
                   const float *theRates, int theFlags, float theTimeA, float theTimeB)
{
    const I3mRoot *first = (const I3mRoot *)theFirst;
    const I3mRoot *second = (const I3mRoot *)theSecond;
    int count = first->m_nodeCount;
    int index;

    for (index = 0; index < count; ++index) {
        i3dBlendNodeKeyframes(&theOut[index], first, &first->m_nodes[index], second,
                      &second->m_nodes[index], theFlags, theTimeA, theTimeB, theRates[index]);
    }
}

void i3dBlendPosturesPerNodeTimes(const I3mRoot *theFirst, I3dVector (*theOut)[3], const float *theTimesA,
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

            i3dBlendNodeKeyframes(posture, theFirst, nodeA, theSecond, nodeB, theFlags,
                          theTimesA[index], theTimesB[index], theRate);
            ++index;
            offset += sizeof(*nodeA);
            ++posture;
        } while (index < count);
    }
}

// Blends two animations node by node, each node with its own times and rate.
void i3dBlendPosturesPerNodeTimesRates(const I3mRoot *theFirst, I3dVector (*theOut)[3], const float *theTimesA,
                   const I3mRoot *theSecond, const float *theTimesB,
                   const float *theRates, int theFlags)
{
    int count = theFirst->m_nodeCount;
    int index;

    for (index = 0; index < count; ++index) {
        i3dBlendNodeKeyframes(&theOut[index], theFirst, &theFirst->m_nodes[index], theSecond,
                      &theSecond->m_nodes[index], theFlags, theTimesA[index],
                      theTimesB[index], theRates[index]);
    }
}

void i3mRootBlendIntoPosture(void *theRoot, I3dVector (*theOut)[3], int theFlags,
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
            keyframe = i3mNodeFindKeyframeAtTime(node, root->m_timeTable, theTime);
            sampled = i3dSampleKeyframeAtTime(keyframe, &sample, theFlags, root, theTime);
            target = posture;
            source = posture++;
            if (sampled != 0) {
                func_0022F610(target, source, &sample, theRate);
            }
            --remaining;
        } while (remaining != 0);
    }
}

void i3mRootBlendIntoPosturePerNodeRates(void *theRoot, I3dVector (*theOut)[3], const float *theRates,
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
            keyframe = i3mNodeFindKeyframeAtTime(node, root->m_timeTable, theTime);
            sampled = i3dSampleKeyframeAtTime(keyframe, &sample, theFlags, root, theTime);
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

void i3mRootBlendIntoPosturePerNodeTimes(void *theRoot, I3dVector (*theOut)[3], const float *theTimes,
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
            keyframe = i3mNodeFindKeyframeAtTime(node, root->m_timeTable, *time);
            buffer = &sample;
            sampled = i3dSampleKeyframeAtTime(keyframe, buffer, theFlags, root, *time++);
            target = posture;
            source = posture++;
            if (sampled != 0) {
                func_0022F610(target, source, &sample, theRate);
            }
            --remaining;
        } while (remaining != 0);
    }
}

// Blends every node's posture at its own time into theOut, by its own rate.
void i3mRootBlendIntoPosturePerNodeTimesRates(const void *theRoot, I3dVector (*theOut)[3], const float *theTimes,
                   const float *theRates, int theFlags)
{
    const I3mRoot *root = (const I3mRoot *)theRoot;
    int count = root->m_nodeCount;
    I3dVector sample[3];
    int index;

    for (index = 0; index < count; ++index) {
        const unsigned short *keyframe =
            i3mNodeFindKeyframeAtTime(&root->m_nodes[index], root->m_timeTable, theTimes[index]);

        if (i3dSampleKeyframeAtTime(keyframe, &sample, theFlags, root, theTimes[index])) {
            func_0022F610(&theOut[index], &theOut[index], &sample, theRates[index]);
        }
    }
}

int i3dHasSameNodeNames(const I3mRoot *theFirst, const I3mRoot *theSecond)
{
    int count = i3mRootGetMotionNodeCount(theFirst);
    int secondCount = i3mRootGetMotionNodeCount(theSecond);
    register int result PS2_REG("$15") = 0;

    if (count == secondCount) {
        int index;

        for (index = 0; index < count; ++index) {
            unsigned short node = index;
            const char *first = i3mRootGetMotionNodeName(theFirst, node);
            const char *second = i3mRootGetMotionNodeName(theSecond, node);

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

void *i3dZeroTransformArray(I3dVector (*theTransforms)[3], int theCount)
{
    return __builtin_memset(theTransforms, 0, theCount * sizeof(*theTransforms));
}

void i3dAccumWeightedTransforms(I3dVector (*theTransforms)[3], int theCount,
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
            i3dVuScaleVector(scaled, (const float *)poseRotation, theWeight);
            if (func_00230610((const float *)rotation, scaled) < 0.0f) {
                i3dVuSubtractVector((float *)rotation, (const float *)rotation, scaled);
            } else {
                i3dVuAddVector((float *)rotation, (const float *)rotation, scaled);
            }

            --index;
            rotation -= sizeof(*theTransforms);
            i3dVuScaleVector(scaled, (*(const I3dVector (*)[3])pose)[0], theWeight);
            poseRotation -= sizeof(*thePoses);
            i3dVuAddVector((*(I3dVector (*)[3])transform)[0], (*(const I3dVector (*)[3])transform)[0], scaled);

            {
                const I3dVector *poseTail = &(*(const I3dVector (*)[3])pose)[2];
                I3dVector *transformTail;

                i3dVuScaleVector(scaled, *poseTail, theWeight);
                pose -= sizeof(*thePoses);
                transformTail = &(*(I3dVector (*)[3])transform)[2];
                transform -= sizeof(*theTransforms);
                i3dVuAddVector(*transformTail, *transformTail, scaled);
            }
        } while (index >= 0);
    }
}

void i3dAccumPerNodeWeightedTransforms(I3dVector (*theTransforms)[3], int theCount,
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
            i3dVuScaleVector(scaled, (const float *)poseRotation, *(const float *)weights);
            if (func_00230610((const float *)rotation, scaled) < 0.0f) {
                i3dVuSubtractVector((float *)rotation, (const float *)rotation, scaled);
            } else {
                i3dVuAddVector((float *)rotation, (const float *)rotation, scaled);
            }

            --index;
            rotation -= sizeof(*theTransforms);
            i3dVuScaleVector(scaled, (*(const I3dVector (*)[3])pose)[0], *(const float *)weights);
            poseRotation -= sizeof(*thePoses);
            i3dVuAddVector((*(I3dVector (*)[3])transform)[0], (*(I3dVector (*)[3])transform)[0], scaled);

            {
                const I3dVector *poseTail = &(*(const I3dVector (*)[3])pose)[2];
                I3dVector *transformTail;

                i3dVuScaleVector(scaled, *poseTail, *(const float *)weights);
                pose -= sizeof(*thePoses);
                weights -= sizeof(*theWeights);
                transformTail = &(*(I3dVector (*)[3])transform)[2];
                transform -= sizeof(*theTransforms);
                i3dVuAddVector(*transformTail, *transformTail, scaled);
            }
        } while (index >= 0);
    }
}

void i3dNormalizeTransformRotations(I3dVector (*theTransforms)[3], int theCount)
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

void i3dCombineWeightedPoses(I3dVector (*theTransforms)[3], int theTransformCount, int thePoseCount,
                   const I3dVector (*const thePoses[])[3], const float *theWeights)
{
    int index;

    i3dZeroTransformArray(theTransforms, theTransformCount);
    for (index = 0; index < thePoseCount; ++index) {
        i3dAccumWeightedTransforms(theTransforms, theTransformCount, thePoses[index], theWeights[index]);
    }
    return i3dNormalizeTransformRotations(theTransforms, theTransformCount);
}

void i3dCombinePerNodePoses(I3dVector (*theTransforms)[3], int theTransformCount, int thePoseCount,
                   const I3dVector (*const thePoses[])[3], const float *const theWeights[])
{
    int index;

    i3dZeroTransformArray(theTransforms, theTransformCount);
    for (index = 0; index < thePoseCount; ++index) {
        i3dAccumPerNodeWeightedTransforms(theTransforms, theTransformCount, thePoses[index], theWeights[index]);
    }
    return i3dNormalizeTransformRotations(theTransforms, theTransformCount);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022F610);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022F7A0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022F870);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dDecodeSingleKeyframe);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dDecodeKeyframePair);

void i3dDecodeKeyframeWindow(I3dVector (*theOut)[3], const unsigned short *theKeyframe,
                   const I3mRoot *theRoot, unsigned int theFlags)
{
    register unsigned int flags PS2_REG("$16") = theFlags;

    i3dDecodeKeyframePair(theOut, theKeyframe, theRoot);
    flags &= 0x222;
    if (flags != 0) {
        flags = theRoot->m_encodingMask;
        flags >>= 1;
        flags &= 1;

        i3dDecodeSingleKeyframe(theOut + 2, flags != 0 ? theKeyframe + 4 : theKeyframe + 6, theRoot);
        return i3dDecodeSingleKeyframe(theOut + 3, flags != 0 ? theKeyframe + 2 : theKeyframe + 3, theRoot);
    }
}

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303A80);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022FC38);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_0022FD58);

extern void func_0022FD58(const unsigned short *, const I3mRoot *, I3dVector (*)[3], int, float);
// The posture of a node at a time: the keyframe's own when the time is on it,
// or blended with the next one.
int i3dSampleKeyframeAtTime(const unsigned short *theKeyframe, I3dVector (*theOut)[3],
                  int theFlags, const I3mRoot *theRoot, float theTime)
{
    const float *times;
    float start;
    float rate;

    if (theKeyframe == 0) {
        return 0;
    }
    if (theRoot == 0) {
        return 0;
    }
    times = theRoot->m_timeTable;
    start = times[theKeyframe[0]];
    if (theTime < start) {
        rate = 1.0f;
    } else {
        rate = 1.0f - (theTime - start) * times[theKeyframe[1]];
        if (rate < 0.0f) {
            rate = 0.0f;
        }
    }
    if (rate == 1.0f) {
        i3dDecodeSingleKeyframe(theOut, theKeyframe, theRoot);
        return 1;
    }
    if ((theFlags & 0x222) && (theRoot->m_encodingMask & 4)) {
        theFlags = (theFlags & ~0x222) | ((theFlags & 0x222) >> 1);
    }
    func_0022FD58(theKeyframe, theRoot, theOut, theFlags, rate);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230258);

unsigned short i3mTrackGetKeyframeCount(const I3mTrack *theTrack)
{
    return theTrack->m_keyCount;
}

const unsigned short *i3mNodeFindKeyframeAtTime(const I3mNode *theNode, const float *theTimes,
                                     float theTime)
{
    int stride = (unsigned char)theNode->m_keyStride;
    int count = theNode->m_keyCount;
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
    keys = theNode->m_keyframes;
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

void i3dMultiplyQuat(float *theOut, const float *a, const float *b)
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

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002307C0);

extern void func_00237480(I3dVector, const I3dVector, const I3dVector, float);

// the shorter way round: the first one's sign is turned when they point apart
void i3dLerpQuatShortest(I3dVector theOut, const I3dVector theFirst, const I3dVector theSecond,
                         float theWeight)
{
    if (func_00230610(theFirst, theSecond) < 0.0f) {
        I3dVector negated ALIGNED(16);

        i3dVuScaleVector(negated, theFirst, -1.0f);
        func_00237480(theOut, negated, theSecond, theWeight);
    } else {
        func_00237480(theOut, theFirst, theSecond, theWeight);
    }
}
extern float acosf(float);

void i3dSlerpQuat(I3dVector theOut, const I3dVector theFirst, const I3dVector theSecond,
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

        i3dVuScaleVector(weighted[0], theFirst, firstWeight);
        i3dVuScaleVector(weighted[1], theSecond, secondWeight);
        i3dVuAddVector(theOut, weighted[0], weighted[1]);
    }
    func_00230660(theOut, theOut);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230AE8);

void i3dSquadQuat(I3dVector theOut, const I3dVector theFirst, const I3dVector theSecond,
                  const I3dVector theControl0, const I3dVector theControl1, float theWeight)
{
    I3dVector ends ALIGNED(16);
    I3dVector controls ALIGNED(16);

    i3dSlerpQuat(ends, theFirst, theSecond, theWeight);
    if (theControl0 != theControl1 || theControl0[3] != theControl0[3] || theControl0[0] != theControl0[0] ||
        theControl0[1] != theControl0[1] || theControl0[2] != theControl0[2]) {
        i3dSlerpQuat(controls, theControl0, theControl1, theWeight);
        i3dSlerpQuat(theOut, controls, ends, 2.0f * theWeight * (1.0f - theWeight));
    } else {
        i3dSlerpQuat(theOut, theControl0, ends, 2.0f * theWeight * (1.0f - theWeight));
    }
}

extern u_long128 func_00230AE8(u_long128, u_long128, float);

// i3dSquadQuat with the quaternions in registers
u_long128 i3dVuSquadQuat(u_long128 theFirst, u_long128 theSecond, u_long128 theControl0,
                         u_long128 theControl1, float theWeight)
{
    u_long128 ends = func_00230AE8(theFirst, theSecond, theWeight);
    u_long128 controls = func_00230AE8(theControl0, theControl1, theWeight);

    return func_00230AE8(controls, ends, 2.0f * theWeight * (1.0f - theWeight));
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230D70);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00230DF8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00231098);

void i3dEulerToQuat(I3dVector theOut, const I3dVector theAngles)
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

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dTransformRay);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002312E0);

extern int func_002312E0(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, int);

int i3dTestTriangleRayModeZero(const float *theRay, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theUnusedMat)
{
    return func_002312E0(theRay, theTriangle, theVertices, theQuery, theNode, theTwoSided, 0);
}

int i3dTestTriangleRayModeOne(const float *theRay, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theUnusedMat)
{
    return func_002312E0(theRay, theTriangle, theVertices, theQuery, theNode, theTwoSided, 1);
}

int i3dTestTriangleRayModeThree(const float *theRay, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theUnusedMat)
{
    return func_002312E0(theRay, theTriangle, theVertices, theQuery, theNode, theTwoSided, 3);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00231528);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00231948);

extern int func_00231948(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char,
                         I3dMatrix *, int);

int i3dTestTriangleShapeModeZero(const float *theShape, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theMat)
{
    return func_00231948(theShape, theTriangle, theVertices, theQuery, theNode, theTwoSided, theMat, 0);
}

int i3dTestTriangleShapeModeOne(const float *theShape, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theMat)
{
    return func_00231948(theShape, theTriangle, theVertices, theQuery, theNode, theTwoSided, theMat, 1);
}

int i3dTestTriangleShapeModeTwo(const float *theShape, unsigned short *theTriangle, I3dVector *theVertices,
                  I3cQuery *theQuery, int theNode, unsigned char theTwoSided, I3dMatrix *theMat)
{
    return func_00231948(theShape, theTriangle, theVertices, theQuery, theNode, theTwoSided, theMat, 2);
}

// Goes down the collision tree and tests the triangles of each leaf whose box
// the shape touches. Returns the number of hits, or -1 when the query stops.
int i3dTraverseBvhNode(const I3cTraverseContext *theContext, I3cTreeNode *theNode,
                  I3dVector *theVertices, const I3dVector theParentCenter,
                  const I3dVector theParentExtent, unsigned char theTwoSided);
int i3dTraverseBvhNode(const I3cTraverseContext *theContext, I3cTreeNode *theNode,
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

    i3dSubtractVector(delta, theContext->m_shape, center);
    hits = 0;
    if (theContext->m_boundsTest(delta, theContext->m_shape + 4, halfSize)) {
        hits = 1;
    }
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
                    int res = i3dTraverseBvhNode(theContext, child, theVertices, center, halfSize, theTwoSided);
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

// NON_MATCHING: only five stores of the prologue are in another order
// (0xC4 before 0x90, 0xD0 before 0x84, 0xD4 before 0x88): the spilled
// parameters and the locals alternate with the context's fields one place off.
// Runs a query over every collision tree of the model: the shape is taken to
// each node's space (without its scale when theScaled) and goes down the tree.
#ifdef NON_MATCHING
extern void i3dTransformRay(I3dVector *, const I3dMatrix, const float *);

int i3cQueryQueryShape(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat, I3cBoundsTest theBoundsTest,
                  I3cTriangleTest theTriangleTest, unsigned char theScaled)
{
    I3dMatrix matrix;
    I3dVector scale[2]; /* The scale of the node's matrix and its inverse. */
    I3dVector shape[2];
    I3cTraverseContext context;
    I3dVector center;
    I3dVector extent;
    const I3cRoot *root;
    int count;
    int hits;
    int perNode;
    unsigned char twoSided;
    int anyGroup;
    int i, j;

    root = (const I3cRoot *)theQuery->m_root;
    anyGroup = theQuery->m_allGroups != 0;
    count = root->m_nodeCount;
    hits = 0;
    perNode = 1;
    context.m_boundsTest = theBoundsTest;
    context.m_triTest = theTriangleTest;
    context.m_mat = 0;
    context.m_shape = (const float *)shape;
    context.m_query = theQuery;
    context.m_group = 0;
    twoSided = root->m_twoSided != 0;
    if (theScaled) {
        if (D_002DB634) {
            context.m_mat = (I3dMatrix *)scale;
            scale[1][3] = scale[0][3] = 1.0f;
        } else {
            theScaled = 0;
        }
    }
    if (theQuery->m_colli_tbl == 0 || theQuery->m_mat == 0) {
        perNode = 0;
        i3dCopyMatrixQuads(matrix, *theMat);
        if (theScaled) {
            for (i = 0; i < 3; ++i) {
                float s = func_002375A8(matrix[i]);

                scale[0][i] = s;
                if (s != 0.0f) {
                    s = 1.0f / s;
                }
                scale[1][i] = s;
                i3dScaleVectorFour(matrix[i], matrix[i], s);
            }
        }
        i3dInvertAffineMatrix(matrix, matrix);
        i3dTransformRay(shape, matrix, theShape);
    }
    for (i = 0; i < count; ++i) {
        if (root->m_nodes[i].m_unk06 == 0) {
            continue;
        }
        if (perNode) {
            unsigned short index = theQuery->m_colli_tbl[i];

            if (index == 0xFFFF) {
                continue;
            }
            i3dMultiplyMatrix(matrix, *theMat, theQuery->m_mat[index]);
            if (theScaled) {
                for (j = 0; j < 3; ++j) {
                    float s = func_002375A8(matrix[j]);

                    scale[0][j] = s;
                    if (s != 0.0f) {
                        s = 1.0f / s;
                    }
                    scale[1][j] = s;
                    i3dScaleVectorFour(matrix[j], matrix[j], s);
                }
            }
            i3dInvertAffineMatrix(matrix, matrix);
            i3dTransformRay(shape, matrix, theShape);
        }
        context.m_group = i;
        {
            int entries = root->m_nodes[i].m_entryCount;

            for (j = 0; j < entries; ++j) {
                I3cNodeEntry *entry = &root->m_nodes[i].m_entries[j];

                if (anyGroup || entry->m_group == theQuery->m_group) {
                    theQuery->m_nodeEntry = (int)entry;
                    if (theScaled) {
                        i3dMultiplyVectorLanes(center, entry->m_center, scale[0]);
                        i3dMultiplyVectorLanes(extent, entry->m_extent, scale[0]);
                        hits += i3dTraverseBvhNode(&context, entry->m_bvhRoot, (I3dVector *)entry->m_vertices, center,
                                              extent, twoSided);
                    } else {
                        hits += i3dTraverseBvhNode(&context, entry->m_bvhRoot, (I3dVector *)entry->m_vertices,
                                              entry->m_center, entry->m_extent, twoSided);
                    }
                }
            }
        }
    }
    return hits;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3cQueryQueryShape);
#endif

int i3cQueryQuerySphereShape(I3cQuery *theQuery, float *theSphere, I3dMatrix *theMat)
{
    return i3cQueryQueryShape(theQuery, theSphere, theMat, func_002348F8, func_00231528, 1);
}

extern int i3dTestBoxEdgeCrossAxes(const float *, const float *, const float *);

int i3cQueryCollideLine(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return i3cQueryQueryShape(theQuery, theShape, theMat, i3dTestBoxEdgeCrossAxes, i3dTestTriangleRayModeZero, 0);
}

extern int i3dTestBoxDirectionAxes(const float *, const float *, const float *);

void i3cQueryQuerySegmentShape(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    i3cQueryQueryShape(theQuery, theShape, theMat, i3dTestBoxDirectionAxes, i3dTestTriangleRayModeOne, 0);
}

extern int func_00234A50(const float *, const float *, const float *);

int i3cQueryCollideRay(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return i3cQueryQueryShape(theQuery, theShape, theMat, func_00234A50, i3dTestTriangleRayModeThree, 0);
}

extern int func_00234CE8(const float *, const float *, const float *);

int i3cQueryCollideSweptZero(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return i3cQueryQueryShape(theQuery, theShape, theMat, func_00234CE8, i3dTestTriangleShapeModeZero, 1);
}

extern int func_00234C30(const float *, const float *, const float *);
extern int i3dTestTriangleShapeModeOne(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);

int i3cQueryCollideSweptOne(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return i3cQueryQueryShape(theQuery, theShape, theMat, func_00234C30, i3dTestTriangleShapeModeOne, 1);
}

extern int i3dTestExpandedBoxBounds(const float *, const float *, const float *);
extern int i3dTestTriangleShapeModeTwo(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);

int i3cQueryCollideCapsule(I3cQuery *theQuery, float *theCapsule, I3dMatrix *theMat)
{
    return i3cQueryQueryShape(theQuery, theCapsule, theMat, i3dTestExpandedBoxBounds, i3dTestTriangleShapeModeTwo, 1);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002325D0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00232BE8);

extern int func_002325D0(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);

int func_002331C8(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return i3cQueryQueryShape(theQuery, theShape, theMat, i3dTestExpandedBoxBounds, func_002325D0, 1);
}

extern int func_00232BE8(const float *, unsigned short *, I3dVector *, I3cQuery *, int, unsigned char, I3dMatrix *);

int i3cQueryCollideAltShape(I3cQuery *theQuery, float *theShape, I3dMatrix *theMat)
{
    return i3cQueryQueryShape(theQuery, theShape, theMat, func_00234C30, func_00232BE8, 1);
}

void i3dSetToleranceFloat(float theValue)
{
    D_002DB630 = theValue;
}

float i3dGetToleranceFloat(void)
{
    return D_002DB630;
}

void i3dSetScaledQueryEnabled(int theValue)
{
    D_002DB634 = theValue;
}

unsigned char i3dGetScaledQueryEnabled(void)
{
    return D_002DB634;
}

void i3dComputeBarycentricWeights(I3dVector theWeights, const I3dVector *theVertices,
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

    i3dVuSubtractVector(a, theVertices[theTriangle[0]], thePoint);
    i3dVuSubtractVector(b, theVertices[theTriangle[1]], thePoint);
    i3dVuSubtractVector(c, theVertices[theTriangle[2]], thePoint);
    i3dVuCrossVector(crossA, b, c);
    i3dVuCrossVector(crossB, c, a);
    i3dVuCrossVector(crossC, a, b);
    areas[0] = func_002375A8(crossA);
    areas[1] = func_002375A8(crossB);
    areaC = func_002375A8(crossC);
    areas[2] = areaC;
    i3dVuScaleVector(theWeights, areas, 1.0f / (areas[0] + areas[1] + areaC));
}

// NON_MATCHING: 2 edits: the load of c[0] and the first mula.s are the other way round
#ifdef NON_MATCHING
typedef struct I3cAttrPtrs {
    const float *p[3];
} I3cAttrPtrs;

long long i3dInterpolateTriangleAttrs(I3cAttrValue *theOut, const I3cQuery *theQuery, const unsigned short *theTriangle,
                  const I3dVector *theVertices, const float *theDefault, const I3dVector thePoint)
{
    long long ret = 0;
    const I3cNodeEntry *entry = (const I3cNodeEntry *)theQuery->m_nodeEntry;
    const I3cTriangleAttr *table = (const I3cTriangleAttr *)entry->m_triAttrs;
    register const float *def PS2_REG("$17") = theDefault;

    if (table != 0) {
        const I3cRoot *root = (const I3cRoot *)theQuery->m_root;
        const I3cTriangleAttr *attr = &table[theTriangle[3]];
        unsigned int stride = root->m_attrStride;
        const unsigned char *base = (const unsigned char *)(root + 1);
        I3cAttrPtrs verts;
        {
            I3cAttrPtrs tmp;
            tmp.p[0] = (const float *)(base + attr->m_index0 * stride);
            tmp.p[1] = (const float *)(base + attr->m_index1 * stride);
            tmp.p[2] = (const float *)(base + attr->m_index2 * stride);
            verts = tmp;
        }
        {
            I3dVector weights ALIGNED(16);

            i3dComputeBarycentricWeights(weights, theVertices, theTriangle, thePoint);

            switch ((long long)attr->m_attrMode >> 4) {
            default:
                __builtin_memset(theOut, 0, 20);
                break;
            case 1:
                theOut[0].f = verts.p[0][0] * weights[0] + verts.p[1][0] * weights[1] + verts.p[2][0] * weights[2];
                theOut[1].f = verts.p[0][1] * weights[0] + verts.p[1][1] * weights[1] + verts.p[2][1] * weights[2];
                theOut[2].f = def[0];
                theOut[3].f = def[1];
                theOut[4].f = def[2];
                break;
            case 3:
                {
                    float w0 = weights[0];
                    float w1 = weights[1];
                    float w2 = weights[2];
                    register const float *a PS2_REG("$15") = verts.p[0];
                    register const float *b PS2_REG("$14") = verts.p[1];
                    const float *c = verts.p[2];
                    float v0 = a[0] * w0 + b[0] * w1;
                    v0 += c[0] * w2;
                    float v1 = a[1] * w0 + b[1] * w1;
                    v1 += c[1] * w2;
                    float v2 = a[2] * w0 + b[2] * w1;
                    v2 += c[2] * w2;
                    float v3 = a[3] * w0 + b[3] * w1;
                    v3 += c[3] * w2;
                    float v4 = a[4] * w0 + b[4] * w1;
                    v4 += c[4] * w2;

                    theOut[0].f = v0;
                    theOut[1].f = v1;
                    theOut[2].f = v2;
                    theOut[3].f = v3;
                    theOut[4].f = v4;
                }
                break;
            case 2:
                theOut[0].f = 0.0f;
                theOut[1].f = 0.0f;
                theOut[2].f = verts.p[0][0] * weights[0] + verts.p[1][0] * weights[1] + verts.p[2][0] * weights[2];
                theOut[3].f = verts.p[0][1] * weights[0] + verts.p[1][1] * weights[1] + verts.p[2][1] * weights[2];
                theOut[4].f = verts.p[0][2] * weights[0] + verts.p[1][2] * weights[1] + verts.p[2][2] * weights[2];
                break;
            }
            ret = (long long)attr->m_attrMode >> 4;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dInterpolateTriangleAttrs);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00233628);

float i3dDistanceSqPointLine(const I3dVector thePoint, const I3dVector theOrigin,
                    const I3dVector theDirection, float *theProjection)
{
    I3dVector delta ALIGNED(16);
    I3dVector projected ALIGNED(16);
    register float lengthSq PS2_REG("$f20");
    float projection;
    register float zero PS2_REG("$f0");

    i3dSubtractVector(delta, thePoint, theOrigin);
    lengthSq = i3dDotVector(theDirection, theDirection);
    zero = 0.0f;
    projection = zero;
    if (lengthSq > zero) {
        float dot = i3dDotVector(delta, theDirection);
        projection = dot / lengthSq;
        i3dScaleVectorFour(projected, theDirection, projection);
        i3dSubtractVector(delta, delta, projected);
    }
    if (theProjection != 0) {
        *theProjection = projection;
    }
    return i3dDotVector(delta, delta);
}

float i3dDistanceSqPointRay(const I3dVector thePoint, const I3dVector theOrigin,
                    const I3dVector theDirection, float *theProjection)
{
    I3dVector delta ALIGNED(16);
    I3dVector projected ALIGNED(16);
    register float projection PS2_REG("$f20");
    register float zero PS2_REG("$f0");

    i3dSubtractVector(delta, thePoint, theOrigin);
    projection = i3dDotVector(delta, theDirection);
    zero = 0.0f;
    if (projection <= zero) {
        projection = zero;
    } else {
        float lengthSq = i3dDotVector(theDirection, theDirection);
        projection /= lengthSq;
        i3dScaleVectorFour(projected, theDirection, projection);
        i3dSubtractVector(delta, delta, projected);
    }
    if (theProjection != 0) {
        *theProjection = projection;
    }
    return i3dDotVector(delta, delta);
}

float i3dDistSqPointSegment(const I3dVector thePoint, const I3dVector theOrigin,
                    const I3dVector theDirection, float *theProjection)
{
    I3dVector delta ALIGNED(16);
    I3dVector projected ALIGNED(16);
    register float projection PS2_REG("$f20");
    register float zero PS2_REG("$f0");

    i3dSubtractVector(delta, thePoint, theOrigin);
    projection = i3dDotVector(delta, theDirection);
    zero = 0.0f;
    if (projection <= zero) {
        projection = zero;
    } else {
        float lengthSq = i3dDotVector(theDirection, theDirection);

        if (lengthSq <= projection) {
            projection = 1.0f;
            i3dSubtractVector(delta, delta, theDirection);
        } else {
            projection /= lengthSq;
            i3dScaleVectorFour(projected, theDirection, projection);
            i3dSubtractVector(delta, delta, projected);
        }
    }
    if (theProjection != 0) {
        *theProjection = projection;
    }
    return i3dDotVector(delta, delta);
}

float i3dDistanceSqLineLine(const I3dVector theOrigin0, const I3dVector theDir0,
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

    i3dSubtractVector(r, theOrigin1, theOrigin0);
    a = i3dDotVector(theDir0, theDir0);
    b = i3dDotVector(theDir0, theDir1);
    e = i3dDotVector(theDir1, theDir1);
    c = i3dDotVector(r, theDir0);
    f = i3dDotVector(r, r);
    det = __builtin_fabsf(a * e - b * b);

    if (det >= 0.0001f) {
        float invDet = 1.0f / det;

        d = i3dDotVector(r, theDir1);
        s = (e * c - b * d) * invDet;
        t = (b * c - a * d) * invDet;
        distSq = s * (a * s - b * t - 2.0f * c) + t * (e * t - b * s + 2.0f * d) + f;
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

float i3dDistanceSqLineRay(const I3dVector theOrigin0, const I3dVector theDir0,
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

    i3dSubtractVector(r, theOrigin1, theOrigin0);
    a = i3dDotVector(theDir0, theDir0);
    b = i3dDotVector(theDir0, theDir1);
    e = i3dDotVector(theDir1, theDir1);
    c = i3dDotVector(r, theDir0);
    f = i3dDotVector(r, r);
    det = __builtin_fabsf(a * e - b * b);

    if (det >= 0.0001f) {
        d = i3dDotVector(r, theDir1);
        t = b * c - a * d;
        if (t >= 0.0f) {
            float invDet = 1.0f / det;

            s = (e * c - b * d) * invDet;
            t *= invDet;
            distSq = s * (a * s - b * t - 2.0f * c) + t * (e * t - b * s + 2.0f * d) + f;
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

float i3dDistanceSqLineSegment(const I3dVector theOrigin0, const I3dVector theDir0,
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

    i3dSubtractVector(r, theOrigin1, theOrigin0);
    a = i3dDotVector(theDir0, theDir0);
    b = i3dDotVector(theDir0, theDir1);
    e = i3dDotVector(theDir1, theDir1);
    c = i3dDotVector(r, theDir0);
    f = i3dDotVector(r, r);
    det = __builtin_fabsf(a * e - b * b);

    if (det >= 0.0001f) {
        d = i3dDotVector(r, theDir1);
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

float i3dDistanceSqRayRay(const I3dVector theOrigin0, const I3dVector theDir0,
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

    i3dSubtractVector(r, theOrigin1, theOrigin0);
    a = i3dDotVector(theDir0, theDir0);
    b = i3dDotVector(theDir0, theDir1);
    e = i3dDotVector(theDir1, theDir1);
    c = i3dDotVector(r, theDir0);
    f = i3dDotVector(r, r);
    det = __builtin_fabsf(a * e - b * b);

    if (det >= 0.0001f) {
        d = -i3dDotVector(r, theDir1);
        s = e * c + b * d;
        t = b * c + a * d;
        if (s >= 0.0f) {
            if (t >= 0.0f) {
                float invDet = 1.0f / det;

                s *= invDet;
                t *= invDet;
                distSq = s * (a * s - b * t - 2.0f * c) + t * (e * t - b * s - 2.0f * d) + f;
            } else {
                t = 0.0f;
                if (c < 0.0f) {
                    s = 0.0f;
                    distSq = f;
                } else {
                    s = c / a;
                    distSq = f - c * s;
                }
            }
        } else if (t >= 0.0f) {
            s = 0.0f;
            if (d < 0.0f) {
                t = 0.0f;
                distSq = f;
            } else {
                t = d / e;
                distSq = f - d * t;
            }
        } else if (c > 0.0f) {
            s = c / a;
            t = 0.0f;
            distSq = f - c * s;
        } else {
            s = 0.0f;
            if (d <= 0.0f) {
                t = 0.0f;
                distSq = f;
            } else {
                t = d / e;
                distSq = f - d * t;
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
    } else if (c <= 0.0f) {
        d = -i3dDotVector(r, theDir1);
        s = 0.0f;
        t = d / e;
        distSq = f - d * t;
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

float i3dDistSqSegmentSegment(const I3dVector theOrigin0, const I3dVector theDir0,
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

    i3dSubtractVector(r, theOrigin1, theOrigin0);
    a = i3dDotVector(theDir0, theDir0);
    b = i3dDotVector(theDir0, theDir1);
    e = i3dDotVector(theDir1, theDir1);
    c = i3dDotVector(r, theDir0);
    f = i3dDotVector(r, r);
    det = __builtin_fabsf(a * e - b * b);

    if (det >= 0.0001f) {
        float d = -i3dDotVector(r, theDir1);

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
        float d = -i3dDotVector(r, theDir1);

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

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002348F8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00234A50);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dTestBoxEdgeCrossAxes);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dTestBoxDirectionAxes);

int i3dTestExpandedBoxBounds(const I3dVector theCapsule, const I3dVector theAxis, const I3dVector theHalfExtents)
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

int i3dTestSphereSphereHit(const I3dVector theFirstSphere, const I3dVector theSecondSphere)
{
    float radius = theFirstSphere[3] + theSecondSphere[3];
    float radiusSq = radius * radius;

    return func_00233628(theFirstSphere, theSecondSphere) <= radiusSq;
}

int i3dTestSphereLineHit(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];

    return i3dDistanceSqPointLine(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int i3dTestSphereRayHit(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];
    return i3dDistanceSqPointRay(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int i3dTestSphereSegmentHit(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];
    return i3dDistSqPointSegment(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int i3dTestSweptSphereLineHit(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radius = theSphere[3] + theLinePoint[3];
    float radiusSq = radius * radius;

    return i3dDistanceSqPointLine(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int i3dTestSweptSphereRayHit(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radius = theSphere[3] + theLinePoint[3];
    float radiusSq = radius * radius;
    return i3dDistanceSqPointRay(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int i3dTestSweptSphereSegmentHit(const I3dVector theSphere, const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radius = theSphere[3] + theLinePoint[3];
    float radiusSq = radius * radius;
    return i3dDistSqPointSegment(theSphere, theLinePoint, theLineDir, 0) <= radiusSq;
}

int i3dTestCapsuleLineHit(const I3dVector theSphere, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];
    return i3dDistanceSqLineSegment(theLinePoint, theLineDir, theSphere, theAxis, 0, 0) <= radiusSq;
}

int i3dTestCapsuleRayHit(const I3dVector theSphere, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];
    return i3dDistSqSegmentSegment(theLinePoint, theLineDir, theSphere, theAxis, 0, 0) <= radiusSq;
}

int i3dTestCapsuleSegmentHit(const I3dVector theSphere, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    float radiusSq = theSphere[3] * theSphere[3];
    return func_00234390(theLinePoint, theLineDir, theSphere, theAxis, 0, 0) <= radiusSq;
}

int i3dTestDualCapsuleLineHit(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theOtherCapsule, const I3dVector theOtherAxis)
{
    float radius = theCapsule[3] + theOtherCapsule[3];
    float radiusSq = radius * radius;

    return i3dDistanceSqLineSegment(theOtherCapsule, theOtherAxis, theCapsule, theAxis, 0, 0) <= radiusSq;
}

int i3dTestDualCapsuleRayHit(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theOtherCapsule, const I3dVector theOtherAxis)
{
    float radius = theCapsule[3] + theOtherCapsule[3];
    float radiusSq = radius * radius;

    return i3dDistSqSegmentSegment(theOtherCapsule, theOtherAxis, theCapsule, theAxis, 0, 0) <= radiusSq;
}

int i3dTestDualCapsuleSegmentHit(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theOtherCapsule, const I3dVector theOtherAxis)
{
    float radius = theCapsule[3] + theOtherCapsule[3];
    float radiusSq = radius * radius;

    return func_00234390(theCapsule, theAxis, theOtherCapsule, theOtherAxis, 0, 0) <= radiusSq;
}

int i3dIntersectLineSphere(const I3dVector theCapsule, const I3dVector theAxis,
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

    i3dSubtractVector(delta, theSphere, theCapsule);
    radiusSq = radius * radius;
    axisSq = i3dDotVector(theAxis, theAxis);
    projection = i3dDotVector(delta, theAxis);
    distanceSq = i3dDotVector(delta, delta);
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

int i3dIntersectRaySphere(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = i3dIntersectLineSphere(theCapsule, theAxis, theSphere, &near, &far);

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

int i3dIntersectSegmentSphere(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = i3dIntersectLineSphere(theCapsule, theAxis, theSphere, &near, &far);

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

int i3dIntersectSweptSegmentSphere(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    I3dVector sphere;

    i3dCopyVectorQuad(sphere, theSphere);
    sphere[3] += theCapsule[3];
    return i3dIntersectSegmentSphere(theCapsule, theAxis, sphere, theNear, theFar);
}

int i3dIntersectSweptLineSphere(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    I3dVector sphere;

    i3dCopyVectorQuad(sphere, theSphere);
    sphere[3] += theCapsule[3];
    return i3dIntersectLineSphere(theCapsule, theAxis, sphere, theNear, theFar);
}

int i3dIntersectSweptRaySphere(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, float *theNear, float *theFar)
{
    I3dVector sphere;

    i3dCopyVectorQuad(sphere, theSphere);
    sphere[3] += theCapsule[3];
    return i3dIntersectRaySphere(theCapsule, theAxis, sphere, theNear, theFar);
}

int i3dTestCylinderSphereOverlap(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere)
{
    I3dVector end ALIGNED(16);
    I3dVector direction ALIGNED(16);
    I3dVector delta ALIGNED(16);
    float radius = theCapsule[3] + theSphere[3];
    float radiusSq = radius * radius;
    float projection;

    if (i3dDistSqPointSegment(theSphere, theCapsule, theAxis, 0) > radiusSq) {
        return 0;
    }
    i3dAddVector(end, theCapsule, theAxis);
    i3dNormalizeVector(direction, theAxis);
    i3dSubtractVector(delta, theCapsule, theSphere);
    projection = i3dDotVector(direction, delta);
    if (projection > theSphere[3]) {
        return 0;
    }
    i3dSubtractVector(delta, theSphere, end);
    projection = i3dDotVector(direction, delta);
    if (projection > theSphere[3]) {
        return 0;
    }
    return 1;
}

int i3dTestLineCylinderHit(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    return i3dIntersectCenteredCylinder(theLinePoint, theLineDir, theCapsule, theAxis, 0, 0) != 0;
}

int i3dTestRayCylinderHit(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    return i3dIntersectRayCylinder(theLinePoint, theLineDir, theCapsule, theAxis, 0, 0) != 0;
}

int i3dTestSegmentCylinderHit(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theLinePoint, const I3dVector theLineDir)
{
    return i3dIntersectSegmentCylinder(theLinePoint, theLineDir, theCapsule, theAxis, 0, 0) != 0;
}

void i3dBuildOrthonormalPair(I3dVector thePerpendicular, I3dVector theCross, const I3dVector theDirection)
{
    float x = theDirection[0];
    float y = theDirection[1];

    if (__builtin_fabsf(x) >= __builtin_fabsf(y)) {
        float z = theDirection[2];
        float scale = x * x + z * z;

        scale = 1.0f / __builtin_sqrtf(scale);
        thePerpendicular[1] = 0.0f;
        thePerpendicular[0] = -z * scale;
        thePerpendicular[2] = theDirection[0] * scale;
    } else {
        float z = theDirection[2];
        float scale = 1.0f / __builtin_sqrtf(y * y + z * z);

        thePerpendicular[0] = 0.0f;
        thePerpendicular[1] = theDirection[2] * scale;
        thePerpendicular[2] = -theDirection[1] * scale;
    }
    i3dCrossVector(theCross, theDirection, thePerpendicular);
}

// Constants of a function the linker dropped: 1e-7f and the "both ends hit" 0x111.
extern const unsigned int D_00303BB8[2] ALIGNED(8) = { 0x33D6BF95, 0x111 };

// NON_MATCHING: 23 edits, registers only: theRadius ($f20) and theLength ($f21) are the other way
// round, and with them b and the zero of the last part
#ifdef NON_MATCHING
int i3dIntersectLineCylinder(const I3dVector theLinePoint, const I3dVector theLineDir,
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
    i3dNormalizeVector(w, theAxis);
    i3dBuildOrthonormalPair(u, v, w);
    dirLocal[0] = i3dDotVector(u, theLineDir);
    dirLocal[1] = i3dDotVector(v, theLineDir);
    dirLocal[2] = i3dDotVector(w, theLineDir);
    invLen = 1.0f / __builtin_sqrtf(i3dDotVector(dirLocal, dirLocal));
    i3dScaleVectorFour(dirLocal, dirLocal, invLen);

    i3dSubtractVector(delta, theLinePoint, theCenter);
    originLocal[0] = i3dDotVector(u, delta);
    originLocal[1] = i3dDotVector(v, delta);
    pz = i3dDotVector(w, delta);
    originLocal[2] = pz;

    dz = dirLocal[2];
    absDz = __builtin_fabsf(dz);
    theLength *= 0.5f;

    if (1.0f - absDz <= 1e-7f) {
        hitCount = 2;
        if (originLocal[0] * originLocal[0] + originLocal[1] * originLocal[1] <= theRadius) {
            float invDz = -invLen / dz;

            t[0] = (pz - theLength) * invDz;
            t[1] = (pz + theLength) * invDz;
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
                t[0] = (b + root) * invA;
                t[1] = (b - root) * invA;
            }
        }
    } else {
        float invDz = 1.0f / dz;
        float tCap0 = (theLength - pz) * invDz;
        float tCap1 = (-theLength - pz) * invDz;
        float px = originLocal[0];
        float dx = dirLocal[0];
        float dy = dirLocal[1];
        float py = originLocal[1];
        float x = px + tCap0 * dx;
        float y = py + tCap0 * dy;

        if (x * x + y * y <= theRadius) {
            t[hitCount++] = tCap0 * invLen;
        }
        x = px + tCap1 * dx;
        y = py + tCap1 * dy;
        if (x * x + y * y <= theRadius) {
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
                float invA;
                float t0;

                theRadius = __builtin_sqrtf(disc);
                invA = 1.0f / a;
                t0 = (-b - theRadius) * invA;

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
                    float t1 = (theRadius - b) * invA;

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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dIntersectLineCylinder);
#endif

// The same of another dropped function, with its 0.5. The section is named so that the compiler
// says it again for the constants of the function below (it has lost count after the asm above).
extern const unsigned int D_00303BC8[3] __attribute__((section(".rodata"))) ALIGNED(8) = { 0x3F000000, 0x33D6BF95, 0x111 };

int i3dIntersectLineCapsule(const I3dVector theLinePoint, const I3dVector theLineDir,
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

    i3dNormalizeVector(w, theAxis);
    one = 1.0f;
    i3dBuildOrthonormalPair(u, v, w);

    dirLocal[0] = i3dDotVector(u, theLineDir);
    dirLocal[1] = i3dDotVector(v, theLineDir);
    dirLocal[2] = i3dDotVector(w, theLineDir);
    dirLen = __builtin_sqrtf(i3dDotVector(dirLocal, dirLocal));
    invLen = one / dirLen;
    i3dScaleVectorFour(dirLocal, dirLocal, invLen);

    i3dSubtractVector(delta, theLinePoint, theCapsule);
    originLocal[0] = i3dDotVector(u, delta);
    originLocal[1] = i3dDotVector(v, delta);
    originLocal[2] = i3dDotVector(w, delta);
    radiusSq = theCapsule[3] * theCapsule[3];
    axisLen = __builtin_sqrtf(i3dDotVector(theAxis, theAxis));

    dz = dirLocal[2];
    if (__builtin_fabsf(dz) >= 0.9999998808f || dirLen < 1e-7f) {
        float dot = i3dDotVector(theLineDir, theAxis);
        float d = radiusSq - originLocal[0] * originLocal[0] - originLocal[1] * originLocal[1];

        if (dot < 0.0f && d >= 0.0f) {
            float root = __builtin_sqrtf(d);

            t[0] = (originLocal[2] + root) * invLen;
            t[1] = ((originLocal[2] - root) - axisLen) * invLen;
            return 0x111;
        }
        if (dot > 0.0f && d >= 0.0f) {
            float root = __builtin_sqrtf(d);

            t[0] = -(root + originLocal[2]) * invLen;
            t[1] = ((root - originLocal[2]) + axisLen) * invLen;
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
        float s;
        float z;

        if (disc < 0.0f) {
            return 0;
        }
        if (disc > 0.0f) {
            float root = __builtin_sqrtf(disc);
            float invA = one / a;

            s = (-b - root) * invA;
            z = originLocal[2] + s * dz;
            if (z >= 0.0f && z <= axisLen) {
                t[hitCount++] = s * invLen;
            }
            s = (root - b) * invA;
            z = originLocal[2] + s * dz;
            if (z >= 0.0f && z <= axisLen) {
                t[hitCount++] = s * invLen;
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
                float z;

                s = -b - root;
                z = originLocal[2] + s * dz;
                if (z <= 0.0f) {
                    t[hitCount++] = s * invLen;
                }
                if (hitCount < 2) {
                    s = root - b;
                    z = originLocal[2] + s * dz;
                    if (z <= 0.0f) {
                        t[hitCount++] = s * invLen;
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

                    s = -b - root;
                    z = originLocal[2] + s * dz;
                    if (z >= axisLen) {
                        t[hitCount++] = s * invLen;
                    }
                    if (hitCount < 2) {
                        s = root - b;
                        z = originLocal[2] + s * dz;
                        if (z >= axisLen) {
                            t[hitCount++] = s * invLen;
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

int i3dIntersectCenteredCylinder(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    I3dVector center ALIGNED(16);
    float length;

    i3dScaleVectorFour(center, theAxis, 0.5f);
    i3dAddVector(center, center, theCapsule);
    length = __builtin_sqrtf(i3dDotVector(theAxis, theAxis));
    return i3dIntersectLineCylinder(theLinePoint, theLineDir, center, theAxis,
                         theNear, theFar, length, theCapsule[3]);
}

int i3dIntersectRayCylinder(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = i3dIntersectCenteredCylinder(theLinePoint, theLineDir, theCapsule, theAxis, &near, &far);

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

int i3dIntersectSegmentCylinder(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = i3dIntersectCenteredCylinder(theLinePoint, theLineDir, theCapsule, theAxis, &near, &far);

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

int i3dTestLineSweptCylinderHit(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, const I3dVector theRay)
{
    I3dVector center ALIGNED(16);
    float length;
    float radius;

    i3dScaleVectorFour(center, theAxis, 0.5f);
    i3dAddVector(center, center, theCapsule);
    length = __builtin_sqrtf(i3dDotVector(theAxis, theAxis));
    radius = theSphere[3];
    return i3dIntersectLineCylinder(theSphere, theRay, center, theAxis, 0, 0,
                         length + 2.0f * radius, theCapsule[3] + radius) != 0;
}

int i3dTestRaySweptCylinderHit(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, const I3dVector theRay)
{
    I3dVector center ALIGNED(16);
    float near;
    float far;
    float length;
    float radius;
    int hit;
    if (i3dTestCylinderSphereOverlap(theCapsule, theAxis, theSphere) != 0) {
        return 1;
    }
    i3dScaleVectorFour(center, theAxis, 0.5f);
    i3dAddVector(center, center, theCapsule);
    length = __builtin_sqrtf(i3dDotVector(theAxis, theAxis));
    radius = theSphere[3];
    hit = i3dIntersectLineCylinder(theSphere, theRay, center, theAxis, &near, &far,
                        length + 2.0f * radius, theCapsule[3] + radius);
    if (hit == 0 || far < 0.0f) {
        return 0;
    }
    return 1;
}

int i3dTestSegmentSweptCylinderHit(const I3dVector theCapsule, const I3dVector theAxis,
                  const I3dVector theSphere, const I3dVector theRay)
{
    I3dVector center;
    float near;
    float far;
    float length;
    float radius;
    int hit;

    if (i3dTestCylinderSphereOverlap(theCapsule, theAxis, theSphere) != 0) {
        return 1;
    }
    i3dScaleVectorFour(center, theAxis, 0.5f);
    i3dAddVector(center, center, theCapsule);
    length = __builtin_sqrtf(i3dDotVector(theAxis, theAxis));
    radius = theSphere[3];
    hit = i3dIntersectLineCylinder(theSphere, theRay, center, theAxis, &near, &far,
                        length + 2.0f * radius, theCapsule[3] + radius);
    if (hit == 0 || near > 1.0f || far < 0.0f) {
        return 0;
    }
    return 1;
}

int i3dIntersectRayCapsule(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = i3dIntersectLineCapsule(theLinePoint, theLineDir, theCapsule, theAxis, &near, &far);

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

int i3dIntersectSegmentCapsule(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    float near;
    float far;
    int hit = i3dIntersectLineCapsule(theLinePoint, theLineDir, theCapsule, theAxis, &near, &far);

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

int i3dIntersectLineSweptCapsule(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    I3dVector capsule;

    i3dCopyVectorQuad(capsule, theCapsule);
    capsule[3] += theLinePoint[3];
    return i3dIntersectLineCapsule(theLinePoint, theLineDir, capsule, theAxis, theNear, theFar);
}

int i3dIntersectRaySweptCapsule(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    I3dVector capsule;
    float near;
    float far;
    int hit;

    i3dCopyVectorQuad(capsule, theCapsule);
    capsule[3] += theLinePoint[3];
    hit = i3dIntersectLineCapsule(theLinePoint, theLineDir, capsule, theAxis, &near, &far);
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

int i3dIntersectSegmentSweptCapsule(const I3dVector theLinePoint, const I3dVector theLineDir,
                  const I3dVector theCapsule, const I3dVector theAxis,
                  float *theNear, float *theFar)
{
    I3dVector capsule;
    float near;
    float far;
    int hit;

    i3dCopyVectorQuad(capsule, theCapsule);
    capsule[3] += theLinePoint[3];
    hit = i3dIntersectLineCapsule(theLinePoint, theLineDir, capsule, theAxis, &near, &far);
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

void i3dZeroVectorQuad(I3dVector theVector)
{
#ifndef TARGET_PS2
    const u_long128 i3dZeroQuadword = {{0, 0, 0, 0}};
#endif

    *(u_long128 *)theVector = i3dZeroQuadword;
}

void i3dZeroMatrixQuads(I3dMatrix theMatrix)
{
    u_long128 *rows = (u_long128 *)theMatrix;
#ifndef TARGET_PS2
    const u_long128 i3dZeroQuadword = {{0, 0, 0, 0}};
#endif

    rows[1] = i3dZeroQuadword;
    rows[2] = i3dZeroQuadword;
    rows[3] = i3dZeroQuadword;
    rows[0] = i3dZeroQuadword;
}

void i3dCopyVectorQuad(I3dVector theOut, const I3dVector theIn)
{
    *(u_long128 *)theOut = *(const u_long128 *)theIn;
}

void i3dCopyMatrixQuads(I3dMatrix theOut, const I3dMatrix theIn)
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
void i3dSetIdentityMatrix(I3dMatrix theMatrix)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dSetIdentityMatrix);
#endif

// NON_MATCHING: 10/10 differ, 13 edits
#ifdef NON_MATCHING
void i3dScaleVectorFour(I3dVector theOut, const I3dVector theIn, float theScale)
{
    int count;

    for (count = 4; count != 0; --count) {
        *theOut = *theIn * theScale;
        ++theOut;
        ++theIn;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dScaleVectorFour);
#endif

// NON_MATCHING: 12/12 differ, 17 edits
#ifdef NON_MATCHING
void i3dScaleVectorThree(I3dVector theOut, const I3dVector theIn, float theScale)
{
    *(u_long128 *)theOut = *(const u_long128 *)theIn;
    theOut[0] *= theScale;
    theOut[1] *= theScale;
    theOut[2] *= theScale;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dScaleVectorThree);
#endif

// NON_MATCHING: 25/25 differ, 38 edits
#ifdef NON_MATCHING
void i3dTransformVector(I3dVector theOut, const I3dMatrix theMatrix, const I3dVector theIn)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dTransformVector);
#endif

// NON_MATCHING: 16/17 differ, 28 edits
#ifdef NON_MATCHING
void i3dAddVector(I3dVector theOut, const I3dVector theLeft, const I3dVector theRight)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dAddVector);
#endif

// NON_MATCHING: 10/11 differ, 15 edits
#ifdef NON_MATCHING
void i3dSubtractVector(I3dVector theOut, const I3dVector theLeft, const I3dVector theRight)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dSubtractVector);
#endif

// NON_MATCHING: 10/10 differ, 13 edits
#ifdef NON_MATCHING
void i3dNegateVector(I3dVector theOut, const I3dVector theIn)
{
    const float *end = theIn + 4;

    do {
        *theOut++ = 0.0f - *theIn++;
    } while (theIn != end);
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dNegateVector);
#endif

// NON_MATCHING: 11/11 differ, 15 edits
#ifdef NON_MATCHING
void i3dMultiplyVectorLanes(I3dVector theOut, const I3dVector theLeft, const I3dVector theRight)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dMultiplyVectorLanes);
#endif

// NON_MATCHING: 16/16 differ, 19 edits
#ifdef NON_MATCHING
void i3dLerpVector(I3dVector theOut, const I3dVector theLeft, const I3dVector theRight, float theWeight)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dLerpVector);
#endif

// NON_MATCHING: 14/14 differ, 17 edits
#ifdef NON_MATCHING
void i3dClampVector(I3dVector theOut, const I3dVector theIn, float theMin, float theMax)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dClampVector);
#endif

// NON_MATCHING: 16/17 differ, 26 edits
#ifdef NON_MATCHING
void i3dCrossVector(I3dVector theOut, const I3dVector theLeft, const I3dVector theRight)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dCrossVector);
#endif

// NON_MATCHING: 10/10 differ, 10 edits
#ifdef NON_MATCHING
float i3dDotVector(const I3dVector theLeft, const I3dVector theRight)
{
    float x = theLeft[0] * theRight[0];
    float y = theLeft[1] * theRight[1];
    float z = theLeft[2] * theRight[2];

    return (x + y) + z;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dDotVector);
#endif

// NON_MATCHING: 27/27 differ, 43 edits
#ifdef NON_MATCHING
void i3dNormalizeVector(I3dVector theOut, const I3dVector theIn)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dNormalizeVector);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236B60);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236B70);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236B80);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236B90);

// NON_MATCHING: 15/22 differ, 23 edits
#ifdef NON_MATCHING
void i3dTranslateMatrixCopy(I3dMatrix theOut, const I3dMatrix theIn, const I3dVector theTranslation)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dTranslateMatrixCopy);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dInvertAffineMatrix);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236C78);

// NON_MATCHING: 25/25 differ, 32 edits
#ifdef NON_MATCHING
void i3dTransposeMatrix(I3dMatrix theOut, const I3dMatrix theIn)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dTransposeMatrix);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dMultiplyMatrix);

void i3dRotateMatrixX(I3dMatrix theOut, I3dMatrix theIn, float theAngle)
{
    I3dMatrix rotation;

    i3dSetIdentityMatrix(rotation);
    rotation[1][1] = __builtin_cosf(theAngle);
    rotation[1][2] = -__builtin_sinf(theAngle);
    rotation[2][1] = __builtin_sinf(theAngle);
    rotation[2][2] = __builtin_cosf(theAngle);
    i3dMultiplyMatrix(theOut, rotation, theIn);
}

void i3dRotateMatrixY(I3dMatrix theOut, I3dMatrix theIn, float theAngle)
{
    I3dMatrix rotation;

    i3dSetIdentityMatrix(rotation);
    rotation[0][0] = __builtin_cosf(theAngle);
    rotation[2][0] = __builtin_sinf(theAngle);
    rotation[0][2] = -__builtin_sinf(theAngle);
    rotation[2][2] = __builtin_cosf(theAngle);
    i3dMultiplyMatrix(theOut, rotation, theIn);
}

void i3dRotateMatrixZ(I3dMatrix theOut, I3dMatrix theIn, float theAngle)
{
    I3dMatrix rotation;

    i3dSetIdentityMatrix(rotation);
    rotation[0][0] = __builtin_cosf(theAngle);
    rotation[0][1] = -__builtin_sinf(theAngle);
    rotation[1][0] = __builtin_sinf(theAngle);
    rotation[1][1] = __builtin_cosf(theAngle);
    i3dMultiplyMatrix(theOut, rotation, theIn);
}

void i3dRotateMatrixZyx(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    i3dRotateMatrixZ(theOut, theIn, theAngles[2]);
    i3dRotateMatrixY(theOut, theOut, theAngles[1]);
    return i3dRotateMatrixX(theOut, theOut, theAngles[0]);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236F60);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00236F98);

extern void i3dTransformVector(I3dVector, const I3dMatrix, const I3dVector);
extern void i3dTranslateMatrixCopy(I3dMatrix, const I3dMatrix, const I3dVector);
// Projects a point to the GS's fixed-point window coordinates (x and y with 4
// bits of fraction); theMode says whether z and w carry the fraction too.
void i3dProjectVertexFixed(int theOut[4], const I3dMatrix theMatrix, const I3dVector theVertex, int theMode)
{
    I3rClipSphere projected;
    float w;
    float reciprocal;

    i3dTransformVector(projected.m_vector, theMatrix, theVertex);
    w = projected.m_vector[3];
    reciprocal = 1.0f / w;
    projected.m_vector[0] *= reciprocal;
    projected.m_vector[1] *= reciprocal;
    projected.m_vector[2] *= reciprocal;
    theOut[0] = (int)(projected.m_vector[0] * 16.0f);
    theOut[1] = (int)(projected.m_vector[1] * 16.0f);
    switch (theMode) {
    case 0:
        theOut[2] = (int)(projected.m_vector[2] * 16.0f);
        theOut[3] = (int)(w * 16.0f);
        break;
    case 1:
        theOut[2] = (int)projected.m_vector[2];
        theOut[3] = (int)w;
        break;
    }
}

void i3dBuildCameraViewMatrix(I3dMatrix theOut, const I3dVector theTranslation,
                  const I3dVector theForward, const I3dVector theUp)
{
    I3dMatrix view ALIGNED(16);
    I3dVector right ALIGNED(16);

    i3dSetIdentityMatrix(view);
    i3dCrossVector(right, theUp, theForward);
    i3dNormalizeVector(view[0], right);
    i3dNormalizeVector(view[2], theForward);
    i3dCrossVector(view[1], view[2], view[0]);
    i3dTranslateMatrixCopy(view, view, theTranslation);
    i3dInvertAffineMatrix(theOut, view);
}

// The game has eight zero bytes after i3dProjectVertexFixed's float constants
// (splat groups them into D_00303C04) before the D_00303C10 matrix.
extern const unsigned int D_00303C08_pad[2] ALIGNED(8) = { 0, 0 };

const I3dMatrix *i3dGetUnitMatrixPtr(void)
{
    return &D_00303C10;
}

void func_00237178(void) {
}

void i3dClearVectorZero(I3dVector theVector)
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

unsigned char i3dEqualQuadwordPair(const unsigned long long *theLeft, const unsigned long long *theRight)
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

unsigned char i3dEqualQuadwordPairInline(const unsigned long long *theLeft, const unsigned long long *theRight)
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
unsigned char i3dEqualMatrixQuadwords(const u_long128 theLeft[4], const u_long128 theRight[4])
{
    return __builtin_memcmp(theLeft, theRight, 4 * sizeof(*theLeft)) == 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dEqualMatrixQuadwords);
#endif

void i3dCopyPointQuad(I3dVector theOut, const I3dVector theIn)
{
    *(u_long128 *)theOut = *(const u_long128 *)theIn;
}

void i3dCopyColorQuad(I3dVector theOut, const I3dVector theIn)
{
    *(u_long128 *)theOut = *(const u_long128 *)theIn;
}

void i3dCopyMatrixRowsCopy(I3dMatrix theOut, const I3dMatrix theIn)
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

void i3dPackMatrixRows(I3dMatrix theOut, const I3dVector row0, const I3dVector row1,
                   const I3dVector row2, const I3dVector row3)
{
    *(u_long128 *)theOut[0] = *(const u_long128 *)row0;
    *(u_long128 *)theOut[1] = *(const u_long128 *)row1;
    *(u_long128 *)theOut[2] = *(const u_long128 *)row2;
    *(u_long128 *)theOut[3] = *(const u_long128 *)row3;
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuIdentityMatrix);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuScaleVector);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237378);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237390);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuTransformVector);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuAddVector);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002373F0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuSubtractVector);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237420);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237438);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237450);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuNegateVector);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237480);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002374B0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002374E0);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237508);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237530);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuCrossVector);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVecDot);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_002375A8);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuNormalizeVector);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237600);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237610);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237620);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237630);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuTranslateMatrix);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuInvertAffineMatrix);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", func_00237718);

// NON_MATCHING: 25/25 differ, 32 edits
#ifdef NON_MATCHING
void i3dVuTransposeMatrix(I3dMatrix theOut, const I3dMatrix theIn)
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
INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuTransposeMatrix);
#endif

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuMultiplyMatrix);

void i3dVuRotateX(I3dMatrix theOut, I3dMatrix theIn, float theRot)
{
    return sceVu0RotMatrixX(theOut, theIn, theRot);
}

void i3dVuRotateY(I3dMatrix theOut, I3dMatrix theIn, float theRot)
{
    return sceVu0RotMatrixY(theOut, theIn, theRot);
}

void i3dVuRotateZ(I3dMatrix theOut, I3dMatrix theIn, float theRot)
{
    return sceVu0RotMatrixZ(theOut, theIn, theRot);
}

void i3dVuRotateZyx(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    i3dVuRotateZ(theOut, theIn, theAngles[2]);
    i3dVuRotateY(theOut, theOut, theAngles[1]);
    return i3dVuRotateX(theOut, theOut, theAngles[0]);
}

void i3dVuRotateZxy(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    i3dVuRotateZ(theOut, theIn, theAngles[2]);
    i3dVuRotateX(theOut, theOut, theAngles[0]);
    return i3dVuRotateY(theOut, theOut, theAngles[1]);
}

void i3dVuRotateXyz(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    i3dVuRotateX(theOut, theIn, theAngles[0]);
    i3dVuRotateY(theOut, theOut, theAngles[1]);
    return i3dVuRotateZ(theOut, theOut, theAngles[2]);
}

void i3dVuRotateXzy(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    i3dVuRotateX(theOut, theIn, theAngles[0]);
    i3dVuRotateZ(theOut, theOut, theAngles[2]);
    return i3dVuRotateY(theOut, theOut, theAngles[1]);
}

void i3dVuRotateYxz(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    i3dVuRotateY(theOut, theIn, theAngles[1]);
    i3dVuRotateX(theOut, theOut, theAngles[0]);
    return i3dVuRotateZ(theOut, theOut, theAngles[2]);
}

void i3dVuRotateYzx(I3dMatrix theOut, I3dMatrix theIn, const I3dVector theAngles)
{
    i3dVuRotateY(theOut, theIn, theAngles[1]);
    i3dVuRotateZ(theOut, theOut, theAngles[2]);
    return i3dVuRotateX(theOut, theOut, theAngles[0]);
}

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuScaleMatrixAll);

INCLUDE_ASM("asm/nonmatchings/mw/i3d", i3dVuScaleMatrixAxes);

INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303C10);

extern void i3dVuTransformVector(I3dVector, const I3dMatrix, const I3dVector);
extern void func_00237390(I3dVector, const I3dVector, float);
void i3dVuProjectVertexFixed(int theOut[4], const I3dMatrix theMatrix, const I3dVector thePoint,
                   int theMode)
{
    I3dVector projected ALIGNED(16);
    float x;
    float y;

    i3dVuTransformVector(projected, theMatrix, thePoint);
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

// The game has eight zero bytes after i3dVuProjectVertexFixed's float constants
// (splat groups them into D_00303C54) before the D_00303C60 matrix.
extern const unsigned int D_00303C58_pad[2] ALIGNED(8) = { 0, 0 };

void i3dVuBuildCameraMatrix(I3dMatrix theOut, const I3dVector thePosition,
                   const I3dVector theDirection, const I3dVector theUp)
{
    I3dMatrix matrix ALIGNED(16);
    I3dVector side ALIGNED(16);

    i3dVuIdentityMatrix(matrix);
    i3dVuCrossVector(side, theUp, theDirection);
    i3dVuNormalizeVector(matrix[0], side);
    i3dVuNormalizeVector(matrix[2], theDirection);
    i3dVuCrossVector(matrix[1], matrix[2], matrix[0]);
    i3dVuTranslateMatrix(matrix, matrix, thePosition);
    i3dVuInvertAffineMatrix(theOut, matrix);
}

const I3dMatrix *i3dGetUnitMatrixConstPtr(void)
{
    return &D_00303C60;
}

int i3dPrintf(const char *theFormat, ...)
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

int i3dFlushDataCache(void)
{
    FlushCache(0);
    return 0;
}

int i3dChangeSoundThread(int theThread)
{
    return rxSndChangeThread(theThread);
}


INCLUDE_RODATA("asm/nonmatchings/mw/i3d", D_00303C60);
