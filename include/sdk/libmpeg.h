// Sony libmpeg (SDK 3.0), reconstructed from the game's machine code. Function
// names come from tools/sce_symbols.py; the members' names are ours.
#ifndef SDK_LIBMPEG_H
#define SDK_LIBMPEG_H

#include "target.h"

struct sceMpegSys;

typedef struct {
    int width;                      // +0x00
    int height;                     // +0x04
    int frameCount;                 // +0x08
    long pts;                       // +0x10
    long dts;                       // +0x18
    unsigned long flags;            // +0x20
    long pts2nd;                    // +0x28: the second field's
    long dts2nd;                    // +0x30
    unsigned long flags2nd;         // +0x38
    struct sceMpegSys *sys;         // +0x40
} sceMpeg;                          // 0x48

// What a callback is told: the event, and its data.
enum {
    sceMpegCbError,
    sceMpegCbNodata,
    sceMpegCbStopDMA,
    sceMpegCbRestartDMA,
    sceMpegCbBackground,
    sceMpegCbTimeStamp
};

typedef struct {
    int type;                       // +0x00
    const char *message;            // +0x04
} sceMpegCbDataError;               // 0x08

typedef struct {
    int type;                       // +0x00
    long pts;                       // +0x08
    long dts;                       // +0x10
} sceMpegCbDataTimeStamp;           // 0x18

typedef union {
    int type;
    sceMpegCbDataError error;
    sceMpegCbDataTimeStamp ts;
} sceMpegCbData;                    // 0x18

typedef int (*sceMpegCallback)(sceMpeg *mp, sceMpegCbData *data, void *arg);

#ifdef __cplusplus
extern "C" {
#endif

int sceMpegInit(void);
int sceMpegCreate(sceMpeg *mp, unsigned char *work, int size);
int sceMpegDelete(sceMpeg *mp);
int sceMpegAddBs(sceMpeg *mp, void *stream, int size);
int sceMpegGetPicture(sceMpeg *mp, void *image, int blocks);
int sceMpegGetPictureRAW8(sceMpeg *mp, void *image, int blocks);
int sceMpegGetPictureRAW8xy(sceMpeg *mp, void *image, int width, int height);
void sceMpegGetPictureAbort(sceMpeg *mp);
int sceMpegReset(sceMpeg *mp);
int sceMpegIsEnd(sceMpeg *mp);
int sceMpegIsRefBuffEmpty(sceMpeg *mp);
void sceMpegSetDecodeMode(sceMpeg *mp, int i, int p, int b);
void sceMpegGetDecodeMode(sceMpeg *mp, int *i, int *p, int *b);
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, int type, sceMpegCallback function, void *arg);
int sceMpegSetBuffType(sceMpeg *mp, int type);
int sceMpegGetBuffType(sceMpeg *mp);
int sceMpegClearRefBuff(sceMpeg *mp);
int sceMpegSetDefaultPtsGap(sceMpeg *mp, long gap);
int sceMpegResetDefaultPtsGap(sceMpeg *mp);
int sceMpegSetImageBuff(sceMpeg *mp, void *image);
int sceMpegDemuxPss(sceMpeg *mp, void *stream, int size);
int sceMpegDemuxPssRing(sceMpeg *mp, void *stream, int size, void *ring, int ringSize);
int sceMpegDispWidth(sceMpeg *mp);
int sceMpegDispHeight(sceMpeg *mp);
int *sceMpegDispCenterOffX(sceMpeg *mp);
int *sceMpegDispCenterOffY(sceMpeg *mp);

#ifdef __cplusplus
}
#endif

#endif
