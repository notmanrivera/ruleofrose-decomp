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
    long64 pts;                     // +0x10
    long64 dts;                     // +0x18
    u_long64 flags;                 // +0x20
    long64 pts2nd;                  // +0x28: the second field's
    long64 dts2nd;                  // +0x30
    u_long64 flags2nd;              // +0x38
    struct sceMpegSys *sys;         // +0x40
} sceMpeg;                          // 0x48

// What a callback is told: the event, and its data.
enum {
    sceMpegCbError,
    sceMpegCbNodata,
    sceMpegCbStopDMA,
    sceMpegCbRestartDMA,
    sceMpegCbBackground,
    sceMpegCbTimeStamp,
    sceMpegCbStr
};

typedef struct {
    int type;                       // +0x00
    const char *message;            // +0x04
} sceMpegCbDataError;               // 0x08

typedef struct {
    int type;                       // +0x00
    long64 pts;                     // +0x08
    long64 dts;                     // +0x10
} sceMpegCbDataTimeStamp;           // 0x18

typedef union {
    int type;
    sceMpegCbDataError error;
    sceMpegCbDataTimeStamp ts;
} sceMpegCbData;                    // 0x18

// A packet that the demuxer found, for its stream's callback.
typedef struct {
    int type;                       // +0x00: sceMpegCbStr
    unsigned char *header;          // +0x04: where the packet starts
    unsigned char *data;            // +0x08
    int size;                       // +0x0C: of the data
    long64 pts;                     // +0x10: -1 if there is none
    long64 dts;                     // +0x18
} sceMpegCbDataStr;                 // 0x20

typedef int (*sceMpegCallback)(sceMpeg *mp, sceMpegCbData *data, void *arg);
// Returns 0 if it has no room: the demuxer stops before that packet.
typedef int (*sceMpegStrCallback)(sceMpeg *mp, sceMpegCbDataStr *packet, void *arg);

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
// The one that the stream had; type is an index of _sceMpegStreamTypes (libmpeg/pack).
sceMpegStrCallback sceMpegAddStrCallback(sceMpeg *mp, int type, int channel, sceMpegStrCallback function, void *arg);
int sceMpegSetBuffType(sceMpeg *mp, int type);
int sceMpegGetBuffType(sceMpeg *mp);
int sceMpegClearRefBuff(sceMpeg *mp);
int sceMpegSetDefaultPtsGap(sceMpeg *mp, long64 gap);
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
