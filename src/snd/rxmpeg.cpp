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

extern "C" int movieAudioIsOpen(int arg0);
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
extern "C" void movieAudioInit(int arg0);
extern "C" void movieAudioReset(int arg0);
extern "C" void movieAudioClose(int arg0);
extern "C" void movieAudioFree(int arg0);
extern "C" void movieAudioStep(int arg0);
extern "C" void movieBufFree();
extern "C" void func_0018210C(int arg0);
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
extern "C" void movieSetFieldOrder(int arg0);
extern "C" void func_00182FC8(int);
extern "C" void func_00182FDC(int arg0);
extern "C" void movieSetVolume(int arg0);
extern "C" int movieSetPause(int arg0);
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

static inline int rxBad(const int &n) { return n >= 0x41; }

extern "C" int sndOpenBank(SndMan *arg0, int n, void *arg2, int arg3)
{
    if (rxBad(n)) {
        return -1;
    }
    if (arg0->m_vabHandles[n] >= 0) {
        sndCloseBank(arg0, n);
    }
    int h = rxSndXVabOpen(-1, arg2, 0, 0);
    arg0->m_vabHandles[n] = h;
    if (h < 0) {
        return -1;
    }
    if (arg3 == 0) {
        rxSndXVabOpenSync(h, 1);
    }
    return h;
}

extern "C" int sndOpenBankSync(SndMan *arg0, int n)
{
    if (rxBad(n)) {
        return -1;
    }
    if (arg0->m_vabHandles[n] < 0) {
        return -1;
    }
    if (arg0->m_bankBufs[n] == 0) {
        return -1;
    }
    if (rxSndXVabOpenSync(arg0->m_vabHandles[n], 0) == 1) {
        return 0;
    }
    g_rxMemFree(arg0->m_bankBufs[n]);
    arg0->m_bankBufs[n] = 0;
    return 1;
}

extern "C" int sndCloseBank(SndMan *arg0, int n)
{
    if (rxBad(n)) {
        return -1;
    }
    if (arg0->m_vabHandles[n] < 0) {
        return -1;
    }
    rxSndXVabClose(arg0->m_vabHandles[n], 1);
    arg0->m_vabHandles[n] = -1;
    return 0;
}

extern "C" void sndSeSlotInit(SndMan *arg0, SndSlot *arg1)
{
    arg1->m_kind = 8;
    arg1->m_mpeg.m_bankNo = 0x41;
    arg1->m_loop = 0;
    arg1->m_state = 0;
    arg1->m_voiceHandle = -1;
    arg1->m_mpeg.m_progNo = -1;
    arg1->m_mpeg.m_leftVolume = 0x80;
    arg1->m_mpeg.m_reverb = 0;
    arg1->m_mpeg.m_toneNo = -1;
    arg1->m_mpeg.m_rightVolume = 0x80;
    arg1->m_mpeg.m_pitch = 1.0f;
}

extern "C" int sndSePlay(SndMan *arg0, int arg1, int arg2, int arg3)
{
    if (arg0->m_vabHandles[arg1] < 0) {
        return -1;
    }

    int s1 = sndFindFreeNo(arg0, 1);
    if (s1 < 0) {
        return -1;
    }

    SndSlot *s0 = sndFindEmptySlot(arg0);
    if (s0 == 0) {
        return -1;
    }

    sndSeSlotInit(arg0, s0);
    s0->m_mpeg.m_bankNo = arg1;
    s0->m_mpeg.m_progNo = arg2;
    s0->m_mpeg.m_toneNo = arg3;
    sndUseNo(arg0, s1);
    s0->m_id = s1;
    return s1;
}

extern "C" int sndSeGetState(SndMan *arg0, int arg1)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p != 0 && p->m_kind == 8) {
        return p->m_state;
    }
    return -1;
}

extern "C" int sndSeSet(SndMan *arg0, int arg1, int arg2, int arg3, float fparg0, int arg4)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 8) {
        return -1;
    }
    if (arg2 != -0x400) {
        p->m_mpeg.m_leftVolume = arg2;
    }
    if (arg3 != -0x400) {
        p->m_mpeg.m_rightVolume = arg3;
    }
    if (fparg0 != -1024.0f) {
        p->m_mpeg.m_pitch = fparg0;
    }
    if (arg4 != -0x400) {
        p->m_mpeg.m_reverb = arg4;
    }
    int v = p->m_state;
    if (v != 0) {
        if (v == 2) {
            p->m_state = 3;
        }
    }
    return 0;
}

extern "C" int sndSeSetReverb(SndMan *arg0, int arg1, int arg2)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 8) {
        return -1;
    }
    if (arg2 != -0x400) {
        p->m_mpeg.m_reverb = arg2;
    }
    int v = p->m_state;
    if (v != 0) {
        if (v == 2) {
            p->m_state = 3;
        }
    }
    return 0;
}

extern "C" int sndSePause(SndMan *arg0, int arg1)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 8) {
        return -1;
    }
    if (p->m_state == 2) {
        p->m_state = 4;
    }
    return 0;
}

extern "C" int sndSeResume(SndMan *arg0, int arg1)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 8) {
        return -1;
    }
    if (p->m_state == 5) {
        p->m_state = 6;
    }
    return 0;
}

extern "C" int sndSeStop(SndMan *arg0, int arg1)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p != 0) {
        if (p->m_kind == 8) {
            p->m_state = 7;
            return 0;
        }
    }
    return -1;
}

extern "C" int sndSeSetLoop(SndMan *arg0, int arg1, int arg2)
{
    SndSlot *p = sndFindSlot(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_kind != 8) {
        return -1;
    }
    if (arg2 == 0) {
        p->m_loop = 0;
    } else {
        p->m_loop = 1;
    }
    return 0;
}

extern "C" int sndSeStep(SndMan *arg0, SndSlot *arg1)
{
    int ret = 0;
    if (arg1->m_voiceHandle < 0) {
        if (arg1->m_state == 0) {
            arg1->m_voiceHandle = rxSndSePlay(arg0->m_vabHandles[arg1->m_mpeg.m_bankNo], arg1->m_mpeg.m_progNo, arg1->m_mpeg.m_toneNo, arg1->m_mpeg.m_leftVolume, arg1->m_mpeg.m_rightVolume, 1);
            rxSndSeSetPitch(arg1->m_voiceHandle, arg1->m_mpeg.m_pitch);
            rxSndSeSetReverb(arg1->m_voiceHandle, arg1->m_mpeg.m_reverb);
            arg1->m_state = 2;
        }
        if (arg1->m_voiceHandle < 0) {
            goto end;
        }
    }

    switch (arg1->m_state) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 8:
    case 9:
        break;
    case 3:
        rxSndSeSetVolume(arg1->m_voiceHandle, arg1->m_mpeg.m_leftVolume, arg1->m_mpeg.m_rightVolume);
        rxSndSeSetPitch(arg1->m_voiceHandle, arg1->m_mpeg.m_pitch);
        rxSndSeSetReverb(arg1->m_voiceHandle, arg1->m_mpeg.m_reverb);
        arg1->m_state = 2;
        break;
    case 4:
        arg1->m_state = 5;
        if (rxSndSeGetStatus(arg1->m_voiceHandle) != 8) {
            rxSndSePause(arg1->m_voiceHandle, 1, 0);
        }
        break;
    case 6:
        arg1->m_state = 2;
        if (rxSndSeGetStatus(arg1->m_voiceHandle) == 8) {
            rxSndSePause(arg1->m_voiceHandle, 0, 0);
        }
        break;
    case 7:
        if (arg1->m_voiceHandle >= 0) {
            rxSndSeStop(arg1->m_voiceHandle, 1);
        }
        arg1->m_voiceHandle = -1;
        ret = -1;
        break;
    }

    if (arg1->m_voiceHandle >= 0) {
        if (rxSndSeGetStatus(arg1->m_voiceHandle) & 4) {
            rxSndSeStop(arg1->m_voiceHandle, 1);
            arg1->m_voiceHandle = -1;
            switch (arg1->m_loop) {
            case 1:
                arg1->m_state = 0;
                break;
            case 0:
                ret = -1;
                break;
            }
        }
    }

end:
    return ret;
}

// Returns the 0x180: $v0 holds it at the end, and only a pseudo tied to
// the return register is allocated ahead of the 0x80 used three times.
extern "C" int movieCtor(RxMpegPlayer *arg0)
{
    int r = 0x180;
    arg0->m_height = r;
    arg0->m_unk28 = 0xE00;
    arg0->m_width = 0x200;
    arg0->m_open = 0;
    arg0->m_playing = 0;
    arg0->m_volume = 0x80;
    arg0->m_unk18 = 0x80;
    arg0->m_unk1C = 0x80;
    return r;
}

extern "C" void movieDtor(void *self, int theFlags)
{
    if (theFlags & 1) {
        return operator delete(self);
    }
}

extern "C" void movieInit(RxMpegPlayer *arg0)
{
    arg0->m_open = 1;
    arg0->m_unk28 = 0xE00;
    arg0->m_playing = 0;
    arg0->m_paused = 0;
    arg0->m_unk08 = 0;
    movieInitDecoder();
    func_00182FDC(0);
    func_00182FC8(0);
    movieSetFieldOrder(0);
    arg0->m_unk24 = 0;
    arg0->m_isEnding = 0;
}

extern "C" void movieEnd(RxMpegPlayer *arg0)
{
    if (arg0->m_open == 1) {
        arg0->m_open = 0;
        arg0->m_unk28 = 0xE00;
    }
}


extern "C" void func_001811D0(RxMpegPlayer *arg0, int arg1)
{
    arg0->m_unk28 = 0xE00;
    func_0018210C(arg1);
}


extern "C" void movieAddFrames(RxMpegPlayer *arg0, int arg1)
{
    arg0->m_frameNum = (int) (arg0->m_frameNum + arg1);
}


extern "C" void movieSetField(RxMpegPlayer *arg0, int arg1)
{
    arg0->m_field = arg1;
}


extern "C" void movieUpdate(RxMpegPlayer *arg0)
{
    if (arg0->m_open == 1) {
        if (arg0->m_paused != 0) {
            if (arg0->m_stepFrame < 0) {
                movieSetPause(1);
            } else if (movieGetFrameNo() == arg0->m_stepFrame) {
                movieSetPause(0);
            } else {
                movieSetPause(1);
                arg0->m_stepFrame = -1;
            }
        }
        movieSetVolume(arg0->m_volume);
        movieDemux();
    }
}


extern "C" void movieDraw(RxMpegPlayer *self, I3dRenderStage *theStage)
{
    int w = self->m_width;
    int h = movieGetHeight();
    if (h == 0) {
        return;
    }
    int y = (h < 0x1C0) << 9;
    int base;
    if (w < 0x201) {
        base = self->m_field ? 0 : 0xE00;
    } else {
        base = self->m_field ? 0 : 0x12C0;
    }
    int image = movieGetPicture();
    movieIsOver(self);
    self->m_picture = image;
    unsigned long long *pkt = func_00223378(theStage);
    int n = w / 16;
    int rows = h / 16;
    int qwc = rows << 6;
    pkt = func_0021B550(pkt, 0x50, ((long64)(base + y) << 32) | ((long64)(w / 64) << 48));
    pkt = func_0021B550(pkt, 0x52, ((long64)h << 32) | 0x10);
    for (int i = 0; i < n; i++) {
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


extern "C" int moviePlay(RxMpegPlayer *arg0, const char *arg1, int arg2, int arg3)
{
    arg0->m_width = arg2;
    arg0->m_height = arg3;
    return movieStartFile(arg0, arg1);
}

extern "C" int movieStartFile(RxMpegPlayer *arg0, const char *arg1)
{
    int ret = -1;
    int s3 = arg0->m_open;
    if (s3 != 1) {
        return -1;
    }
    arg0->m_picture = 0;
    if (movieIsAtEnd() != 0) {
        movieReadyDecoder();
        ret = movieStartStream(arg1);
        if (ret >= 0) {
            arg0->m_playing = s3;
        }
    }
    return ret;
}

extern "C" int movieOpen(RxMpegPlayer *arg0, const char *arg1, int arg2, int arg3)
{
    arg0->m_width = arg2;
    arg0->m_height = arg3;
    return movieOpenFile(arg0, (int)arg1);
}

extern "C" int movieOpenFile(RxMpegPlayer *arg0, int arg1)
{
    int ret = -1;
    if (arg0->m_open != 1) {
        return -1;
    }

    GamMan *obj = &g_gamMan;
    int *pC4 = &arg0->m_savedSetting;
    gamQuery(obj, 0x10, pC4);
    int val = *pC4;
    gamApplySetting(obj, 0, (5 - val) / 2 + val);
    arg0->m_picture = 0;

    do {
        if (movieIsAtEnd() != 0) {
            movieReadyDecoder();
            ret = movieOpenStream((const char *)arg1);
            if (ret < 0) {
                continue;
            }
            arg0->m_playing = 1;
        }
    } while (ret < 0);

    return ret;
}

extern "C" int movieStart(RxMpegPlayer *arg0)
{
    if (arg0->m_playing == 1) {
        if (g_magGameBits->m_flags & 0x08000000) {
            requestFadeIn(&MagSystem::m_current_system->m_scene, 0x1E, 7, 0);
        }
        moviePlayStream();
        return 0;
    }
    return -1;
}

extern "C" int movieClose(RxMpegPlayer *arg0)
{
    if (movieIsOver(arg0) < 0) {
        return -1;
    }

    arg0->m_playing = 0;
    arg0->m_open = 0;
    movieCloseStream();
    gamApplySetting(&g_gamMan, 0, arg0->m_savedSetting);
    arg0->m_width = 0x200;
    arg0->m_height = 0x180;
    return 0;
}

extern "C" int movieTogglePause(RxMpegPlayer *arg0)
{
    int temp_v0;

    temp_v0 = arg0->m_paused == 0;
    arg0->m_paused = temp_v0;
    if (temp_v0 != 0) {
        arg0->m_stepFrame = -1;
    }
    return arg0->m_paused;
}


extern "C" int func_00181734()
{
    return 0;
}


extern "C" int movieIsOver(RxMpegPlayer *arg0)
{
    if (arg0->m_open != 1) {
        return -1;
    }
    return movieIsAtEnd();
}

extern "C" int movieIsReady(RxMpegPlayer *)
{
    return movieHasBuffered();
}


extern "C" int movieIsEnding(RxMpegPlayer *arg0)
{
    if ((movieIsFileRead() != 0) && (arg0->m_isEnding == 0)) {
        // the 4 and the 1 are set a block before their use (locals, or
        // arguments of inline helpers): each lands in a branch delay slot
        int four = 4;
        if (g_magGameBits->m_flags & 0x08000000) {
            MagSystem *p = &g_magSystem;
            int r = getFadeState(&p->m_scene);
            int one = 1;
            if (r != four && r != 6) {
                arg0->m_isEnding = one;
                requestFadeOut(&MagSystem::m_current_system->m_scene, 0x1E, 7, 0);
            }
        }
    }
    return movieIsFileRead();
}

extern "C" int movieAudioOpenPcm(int arg0, int arg1, void *arg2, int arg3, int, int)
{
    return rxSndPcmOpen(arg0, arg2, arg3);
}

extern "C" int movieAudioOpenAdpcm(int arg0, int arg1, void *arg2, int arg3, int arg4, int arg5)
{
    return rxSndAdpcmOpen(arg0, arg1, arg2, arg3, arg4, arg5);
}


extern "C" void movieAudioInit(int arg0)
{
    RxMpegAudioStream *temp_v0 = &s_movieAudioStreams[arg0];
    temp_v0->m_unk00 = arg0;
    temp_v0->m_handle = -1;
    temp_v0->m_volLeft = 0x80;
    temp_v0->m_kind = -1;
    temp_v0->m_volRight = 0x80;
    temp_v0->m_queue = 0;
    memset(temp_v0->m_header, 0, 0x20);
}

extern "C" void movieAudioReset(int arg0)
{
    RxMpegAudioStream *temp_s0 = &s_movieAudioStreams[arg0];
    msgQueueReset(temp_s0->m_queue);
    temp_s0->m_unk00 = arg0;
    temp_s0->m_handle = -1;
    temp_s0->m_kind = -1;
    temp_s0->m_volLeft = 0x80;
    temp_s0->m_volRight = 0x80;
    memset(temp_s0->m_header, 0, 0x20);
}

extern "C" void movieAudioOpen(int arg0)
{
    RxMpegAudioStream *elem = &s_movieAudioStreams[arg0];
    if (elem->m_handle < 0) {
        int idx = elem->m_kind;
        if (idx != -1) {
            elem->m_handle = s_rxAudioOpenFuncs[idx](elem->m_header[4] >= 2, elem->m_header[3], 0, 8, 0, 8);
        }
    }
}

extern "C" void movieAudioClose(int arg0)
{
    RxMpegAudioStream *elem = &s_movieAudioStreams[arg0];
    int val = elem->m_handle;
    if (val >= 0) {
        s_rxAudioCloseFuncs[elem->m_kind](val);
        elem->m_handle = -1;
    }
}

extern "C" int movieAudioIsOpen(int arg0)
{
    int var_v1;
    RxMpegAudioStream *temp_a0;

    temp_a0 = &s_movieAudioStreams[arg0];
    var_v1 = 0;
    if (temp_a0->m_handle >= 0) {
        var_v1 = ~temp_a0->m_kind != 0;
    }
    return var_v1;
}


extern "C" void movieAudioMake(int arg0)
{
    RxMpegAudioStream *elem = &s_movieAudioStreams[arg0];
    elem->m_queue = msgQueueMake(0x20000);
    movieAudioReset(arg0);
}

extern "C" void movieAudioFree(int arg0)
{
    MsgQueue *temp_v0;
    RxMpegAudioStream *temp_s0;

    temp_s0 = &s_movieAudioStreams[arg0];
    temp_v0 = temp_s0->m_queue;
    if (temp_v0 != 0) {
        msgQueueFree(temp_v0);
        temp_s0->m_queue = 0;
    }
}


extern "C" void movieAudioStep(int arg0)
{
    RxMpegAudioStream *elem = &s_movieAudioStreams[arg0];
    if (movieAudioIsOpen(arg0) == 0) {
        return;
    }
    int len = elem->m_header[5];
    MsgQueue *q = elem->m_queue;
    int kind = elem->m_kind;
    int h = elem->m_handle;
    int ch = elem->m_header[4];
    for (;;) {
        int size = len * ch;
        if (msgQueueGetUsed(q) < size) {
            break;
        }
        if (s_rxAudioFreeFuncs[kind](h) < size) {
            break;
        }
        register char *left PS2_REG("$5") = msgQueueGetTop(q);
        char *right = left + len;
        if (ch < 2) {
            right = 0;
        }
        register RxMpegAudioWrite w PS2_REG("$2") = s_rxAudioWriteFuncs[kind];
        w(h, left, (int)right, size);
        msgQueueSkip(q, size);
    }
    s_rxAudioPauseFuncs[kind](h, g_moviePaused);
    s_rxAudioVolumeFuncs[kind](h, elem->m_volLeft, elem->m_volRight);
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


extern "C" int movieOnVideo(void *arg0, const RxMpegPacket *arg1, MsgQueue *arg2)
{
    int temp_s1;
    const char *temp_s2;
    int var_s3;

    var_s3 = 1;
    temp_s1 = arg1->m_size;
    temp_s2 = arg1->m_data;
    func_0024A8C8();
    if (msgQueueGetFree(arg2) < temp_s1) {
        var_s3 = 0;
    } else {
        msgQueuePut(arg2, temp_s2, temp_s1);
    }
    func_0024A958();
    return var_s3;
}


extern "C" int movieOnAudio(void *arg0, const RxMpegPacket *arg1, int arg2)
{
    RxMpegAudioStream *elem = &s_movieAudioStreams[arg2];
    int ret = 1;
    int size = arg1->m_size - 4;
    MsgQueue *q = elem->m_queue;
    const char *data = arg1->m_data + 4;
    if (q->m_hasHeader == 0) {
        memcpy(elem->m_header, data, 0x20);
        memcpy(elem->m_unk38, data + 0x20, 8);
        elem->m_kind = elem->m_header[2] >= 0x10;
        size = arg1->m_size - 0x2C;
        data = arg1->m_data + 0x2C;
        q->m_hasHeader = 1;
    }
    func_0024A8C8();
    if (msgQueueGetFree(q) < size) {
        ret = 0;
    } else {
        msgQueuePut(q, data, size);
    }
    func_0024A958();
    return ret;
}

extern "C" int movieOnError()
{
    return 1;
}


extern "C" void movieSetIpuDma(int arg0)
{
    DIntr();
    volatile int *f520 = (volatile int *)EE_REGISTER(0x1000F520);
    volatile int *f590 = (volatile int *)EE_REGISTER(0x1000F590);
    volatile int *b400 = (volatile int *)EE_REGISTER(0x1000B400);

    *f590 = *f520 | 0x10000;
    *b400 = arg0;
    *f590 = *f520 & 0xFFFEFFFF;
    EIntr();
}

extern "C" int movieOnNoData()
{
    func_0024A8C8();
    if (g_movieIpuDmaEnabled == 0) {
        return 0;
    }
    int size;
    MsgQueue *q = g_movieVideoQueue;
    msgQueueSkip(q, g_movieDmaSentSize);
    size = msgQueueGetRun(q) / 0x800 << 11;
#ifdef TARGET_PC
    // The port's decoder keeps what it is given: one sector at a time.
    size = size > 0x800 ? 0x800 : size;
#else
    size = size > 0x80000 ? 0x80000 : size;
#endif
    if (size > 0) {
        FlushCache(0);
        *(volatile int *)EE_REGISTER(0x1000B420) = size >> 4;
        *(volatile int *)EE_REGISTER(0x1000B410) = (int)msgQueueGetTop(q) & 0x0FFFFFFF;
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


extern "C" void func_0018210C(int arg0)
{
    D_00298FE0 = arg0;
}


extern "C" void movieSetVCount(int arg0)
{
    g_movieVCount = arg0;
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


extern "C" void movieSetDemuxed(int arg0)
{
    g_movieDemuxed = arg0;
}


extern "C" void movieDecodeThread()
{
    while (*(volatile int *)&g_movieStopThreadReq == 0) {
        if (g_moviePlaying == 1) {
            while (s_movieFreeBufSlots >= 2 && msgQueueGetUsed(g_movieVideoQueue) >= 0x801) {
                g_movieDecoding = 1;
                int a5 = g_movieHeight * g_movieWidth;
                int a2 = (g_movieWidth / 16) * g_movieHeight;
                int a3 = (s_movieWriteBufIdx * a5) * 4;
                int a1 = ((g_movieVoBuf + 0x3F) & -0x40) + a3;
                int ret = sceMpegGetPicture(&s_movieMpeg, (void *)a1, a2 / 16);
                s_rxDecodeThreadResult = ret;
                g_movieDecodedCount++;
                if (ret >= 0) {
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
            int a5 = g_movieHeight * g_movieWidth;
            int a2 = (g_movieWidth / 16) * g_movieHeight;
            int a3 = (s_movieWriteBufIdx * a5) * 4;
            int a1 = ((g_movieVoBuf + 0x3F) & -0x40) + a3;
            int ret = sceMpegGetPicture(&s_movieMpeg, (void *)a1, a2 / 16);
            s_rxDecodeOnceResult = ret;
            if (ret >= 0) {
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

extern "C" void movieSetSize(int arg0, int arg1)
{
    g_movieWidth = arg0;
    g_movieHeight = arg1;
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
    int *p00 = &g_movieStrBuf;
    *p00 = g_rxMemAlloc(0x60040);
    RXMPEG_CHECK(*p00, "gBuffer");
#line 1155
    int *p20 = &D_00298F20;
    *p20 = g_rxMemAlloc(g_movieWidth * g_movieHeight * 9 / 2 + 0x2840);
    RXMPEG_CHECK(*p20, "gMpegWork");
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
    int *p30 = (int *)&g_movieDecoderOpen;
    if (*p30 != 0) {
        *p30 = 0;
        SceMpeg *p_6e9200 = &s_movieMpeg;
        sceMpegReset(p_6e9200);
        sceMpegDelete(p_6e9200);
        MsgQueue **p2c = &g_movieVideoQueue;
        msgQueueFree(*p2c);
        *p2c = 0;
        movieAudioFree(0);
        movieBufFree();
        int *p20 = (int *)&D_00298F20;
        g_rxMemFree(*p20);
        *p20 = 0;
        int *p00 = (int *)&g_movieStrBuf;
        g_rxMemFree(*p00);
        *p00 = 0;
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
    int fd = rxFileOpenStr(path, (void *)((g_movieStrBuf + 0x3F) & ~0x3F), 0x60000, 0x30000);
    g_movieFd = fd;
    if (fd < 0) {
        return -1;
    }
    g_movieBytesLeft = size;
    g_movieStreamTotalBytes = g_movieBytesLeft;
    rxFilePauseStr(fd, 0);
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
    int fd = rxFileOpenStr(path, (void *)((g_movieStrBuf + 0x3F) & ~0x3F), 0x60000, 0x30000);
    g_movieFd = fd;
    if (fd < 0) {
        return -1;
    }
    g_movieBytesLeft = size;
    g_movieAtEnd = 0;
    g_movieFrameCounter = 0;
    g_movieStarted = 0;
    g_movieStreamTotalBytes = g_movieBytesLeft;
    rxFilePauseStr(fd, 0);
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
    int temp_v0;

    temp_v0 = s_movieNewPicReady;
    s_movieNewPicReady = 0;
    return temp_v0;
}


extern "C" int movieGetFieldNo()
{
    return s_movieFieldToggle ^ g_movieFieldOrder ^ 1;
}


extern "C" int movieGetFieldOrder()
{
    return g_movieFieldOrder;
}


extern "C" void movieSetFieldOrder(int arg0)
{
    g_movieFieldOrder = arg0 != 0;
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


extern "C" void func_00182FDC(int arg0)
{
    D_00298F34 = arg0 != 0;
}


extern "C" void movieSetVolume(int arg0)
{
    int var_v1;

    if (arg0 < 0) {
        goto label_zero;
    }
    var_v1 = arg0;
    if (var_v1 > 0x80) {
        var_v1 = 0x80;
    }
    goto label_store;

label_zero:
    var_v1 = 0;

label_store:
    g_movieVolume = var_v1;
}

extern "C" int movieAudioGetHandle(int arg0)
{
    int var_v0;

    var_v0 = -1;
    if (arg0 == 0) {
        var_v0 = s_movieAudioStreams[0].m_handle;
    }
    return var_v0;
}


extern "C" int movieAudioGetKind(int arg0)
{
    int var_v0;

    var_v0 = -1;
    if (arg0 == 0) {
        var_v0 = s_movieAudioStreams[0].m_kind;
    }
    return var_v0;
}


extern "C" int movieAudioGetRate(int arg0)
{
    int var_v0;

    var_v0 = 0;
    if (arg0 == 0) {
        var_v0 = s_movieAudioStreams[0].m_header[3];
    }
    return var_v0;
}


extern "C" int movieAudioGetChannels(int arg0)
{
    int var_v0;

    var_v0 = 0;
    if (arg0 == 0) {
        var_v0 = s_movieAudioStreams[0].m_header[4];
    }
    return var_v0;
}

extern "C" void movieAudioSetVolume(int arg0, int arg1, int arg2)
{
    if (arg0 == 0) {
        RxMpegAudioStream *p = &s_movieAudioStreams[0];
        p->m_volLeft = arg1;
        p->m_volRight = arg2;
    }
}

extern "C" int movieAudioGetLeft(int arg0)
{
    int var_v0;

    var_v0 = 0;
    if (arg0 == 0) {
        var_v0 = s_movieAudioStreams[0].m_volLeft;
    }
    return var_v0;
}


extern "C" int movieAudioGetRight(int arg0)
{
    int var_v0;

    var_v0 = 0;
    if (arg0 == 0) {
        var_v0 = s_movieAudioStreams[0].m_volRight;
    }
    return var_v0;
}

extern "C" int movieGetVolume()
{
    return g_movieVolume;
}


extern "C" int movieGetFile()
{
    return g_movieFd;
}


extern "C" int movieSetPause(int arg0)
{
    int temp_v0;

    temp_v0 = g_moviePaused;
    g_moviePaused = arg0;
    return temp_v0;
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
