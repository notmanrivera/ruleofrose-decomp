#include "snd/rxmpeg.h"
#include "game/gamflags.h"
#include "game/gamman.h"
#include "include_asm.h"
#include "mag/magsystem.h"
#include "msg/msgman.h"
#include "sdk/string.h"
#include "snd/sndman.h"
#include "bed/bedmemory.h"

struct SceMpeg {
    int m_width;
    int m_height;
    int m_frameCount;
    int m_unk0C[15];
};
STATIC_ASSERT(sizeof(SceMpeg) == 0x48, SceMpeg_size);
// libipu's saved DMA state (sceIpuStopDMA/sceIpuRestartDMA).
struct IpuDmaEnv {
    unsigned int m_unk00[9];
};

#include "mw/i3dbuild.h"

extern "C" int movieAudioIsOpen(int streamIdx);
extern "C" int msgQueueGetRun(MsgQueue *);
extern "C" char *msgQueueGetTop(MsgQueue *);
extern "C" void msgQueueSkip(MsgQueue *, int);
extern "C" void assertFailed(const char *theFile, int theLine, const char *theExpr);
extern "C" int fileGetSize(const char *theName);
extern "C" int movieGetHeight();
extern "C" int movieGetPicture();
extern "C" int rxSndXVabOpen(int, void *, int, int);
extern "C" int rxSndXVabOpenSync(int, int);
extern "C" int rxFileOpenStr(const char *, void *, int, int);
extern "C" void FlushCache(int);
void utlStrJoin(char *, int, const char *, const char *);
typedef int (*SceMpegStrCallback)(void *, const RxMpegPacket *, MsgQueue *);
typedef int (*SceMpegCallback)();
extern "C" int sceMpegCreate(SceMpeg *, void *, int);
extern "C" int sceMpegSetBuffType(SceMpeg *, int);
extern "C" int sceMpegAddStrCallback(SceMpeg *, int, int, SceMpegStrCallback, MsgQueue *);
extern "C" int sceMpegAddCallback(SceMpeg *, int, SceMpegCallback, int);
// Warns with the file, line and expression when e is 0, and goes on.
#define RXMPEG_CHECK(e, str) ((e) ? (void)0 : assertFailed(__FILE__, __LINE__, str))
extern "C" int DIntr();
extern "C" int EIntr();
extern "C" MsgQueue *msgQueueMake(int);
extern "C" void msgQueueFree(MsgQueue *);
extern "C" void msgQueueReset(MsgQueue *);
extern "C" int msgQueueGetUsed(MsgQueue *);
extern "C" int msgQueueGetFree(MsgQueue *);
extern "C" void msgQueuePut(MsgQueue *, const char *, int);
extern "C" int gamApplySetting(GamMan *, unsigned int, int);
extern "C" int func_00249DE0();
extern "C" void func_00244028(int, int);
extern "C" void func_0024A508();
extern "C" void func_0024A8C8();
extern "C" void func_0024A958();
extern "C" void func_0024AE60(int (*)(), int, int, int);
extern "C" int rxFileClose(int);
extern "C" int rxFilePauseStr(int, int);
extern "C" int rxFileGetStrBufferSize(int);
extern "C" int rxFileGetStrLeft(int);
extern "C" void *rxFileGetStrPtr(int);
extern "C" int rxFileGetStrPtrOffset(int);
extern "C" int rxSndAdpcmOpen(int, int, void *, int, int, int);
extern "C" int rxSndPcmOpen(int, void *, int);
extern "C" int rxSndSeGetStatus(int);
extern "C" void rxSndSePause(int, int, int);
extern "C" int rxSndSePlay(int, int, int, int, int, int);
extern "C" void rxSndSeSetPitch(int, float);
extern "C" void rxSndSeSetReverb(int, int);
extern "C" void rxSndSeSetVolume(int, int, int);
extern "C" void rxSndSeStop(int, int);
extern "C" void rxSndXVabClose(int, int);
extern "C" int rxThAddBgFunc(void (*)(), int, int, int);
extern "C" void sceIpuRestartDMA(IpuDmaEnv *);
extern "C" void sceIpuStopDMA(IpuDmaEnv *);
extern "C" int sceMpegDelete(SceMpeg *);
extern "C" int sceMpegDemuxPss(SceMpeg *, void *, int);
extern "C" int sceMpegGetPicture(SceMpeg *, void *, int);
extern "C" int sceMpegInit();
extern "C" int sceMpegReset(SceMpeg *);

extern "C" int movieStartFile(RxMpegPlayer *, const char *);
extern "C" int movieOpenFile(RxMpegPlayer *, int);
extern "C" int movieIsOver(RxMpegPlayer *);
extern "C" void movieAudioInit(int streamIdx);
extern "C" void movieAudioReset(int streamIdx);
extern "C" void movieAudioClose(int streamIdx);
extern "C" void movieAudioFree(int streamIdx);
extern "C" void movieAudioStep(int streamIdx);
extern "C" void movieBufFree();
extern "C" void func_0018210C(int modeFlag);
extern "C" void movieDecodeThread();
extern "C" void movieStopThread();
extern "C" void movieReset();
extern "C" void movieMakeDecoder();
extern "C" void movieFreeDecoder();
extern "C" void movieInitDecoder();
extern "C" void movieReadyDecoder();
extern "C" int movieStartStream(const char *);
extern "C" int movieIsFileRead();
extern "C" int movieOpenStream(const char *);
extern "C" void moviePlayStream();
extern "C" void movieCloseStream();
extern "C" int movieGetFrameNo();
extern "C" int movieHasBuffered();
extern "C" void movieDemux();
extern "C" void movieSetFieldOrder(int order);
extern "C" void func_00182FC8(int);
extern "C" void func_00182FDC(int flagVal);
extern "C" void movieSetVolume(int volume);
extern "C" int movieSetPause(int paused);
extern "C" int movieIsAtEnd();

typedef void (*DestructorFn)(int);
typedef int (*RxMpegAudioFree)(int);
extern RxMpegAudioFree s_rxAudioFreeFuncs[];            // room left in the stream, by kind
typedef void (*RxMpegAudioWrite)(int, void *, int, int);
extern RxMpegAudioWrite s_rxAudioWriteFuncs[];
typedef void (*RxMpegAudioPause)(int, int);
extern RxMpegAudioPause s_rxAudioPauseFuncs[];
typedef void (*RxMpegAudioVolume)(int, int, int);
extern RxMpegAudioVolume s_rxAudioVolumeFuncs[];
typedef int (*RxMpegAudioOpen)(int, int, void *, int, int, int);
extern RxMpegAudioOpen s_rxAudioOpenFuncs[];
typedef int (*RxMpegAudioClose)(int);
extern RxMpegAudioClose s_rxAudioCloseFuncs[];

extern int g_movieStrBuf;
extern int g_movieFd;
extern volatile int g_movieBytesLeft;                 // bytes of the movie left; the read thread counts it down
extern int g_movieStreamTotalBytes;
extern int g_movieVolume;
extern int g_moviePaused;
extern int g_movieAtEnd;
extern int g_movieFrameCounter;
extern int D_00298F20;
extern int g_movieIpuDmaEnabled;
extern int g_movieDmaSentSize;
extern MsgQueue *g_movieVideoQueue;
extern int g_movieDecoderOpen;
extern int D_00298F34;
extern int g_moviePlaying;
extern int g_movieHasBuffered;
extern int g_movieVoBuf;
extern int g_movieStopThreadReq;
extern int g_movieStarted;
extern int g_movieFieldOrder;
extern int D_00298F50;
extern int g_movieFileRead;
extern int g_movieWidth;
extern int g_movieHeight;
extern int g_movieDecodedCount;
extern int g_movieDecoding;
extern int s_rxIpuZeroPadding[4];
extern int g_movieVCount;
extern int g_movieDemuxed;
extern int s_rxDecodeThreadResult;
extern int s_rxDecodeOnceResult;
extern int D_00298FE0;
extern DestructorFn g_rxMemFree;                 // free (rx/ memory hooks)
extern int (*g_rxMemAlloc)(int);                 // malloc
extern BedMemory g_bedMemory;       // the game heap (unk/001056E8.cpp)
static int D_006E9180[32];                    // no code refers to it
static SceMpeg s_movieMpeg;
static IpuDmaEnv s_movieIpuDmaEnv;
static int s_movieTopFieldFirst;
static int s_movieFieldToggle;
static int s_movieNewPicReady;
static int s_movieWriteBufIdx;
static int s_movieReadBufIdx;
static int s_movieFreeBufSlots;
static RxMpegAudioStream s_movieAudioStreams[1];
static int D_006E92C8[2];                      // no code refers to it; the next file starts at 0x6E92D0

static inline int rxBad(const int &bankNo) { return bankNo >= 0x41; }

extern "C" int sndOpenBank(SndMan *self, int bankNo, void *vabBuf, int asyncFlag)
{
    if (rxBad(bankNo)) {
        return -1;
    }
    if (self->m_vabHandles[bankNo] >= 0) {
        sndCloseBank(self, bankNo);
    }
    int handle = rxSndXVabOpen(-1, vabBuf, 0, 0);
    self->m_vabHandles[bankNo] = handle;
    if (handle < 0) {
        return -1;
    }
    if (asyncFlag == 0) {
        rxSndXVabOpenSync(handle, 1);
    }
    return handle;
}

extern "C" int sndOpenBankSync(SndMan *self, int bankNo)
{
    if (rxBad(bankNo)) {
        return -1;
    }
    if (self->m_vabHandles[bankNo] < 0) {
        return -1;
    }
    if (self->m_bankBufs[bankNo] == 0) {
        return -1;
    }
    if (rxSndXVabOpenSync(self->m_vabHandles[bankNo], 0) == 1) {
        return 0;
    }
    g_rxMemFree(self->m_bankBufs[bankNo]);
    self->m_bankBufs[bankNo] = 0;
    return 1;
}

extern "C" int sndCloseBank(SndMan *self, int bankNo)
{
    if (rxBad(bankNo)) {
        return -1;
    }
    if (self->m_vabHandles[bankNo] < 0) {
        return -1;
    }
    rxSndXVabClose(self->m_vabHandles[bankNo], 1);
    self->m_vabHandles[bankNo] = -1;
    return 0;
}

extern "C" void sndSeSlotInit(SndMan *self, SndSlot *slot)
{
    slot->m_kind = 8;
    slot->m_mpeg.m_bankNo = 0x41;
    slot->m_loop = 0;
    slot->m_state = 0;
    slot->m_voiceHandle = -1;
    slot->m_mpeg.m_progNo = -1;
    slot->m_mpeg.m_leftVolume = 0x80;
    slot->m_mpeg.m_reverb = 0;
    slot->m_mpeg.m_toneNo = -1;
    slot->m_mpeg.m_rightVolume = 0x80;
    slot->m_mpeg.m_pitch = 1.0f;
}

extern "C" int sndSePlay(SndMan *self, int bankNo, int progNo, int toneNo)
{
    if (self->m_vabHandles[bankNo] < 0) {
        return -1;
    }

    int seId = sndFindFreeNo(self, 1);
    if (seId < 0) {
        return -1;
    }

    SndSlot *slot = sndFindEmptySlot(self);
    if (slot == 0) {
        return -1;
    }

    sndSeSlotInit(self, slot);
    slot->m_mpeg.m_bankNo = bankNo;
    slot->m_mpeg.m_progNo = progNo;
    slot->m_mpeg.m_toneNo = toneNo;
    sndUseNo(self, seId);
    slot->m_id = seId;
    return seId;
}

extern "C" int sndSeGetState(SndMan *self, int seId)
{
    SndSlot *slot = sndFindSlot(self, seId);
    if (slot != 0 && slot->m_kind == 8) {
        return slot->m_state;
    }
    return -1;
}

extern "C" int sndSeSet(SndMan *self, int seId, int leftVol, int rightVol, float fparg0, int reverb)
{
    SndSlot *slot = sndFindSlot(self, seId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 8) {
        return -1;
    }
    if (leftVol != -0x400) {
        slot->m_mpeg.m_leftVolume = leftVol;
    }
    if (rightVol != -0x400) {
        slot->m_mpeg.m_rightVolume = rightVol;
    }
    if (fparg0 != -1024.0f) {
        slot->m_mpeg.m_pitch = fparg0;
    }
    if (reverb != -0x400) {
        slot->m_mpeg.m_reverb = reverb;
    }
    int state = slot->m_state;
    if (state != 0) {
        if (state == 2) {
            slot->m_state = 3;
        }
    }
    return 0;
}

extern "C" int sndSeSetReverb(SndMan *self, int seId, int reverb)
{
    SndSlot *slot = sndFindSlot(self, seId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 8) {
        return -1;
    }
    if (reverb != -0x400) {
        slot->m_mpeg.m_reverb = reverb;
    }
    int state = slot->m_state;
    if (state != 0) {
        if (state == 2) {
            slot->m_state = 3;
        }
    }
    return 0;
}

extern "C" int sndSePause(SndMan *self, int seId)
{
    SndSlot *slot = sndFindSlot(self, seId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 8) {
        return -1;
    }
    if (slot->m_state == 2) {
        slot->m_state = 4;
    }
    return 0;
}

extern "C" int sndSeResume(SndMan *self, int seId)
{
    SndSlot *slot = sndFindSlot(self, seId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 8) {
        return -1;
    }
    if (slot->m_state == 5) {
        slot->m_state = 6;
    }
    return 0;
}

extern "C" int sndSeStop(SndMan *self, int seId)
{
    SndSlot *slot = sndFindSlot(self, seId);
    if (slot != 0) {
        if (slot->m_kind == 8) {
            slot->m_state = 7;
            return 0;
        }
    }
    return -1;
}

extern "C" int sndSeSetLoop(SndMan *self, int seId, int loop)
{
    SndSlot *slot = sndFindSlot(self, seId);
    if (slot == 0) {
        return -1;
    }
    if (slot->m_kind != 8) {
        return -1;
    }
    if (loop == 0) {
        slot->m_loop = 0;
    } else {
        slot->m_loop = 1;
    }
    return 0;
}

extern "C" int sndSeStep(SndMan *self, SndSlot *slot)
{
    int finished = 0;
    if (slot->m_voiceHandle < 0) {
        if (slot->m_state == 0) {
            slot->m_voiceHandle = rxSndSePlay(self->m_vabHandles[slot->m_mpeg.m_bankNo], slot->m_mpeg.m_progNo, slot->m_mpeg.m_toneNo, slot->m_mpeg.m_leftVolume, slot->m_mpeg.m_rightVolume, 1);
            rxSndSeSetPitch(slot->m_voiceHandle, slot->m_mpeg.m_pitch);
            rxSndSeSetReverb(slot->m_voiceHandle, slot->m_mpeg.m_reverb);
            slot->m_state = 2;
        }
        if (slot->m_voiceHandle < 0) {
            goto end;
        }
    }

    switch (slot->m_state) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 8:
    case 9:
        break;
    case 3:
        rxSndSeSetVolume(slot->m_voiceHandle, slot->m_mpeg.m_leftVolume, slot->m_mpeg.m_rightVolume);
        rxSndSeSetPitch(slot->m_voiceHandle, slot->m_mpeg.m_pitch);
        rxSndSeSetReverb(slot->m_voiceHandle, slot->m_mpeg.m_reverb);
        slot->m_state = 2;
        break;
    case 4:
        slot->m_state = 5;
        if (rxSndSeGetStatus(slot->m_voiceHandle) != 8) {
            rxSndSePause(slot->m_voiceHandle, 1, 0);
        }
        break;
    case 6:
        slot->m_state = 2;
        if (rxSndSeGetStatus(slot->m_voiceHandle) == 8) {
            rxSndSePause(slot->m_voiceHandle, 0, 0);
        }
        break;
    case 7:
        if (slot->m_voiceHandle >= 0) {
            rxSndSeStop(slot->m_voiceHandle, 1);
        }
        slot->m_voiceHandle = -1;
        finished = -1;
        break;
    }

    if (slot->m_voiceHandle >= 0) {
        if (rxSndSeGetStatus(slot->m_voiceHandle) & 4) {
            rxSndSeStop(slot->m_voiceHandle, 1);
            slot->m_voiceHandle = -1;
            switch (slot->m_loop) {
            case 1:
                slot->m_state = 0;
                break;
            case 0:
                finished = -1;
                break;
            }
        }
    }

end:
    return finished;
}

// Returns the 0x180: $v0 holds it at the end, and only a pseudo tied to
// the return register is allocated ahead of the 0x80 used three times.
extern "C" int movieCtor(RxMpegPlayer *self)
{
    int defHeight = 0x180;
    self->m_height = defHeight;
    self->m_unk28 = 0xE00;
    self->m_width = 0x200;
    self->m_open = 0;
    self->m_playing = 0;
    self->m_volume = 0x80;
    self->m_unk18 = 0x80;
    self->m_unk1C = 0x80;
    return defHeight;
}

extern "C" void movieDtor(void *self, int theFlags)
{
    if (theFlags & 1) {
        return operator delete(self);
    }
}

extern "C" void movieInit(RxMpegPlayer *self)
{
    self->m_open = 1;
    self->m_unk28 = 0xE00;
    self->m_playing = 0;
    self->m_paused = 0;
    self->m_unk08 = 0;
    movieInitDecoder();
    func_00182FDC(0);
    func_00182FC8(0);
    movieSetFieldOrder(0);
    self->m_unk24 = 0;
    self->m_isEnding = 0;
}

extern "C" void movieEnd(RxMpegPlayer *self)
{
    if (self->m_open == 1) {
        self->m_open = 0;
        self->m_unk28 = 0xE00;
    }
}


extern "C" void func_001811D0(RxMpegPlayer *self, int modeFlag)
{
    self->m_unk28 = 0xE00;
    func_0018210C(modeFlag);
}


extern "C" void movieAddFrames(RxMpegPlayer *self, int frames)
{
    self->m_frameNum = (int) (self->m_frameNum + frames);
}


extern "C" void movieSetField(RxMpegPlayer *self, int field)
{
    self->m_field = field;
}


extern "C" void movieUpdate(RxMpegPlayer *self)
{
    if (self->m_open == 1) {
        if (self->m_paused != 0) {
            if (self->m_stepFrame < 0) {
                movieSetPause(1);
            } else if (movieGetFrameNo() == self->m_stepFrame) {
                movieSetPause(0);
            } else {
                movieSetPause(1);
                self->m_stepFrame = -1;
            }
        }
        movieSetVolume(self->m_volume);
        movieDemux();
    }
}


extern "C" void movieDraw(RxMpegPlayer *self, I3dRenderStage *theStage)
{
    int width = self->m_width;
    int height = movieGetHeight();
    if (height == 0) {
        return;
    }
    int yOfs = (height < 0x1C0) << 9;
    int base;
    if (width < 0x201) {
        base = self->m_field ? 0 : 0xE00;
    } else {
        base = self->m_field ? 0 : 0x12C0;
    }
    int image = movieGetPicture();
    movieIsOver(self);
    self->m_picture = image;
    unsigned long long *pkt = func_00223378(theStage);
    int colCount = width / 16;
    int rows = height / 16;
    int qwc = rows << 6;
    pkt = func_0021B550(pkt, 0x50, ((long64)(base + yOfs) << 32) | ((long64)(width / 64) << 48));
    pkt = func_0021B550(pkt, 0x52, ((long64)height << 32) | 0x10);
    for (int i = 0; i < colCount; i++) {
        pkt = func_0021B4D0(pkt, 4, 0x10, 0);
        pkt[0] = 0x1000000000008002ULL;
        pkt[1] = 0xE;
        pkt[2] = (long64)(i * 16) << 32;
        pkt[3] = 0x51;
        pkt[4] = 0;
        pkt[5] = 0x53;
        pkt[6] = (qwc | 0x8000) | 0x0800000000000000ULL;
        pkt = func_0021B490(pkt + 8, qwc & 0xFFFF, 0x30, image, 0, qwc | 0x50000000);
        image += rows << 10;
    }
    func_00223398(theStage, pkt);
}

extern "C" void func_00181494(RxMpegPlayer *self) {
}

extern "C" void func_0018149C(void) {
}

extern "C" int func_001814A4()
{
    return 0;
}


extern "C" int moviePlay(RxMpegPlayer *self, const char *fileName, int width, int height)
{
    self->m_width = width;
    self->m_height = height;
    return movieStartFile(self, fileName);
}

extern "C" int movieStartFile(RxMpegPlayer *self, const char *fileName)
{
    int started = -1;
    int isOpen = self->m_open;
    if (isOpen != 1) {
        return -1;
    }
    self->m_picture = 0;
    if (movieIsAtEnd() != 0) {
        movieReadyDecoder();
        started = movieStartStream(fileName);
        if (started >= 0) {
            self->m_playing = isOpen;
        }
    }
    return started;
}

extern "C" int movieOpen(RxMpegPlayer *self, const char *fileName, int width, int height)
{
    self->m_width = width;
    self->m_height = height;
    return movieOpenFile(self, (int)fileName);
}

extern "C" int movieOpenFile(RxMpegPlayer *self, int fileNameInt)
{
    int opened = -1;
    if (self->m_open != 1) {
        return -1;
    }

    GamMan *obj = &g_gamMan;
    int *pC4 = &self->m_savedSetting;
    gamQuery(obj, 0x10, pC4);
    int curSetting = *pC4;
    gamApplySetting(obj, 0, (5 - curSetting) / 2 + curSetting);
    self->m_picture = 0;

    do {
        if (movieIsAtEnd() != 0) {
            movieReadyDecoder();
            opened = movieOpenStream((const char *)fileNameInt);
            if (opened < 0) {
                continue;
            }
            self->m_playing = 1;
        }
    } while (opened < 0);

    return opened;
}

extern "C" int movieStart(RxMpegPlayer *self)
{
    if (self->m_playing == 1) {
        if (g_magGameBits->m_flags & 0x08000000) {
            requestFadeIn(&MagSystem::m_current_system->m_scene, 0x1E, 7, 0);
        }
        moviePlayStream();
        return 0;
    }
    return -1;
}

extern "C" int movieClose(RxMpegPlayer *self)
{
    if (movieIsOver(self) < 0) {
        return -1;
    }

    self->m_playing = 0;
    self->m_open = 0;
    movieCloseStream();
    gamApplySetting(&g_gamMan, 0, self->m_savedSetting);
    self->m_width = 0x200;
    self->m_height = 0x180;
    return 0;
}

extern "C" int movieTogglePause(RxMpegPlayer *self)
{
    int paused;

    paused = self->m_paused == 0;
    self->m_paused = paused;
    if (paused != 0) {
        self->m_stepFrame = -1;
    }
    return self->m_paused;
}


extern "C" int func_00181734()
{
    return 0;
}


extern "C" int movieIsOver(RxMpegPlayer *self)
{
    if (self->m_open != 1) {
        return -1;
    }
    return movieIsAtEnd();
}

extern "C" int movieIsReady(RxMpegPlayer *)
{
    return movieHasBuffered();
}


extern "C" int movieIsEnding(RxMpegPlayer *self)
{
    if ((movieIsFileRead() != 0) && (self->m_isEnding == 0)) {
        // the 4 and the 1 are set a block before their use (locals, or
        // arguments of inline helpers): each lands in a branch delay slot
        int four = 4;
        if (g_magGameBits->m_flags & 0x08000000) {
            MagSystem *magSys = &g_magSystem;
            int fadeState = getFadeState(&magSys->m_scene);
            int one = 1;
            if (fadeState != four && fadeState != 6) {
                self->m_isEnding = one;
                requestFadeOut(&MagSystem::m_current_system->m_scene, 0x1E, 7, 0);
            }
        }
    }
    return movieIsFileRead();
}

extern "C" int movieAudioOpenPcm(int chan, int arg1, void *pcmBuf, int bufSize, int, int)
{
    return rxSndPcmOpen(chan, pcmBuf, bufSize);
}

extern "C" int movieAudioOpenAdpcm(int chan, int rate, void *adpcmBuf, int bufSize, int loopFlag, int vol)
{
    return rxSndAdpcmOpen(chan, rate, adpcmBuf, bufSize, loopFlag, vol);
}


extern "C" void movieAudioInit(int streamIdx)
{
    RxMpegAudioStream *stream = &s_movieAudioStreams[streamIdx];
    stream->m_unk00 = streamIdx;
    stream->m_handle = -1;
    stream->m_volLeft = 0x80;
    stream->m_kind = -1;
    stream->m_volRight = 0x80;
    stream->m_queue = 0;
    memset(stream->m_header, 0, 0x20);
}

extern "C" void movieAudioReset(int streamIdx)
{
    RxMpegAudioStream *stream = &s_movieAudioStreams[streamIdx];
    msgQueueReset(stream->m_queue);
    stream->m_unk00 = streamIdx;
    stream->m_handle = -1;
    stream->m_kind = -1;
    stream->m_volLeft = 0x80;
    stream->m_volRight = 0x80;
    memset(stream->m_header, 0, 0x20);
}

extern "C" void movieAudioOpen(int streamIdx)
{
    RxMpegAudioStream *elem = &s_movieAudioStreams[streamIdx];
    if (elem->m_handle < 0) {
        int idx = elem->m_kind;
        if (idx != -1) {
            elem->m_handle = s_rxAudioOpenFuncs[idx](elem->m_header[4] >= 2, elem->m_header[3], 0, 8, 0, 8);
        }
    }
}

extern "C" void movieAudioClose(int streamIdx)
{
    RxMpegAudioStream *elem = &s_movieAudioStreams[streamIdx];
    int handle = elem->m_handle;
    if (handle >= 0) {
        s_rxAudioCloseFuncs[elem->m_kind](handle);
        elem->m_handle = -1;
    }
}

extern "C" int movieAudioIsOpen(int streamIdx)
{
    int isOpen;
    RxMpegAudioStream *stream;

    stream = &s_movieAudioStreams[streamIdx];
    isOpen = 0;
    if (stream->m_handle >= 0) {
        isOpen = ~stream->m_kind != 0;
    }
    return isOpen;
}


extern "C" void movieAudioMake(int streamIdx)
{
    RxMpegAudioStream *elem = &s_movieAudioStreams[streamIdx];
    elem->m_queue = msgQueueMake(0x20000);
    movieAudioReset(streamIdx);
}

extern "C" void movieAudioFree(int streamIdx)
{
    MsgQueue *queue;
    RxMpegAudioStream *stream;

    stream = &s_movieAudioStreams[streamIdx];
    queue = stream->m_queue;
    if (queue != 0) {
        msgQueueFree(queue);
        stream->m_queue = 0;
    }
}


extern "C" void movieAudioStep(int streamIdx)
{
    RxMpegAudioStream *elem = &s_movieAudioStreams[streamIdx];
    if (movieAudioIsOpen(streamIdx) == 0) {
        return;
    }
    int len = elem->m_header[5];
    MsgQueue *queue = elem->m_queue;
    int kind = elem->m_kind;
    int handle = elem->m_handle;
    int channels = elem->m_header[4];
    for (;;) {
        int size = len * channels;
        if (msgQueueGetUsed(queue) < size) {
            break;
        }
        if (s_rxAudioFreeFuncs[kind](handle) < size) {
            break;
        }
        register char *left PS2_REG("$5") = msgQueueGetTop(queue);
        char *right = left + len;
        if (channels < 2) {
            right = 0;
        }
        register RxMpegAudioWrite writeFn PS2_REG("$2") = s_rxAudioWriteFuncs[kind];
        writeFn(handle, left, (int)right, size);
        msgQueueSkip(queue, size);
    }
    s_rxAudioPauseFuncs[kind](handle, g_moviePaused);
    s_rxAudioVolumeFuncs[kind](handle, elem->m_volLeft, elem->m_volRight);
}

extern "C" void movieBufReset()
{
    s_movieWriteBufIdx = 0;
    s_movieReadBufIdx = 0;
    s_movieFreeBufSlots = 2;
}

extern "C" void movieBufMake()
{
    s_movieWriteBufIdx = 0;
    s_movieReadBufIdx = 0;
    s_movieFreeBufSlots = 2;
#line 374
    g_movieVoBuf = (int)g_bedMemory.alloc(g_movieWidth * g_movieHeight * 8 + 0x40, __FILE__, __LINE__, 0, 2);
#line 376
    RXMPEG_CHECK(g_movieVoBuf, "voData");
#line 380
    ASSERT_S(g_movieVoBuf, "voData");
}

extern "C" void movieBufFree()
{
    heapFree((void *)g_movieVoBuf);
    g_movieVoBuf = 0;
}


extern "C" int movieBufGetWrite()
{
    return ((g_movieVoBuf + 0x3F) & ~0x3F) + (s_movieWriteBufIdx * (g_movieHeight * g_movieWidth) * 4);
}


extern "C" int movieOnVideo(void *arg0, const RxMpegPacket *pkt, MsgQueue *queue)
{
    int pktSize;
    const char *pktData;
    int enqueued;

    enqueued = 1;
    pktSize = pkt->m_size;
    pktData = pkt->m_data;
    func_0024A8C8();
    if (msgQueueGetFree(queue) < pktSize) {
        enqueued = 0;
    } else {
        msgQueuePut(queue, pktData, pktSize);
    }
    func_0024A958();
    return enqueued;
}


extern "C" int movieOnAudio(void *arg0, const RxMpegPacket *pkt, int streamIdx)
{
    RxMpegAudioStream *elem = &s_movieAudioStreams[streamIdx];
    int enqueued = 1;
    int size = pkt->m_size - 4;
    MsgQueue *queue = elem->m_queue;
    const char *data = pkt->m_data + 4;
    if (queue->m_hasHeader == 0) {
        memcpy(elem->m_header, data, 0x20);
        memcpy(elem->m_unk38, data + 0x20, 8);
        elem->m_kind = elem->m_header[2] >= 0x10;
        size = pkt->m_size - 0x2C;
        data = pkt->m_data + 0x2C;
        queue->m_hasHeader = 1;
    }
    func_0024A8C8();
    if (msgQueueGetFree(queue) < size) {
        enqueued = 0;
    } else {
        msgQueuePut(queue, data, size);
    }
    func_0024A958();
    return enqueued;
}

extern "C" int movieOnError()
{
    return 1;
}


extern "C" void movieSetIpuDma(int dmaChcr)
{
    DIntr();
    volatile int *ipuCtrl = (volatile int *)EE_REGISTER(0x1000F520);
    volatile int *ipuBp = (volatile int *)EE_REGISTER(0x1000F590);
    volatile int *d4Chcr = (volatile int *)EE_REGISTER(0x1000B400);

    *ipuBp = *ipuCtrl | 0x10000;
    *d4Chcr = dmaChcr;
    *ipuBp = *ipuCtrl & 0xFFFEFFFF;
    EIntr();
}

extern "C" int movieOnNoData()
{
    func_0024A8C8();
    if (g_movieIpuDmaEnabled == 0) {
        return 0;
    }
    int size;
    MsgQueue *queue = g_movieVideoQueue;
    msgQueueSkip(queue, g_movieDmaSentSize);
    size = msgQueueGetRun(queue) / 0x800 << 11;
#ifdef TARGET_PC
    // The port's decoder keeps what it is given: one sector at a time.
    size = size > 0x800 ? 0x800 : size;
#else
    size = size > 0x80000 ? 0x80000 : size;
#endif
    if (size > 0) {
        FlushCache(0);
        *(volatile int *)EE_REGISTER(0x1000B420) = size >> 4;
        *(volatile int *)EE_REGISTER(0x1000B410) = (int)msgQueueGetTop(queue) & 0x0FFFFFFF;
        movieSetIpuDma(0x101);
    } else if (g_movieBytesLeft < 5) {
        FlushCache(0);
        *(volatile int *)EE_REGISTER(0x1000B420) = 1;
        *(volatile int *)EE_REGISTER(0x1000B410) = (int)s_rxIpuZeroPadding & 0x0FFFFFFF;
        movieSetIpuDma(0x101);
    }
    g_movieDmaSentSize = size;
    func_0024A958();
    return 1;
}

extern "C" int movieOnStopDma()
{
    func_0024A8C8();
    g_movieIpuDmaEnabled = 0;
    sceIpuStopDMA(&s_movieIpuDmaEnv);
    func_0024A958();
    return 1;
}


extern "C" int movieOnRestartDma()
{
    func_0024A8C8();
    sceIpuRestartDMA(&s_movieIpuDmaEnv);
    g_movieIpuDmaEnabled = 1;
    func_0024A958();
    return 1;
}


extern "C" void func_0018210C(int modeFlag)
{
    D_00298FE0 = modeFlag;
}


extern "C" void movieSetVCount(int vcount)
{
    g_movieVCount = vcount;
}


extern "C" int movieGetVCount()
{
    return g_movieVCount;
}


extern "C" int movieIsDecoding()
{
    return g_movieDecoding;
}


extern "C" int movieHasDemuxed()
{
    return g_movieDemuxed;
}


extern "C" void movieSetDemuxed(int demuxed)
{
    g_movieDemuxed = demuxed;
}


extern "C" void movieDecodeThread()
{
    while (*(volatile int *)&g_movieStopThreadReq == 0) {
        if (g_moviePlaying == 1) {
            while (s_movieFreeBufSlots >= 2 && msgQueueGetUsed(g_movieVideoQueue) >= 0x801) {
                g_movieDecoding = 1;
                int pixels = g_movieHeight * g_movieWidth;
                int mbCount = (g_movieWidth / 16) * g_movieHeight;
                int bufOfs = (s_movieWriteBufIdx * pixels) * 4;
                int outBuf = ((g_movieVoBuf + 0x3F) & -0x40) + bufOfs;
                int picRet = sceMpegGetPicture(&s_movieMpeg, (void *)outBuf, mbCount / 16);
                s_rxDecodeThreadResult = picRet;
                g_movieDecodedCount++;
                if (picRet >= 0) {
                    func_0024A8C8();
                    s_movieFreeBufSlots--;
                    int rem = (s_movieWriteBufIdx + 3) % 2;
                    s_movieWriteBufIdx = rem;
                    func_0024A958();
                }
            }
            g_movieDecoding = 0;
        }
    }
}

extern "C" void movieDecodeOnce()
{
    if (*(volatile int *)&g_movieStopThreadReq == 0 && g_moviePlaying == 1) {
        while (s_movieFreeBufSlots >= 2 && msgQueueGetUsed(g_movieVideoQueue) >= 0x801) {
            g_movieDecoding = 1;
            int pixels = g_movieHeight * g_movieWidth;
            int mbCount = (g_movieWidth / 16) * g_movieHeight;
            int bufOfs = (s_movieWriteBufIdx * pixels) * 4;
            int outBuf = ((g_movieVoBuf + 0x3F) & -0x40) + bufOfs;
            int picRet = sceMpegGetPicture(&s_movieMpeg, (void *)outBuf, mbCount / 16);
            s_rxDecodeOnceResult = picRet;
            if (picRet >= 0) {
                func_0024A8C8();
                s_movieFreeBufSlots--;
                int rem = (s_movieWriteBufIdx + 3) % 2;
                s_movieWriteBufIdx = rem;
                func_0024A958();
            }
        }
        g_movieDecoding = 0;
    }
}

extern "C" int movieIdle()
{
    return 1;
}


extern "C" void movieStopThread()
{
    *(volatile int *)&g_movieStopThreadReq = 1;
    while (func_00249DE0() > 0) {
        func_0024AE60(movieIdle, 0, 0, 0);
        func_0024A508();
    }
    *(volatile int *)&g_movieStopThreadReq = 0;
}

extern "C" void movieStartThread()
{
    *(volatile int *)&g_movieStopThreadReq = 0;
    rxThAddBgFunc(movieDecodeThread, 0, 0, 0);
}

extern "C" void movieSetSize(int width, int height)
{
    g_movieWidth = width;
    g_movieHeight = height;
}


extern "C" void movieCloseFile()
{
    g_movieBytesLeft = 0;
    movieStopThread();
    if (g_movieFd >= 0) {
        rxFileClose(g_movieFd);
        g_movieBytesLeft = 0;
        g_movieFd = -1;
    }
    movieAudioClose(0);
}


extern "C" void movieReset()
{
    if (g_movieDecoderOpen != 0) {
        // set before the first call: it stays in $s0 for both stores
        int one = 1;
        movieCloseFile();
        g_movieFileRead = 0;
        g_movieAtEnd = one;
        g_movieFrameCounter = 0;
        g_movieStarted = 0;
        sceMpegReset(&s_movieMpeg);
        movieAudioReset(0);
        msgQueueReset(g_movieVideoQueue);
        movieSetIpuDma(1);
        g_movieIpuDmaEnabled = one;
        g_movieDmaSentSize = 0;
        s_movieTopFieldFirst = 0;
        s_movieFieldToggle = 0;
        s_movieNewPicReady = 0;
        g_moviePaused = 0;
        g_movieVolume = 0x80;
        movieBufReset();
    }
}

extern "C" void movieMakeDecoder()
{
    int *open = &g_movieDecoderOpen;
    if (*open != 0) {
        return;
    }
    *open = 1;
    g_movieFileRead = 0;
#line 1149
    int *strBufPtr = &g_movieStrBuf;
    *strBufPtr = g_rxMemAlloc(0x60040);
    RXMPEG_CHECK(*strBufPtr, "gBuffer");
#line 1155
    int *mpegWorkPtr = &D_00298F20;
    *mpegWorkPtr = g_rxMemAlloc(g_movieWidth * g_movieHeight * 9 / 2 + 0x2840);
    RXMPEG_CHECK(*mpegWorkPtr, "gMpegWork");
    movieBufMake();
    movieAudioMake(0);
    g_movieVideoQueue = msgQueueMake(0x80000);
    sceMpegCreate(&s_movieMpeg, (void *)((D_00298F20 + 0x3F) & ~0x3F), g_movieWidth * g_movieHeight * 9 / 2 + 0x2800);
    sceMpegSetBuffType(&s_movieMpeg, 1);
    sceMpegAddStrCallback(&s_movieMpeg, 0, 0, movieOnVideo, g_movieVideoQueue);
    sceMpegAddStrCallback(&s_movieMpeg, 2, 0, (SceMpegStrCallback)movieOnAudio, 0);
    sceMpegAddStrCallback(&s_movieMpeg, 3, 0, (SceMpegStrCallback)movieOnAudio, 0);
    sceMpegAddCallback(&s_movieMpeg, 0, movieOnError, 0);
    sceMpegAddCallback(&s_movieMpeg, 1, movieOnNoData, 0);
    sceMpegAddCallback(&s_movieMpeg, 2, movieOnStopDma, 0);
    sceMpegAddCallback(&s_movieMpeg, 3, movieOnRestartDma, 0);
    g_movieFd = -1;
}

extern "C" void movieFreeDecoder()
{
    int *openPtr = (int *)&g_movieDecoderOpen;
    if (*openPtr != 0) {
        *openPtr = 0;
        SceMpeg *p_6e9200 = &s_movieMpeg;
        sceMpegReset(p_6e9200);
        sceMpegDelete(p_6e9200);
        MsgQueue **p2c = &g_movieVideoQueue;
        msgQueueFree(*p2c);
        *p2c = 0;
        movieAudioFree(0);
        movieBufFree();
        int *mpegWorkPtr = (int *)&D_00298F20;
        g_rxMemFree(*mpegWorkPtr);
        *mpegWorkPtr = 0;
        int *strBufPtr = (int *)&g_movieStrBuf;
        g_rxMemFree(*strBufPtr);
        *strBufPtr = 0;
    }
}

extern "C" void movieInitDecoder()
{
    g_movieHasBuffered = 0;
    g_movieDecoderOpen = 0;
    g_movieVolume = 0x80;
    g_movieFileRead = 0;
    g_movieVideoQueue = 0;
    D_00298F34 = 0;
    D_00298F50 = 0;
    sceMpegInit();
    movieAudioInit(0);
}

extern "C" void func_00182920(void) {
}

extern "C" void movieReadyDecoder()
{
    movieMakeDecoder();
    movieReset();
}


extern "C" int movieStartStream(const char *theName)
{
    char path[0x80];
    g_movieFileRead = 0;
    g_movieDecodedCount = 0;
    utlStrJoin(path, sizeof(path), "movie/", theName);
    int size = fileGetSize(path);
    if (size < 0) {
        return -1;
    }
    utlStrJoin(path, sizeof(path), "movie/", theName);
    int fileDesc = rxFileOpenStr(path, (void *)((g_movieStrBuf + 0x3F) & ~0x3F), 0x60000, 0x30000);
    g_movieFd = fileDesc;
    if (fileDesc < 0) {
        return -1;
    }
    g_movieBytesLeft = size;
    g_movieStreamTotalBytes = g_movieBytesLeft;
    rxFilePauseStr(fileDesc, 0);
    g_movieAtEnd = 0;
    g_movieFrameCounter = 0;
    g_movieStarted = 0;
    g_moviePlaying = 1;
    movieStartThread();
    return g_movieFd;
}

extern "C" int movieIsFileRead()
{
    return g_movieFileRead;
}


extern "C" int movieOpenStream(const char *theName)
{
    char path[0x80];
    g_movieFileRead = 0;
    g_movieDecodedCount = 0;
    utlStrJoin(path, sizeof(path), "movie/", theName);
    int size = fileGetSize(path);
    if (size < 0) {
        return -1;
    }
    utlStrJoin(path, sizeof(path), "movie/", theName);
    int fileDesc = rxFileOpenStr(path, (void *)((g_movieStrBuf + 0x3F) & ~0x3F), 0x60000, 0x30000);
    g_movieFd = fileDesc;
    if (fileDesc < 0) {
        return -1;
    }
    g_movieBytesLeft = size;
    g_movieAtEnd = 0;
    g_movieFrameCounter = 0;
    g_movieStarted = 0;
    g_movieStreamTotalBytes = g_movieBytesLeft;
    rxFilePauseStr(fileDesc, 0);
    g_moviePlaying = 0;
    movieStartThread();
    return g_movieFd;
}

extern "C" void moviePlayStream()
{
    if (g_movieFd >= 0) {
        g_moviePlaying = 1;
        rxFilePauseStr(g_movieFd, 0);
    }
}


extern "C" void movieCloseStream()
{
    movieReset();
    movieFreeDecoder();
    g_movieHasBuffered = 0;
    g_moviePlaying = 0;
}


extern "C" int movieGetFrameNo()
{
    return s_movieMpeg.m_frameCount < 0 ? 0 : s_movieMpeg.m_frameCount;
}

extern "C" int movieHasBuffered()
{
    return g_movieHasBuffered;
}


// The next of the two picture buffers.
static inline int nextBuffer(int theNo)
{
    return (theNo + 3) % 2;
}

// Per frame: feeds the demuxer from the stream and, once two pictures are
// decoded, shows them in turn. The loops run once: there is one movie.
extern "C" void movieDemux()
{
    int count;
    int size;

    movieSetDemuxed(0);
    if (g_movieFd >= 0 && (g_movieStarted != 0 || rxFileGetStrLeft(g_movieFd) > 0x2FFFF)) {
        g_movieHasBuffered = 1;
        if (g_moviePlaying != 1) {
            rxFilePauseStr(g_movieFd, 1);
            return;
        }
        count = 0;
loop:
        size = rxFileGetStrLeft(g_movieFd) < 0x4000 ? rxFileGetStrLeft(g_movieFd) : 0x4000;
        size = size < rxFileGetStrBufferSize(g_movieFd) - rxFileGetStrPtrOffset(g_movieFd)
            ? size
            : rxFileGetStrBufferSize(g_movieFd) - rxFileGetStrPtrOffset(g_movieFd);
        size = sceMpegDemuxPss(&s_movieMpeg, rxFileGetStrPtr(g_movieFd), size);
        func_00244028(g_movieFd, size);
        if (size > 0) {
            movieSetDemuxed(1);
        }
        count++;
        g_movieBytesLeft -= size;
        if (size > 0) {
            if (count < 2) {
                goto loop;
            }
        }
        if (g_movieStarted == 0 && s_movieFreeBufSlots < 2) {
            for (count = 0; count < 1; count++) {
                movieAudioOpen(count);
            }
            g_movieStarted = 1;
        }
        if (g_moviePlaying == 1 && g_movieStarted != 0) {
            if (g_movieBytesLeft < 0x2800) {
                g_movieFileRead = g_moviePlaying;
            }
            if (s_movieTopFieldFirst == 0 && g_moviePaused == 0) {
                g_movieFrameCounter += 1;
                if (s_movieFreeBufSlots < 2) {
                    s_movieFreeBufSlots += 1;
                    s_movieReadBufIdx = nextBuffer(s_movieReadBufIdx);
                    s_movieFieldToggle = 0;
                    s_movieNewPicReady = g_moviePlaying;
                } else {
                    g_movieAtEnd |= g_movieBytesLeft < 5;
                }
            }
            s_movieTopFieldFirst ^= 1;
            s_movieFieldToggle ^= 1;
            for (count = 0; count < 1; count++) {
                movieAudioStep(count);
            }
        }
    }
}

extern "C" int movieHasStarted()
{
    return g_movieStarted;
}


extern "C" int movieTakeNewPicture()
{
    int ready;

    ready = s_movieNewPicReady;
    s_movieNewPicReady = 0;
    return ready;
}


extern "C" int movieGetFieldNo()
{
    return s_movieFieldToggle ^ g_movieFieldOrder ^ 1;
}


extern "C" int movieGetFieldOrder()
{
    return g_movieFieldOrder;
}


extern "C" void movieSetFieldOrder(int order)
{
    g_movieFieldOrder = order != 0;
}


extern "C" int movieGetWidth()
{
    return s_movieMpeg.m_width;
}


extern "C" int movieGetHeight()
{
    return s_movieMpeg.m_height;
}

extern "C" int movieGetPicture()
{
    int mod = (*(int *)&s_movieReadBufIdx + 1) % 2;
    int size = (*(int *)&g_movieHeight) * (*(int *)&g_movieWidth);
    int base = ((*(int *)&g_movieVoBuf) + 0x3F) & ~0x3F;
    return base + mod * size * 4;
}

extern "C" int func_00182FBC()
{
    return D_00298F50;
}


extern "C" void func_00182FC8(int) {
}

extern "C" int func_00182FD0()
{
    return D_00298F34;
}


extern "C" void func_00182FDC(int flagVal)
{
    D_00298F34 = flagVal != 0;
}


extern "C" void movieSetVolume(int volume)
{
    int clamped;

    if (volume < 0) {
        goto label_zero;
    }
    clamped = volume;
    if (clamped > 0x80) {
        clamped = 0x80;
    }
    goto label_store;

label_zero:
    clamped = 0;

label_store:
    g_movieVolume = clamped;
}

extern "C" int movieAudioGetHandle(int streamIdx)
{
    int streamHandle;

    streamHandle = -1;
    if (streamIdx == 0) {
        streamHandle = s_movieAudioStreams[0].m_handle;
    }
    return streamHandle;
}


extern "C" int movieAudioGetKind(int streamIdx)
{
    int streamKind;

    streamKind = -1;
    if (streamIdx == 0) {
        streamKind = s_movieAudioStreams[0].m_kind;
    }
    return streamKind;
}


extern "C" int movieAudioGetRate(int streamIdx)
{
    int streamRate;

    streamRate = 0;
    if (streamIdx == 0) {
        streamRate = s_movieAudioStreams[0].m_header[3];
    }
    return streamRate;
}


extern "C" int movieAudioGetChannels(int streamIdx)
{
    int streamChannels;

    streamChannels = 0;
    if (streamIdx == 0) {
        streamChannels = s_movieAudioStreams[0].m_header[4];
    }
    return streamChannels;
}

extern "C" void movieAudioSetVolume(int streamIdx, int volLeft, int volRight)
{
    if (streamIdx == 0) {
        RxMpegAudioStream *stream = &s_movieAudioStreams[0];
        stream->m_volLeft = volLeft;
        stream->m_volRight = volRight;
    }
}

extern "C" int movieAudioGetLeft(int streamIdx)
{
    int volLeft;

    volLeft = 0;
    if (streamIdx == 0) {
        volLeft = s_movieAudioStreams[0].m_volLeft;
    }
    return volLeft;
}


extern "C" int movieAudioGetRight(int streamIdx)
{
    int volRight;

    volRight = 0;
    if (streamIdx == 0) {
        volRight = s_movieAudioStreams[0].m_volRight;
    }
    return volRight;
}

extern "C" int movieGetVolume()
{
    return g_movieVolume;
}


extern "C" int movieGetFile()
{
    return g_movieFd;
}


extern "C" int movieSetPause(int paused)
{
    int prevPaused;

    prevPaused = g_moviePaused;
    g_moviePaused = paused;
    return prevPaused;
}


extern "C" int movieIsAtEnd()
{
    return g_movieAtEnd;
}

// The file's data, in link order.
int g_movieStrBuf = 0;
int g_movieFd = -1;
volatile int g_movieBytesLeft = 0;
int g_movieStreamTotalBytes = 0;
int g_movieVolume = 0x80;
int g_moviePaused = 0;
int g_movieAtEnd = 1;
int g_movieFrameCounter = 0;
int D_00298F20 = 0;
int g_movieIpuDmaEnabled = 1;
int g_movieDmaSentSize = 0;
MsgQueue *g_movieVideoQueue = 0;
int g_movieDecoderOpen = 0;
int D_00298F34 = 0;
int g_moviePlaying = 0;
int g_movieHasBuffered = 0;
int g_movieVoBuf = 0;
int g_movieStopThreadReq = 0;
int g_movieStarted = 0;
int g_movieFieldOrder = 0;
int D_00298F50 = 0;
int g_movieFileRead = 0;
int g_movieWidth = 0x200;
int g_movieHeight = 0x180;
int g_movieDecodedCount = 0;
int g_movieDecoding = 0;

extern "C" {
int rxSndPcmClose(int);
int rxSndAdpcmClose(int);
int rxSndPcmGetFreeSize(int);
int func_0023E240(int);
void rxSndPcmWrite(int, void *, int, int);
void func_0023EB10(int, void *, int, int);
void rxSndPcmPause(int, int);
void rxSndAdpcmPause(int, int);
void rxSndPcmSetVolume(int, int, int);
void rxSndAdpcmSetVolume(int, int, int);
}

// The audio stream's functions by kind: 0 PCM, 1 ADPCM.
RxMpegAudioOpen s_rxAudioOpenFuncs[2] = { movieAudioOpenPcm, movieAudioOpenAdpcm };
RxMpegAudioClose s_rxAudioCloseFuncs[2] = { rxSndPcmClose, rxSndAdpcmClose };
RxMpegAudioFree s_rxAudioFreeFuncs[2] = { rxSndPcmGetFreeSize, func_0023E240 };
RxMpegAudioWrite s_rxAudioWriteFuncs[2] = { rxSndPcmWrite, func_0023EB10 };
RxMpegAudioPause s_rxAudioPauseFuncs[2] = { rxSndPcmPause, rxSndAdpcmPause };
RxMpegAudioVolume s_rxAudioVolumeFuncs[2] = { rxSndPcmSetVolume, rxSndAdpcmSetVolume };

// Four MPEG sequence end codes (00 00 01 B7), sent to the IPU after the movie.
int s_rxIpuZeroPadding[4] ALIGNED(64) = { (int)0xB7010000, (int)0xB7010000, (int)0xB7010000, (int)0xB7010000 };
int g_movieVCount = 0;
int g_movieDemuxed = 0;
int s_rxDecodeThreadResult = 0;
int s_rxDecodeOnceResult = 0;
int D_00298FE0 = 0;
