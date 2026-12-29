#include "include_asm.h"
#include "sdk/stdio.h"
#include "rx/rxsnd.h"
#include "rx/sndlocal.h"

typedef struct SndAdpcmCallback {
    struct SndAdpcmCallback *m_next;        // +0x00
    SndCount m_position;                    // +0x04: called when the stream passes here
    RXSndAdpcmCallback m_func;              // +0x0C
    void *m_data;                           // +0x10
} SndAdpcmCallback;

typedef struct SndAdpcmStream {
    struct SndAdpcmStream *m_next;          // +0x00
    int m_mode;                             // +0x04: RX_SND_ADPCM_*
    unsigned char m_id;                     // +0x08
    unsigned char m_status;                 // +0x09: RX_SND_STATUS_*
    unsigned char m_flags;                  // +0x0A: ADPCM_FLAG_*
    unsigned char m_ended;                  // +0x0B: rxSndAdpcmWriteTerm called
    unsigned char m_channels;               // +0x0C
    void *m_data;                           // +0x10: the caller's
    short m_left;                           // +0x14
    short m_right;                          // +0x16
    int m_iopBuffer;                        // +0x18
    int m_iopSize;                          // +0x1C: of one channel
    int m_iopUsed;                          // +0x20
    int m_iopPosition;                      // +0x24
    int m_rest;                             // +0x28: written after the last 64 bytes sent
    int m_spuBuffer;                        // +0x2C
    int m_spuSize;                          // +0x30
    int m_spuPosition;                      // +0x34
    SndCount m_written;                     // +0x38
    u_long64 m_played;                 // +0x40
    SndAdpcmCallback *m_callbacks;          // +0x48: in the order that they are due
} SndAdpcmStream;

enum {                              // the buffers to be freed
    ADPCM_FLAG_OWN_IOP = 1,
    ADPCM_FLAG_OWN_SPU = 2
};

#define ADPCM_CALLBACK_MAX 256

typedef struct SndAdpcmInfo {
    SndAdpcmCallback m_callbacks[ADPCM_CALLBACK_MAX];   // +0x0000
    SndAdpcmCallback *m_freeCallbacks;                  // +0x1400
    SndAdpcmStream m_streams[RX_SND_ADPCM_MAX];         // +0x1408
    SndAdpcmStream *m_used;                             // +0x2308
    SndAdpcmStream *m_closed;                           // +0x230C: here until the driver forgets them
    SndAdpcmStream *m_free;                             // +0x2310
    short m_masterLeft;                                 // +0x2314
    short m_masterRight;                                // +0x2316
    int m_defAllocGroup;                                // +0x2318
    int m_defVoiceGroup;                                // +0x231C
} SndAdpcmInfo;

typedef struct SndAdpcmOpenParam {  // RX_SND_RPC_ADPCM_OPEN
    unsigned char m_id;             // +0x00
    char m_unk1;                    // +0x01
    unsigned char m_channels;       // +0x02
    short m_priority;               // +0x04
    short m_pitch;                  // +0x06: 0x1000 is 48000 Hz
    int m_iopSize;                  // +0x08
    int m_spuSize;                  // +0x0C
    struct {
        int m_iop;
        int m_spu;
    } m_buffers[1];                 // +0x10: m_channels of them
} SndAdpcmOpenParam;

typedef struct SndAdpcmWriteParam { // RX_SND_RPC_ADPCM_WRITE
    unsigned char m_id;             // +0x00
    char m_end;                     // +0x01
    int m_size;                     // +0x04
} SndAdpcmWriteParam;

enum {                              // what the next two set
    ADPCM_SET_CLOSE = 0,
    ADPCM_SET_PAUSE = 1,
    ADPCM_SET_REVERB = 2,
    ADPCM_SET_VOLUME = 3,
    ADPCM_SET_PITCH = 4,
    ADPCM_SET_VOICE = 5,
    ADPCM_SET_ALLOC_GROUP = 6,
    ADPCM_SET_VOICE_GROUP = 7
};

typedef struct SndAdpcmSetParam {   // RX_SND_RPC_ADPCM_SET
    int m_id;                       // +0x00
    int m_item;                     // +0x04
    union {
        int m_value;
        short m_volume[2];
    } m_u;                          // +0x08
} SndAdpcmSetParam;

typedef struct SndAdpcmChannelParam {   // RX_SND_RPC_ADPCM_SET_CHANNEL
    short m_id;                     // +0x00
    short m_channel;                // +0x02
    int m_item;                     // +0x04
    union {
        int m_value;
        short m_volume[2];
    } m_u;                          // +0x08
} SndAdpcmChannelParam;

typedef union AdpcmBlock {          // 28 samples of the SPU2
    u_long128 m_quad;
    unsigned char m_bytes[16];      // 1: the flags
} AdpcmBlock;

#define ADPCM_END 1                 // flags: stop here
#define ADPCM_LOOP 3                // go back to the start of the buffer

#define ADPCM_BUFFER_BLOCKS 0x400
#define ADPCM_SEND_SIZE 0x40        // the driver takes this much at a time
#define ADPCM_LIMIT(v, hi) ((v) < (hi) ? (v) : (hi))
#define ADPCM_RANGE(v, hi) (ADPCM_LIMIT(v, hi) < 0 ? 0 : ADPCM_LIMIT(v, hi))

static unsigned char gEndBlocks[ADPCM_SEND_SIZE] __attribute__((aligned(64))) = {0, ADPCM_END};
static SndAdpcmInfo gInfo;
static AdpcmBlock gLeftBuffer[ADPCM_BUFFER_BLOCKS] __attribute__((aligned(64)));
static AdpcmBlock gRightBuffer[ADPCM_BUFFER_BLOCKS] __attribute__((aligned(64)));

int AdpcmOpen(int theMode, int theRate, int theIopBuffer, int theIopSize, int theSpuBuffer, int theSpuSize,
              int thePriority);
int AdpcmGetFreeSize(int theAdpcm, int theAll);
int AdpcmWrite(int theAdpcm, const AdpcmBlock *theLeft, const AdpcmBlock *theRight, int theSize, int theAll);

// Sets theStream; false: no such stream or not open
#define ADPCM_FIND(theStream, theAdpcm) \
    ((theAdpcm) >= 0 && (theAdpcm) < RX_SND_ADPCM_MAX \
     && (theStream = &gInfo.m_streams[theAdpcm], theStream->m_status & RX_SND_STATUS_USED))

// theOut = theCount + theSize
#define COUNT_ADD(theOut, theCount, theSize) \
    ((theOut).m_high = (theCount).m_high + COUNT_CARRY((theCount).m_low, theSize), \
     (theOut).m_low = (theCount).m_low + (theSize))

// Of the sum of their low words
#define COUNT_CARRY(theLow, theSize) \
    ((((((theLow) & 1) + ((theSize) & 1)) >> 1) + (((theLow) >> 1) + ((unsigned int)(theSize) >> 1))) >> 31)

// -1: theA is lower, 0: equal, 1: higher
#define COUNT_COMPARE(theA, theB) CompareCount((theA).m_high, (theA).m_low, (theB).m_high, (theB).m_low)

static __inline__ int CompareCount(unsigned int theHighA, unsigned int theLowA, unsigned int theHighB,
                                   unsigned int theLowB)
{
    return theHighA < theHighB ? -1 : theHighA > theHighB ? 1 : theLowA < theLowB ? -1 : theLowA > theLowB;
}

// Of theSize bytes of theBuffer, marks the blocks that will be the last of the
// SPU2's buffer.
static __inline__ void SetLoop(AdpcmBlock *theBuffer, const SndAdpcmStream *theStream, int theSize)
{
    int position = theStream->m_spuPosition;
    int end = position + theSize;
    int period = theStream->m_spuSize;
    int i;

    for (i = period; i <= end; i += period) {
        theBuffer[-1].m_bytes[i - position + 1] = ADPCM_LOOP;
    }
}

void rxSndAdpcmSetMasterVolume(int theLeft, int theRight)
{
    SndAdpcmStream *stream;

    theLeft = RX_SND_CLAMP(theLeft, -0x80, 0x80);
    theRight = RX_SND_CLAMP(theRight, -0x80, 0x80);
    gInfo.m_masterLeft = theLeft;
    gInfo.m_masterRight = theRight;
    for (stream = gInfo.m_used; stream != 0; stream = stream->m_next) {
        rxSndAdpcmSetVolume(stream->m_id, stream->m_left, stream->m_right);
    }
}

void rxSndAdpcmSetDefAllocGroup(int theGroup)
{
    theGroup = RX_SND_CLAMP(theGroup, 0, 2);
    gInfo.m_defAllocGroup = theGroup;
}

void rxSndAdpcmSetDefVoiceGroup(int theGroup)
{
    theGroup = RX_SND_CLAMP(theGroup, 0, 127);
    gInfo.m_defVoiceGroup = theGroup;
}

int rxSndAdpcmOpen(int theMode, int theRate, int theIopBuffer, int theIopSize, int theSpuBuffer, int theSpuSize)
{
    return AdpcmOpen(theMode, theRate, theIopBuffer, theIopSize * 1024, theSpuBuffer, theSpuSize * 1024, -1);
}

int rxSndAdpcmOpenPriority(int theMode, int theRate, int theIopBuffer, int theIopSize, int theSpuBuffer, int theSpuSize,
                           int thePriority)
{
    return AdpcmOpen(theMode, theRate, theIopBuffer, theIopSize * 1024, theSpuBuffer, theSpuSize * 1024, thePriority);
}

int AdpcmOpen(int theMode, int theRate, int theIopBuffer, int theIopSize, int theSpuBuffer, int theSpuSize,
              int thePriority)
{
    SndAdpcmStream *stream = gInfo.m_free;
    SndAdpcmOpenParam *param;
    int channels;
    int own = 0;                    // ADPCM_FLAG_*
    int i;

    if (stream == 0) {
        if (rxSndGetDebugMode() & 2) {
            printf("rxsnd : can't allocate ADPCM stream slot\n");
        }
        goto error;
    }
    if (theMode & RX_SND_ADPCM_MULTI) {
        channels = theMode & 0xFF;
        theMode = RX_SND_ADPCM_MULTI;
    } else {
        switch (theMode) {
        case RX_SND_ADPCM_MONO:
            channels = 1;
            break;
        case RX_SND_ADPCM_STEREO:
        case RX_SND_ADPCM_INTERLEAVED:
            channels = 2;
            break;
        default:
            if (rxSndGetDebugMode() & 1) {
                printf("rxsnd : no supported ADPCM stream mode '%d'\n", theMode);
            }
            goto error;
        }
    }
    if (theIopBuffer == 0) {
        theIopBuffer = rxSndIopMalloc(theIopSize * channels);
        if (theIopBuffer == 0) {
            goto error;
        }
        own |= ADPCM_FLAG_OWN_IOP;
    }
    if (theSpuBuffer == 0) {
        theSpuBuffer = rxSndSpuMalloc(theSpuSize * channels);
        if (theSpuBuffer == 0) {
            goto error;
        }
        own |= ADPCM_FLAG_OWN_SPU;
    }
    _SndRpcPacketOpen(RX_SND_RPC_ADPCM_OPEN, 0, channels * 8 + 0x10);
    param = (SndAdpcmOpenParam *)_SndRpcPacketGetSend();
    param->m_id = stream->m_id;
    param->m_priority = thePriority;
    param->m_pitch = theRate * 0x1000 / 48000;
    param->m_channels = channels;
    param->m_iopSize = theIopSize;
    param->m_spuSize = theSpuSize;
    for (i = 0; i < channels; i++) {
        param->m_buffers[i].m_iop = theIopBuffer + theIopSize * i;
        param->m_buffers[i].m_spu = theSpuBuffer + theSpuSize * i;
    }
    _SndRpcPacketClose();
    stream->m_status = RX_SND_STATUS_USED;
    stream->m_mode = theMode;
    stream->m_flags = own;
    stream->m_ended = 0;
    stream->m_channels = channels;
    stream->m_data = 0;
    stream->m_left = 0x80;
    stream->m_right = 0x80;
    stream->m_iopBuffer = theIopBuffer;
    stream->m_iopSize = theIopSize;
    stream->m_iopUsed = 0;
    stream->m_iopPosition = 0;
    stream->m_rest = 0;
    stream->m_spuBuffer = theSpuBuffer;
    stream->m_spuSize = theSpuSize;
    stream->m_spuPosition = 0;
    stream->m_written.m_high = 0;
    stream->m_written.m_low = 0;
    stream->m_played = 0;
    stream->m_callbacks = 0;
    gInfo.m_free = stream->m_next;
    stream->m_next = gInfo.m_used;
    gInfo.m_used = stream;
    if (rxSndGetDebugMode() & 4) {
        printf("rxsnd : open ADPCM '%d'\n        IOP   %08X - %08X ( %d )\n        ADPCM %08X - %08X ( %d )\n",
               stream->m_id, theIopBuffer, theIopBuffer + theIopSize * channels, theIopSize * channels, theSpuBuffer,
               theSpuBuffer + theSpuSize * channels, theSpuSize * channels);
    }
    rxSndAdpcmSetVolume(stream->m_id, 0x80, 0x80);
    if (gInfo.m_defAllocGroup > 0) {
        func_0023F470(stream->m_id, gInfo.m_defAllocGroup);
    }
    if (gInfo.m_defVoiceGroup > 0) {
        func_0023F538(stream->m_id, gInfo.m_defVoiceGroup);
    }
    return stream->m_id;
error:
    if ((own & ADPCM_FLAG_OWN_IOP) && theIopBuffer != 0) {
        rxSndIopFree(theIopBuffer);
    }
    if ((own & ADPCM_FLAG_OWN_SPU) && theSpuBuffer != 0) {
        rxSndSpuFree(theSpuBuffer);
    }
    return -1;
}

void rxSndAdpcmClose(int theAdpcm)
{
    SndAdpcmStream **link;
    SndAdpcmStream *stream;

    func_00238510("rxSndAdpcmClose");
    link = &gInfo.m_used;
    while ((stream = *link) != 0) {
        if (stream->m_id == theAdpcm) {
            SndAdpcmSetParam *param;
            SndAdpcmCallback *callback;

            _SndRpcPacketOpen(RX_SND_RPC_ADPCM_SET, 0, sizeof(SndAdpcmSetParam));
            param = (SndAdpcmSetParam *)_SndRpcPacketGetSend();
            param->m_id = stream->m_id;
            param->m_item = ADPCM_SET_CLOSE;
            param->m_u.m_value = 0;
            _SndRpcPacketClose();
            while ((callback = stream->m_callbacks) != 0) {
                stream->m_callbacks = callback->m_next;
                callback->m_next = gInfo.m_freeCallbacks;
                gInfo.m_freeCallbacks = callback;
            }
            stream->m_status = 0;
            *link = stream->m_next;
            stream->m_next = gInfo.m_closed;
            gInfo.m_closed = stream;
            break;
        }
        link = &stream->m_next;
    }
}

void rxSndAdpcmCloseAll(void)
{
    int i;

    for (i = 0; i < RX_SND_ADPCM_MAX; i++) {
        rxSndAdpcmClose(i);
    }
}

int rxSndAdpcmGetStatus(int theAdpcm)
{
    SndAdpcmStream *stream;

    if (!ADPCM_FIND(stream, theAdpcm)) {
        return 0;
    }
    return stream->m_status;
}

// theAll 0: leaves room for rxSndAdpcmWriteTerm
int AdpcmGetFreeSize(int theAdpcm, int theAll)
{
    SndAdpcmStream *stream;
    int size;

    if (!ADPCM_FIND(stream, theAdpcm)) {
        return 0;
    }
    size = stream->m_iopSize - stream->m_iopUsed;
    switch (stream->m_mode) {
    case RX_SND_ADPCM_MONO:
        break;
    case RX_SND_ADPCM_STEREO:
    case RX_SND_ADPCM_INTERLEAVED:
        size *= 2;
        break;
    case RX_SND_ADPCM_MULTI:
        size *= stream->m_channels;
        break;
    }
    if (theAll == 0) {
        size -= stream->m_channels * (ADPCM_SEND_SIZE * 2);
    }
    return size;
}

int rxSndAdpcmGetFreeSize(int theAdpcm)
{
    return AdpcmGetFreeSize(theAdpcm, 0);
}

int AdpcmWrite(int theAdpcm, const AdpcmBlock *theLeft, const AdpcmBlock *theRight, int theSize, int theAll)
{
    SndAdpcmStream *stream;
    SndAdpcmWriteParam *param;
    int result;
    int written;
    int total;
    unsigned int high;
    unsigned int low;

    if (!ADPCM_FIND(stream, theAdpcm) || stream->m_ended == 1) {
        return 0;
    }
    result = theSize;
    switch (stream->m_mode) {
    case RX_SND_ADPCM_MONO:
        break;
    case RX_SND_ADPCM_STEREO:
    case RX_SND_ADPCM_INTERLEAVED:
        theSize = result / 2;
        break;
    case RX_SND_ADPCM_MULTI:
        theSize = result / stream->m_channels;
        theSize = theSize / 16 * 16;
        break;
    }
    written = ADPCM_RANGE(theSize, AdpcmGetFreeSize(theAdpcm, theAll));
    if (written > 0) {
        switch (stream->m_mode) {
        case RX_SND_ADPCM_MONO: {
            int done;

            for (done = 0; done < written;) {
                int run = written - done;
                int avail = stream->m_iopSize - stream->m_iopPosition;
                int sent;

                run = run >= avail ? avail : run;
                if (run < 0) {
                    run = 0;
                }
                for (sent = 0; sent < run;) {
                    int chunk = run > sizeof(gLeftBuffer) ? sizeof(gLeftBuffer) : run;
                    unsigned int blocks = (unsigned int)chunk / 16;
                    unsigned int i;

                    for (i = 0; i < blocks; i++) {
                        gLeftBuffer[i].m_quad = theLeft[i].m_quad;
                        gLeftBuffer[i].m_bytes[1] = 0;
                    }
                    SetLoop(gLeftBuffer, stream, chunk);
                    stream->m_spuPosition = (stream->m_spuPosition + chunk) % stream->m_spuSize;
                    func_002387B8(stream->m_iopBuffer + stream->m_iopPosition, gLeftBuffer, chunk);
                    stream->m_iopPosition += chunk;
                    if (stream->m_iopPosition >= stream->m_iopSize) {
                        stream->m_iopPosition = 0;
                    }
                    stream->m_iopUsed += chunk;
                    theLeft = (const AdpcmBlock *)((const char *)theLeft + chunk);
                    sent += chunk;
                }
                done += run;
            }
            break;
        }
        case RX_SND_ADPCM_STEREO: {
            int done;

            for (done = 0; done < written;) {
                int run = written - done;
                int avail = stream->m_iopSize - stream->m_iopPosition;
                int sent;

                run = run >= avail ? avail : run;
                if (run < 0) {
                    run = 0;
                }
                for (sent = 0; sent < run;) {
                    int chunk = run > sizeof(gLeftBuffer) ? sizeof(gLeftBuffer) : run;
                    unsigned int blocks = (unsigned int)chunk / 16;
                    unsigned int i;

                    for (i = 0; i < blocks; i++) {
                        gLeftBuffer[i].m_quad = theLeft[i].m_quad;
                        gLeftBuffer[i].m_bytes[1] = 0;
                        gRightBuffer[i].m_quad = theRight[i].m_quad;
                        gRightBuffer[i].m_bytes[1] = 0;
                    }
                    SetLoop(gLeftBuffer, stream, chunk);
                    SetLoop(gRightBuffer, stream, chunk);
                    stream->m_spuPosition = (stream->m_spuPosition + chunk) % stream->m_spuSize;
                    func_002387B8(stream->m_iopBuffer + stream->m_iopPosition, gLeftBuffer, chunk);
                    func_002387B8(stream->m_iopBuffer + stream->m_iopPosition + stream->m_iopSize, gRightBuffer, chunk);
                    stream->m_iopPosition += chunk;
                    if (stream->m_iopPosition >= stream->m_iopSize) {
                        stream->m_iopPosition = 0;
                    }
                    stream->m_iopUsed += chunk;
                    theLeft = (const AdpcmBlock *)((const char *)theLeft + chunk);
                    theRight = (const AdpcmBlock *)((const char *)theRight + chunk);
                    sent += chunk;
                }
                done += run;
            }
            break;
        }
        case RX_SND_ADPCM_INTERLEAVED: {
            int todo = written;

            while (todo > 0) {
                int run = ADPCM_LIMIT(todo, stream->m_iopSize - stream->m_iopPosition);
                int rest = run;

                while (rest > 0) {
                    int chunk = rest > sizeof(gLeftBuffer) ? sizeof(gLeftBuffer) : rest;
                    unsigned int blocks = (unsigned int)chunk / 16;
                    unsigned int i;

                    for (i = 0; i < blocks; i++) {
                        gLeftBuffer[i].m_quad = theLeft[i * 2].m_quad;
                        gLeftBuffer[i].m_bytes[1] = 0;
                        gRightBuffer[i].m_quad = theLeft[i * 2 + 1].m_quad;
                        gRightBuffer[i].m_bytes[1] = 0;
                    }
                    SetLoop(gLeftBuffer, stream, chunk);
                    SetLoop(gRightBuffer, stream, chunk);
                    stream->m_spuPosition = (stream->m_spuPosition + chunk) % stream->m_spuSize;
                    func_002387B8(stream->m_iopBuffer + stream->m_iopPosition, gLeftBuffer, chunk);
                    func_002387B8(stream->m_iopBuffer + stream->m_iopPosition + stream->m_iopSize, gRightBuffer, chunk);
                    stream->m_iopPosition += chunk;
                    if (stream->m_iopPosition >= stream->m_iopSize) {
                        stream->m_iopPosition = 0;
                    }
                    stream->m_iopUsed += chunk;
                    theLeft = (const AdpcmBlock *)((const char *)theLeft + chunk * 2);
                    rest -= chunk;
                }
                todo -= run;
            }
            break;
        }
        case RX_SND_ADPCM_MULTI: {
            const AdpcmBlock *in = theLeft;
            int rest;
            int channels = stream->m_channels;

            rest = written;
            while (rest > 0) {
                int chunk = ADPCM_LIMIT(rest, stream->m_iopSize - stream->m_iopPosition);
                int i;

                chunk = chunk > sizeof(gLeftBuffer) ? sizeof(gLeftBuffer) : chunk;
                for (i = 0; i < channels; i++) {
                    const AdpcmBlock *from = in + i;
                    AdpcmBlock *to = gLeftBuffer;
                    int blocks = (unsigned int)chunk / 16;

                    while (blocks-- > 0) {
                        to->m_quad = from->m_quad;
                        to->m_bytes[1] = 0;
                        from += channels;
                        to++;
                    }
                    SetLoop(gLeftBuffer, stream, chunk);
                    func_002387B8(stream->m_iopBuffer + stream->m_iopSize * i + stream->m_iopPosition, gLeftBuffer, chunk);
                }
                rest -= chunk;
                in = (const AdpcmBlock *)((const char *)in + chunk * channels);
                stream->m_spuPosition = (stream->m_spuPosition + chunk) % stream->m_spuSize;
                stream->m_iopPosition = (stream->m_iopPosition + chunk) % stream->m_iopSize;
                stream->m_iopUsed += chunk;
            }
            break;
        }
        }
        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_WRITE, 0, sizeof(SndAdpcmWriteParam));
        param = (SndAdpcmWriteParam *)_SndRpcPacketGetSend();
        total = stream->m_rest + written;
        stream->m_rest = total & (ADPCM_SEND_SIZE - 1);
        param->m_id = stream->m_id;
        param->m_end = 0;
        param->m_size = total & ~(ADPCM_SEND_SIZE - 1);
        _SndRpcPacketClose();
        high = stream->m_written.m_high;
        low = stream->m_written.m_low;
        stream->m_written.m_low = low + written;
        stream->m_written.m_high = high + COUNT_CARRY(low, written);
    }
    return result;
}

// theRight is for RX_SND_ADPCM_STEREO only.
int rxSndAdpcmWrite(int theAdpcm, const void *theLeft, const void *theRight, int theSize)
{
    return AdpcmWrite(theAdpcm, (const AdpcmBlock *)theLeft, (const AdpcmBlock *)theRight, theSize, 0);
}

void rxSndAdpcmWriteTerm(int theAdpcm)
{
    SndAdpcmStream *stream;

    if (ADPCM_FIND(stream, theAdpcm)) {
        SndAdpcmWriteParam *param;
        int size;
        int i;

        if (stream->m_rest > 0) {
            const void *silence;

            switch (stream->m_mode) {
            case RX_SND_ADPCM_MONO:
            default:
                size = ADPCM_SEND_SIZE - stream->m_rest;
                break;
            case RX_SND_ADPCM_STEREO:
            case RX_SND_ADPCM_INTERLEAVED:
            case 3:
                size = (ADPCM_SEND_SIZE - stream->m_rest) * 2;
                break;
            case RX_SND_ADPCM_MULTI:
                size = (ADPCM_SEND_SIZE - stream->m_rest) * stream->m_channels;
                break;
            }
            silence = _SndGetZeroBuffer();
            AdpcmWrite(theAdpcm, (const AdpcmBlock *)silence, (const AdpcmBlock *)_SndGetZeroBuffer(), size, 1);
        }
        switch (stream->m_mode) {
        case RX_SND_ADPCM_MONO:
        default:
            func_002387B8(stream->m_iopBuffer + stream->m_iopPosition, gEndBlocks, ADPCM_SEND_SIZE);
            break;
        case RX_SND_ADPCM_STEREO:
        case RX_SND_ADPCM_INTERLEAVED:
        case 3:
            func_002387B8(stream->m_iopBuffer + stream->m_iopPosition, gEndBlocks, ADPCM_SEND_SIZE);
            func_002387B8(stream->m_iopBuffer + stream->m_iopPosition + stream->m_iopSize, gEndBlocks,
                          ADPCM_SEND_SIZE);
            break;
        case RX_SND_ADPCM_MULTI:
            for (i = 0; i < stream->m_channels; i++) {
                func_002387B8(stream->m_iopBuffer + stream->m_iopSize * i + stream->m_iopPosition, gEndBlocks,
                              ADPCM_SEND_SIZE);
            }
            break;
        }
        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_WRITE, 0, sizeof(SndAdpcmWriteParam));
        param = (SndAdpcmWriteParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_end = 1;
        param->m_size = ADPCM_SEND_SIZE;
        _SndRpcPacketClose();
        stream->m_ended = 1;
    }
}

int rxSndAdpcmRegistCallback(int theAdpcm, int theOffset, RXSndAdpcmCallback theFunc, void *theData)
{
    SndAdpcmStream *stream;
    SndAdpcmCallback *callback;
    SndAdpcmCallback **link;
    SndAdpcmCallback *next;

    if (!ADPCM_FIND(stream, theAdpcm) || (callback = gInfo.m_freeCallbacks) == 0) {
        return 0;
    }
    switch (stream->m_mode) {
    case RX_SND_ADPCM_MONO:
        break;
    case RX_SND_ADPCM_STEREO:
    case RX_SND_ADPCM_INTERLEAVED:
    case 3:
        theOffset /= 2;
        break;
    case RX_SND_ADPCM_MULTI:
        theOffset /= stream->m_channels;
        break;
    }
    COUNT_ADD(callback->m_position, stream->m_written, theOffset);
    callback->m_func = theFunc;
    callback->m_data = theData;
    gInfo.m_freeCallbacks = callback->m_next;
    link = &stream->m_callbacks;
    while ((next = *link) != 0) {
        if (COUNT_COMPARE(callback->m_position, next->m_position) == -1) {
            break;
        }
        link = &next->m_next;
    }
    callback->m_next = next;
    *link = callback;
    return 1;
}

void *rxSndAdpcmSetData(int theAdpcm, void *theData)
{
    SndAdpcmStream *stream;
    void *old;

    if (!ADPCM_FIND(stream, theAdpcm)) {
        return 0;
    }
    old = stream->m_data;
    stream->m_data = theData;
    return old;
}

void *rxSndAdpcmGetData(int theAdpcm)
{
    SndAdpcmStream *stream;

    if (!ADPCM_FIND(stream, theAdpcm)) {
        return 0;
    }
    return stream->m_data;
}

void rxSndAdpcmPause(int theAdpcm, int thePause)
{
    SndAdpcmStream *stream;

    if (ADPCM_FIND(stream, theAdpcm)) {
        SndAdpcmSetParam *param;

        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_SET, 0, sizeof(SndAdpcmSetParam));
        param = (SndAdpcmSetParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_item = ADPCM_SET_PAUSE;
        param->m_u.m_value = thePause;
        _SndRpcPacketClose();
    }
}

void rxSndAdpcmSetReverb(int theAdpcm, int theReverb)
{
    SndAdpcmStream *stream;

    if (ADPCM_FIND(stream, theAdpcm)) {
        SndAdpcmSetParam *param;

        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_SET, 0, sizeof(SndAdpcmSetParam));
        param = (SndAdpcmSetParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_item = ADPCM_SET_REVERB;
        param->m_u.m_value = theReverb;
        _SndRpcPacketClose();
    }
}

#define SET_STREAM_VOLUME(theStream, theLeft, theRight) \
    do { \
        SndAdpcmSetParam *param; \
 \
        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_SET, 0, sizeof(SndAdpcmSetParam)); \
        param = (SndAdpcmSetParam *)_SndRpcPacketGetSend(); \
        param->m_id = (theStream)->m_id; \
        param->m_item = ADPCM_SET_VOLUME; \
        param->m_u.m_volume[0] = theLeft; \
        param->m_u.m_volume[1] = theRight; \
        _SndRpcPacketClose(); \
    } while (0)

#define SET_CHANNEL_VOLUME(theStream, theChannel, theLeft, theRight) \
    do { \
        SndAdpcmChannelParam *param; \
 \
        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_SET_CHANNEL, 0, sizeof(SndAdpcmChannelParam)); \
        param = (SndAdpcmChannelParam *)_SndRpcPacketGetSend(); \
        param->m_id = (theStream)->m_id; \
        param->m_channel = theChannel; \
        param->m_item = ADPCM_SET_VOLUME; \
        param->m_u.m_volume[0] = theLeft; \
        param->m_u.m_volume[1] = theRight; \
        _SndRpcPacketClose(); \
    } while (0)

void rxSndAdpcmSetVolume(int theAdpcm, int theLeft, int theRight)
{
    SndAdpcmStream *stream;

    if (ADPCM_FIND(stream, theAdpcm)) {
        int left;
        int right;

        theLeft = RX_SND_CLAMP(theLeft, -0x80, 0x80);
        theRight = RX_SND_CLAMP(theRight, -0x80, 0x80);
        stream->m_left = theLeft;
        stream->m_right = theRight;
        left = _SndSysGetMasterVolumeL() * gInfo.m_masterLeft * stream->m_left >> 14;
        right = _SndSysGetMasterVolumeR() * gInfo.m_masterRight * stream->m_right >> 14;
        switch (stream->m_mode) {
        case RX_SND_ADPCM_MONO:
        case RX_SND_ADPCM_MULTI:
        default:
            SET_STREAM_VOLUME(stream, left, right);
            break;
        case RX_SND_ADPCM_STEREO:
        case RX_SND_ADPCM_INTERLEAVED:
        case 3:
            SET_CHANNEL_VOLUME(stream, 0, left, 0);
            SET_CHANNEL_VOLUME(stream, 1, 0, right);
            break;
        }
    }
}

void func_0023F1D8(int theAdpcm, int theChannel, int theLeft, int theRight)
{
    SndAdpcmStream *stream;

    if (ADPCM_FIND(stream, theAdpcm) && theChannel >= 0 && theChannel <= stream->m_channels - 1) {
        SndAdpcmChannelParam *channel;

        theLeft = RX_SND_CLAMP(theLeft, -0x80, 0x80);
        theRight = RX_SND_CLAMP(theRight, -0x80, 0x80);
        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_SET_CHANNEL, 0, sizeof(SndAdpcmChannelParam));
        channel = (SndAdpcmChannelParam *)_SndRpcPacketGetSend();
        channel->m_id = stream->m_id;
        channel->m_channel = theChannel;
        channel->m_item = ADPCM_SET_VOLUME;
        channel->m_u.m_volume[0] = theLeft;
        channel->m_u.m_volume[1] = theRight;
        _SndRpcPacketClose();
    }
}

void rxSndAdpcmSetPitch(int theAdpcm, float thePitch)
{
    SndAdpcmStream *stream;

    if (ADPCM_FIND(stream, theAdpcm)) {
        SndAdpcmSetParam *param;

        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_SET, 0, sizeof(SndAdpcmSetParam));
        param = (SndAdpcmSetParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_item = ADPCM_SET_PITCH;
        param->m_u.m_value = thePitch * 4096.0f;
        _SndRpcPacketClose();
    }
}

void rxSndAdpcmSetVoice(int theAdpcm, int theChannel, int theVoice)
{
    SndAdpcmStream *stream;

    if (ADPCM_FIND(stream, theAdpcm)) {
        SndAdpcmChannelParam *channel;

        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_SET_CHANNEL, 0, sizeof(SndAdpcmChannelParam));
        channel = (SndAdpcmChannelParam *)_SndRpcPacketGetSend();
        channel->m_id = stream->m_id;
        channel->m_channel = theChannel;
        channel->m_item = ADPCM_SET_VOICE;
        channel->m_u.m_value = theVoice;
        _SndRpcPacketClose();
    }
}

void func_0023F470(int theAdpcm, int theGroup)
{
    SndAdpcmStream *stream;

    if (ADPCM_FIND(stream, theAdpcm)) {
        SndAdpcmSetParam *param;

        theGroup = RX_SND_CLAMP(theGroup, 0, 2);
        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_SET, 0, sizeof(SndAdpcmSetParam));
        param = (SndAdpcmSetParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_item = ADPCM_SET_ALLOC_GROUP;
        param->m_u.m_value = theGroup;
        _SndRpcPacketClose();
    }
}

void func_0023F538(int theAdpcm, int theGroup)
{
    SndAdpcmStream *stream;

    if (ADPCM_FIND(stream, theAdpcm)) {
        SndAdpcmSetParam *param;

        theGroup = RX_SND_CLAMP(theGroup, 0, 127);
        _SndRpcPacketOpen(RX_SND_RPC_ADPCM_SET, 0, sizeof(SndAdpcmSetParam));
        param = (SndAdpcmSetParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_item = ADPCM_SET_VOICE_GROUP;
        param->m_u.m_value = theGroup;
        _SndRpcPacketClose();
    }
}

u_long64 func_0023F600(int theAdpcm)
{
    SndAdpcmStream *stream;

    if (!ADPCM_FIND(stream, theAdpcm)) {
        return 0;
    }
    return stream->m_played;
}

void _SndAdpcmInit(void)
{
    SndAdpcmStream *stream;
    int i;
    int j;

    gInfo.m_freeCallbacks = 0;
    for (i = 0; i < ADPCM_CALLBACK_MAX; i++) {
        gInfo.m_callbacks[i].m_next = gInfo.m_freeCallbacks;
        gInfo.m_freeCallbacks = &gInfo.m_callbacks[i];
    }
    gInfo.m_used = 0;
    gInfo.m_closed = 0;
    gInfo.m_free = 0;
    gInfo.m_masterLeft = 0x80;
    gInfo.m_masterRight = 0x80;
    for (j = 0, stream = gInfo.m_streams; j < RX_SND_ADPCM_MAX; j++, stream++) {
        stream->m_id = j;
        stream->m_status = 0;
        stream->m_next = gInfo.m_free;
        gInfo.m_free = stream;
    }
    gInfo.m_defAllocGroup = 0;
    gInfo.m_defVoiceGroup = 0;
}

void _SndAdpcmTerm(void)
{
}

void _SndAdpcmProc(SndAdpcmStatus *theStatus)
{
    SndAdpcmStream *stream;
    SndAdpcmStream *closed;
    SndAdpcmStream **closedLink;
    SndAdpcmCallback *callback;
    SndAdpcmCallback **link;
    SndAdpcmStreamStatus *status;
    int i;
    int j;

    for (stream = gInfo.m_used; stream != 0; stream = stream->m_next) {
        for (i = 0, status = theStatus->m_streams; i < theStatus->m_count; i++, status++) {
            if (status->m_id == stream->m_id) {
                stream->m_status = (((stream->m_status & 0xF5) | (status->m_status & RX_SND_STATUS_PLAY)
                                     | (status->m_status & RX_SND_STATUS_PAUSE)) & 0xFB)
                                   | (status->m_status & RX_SND_STATUS_END);
                stream->m_iopUsed = stream->m_iopSize - status->m_free;
                stream->m_played = status->m_played.m_high | status->m_played.m_low;
                if (status->m_status & RX_SND_STATUS_PLAY) {
                    link = &stream->m_callbacks;
                    while ((callback = *link) != 0) {
                        if (COUNT_COMPARE(callback->m_position, status->m_played) == -1) {
                            if (callback->m_func != 0) {
                                callback->m_func(stream->m_id, callback->m_data);
                            }
                            *link = callback->m_next;
                            callback->m_next = gInfo.m_freeCallbacks;
                            gInfo.m_freeCallbacks = callback;
                        } else {
                            link = &callback->m_next;
                        }
                    }
                }
                break;
            }
        }
    }
    closedLink = &gInfo.m_closed;
    while ((closed = *closedLink) != 0) {
        int found = 0;

        for (j = 0; j < theStatus->m_count; j++) {
            if (theStatus->m_streams[j].m_id == closed->m_id) {
                found = 1;
                break;
            }
        }
        if (!found) {
            if ((closed->m_flags & ADPCM_FLAG_OWN_IOP) && closed->m_iopBuffer != 0) {
                rxSndIopFree(closed->m_iopBuffer);
            }
            if ((closed->m_flags & ADPCM_FLAG_OWN_SPU) && closed->m_spuBuffer != 0) {
                rxSndSpuFree(closed->m_spuBuffer);
            }
            *closedLink = closed->m_next;
            closed->m_next = gInfo.m_free;
            gInfo.m_free = closed;
        } else {
            closedLink = &closed->m_next;
        }
    }
}

int _SndAdpcmGetMasterVolumeL(void)
{
    return gInfo.m_masterLeft;
}

int _SndAdpcmGetMasterVolumeR(void)
{
    return gInfo.m_masterRight;
}
