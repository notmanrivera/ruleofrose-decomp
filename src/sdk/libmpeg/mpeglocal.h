// The decoder's own state, for the files of libmpeg. The names of the sequence's and the picture's
// members are those of ISO 13818-2.
#ifndef SDK_LIBMPEG_MPEGLOCAL_H
#define SDK_LIBMPEG_MPEGLOCAL_H

#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libipu.h"
#include "sdk/libmpeg.h"
#include "sdk/stdio.h"
#include "sdk/string.h"

#define D3_CHCR EE_REG32(0x1000B000)
#define D3_MADR EE_REG32(0x1000B010)
#define D3_QWC EE_REG32(0x1000B020)
#define D4_CHCR EE_REG32(0x1000B400)
#define D4_MADR EE_REG32(0x1000B410)
#define D4_QWC EE_REG32(0x1000B420)
#define D4_TADR EE_REG32(0x1000B430)
#define D8_CHCR EE_REG32(0x1000D000)
#define D8_MADR EE_REG32(0x1000D010)
#define D8_QWC EE_REG32(0x1000D020)
#define D8_SADR EE_REG32(0x1000D080)
#define D9_CHCR EE_REG32(0x1000D400)
#define D9_MADR EE_REG32(0x1000D410)
#define D9_QWC EE_REG32(0x1000D420)
#define D9_SADR EE_REG32(0x1000D480)

#define D_STAT EE_REG32(0x1000E010)
#define D_ENABLER EE_REG32(0x1000F520)
#define D_ENABLEW EE_REG32(0x1000F590)

#define IPU_CMD EE_REG32(0x10002000)
#define IPU_CTRL EE_REG32(0x10002010)
#define IPU_BP EE_REG32(0x10002020)
#define IPU_TOP ((volatile long *)0x10002030)
#define IPU_CMD64 ((volatile long *)0x10002000)
#define IPU_BUSY() ((int)*IPU_CTRL < 0)

#define PHYSICAL(address) ((unsigned int)(address) & 0x0FFFFFFF)
#define UNCACHED(address) (PHYSICAL(address) | 0x20000000)
#define ACCELERATED(address) (PHYSICAL(address) | 0x30000000)

enum { TOP_FIELD = 1, BOTTOM_FIELD = 2, FRAME_PICTURE = 3 };
enum { I_TYPE = 1, P_TYPE = 2, B_TYPE = 3 };

// A decoded picture, or one of its two fields.
typedef struct {
    unsigned char *m_data;          // +0x00
    int m_width;                    // +0x04
    int m_height;                   // +0x08
    int m_mbWidth;                  // +0x0C
    int m_mbHeight;                 // +0x10
    long m_pts;                     // +0x18
    long m_dts;                     // +0x20
    int m_decoded;                  // +0x28
    int m_type;                     // +0x2C
    int m_structure;                // +0x30
    int m_progressiveSequence;      // +0x34
    int m_progressiveFrame;         // +0x38
    int m_topFieldFirst;            // +0x3C
    int m_repeatFirstField;         // +0x40
    int m_centerX[3];               // +0x44
    int m_centerY[3];               // +0x50
    int m_dispWidth;                // +0x5C
    int m_dispHeight;               // +0x60
} RefImage;                         // 0x68

// Memory that is only given: sceMpegCreate's work area.
typedef struct {
    unsigned int m_start;           // +0x00
    unsigned int m_size;            // +0x04
    unsigned int m_next;            // +0x08
    unsigned int m_mark;            // +0x0C
} Alalc;                            // 0x10

typedef struct {
    sceMpegCallback m_function;     // +0x00
    void *m_data;                   // +0x04
    void *m_gp;                     // +0x08
} MpegHandler;                      // 0x0C

// One prediction to make: a block of a reference picture, which may lie on two macroblocks.
typedef struct {
    unsigned char *m_to;            // +0x00
    int m_x;                        // +0x04: the first pixel in its row
    int m_rows;                     // +0x08
    int m_rows2;                    // +0x0C: those in the second macroblock
    int m_step;                     // +0x10
    unsigned char *m_from;          // +0x14
    unsigned char *m_from2;         // +0x18
} RefBlock;                         // 0x1C

typedef void (*RefFunction)(RefBlock *block);

// What a macroblock is made of.
typedef struct {
    void *m_picture;                // +0x000: where the reference macroblocks are brought
    void *m_reference;              // +0x004: the decoded differences
    unsigned char *m_from[4];       // +0x008
    unsigned char *m_from2[4];      // +0x018
    RefFunction m_lumaFunctions[4]; // +0x028
    RefFunction m_chromaFunctions[4]; // +0x038
    RefBlock m_luma[4];             // +0x048
    RefBlock m_chroma[4];           // +0x0B8
    unsigned int m_target;          // +0x128
    int m_count;                    // +0x12C
    int m_isIntra;                  // +0x130
    int m_isPlain;                  // +0x134
    int m_isPredicted;              // +0x138
    int m_isSkipped;                // +0x13C
} MbBuffer;                         // 0x140

typedef struct sceMpegSys {
    int m_ended;                    // +0x000
    int m_shown;                    // +0x004: pictures since the last flush
    int m_state;                    // +0x008: 0 at the start, 1 decoding, 2 showing
    MpegHandler m_handlers[7];      // +0x00C
    void *m_refTags;                // +0x060
    int m_unk64;                    // +0x064
    sceIpuDmaEnv m_ipuEnv;          // +0x068
    int m_hasPtsGap;                // +0x08C
    long m_ptsGap;                  // +0x090
    int m_lastPts;                  // +0x098
    int m_halfGaps;                 // +0x09C
    long m_lastFields;              // +0x0A0
    int m_decodeI;                  // +0x0A8: how many of each to decode, -1 all
    int m_decodeP;                  // +0x0AC
    int m_decodeB;                  // +0x0B0
    int m_countI;                   // +0x0B4
    int m_countP;                   // +0x0B8
    int m_countB;                   // +0x0BC
    int m_firstShown;               // +0x0C0
    int m_toRgb;                    // +0x0C4
    int m_center[6];                // +0x0C8
    int m_dispWidth;                // +0x0E0
    int m_dispHeight;               // +0x0E4
    int m_firstStructure;           // +0x0E8
    unsigned char *m_image;         // +0x0EC
    int m_imageWidth;               // +0x0F0
    int m_imageHeight;              // +0x0F4
    int m_imageBlocks;              // +0x0F8
    int m_brokenLink;               // +0x0FC
    long m_ptm;                     // +0x100
    int m_ptmState;                 // +0x108
    unsigned char *m_buffers[3];    // +0x10C
    Alalc m_alalc;                  // +0x118
    int m_frameNumber;              // +0x128
    int m_error;                    // +0x12C
    int m_secondField;              // +0x130
    int m_horizontalSize;           // +0x134
    int m_verticalSize;             // +0x138
    int m_mbWidth;                  // +0x13C
    int m_mbHeight;                 // +0x140
    int m_bitRate;                  // +0x144
    int m_vbvBufferSize;            // +0x148
    int m_progressiveSequence;      // +0x14C
    int m_chromaFormat;             // +0x150
    int m_matrixCoefficients;       // +0x154
    int m_displayWidth;             // +0x158
    int m_displayHeight;            // +0x15C
    int m_pictureType;              // +0x160
    int m_fullPelForward;           // +0x164
    int m_forwardFCode;             // +0x168
    int m_fullPelBackward;          // +0x16C
    int m_backwardFCode;            // +0x170
    int m_fCode[2][2];              // +0x174
    int m_pictureStructure;         // +0x184
    int m_topFieldFirst;            // +0x188
    int m_framePredFrameDct;        // +0x18C
    int m_concealmentVectors;       // +0x190
    int m_repeatFirstField;         // +0x194
    int m_progressiveFrame;         // +0x198
    int m_frameCenterX[3];          // +0x19C
    int m_frameCenterY[3];          // +0x1A8
    int m_closedGop;                // +0x1B4
    int m_gopBrokenLink;            // +0x1B8
    int m_displayOrder;             // +0x1BC
    int m_sliceStart;               // +0x1C0
    int m_quantiserScale;           // +0x1C4
    RefImage *m_frames[4];          // +0x1C8: forward, backward, the current one, the B picture
    RefImage *m_topFields[4];       // +0x1D8
    RefImage *m_bottomFields[4];    // +0x1E8
    RefImage m_images[9];           // +0x1F8: three frames, their top fields, their bottom fields
    MbBuffer m_mbBuffers[2];        // +0x5A0
    int m_mbSide;                   // +0x820
    int m_unk824;                   // +0x824
    int m_ipuDone;                  // +0x828: the last command gives no result to wait for
    unsigned int m_ipuCommand;      // +0x82C
    void *m_vectors;                // +0x830
    int m_pictureReady;             // +0x834
    long m_pts;                     // +0x838
    long m_dts;                     // +0x840
    int m_bits;                     // +0x848
    int m_bitCount;                  // +0x84C
    int m_loadIntraMatrix;          // +0x850
    int m_loadNonIntraMatrix;       // +0x854
    int m_isMpeg2;                  // +0x858
    int m_orderBase;                // +0x85C
    int m_orderLast;                // +0x860
    int m_gopStart;                 // +0x864
    sceMpeg *m_mpeg;                // +0x868
    int m_unk86C[3];                // +0x86C
    int m_aborted;                  // +0x878
    int m_buffType;                 // +0x87C
    unsigned char m_blocks0[0x300]; // +0x880
    unsigned char m_blocks1[0x300]; // +0xB80
    unsigned char m_unkE80[0x300];  // +0xE80
    unsigned char m_bsTags[0x820];  // +0x1180: the DMA tags of the stream
} sceMpegSys;                       // 0x19A0

// alalc
void _alalcInit(Alalc *alalc, unsigned int start, unsigned int size);
void _alalcMark(Alalc *alalc);
void _alalcFree(Alalc *alalc);
void *_alalcAlloc(sceMpegSys *sys, Alalc *alalc, unsigned int size, unsigned int align);
int _alalcRest(Alalc *alalc);

// defhandler
int _sceMpegDefStopDMA(sceMpeg *mp, sceMpegCbData *data, void *arg);
int _sceMpegDefRestartDMA(sceMpeg *mp, sceMpegCbData *data, void *arg);

// error
extern const char _sceMpegErrorFormat[];
void _ErrMessage(const char *message);
void _sceMpegStopIpuDma(void);
void _sceMpegErrorBdec(sceMpegSys *sys);
void _sceMpegError(sceMpegSys *sys, const char *message);
void _sceMpegError1(sceMpegSys *sys, const char *format, int value);

// mpeg
int _sceMpegDispatchMpegCallback(sceMpeg *mp, sceMpegCbData *data);
int _sceMpegDispatchMpegCbNodata(sceMpeg *mp);

int _sceMpegSetBrokenLink(sceMpeg *mp, int broken);
int _sceMpegSetPtm(sceMpeg *mp, long ptm);
int _sendDataToIPU(sceMpegSys *sys, void *stream, int size);

// ext
int _sceMpegSliceA0(sceMpegSys *sys, int unused, int *address, int *increment, int *vectors);
int _sceMpegNextHeader(sceMpegSys *sys);

// mpc
int _sceMpegPictureData0(sceMpegSys *sys);
int _sceMpegMbAddressIncrement(sceMpegSys *sys);
void _sceMpegWaitIpuIdle(sceMpegSys *sys);
long _sceMpegWaitIpuIdle64(sceMpegSys *sys);
unsigned int _sceMpegNextBit(sceMpegSys *sys, int bits);
unsigned int _sceMpegPeepBit(sceMpegSys *sys, int bits);
void _sceMpegFlushBuf(sceMpegSys *sys, int bits);

// output, csc
int _sceMpegFlush(sceMpeg *mp);
void _sceMpegOutputFrame(sceMpegSys *sys, int number, int show);
void _sceMpegCscStoreRefImage(sceMpegSys *sys, RefImage *image);

// Starts a transfer to the IPU.
#define SET_D4(chcr, from, qwc) \
    { \
        int on = DIntr(); \
        *D4_MADR = (unsigned int)(from); \
        *D4_QWC = qwc; \
        *D4_CHCR = chcr; \
        if (on) { \
            EIntr(); \
        } \
    }

// Starts a transfer from the IPU.
#define SET_D3(chcr, to, qwc) \
    { \
        int on = DIntr(); \
        *D3_MADR = (unsigned int)(to); \
        *D3_QWC = qwc; \
        *D3_CHCR = chcr; \
        if (on) { \
            EIntr(); \
        } \
    }

static __inline__ void _ipuCommand(sceMpegSys *sys, unsigned int command) {
    *IPU_CMD = command;
    sys->m_ipuCommand = command & 0xF0000000;
    // BDEC, VDEC, FDEC
    if (sys->m_ipuCommand == 0x20000000 || sys->m_ipuCommand == 0x30000000 || sys->m_ipuCommand == 0x40000000) {
        sys->m_ipuDone = 0;
    } else {
        sys->m_ipuDone = 1;
    }
}

#endif
