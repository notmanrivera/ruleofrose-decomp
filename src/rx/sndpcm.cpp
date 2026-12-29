#include "include_asm.h"
#include "sdk/stdio.h"
#include "rx/rxsnd.h"
#include "rx/sndlocal.h"

typedef struct SndPcmCallback {
    struct SndPcmCallback *m_next;  // +0x00
    int m_block;                    // +0x04: called when the stream passes here
    int m_offset;                   // +0x08
    RXSndPcmCallback m_func;        // +0x0C
    void *m_data;                   // +0x10
} SndPcmCallback;

typedef struct SndPcmStream {
    struct SndPcmStream *m_next;    // +0x00
    int m_id;                       // +0x04
    void *m_data;                   // +0x08: the caller's
    int m_buffer;                   // +0x0C: in IOP memory
    int m_blocks;                   // +0x10
    int m_blockSize;                // +0x14
    unsigned char m_status;         // +0x18: RX_SND_STATUS_*
    unsigned char m_mode;           // +0x19: RX_SND_PCM_*
    unsigned char m_flags;          // +0x1A: PCM_FLAG_*
    short m_left;                   // +0x1C
    short m_right;                  // +0x1E
    int m_usedBlocks;               // +0x20
    int m_size;                     // +0x24
    int m_position;                 // +0x28
    int m_rest;                     // +0x2C: written of a block not yet sent
    int m_block;                    // +0x30: the next to send
    int m_protectCode;              // +0x34
    SndPcmCallback *m_callbacks;    // +0x38: in the order that they are due
} SndPcmStream;

#define PCM_FLAG_OWN_BUFFER 1       // to be freed

#define PCM_CALLBACK_MAX 256

typedef struct SndPcmInfo {
    SndPcmCallback m_callbacks[PCM_CALLBACK_MAX];   // +0x0000
    SndPcmCallback *m_freeCallbacks;                // +0x1400
    SndPcmStream m_streams[RX_SND_PCM_MAX];         // +0x1404
    SndPcmStream *m_used;                           // +0x1B84
    SndPcmStream *m_closed;                         // +0x1B88: here until the driver forgets them
    SndPcmStream *m_free;                           // +0x1B8C
    short m_masterLeft;                             // +0x1B90
    short m_masterRight;                            // +0x1B92
} SndPcmInfo;

typedef struct SndPcmOpenParam {    // RX_SND_RPC_PCM_OPEN
    unsigned char m_id;             // +0x00
    char m_mode;                    // +0x01
    int m_buffer;                   // +0x04
    int m_blocks;                   // +0x08
} SndPcmOpenParam;

typedef struct SndPcmWriteParam {   // RX_SND_RPC_PCM_WRITE
    unsigned char m_id;             // +0x00
    char m_count;                   // +0x01
    int m_blocks[1];                // +0x04: m_count of them
} SndPcmWriteParam;

enum {                              // what a SndPcmSetParam sets
    PCM_SET_CLOSE = 0,
    PCM_SET_PAUSE = 1,
    PCM_SET_PROTECT_CODE = 2,
    PCM_SET_VOLUME = 4,
    PCM_SET_WRITE_TERM = 5
};

typedef struct SndPcmSetParam {     // RX_SND_RPC_PCM_SET
    int m_id;                       // +0x00
    int m_item;                     // +0x04
    union {
        int m_value;
        short m_volume[2];
    } m_u;                          // +0x08
} SndPcmSetParam;

#define PCM_BLOCK_SIZE 0x800        // of one side
#define PCM_LIMIT(v, hi) ((v) >= (hi) ? (hi) : (v))
#define PCM_RANGE(v, hi) (PCM_LIMIT(v, hi) < 0 ? 0 : PCM_LIMIT(v, hi))

static SndPcmInfo gInfo;
static short gProtectBuffer[PCM_BLOCK_SIZE] __attribute__((aligned(64)));

// Sets theStream; false: no such stream or not open
#define PCM_FIND(theStream, thePcm) \
    ((thePcm) >= 0 && (thePcm) < RX_SND_PCM_MAX \
     && (theStream = &gInfo.m_streams[thePcm], theStream->m_status & RX_SND_STATUS_USED))

void rxSndPcmSetMasterVolume(int theLeft, int theRight)
{
    SndPcmStream *stream;

    theLeft = RX_SND_CLAMP(theLeft, -0x80, 0x80);
    theRight = RX_SND_CLAMP(theRight, -0x80, 0x80);
    gInfo.m_masterLeft = theLeft;
    gInfo.m_masterRight = theRight;
    for (stream = gInfo.m_used; stream != 0; stream = stream->m_next) {
        rxSndPcmSetVolume(stream->m_id, stream->m_left, stream->m_right);
    }
}

void rxSndPcmSetMasterReverb(int theEnable)
{
    SndSpuSetParam *param;

    _SndRpcPacketOpen(RX_SND_RPC_SPU_SET, 0, sizeof(SndSpuSetParam));
    param = (SndSpuSetParam *)_SndRpcPacketGetSend();
    param->m_core = 0;
    param->m_item = 0;
    param->m_u.m_value = 0xFCC;
    if (theEnable) {
        param->m_u.m_value = 0xFFC;
    }
    _SndRpcPacketClose();
}

void func_0023CBF8(int theEnable)
{
    SndSpuSetParam *param;

    _SndRpcPacketOpen(RX_SND_RPC_SPU_SET, 0, sizeof(SndSpuSetParam));
    param = (SndSpuSetParam *)_SndRpcPacketGetSend();
    param->m_core = 0;
    param->m_item = 2;
    param->m_u.m_pair[0] = theEnable ? 0 : 0x7FFF;
    param->m_u.m_pair[1] = theEnable ? 0 : 0x7FFF;
    _SndRpcPacketClose();
}

void func_0023CC68(int theValue)
{
    int *param;

    _SndRpcPacketOpen(RX_SND_RPC_PCM_UNKB4, 0, sizeof(int));
    param = (int *)_SndRpcPacketGetSend();
    *param = theValue;
    _SndRpcPacketClose();
}

int rxSndPcmOpen(int theMode, int theBuffer, int theBlocks)
{
    SndPcmStream *stream = gInfo.m_free;
    SndPcmOpenParam *param;
    int blockSize;
    int own = 0;                    // PCM_FLAG_OWN_BUFFER

    if (stream == 0) {
        if (rxSndGetDebugMode() & 4) {
            printf("rxsnd : can't allocate PCM stream slot\n");
        }
        goto error;
    }
    switch (theMode) {
    case RX_SND_PCM_MONO:
        blockSize = PCM_BLOCK_SIZE;
        break;
    case RX_SND_PCM_STEREO:
    case RX_SND_PCM_INTERLEAVED:
    case RX_SND_PCM_PROTECTED:
        blockSize = PCM_BLOCK_SIZE * 2;
        break;
    default:
        if (rxSndGetDebugMode() & 1) {
            printf("rxsnd : unknow PCM mode '%d'\n", theMode);
        }
        goto error;
    }
    if (theBuffer == 0) {
        theBuffer = rxSndIopMalloc(theBlocks * blockSize);
        if (theBuffer == 0) {
            goto error;
        }
        own = 1;
    }
    _SndRpcPacketOpen(RX_SND_RPC_PCM_OPEN, 0, sizeof(SndPcmOpenParam));
    param = (SndPcmOpenParam *)_SndRpcPacketGetSend();
    param->m_id = stream->m_id;
    param->m_mode = theMode;
    param->m_buffer = theBuffer;
    param->m_blocks = theBlocks;
    _SndRpcPacketClose();
    theMode = RX_SND_CLAMP(theMode, 0, 3);
    stream->m_status = RX_SND_STATUS_USED;
    stream->m_mode = theMode;
    stream->m_flags = own;
    stream->m_data = 0;
    stream->m_blockSize = blockSize;
    stream->m_buffer = theBuffer;
    stream->m_blocks = theBlocks;
    stream->m_left = 0x80;
    stream->m_right = 0x80;
    stream->m_usedBlocks = theBlocks;
    stream->m_size = theBlocks * blockSize;
    stream->m_position = 0;
    stream->m_rest = 0;
    stream->m_block = 0;
    stream->m_callbacks = 0;
    stream->m_protectCode = 0;
    rxSndPcmSetVolume(stream->m_id, 0x80, 0x80);
    gInfo.m_free = stream->m_next;
    stream->m_next = gInfo.m_used;
    gInfo.m_used = stream;
    if (rxSndGetDebugMode() & 4) {
        printf("rxsnd : open PCM '%d'\n        IOP %08X - %08X ( %d )\n", stream->m_id, theBuffer,
               theBuffer + stream->m_blockSize * theBlocks, stream->m_blockSize * theBlocks);
    }
    return stream->m_id;
error:
    return -1;
}

void rxSndPcmClose(int thePcm)
{
    SndPcmStream **link;
    SndPcmStream *stream;

    func_00238510("rxSndPcmClose");
    link = &gInfo.m_used;
    while ((stream = *link) != 0) {
        if (stream->m_id == thePcm) {
            SndPcmSetParam *param;
            SndPcmCallback *callback;

            _SndRpcPacketOpen(RX_SND_RPC_PCM_SET, 0, sizeof(SndPcmSetParam));
            param = (SndPcmSetParam *)_SndRpcPacketGetSend();
            param->m_id = stream->m_id;
            param->m_item = PCM_SET_CLOSE;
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

void rxSndPcmCloseAll(void)
{
    int i;

    for (i = 0; i < RX_SND_PCM_MAX; i++) {
        rxSndPcmClose(i);
    }
}

int rxSndPcmGetStatus(int thePcm)
{
    SndPcmStream *stream;

    if (!PCM_FIND(stream, thePcm)) {
        return 0;
    }
    return stream->m_status;
}

int rxSndPcmGetFreeSize(int thePcm)
{
    SndPcmStream *stream;

    if (!PCM_FIND(stream, thePcm)) {
        return 0;
    }
    return (stream->m_blocks - stream->m_usedBlocks) * stream->m_blockSize - stream->m_rest;
}

// theRight is for RX_SND_PCM_STEREO only. Returns how much it took.
int rxSndPcmWrite(int thePcm, const void *theLeft, const void *theRight, int theSize)
{
    const char *left = (const char *)theLeft;
    const char *right = (const char *)theRight;
    SndPcmStream *stream;
    SndPcmWriteParam *param;
    int written;
    int count;
    int i;

    if (!PCM_FIND(stream, thePcm)) {
        return 0;
    }
    written = PCM_RANGE(theSize, rxSndPcmGetFreeSize(thePcm));
    if (written > 0) {
        switch (stream->m_mode) {
        case RX_SND_PCM_MONO:
        case RX_SND_PCM_INTERLEAVED:
        case RX_SND_PCM_PROTECTED: {
            int rest = written;

            while (rest > 0) {
                int avail = stream->m_size - stream->m_position;
                int size = rest >= avail ? avail : rest;

                if (size < 0) {
                    size = 0;
                }
                rest -= size;
                func_002387B8(stream->m_buffer + stream->m_position, left, size);
                left += size;
                stream->m_position += size;
                if (stream->m_position >= stream->m_size) {
                    stream->m_position = 0;
                }
            }
            break;
        }
        case RX_SND_PCM_STEREO: {
            int rest = written;

            while (rest > 0) {
                int avail = stream->m_size - stream->m_position;
                int size = rest >= avail ? avail : rest;

                if (size < 0) {
                    size = 0;
                }
                rest -= size;
                func_002387B8(stream->m_buffer + stream->m_position / 2, left, size / 2);
                left += size / 2;
                func_002387B8(stream->m_buffer + stream->m_position / 2 + stream->m_blocks * PCM_BLOCK_SIZE, right,
                              size / 2);
                right += size / 2;
                stream->m_position += size;
                if (stream->m_position >= stream->m_size) {
                    stream->m_position = 0;
                }
            }
            break;
        }
        }
        count = (stream->m_rest + written) / stream->m_blockSize;
        stream->m_rest = (stream->m_rest + written) % stream->m_blockSize;
        _SndRpcPacketOpen(RX_SND_RPC_PCM_WRITE, 0, count * sizeof(int) + 4);
        param = (SndPcmWriteParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_count = count;
        for (i = 0; i < count; i++) {
            param->m_blocks[i] = stream->m_block++;
        }
        _SndRpcPacketClose();
        stream->m_usedBlocks += count;
    }
    return written;
}

// Fills the block begun with silence and ends the stream after it
void rxSndPcmWriteTerm(int thePcm)
{
    SndPcmStream *stream;

    if (PCM_FIND(stream, thePcm)) {
        SndPcmSetParam *param;
        const void *silence;
        int i;
        int rest;
        int size;

        if (stream->m_mode == RX_SND_PCM_PROTECTED) {
            for (i = 0; i < PCM_BLOCK_SIZE / 2; i++) {
                gProtectBuffer[i * 2] = (unsigned)stream->m_protectCode >> 16;
                gProtectBuffer[i * 2 + 1] = stream->m_protectCode;
            }
            silence = gProtectBuffer;
        } else {
            silence = _SndGetZeroBuffer();
        }
        if (stream->m_rest > 0) {
            rest = PCM_BLOCK_SIZE * 2 - stream->m_rest;
            while (rest > 0) {
                size = rest > 0x1000 ? 0x1000 : rest;
                rxSndPcmWrite(thePcm, silence, silence, size);
                rest -= size;
            }
        }
        _SndRpcPacketOpen(RX_SND_RPC_PCM_SET, 0, sizeof(SndPcmSetParam));
        param = (SndPcmSetParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_item = PCM_SET_WRITE_TERM;
        param->m_u.m_value = 0;
        _SndRpcPacketClose();
    }
}

int rxSndPcmRegistCallback(int thePcm, int theOffset, RXSndPcmCallback theFunc, void *theData)
{
    SndPcmStream *stream;
    SndPcmCallback *callback;
    SndPcmCallback **link;
    SndPcmCallback *next;
    int block;
    int offset;

    if (!PCM_FIND(stream, thePcm) || (callback = gInfo.m_freeCallbacks) == 0) {
        return 0;
    }
    switch (stream->m_mode) {
    case RX_SND_PCM_MONO:
        block = stream->m_block + (stream->m_rest + theOffset) / stream->m_blockSize;
        offset = (stream->m_rest + theOffset) % stream->m_blockSize;
        break;
    case RX_SND_PCM_STEREO:
    case RX_SND_PCM_INTERLEAVED:
    case RX_SND_PCM_PROTECTED:
        block = stream->m_block + (stream->m_rest + theOffset) / stream->m_blockSize;
        offset = (stream->m_rest + theOffset) % stream->m_blockSize / 2;
        break;
    default:
        block = 0;
        offset = 0;
        break;
    }
    callback->m_func = theFunc;
    callback->m_data = theData;
    callback->m_block = block;
    callback->m_offset = offset;
    gInfo.m_freeCallbacks = callback->m_next;
    link = &stream->m_callbacks;
    while ((next = *link) != 0) {
        if (callback->m_block < next->m_block) {
            break;
        }
        if (callback->m_block == next->m_block && callback->m_offset < next->m_offset) {
            break;
        }
        link = &next->m_next;
    }
    callback->m_next = next;
    *link = callback;
    return 1;
}

void *rxSndPcmSetData(int thePcm, void *theData)
{
    SndPcmStream *stream;
    void *old;

    if (!PCM_FIND(stream, thePcm)) {
        return 0;
    }
    old = stream->m_data;
    stream->m_data = theData;
    return old;
}

void *rxSndPcmGetData(int thePcm)
{
    SndPcmStream *stream;

    if (!PCM_FIND(stream, thePcm)) {
        return 0;
    }
    return stream->m_data;
}

void rxSndPcmSetProtectCode(int thePcm, int theCode)
{
    SndPcmStream *stream;

    if (PCM_FIND(stream, thePcm)) {
        SndPcmSetParam *param;

        stream->m_protectCode = theCode;
        _SndRpcPacketOpen(RX_SND_RPC_PCM_SET, 0, sizeof(SndPcmSetParam));
        param = (SndPcmSetParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_item = PCM_SET_PROTECT_CODE;
        param->m_u.m_value = theCode;
        _SndRpcPacketClose();
    }
}

void rxSndPcmPause(int thePcm, int thePause)
{
    SndPcmStream *stream;

    if (PCM_FIND(stream, thePcm)) {
        SndPcmSetParam *param;

        _SndRpcPacketOpen(RX_SND_RPC_PCM_SET, 0, sizeof(SndPcmSetParam));
        param = (SndPcmSetParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_item = PCM_SET_PAUSE;
        param->m_u.m_value = thePause;
        _SndRpcPacketClose();
    }
}

void rxSndPcmSetVolume(int thePcm, int theLeft, int theRight)
{
    SndPcmStream *stream;

    if (PCM_FIND(stream, thePcm)) {
        SndPcmSetParam *param;
        int left;
        int right;

        theLeft = RX_SND_CLAMP(theLeft, -0x80, 0x80);
        theRight = RX_SND_CLAMP(theRight, -0x80, 0x80);
        stream->m_left = theLeft;
        stream->m_right = theRight;
        left = _SndSysGetMasterVolumeL() * gInfo.m_masterLeft * stream->m_left >> 14;
        right = _SndSysGetMasterVolumeR() * gInfo.m_masterRight * stream->m_right >> 14;
        _SndRpcPacketOpen(RX_SND_RPC_PCM_SET, 0, sizeof(SndPcmSetParam));
        param = (SndPcmSetParam *)_SndRpcPacketGetSend();
        param->m_id = stream->m_id;
        param->m_item = PCM_SET_VOLUME;
        param->m_u.m_volume[0] = left;
        param->m_u.m_volume[1] = right;
        _SndRpcPacketClose();
    }
}

void _SndPcmInit(void)
{
    SndPcmStream *stream;
    int i;
    int j;

    gInfo.m_freeCallbacks = 0;
    for (i = 0; i < PCM_CALLBACK_MAX; i++) {
        gInfo.m_callbacks[i].m_next = gInfo.m_freeCallbacks;
        gInfo.m_freeCallbacks = &gInfo.m_callbacks[i];
    }
    gInfo.m_used = 0;
    gInfo.m_closed = 0;
    gInfo.m_free = 0;
    gInfo.m_masterLeft = 0x80;
    gInfo.m_masterRight = 0x80;
    for (j = 0, stream = gInfo.m_streams; j < RX_SND_PCM_MAX; j++, stream++) {
        stream->m_id = j;
        stream->m_status = 0;
        stream->m_next = gInfo.m_free;
        gInfo.m_free = stream;
    }
}

void _SndPcmTerm(void)
{
}

void _SndPcmProc(SndPcmStatus *theStatus)
{
    SndPcmStream *stream;
    SndPcmStream *closed;
    SndPcmStream **closedLink;
    SndPcmCallback *callback;
    SndPcmCallback **link;
    SndPcmStreamStatus *status;
    int i;
    int j;

    for (stream = gInfo.m_used; stream != 0; stream = stream->m_next) {
        for (i = 0, status = theStatus->m_streams; i < theStatus->m_count; i++, status++) {
            if (status->m_id == stream->m_id) {
                stream->m_status = (((stream->m_status & 0xF5) | (status->m_status & RX_SND_STATUS_PLAY)
                                     | (status->m_status & RX_SND_STATUS_PAUSE)) & 0xFB)
                                   | (status->m_status & RX_SND_STATUS_END);
                stream->m_usedBlocks = status->m_blocks;
                if (status->m_status & RX_SND_STATUS_PLAY) {
                    link = &stream->m_callbacks;
                    while ((callback = *link) != 0) {
                        if (callback->m_block < status->m_block
                            || (callback->m_block == status->m_block && callback->m_offset <= status->m_offset)) {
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
            if ((closed->m_flags & PCM_FLAG_OWN_BUFFER) && closed->m_buffer != 0) {
                rxSndIopFree(closed->m_buffer);
            }
            *closedLink = closed->m_next;
            closed->m_next = gInfo.m_free;
            gInfo.m_free = closed;
        } else {
            closedLink = &closed->m_next;
        }
    }
}

int _SndPcmGetMasterVolumeL(void)
{
    return gInfo.m_masterLeft;
}

int _SndPcmGetMasterVolumeR(void)
{
    return gInfo.m_masterRight;
}
