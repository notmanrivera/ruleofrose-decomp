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
    int m_unk08;
    int m_unk0C[15];
};
STATIC_ASSERT(sizeof(SceMpeg) == 0x48, SceMpeg_size);
// libipu's saved DMA state (sceIpuStopDMA/sceIpuRestartDMA).
struct IpuDmaEnv {
    unsigned int m_unk00[9];
};

#include "mw/i3dbuild.h"

extern "C" int func_001819F4(int arg0);
extern "C" int func_001831A8(MsgQueue *);
extern "C" char *func_001832A4(MsgQueue *);
extern "C" void func_001832B8(MsgQueue *, int);
extern "C" void func_002155F4(const char *theFile, int theLine, const char *theExpr);
extern "C" int func_001BE768(const char *theName);
extern "C" int func_00182F58();
extern "C" int func_00182F64();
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
#define RXMPEG_CHECK(e, str) ((e) ? (void)0 : func_002155F4(__FILE__, __LINE__, str))
extern "C" int DIntr();
extern "C" int EIntr();
extern "C" MsgQueue *func_001830FC(int);
extern "C" void func_0018316C(MsgQueue *);
extern "C" void func_00183194(MsgQueue *);
extern "C" int func_001831C4(MsgQueue *);
extern "C" int func_001831CC(MsgQueue *);
extern "C" void func_001831F8(MsgQueue *, const char *, int);
extern "C" int func_001C9C1C(GamMan *, unsigned int, int);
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

extern "C" int func_001814CC(RxMpegPlayer *, const char *);
extern "C" int func_0018156C(RxMpegPlayer *, int);
extern "C" int func_0018173C(RxMpegPlayer *);
extern "C" void func_0018185C(int arg0);
extern "C" void func_001818B4(int arg0);
extern "C" void func_00181998(int arg0);
extern "C" void func_00181A70(int arg0);
extern "C" void func_00181AB4(int arg0);
extern "C" void func_00181CE4();
extern "C" void func_0018210C(int arg0);
extern "C" void func_00182154();
extern "C" void func_00182414();
extern "C" void func_0018252C();
extern "C" void func_001825E4();
extern "C" void func_00182818();
extern "C" void func_001828C4();
extern "C" void func_00182928();
extern "C" int func_0018294C(const char *);
extern "C" int func_00182A60();
extern "C" int func_00182A6C(const char *);
extern "C" void func_00182B7C();
extern "C" void func_00182BB4();
extern "C" int func_00182BE8();
extern "C" int func_00182BFC();
extern "C" void func_00182C08();
extern "C" void func_00182F3C(int arg0);
extern "C" void func_00182FC8(int);
extern "C" void func_00182FDC(int arg0);
extern "C" void func_00182FEC(int arg0);
extern "C" int func_001830DC(int arg0);
extern "C" int func_001830F0();

typedef void (*DestructorFn)(int);
typedef int (*RxMpegAudioFree)(int);
extern RxMpegAudioFree D_00298F78[];            // room left in the stream, by kind
typedef void (*RxMpegAudioWrite)(int, void *, int, int);
extern RxMpegAudioWrite D_00298F80[];
typedef void (*RxMpegAudioPause)(int, int);
extern RxMpegAudioPause D_00298F88[];
typedef void (*RxMpegAudioVolume)(int, int, int);
extern RxMpegAudioVolume D_00298F90[];
typedef int (*RxMpegAudioOpen)(int, int, void *, int, int, int);
extern RxMpegAudioOpen D_00298F68[];
typedef int (*RxMpegAudioClose)(int);
extern RxMpegAudioClose D_00298F70[];

extern int D_00298F00;
extern int D_00298F04;
extern volatile int D_00298F08;                 // bytes of the movie left; the read thread counts it down
extern int D_00298F0C;
extern int D_00298F10;
extern int D_00298F14;
extern int D_00298F18;
extern int D_00298F1C;
extern int D_00298F20;
extern int D_00298F24;
extern int D_00298F28;
extern MsgQueue *D_00298F2C;
extern int D_00298F30;
extern int D_00298F34;
extern int D_00298F38;
extern int D_00298F3C;
extern int D_00298F40;
extern int D_00298F44;
extern int D_00298F48;
extern int D_00298F4C;
extern int D_00298F50;
extern int D_00298F54;
extern int D_00298F58;
extern int D_00298F5C;
extern int D_00298F60;
extern int D_00298F64;
extern int D_00298FC0[4];
extern int D_00298FD0;
extern int D_00298FD4;
extern int D_00298FD8;
extern int D_00298FDC;
extern int D_00298FE0;
extern DestructorFn D_002DBE98;                 // free (rx/ memory hooks)
extern int (*D_002DBE8C)(int);                 // malloc
extern BedMemory D_006E9800;       // the game heap (unk/001056E8.cpp)
static int D_006E9180[32];                    // no code refers to it
static SceMpeg D_006E9200;
static IpuDmaEnv D_006E9248;
static int D_006E926C;
static int D_006E9270;
static int D_006E9274;
static int D_006E9278;
static int D_006E927C;
static int D_006E9280;
static RxMpegAudioStream D_006E9288[1];
static int D_006E92C8[2];                      // no code refers to it; the next file starts at 0x6E92D0

static inline int rxBad(const int &n) { return n >= 0x41; }

extern "C" int func_001809D8(SndMan *arg0, int n, void *arg2, int arg3)
{
    if (rxBad(n)) {
        return -1;
    }
    if (arg0->m_vabHandles[n] >= 0) {
        func_00180B30(arg0, n);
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

extern "C" int func_00180A90(SndMan *arg0, int n)
{
    if (rxBad(n)) {
        return -1;
    }
    if (arg0->m_vabHandles[n] < 0) {
        return -1;
    }
    if (arg0->m_unk130[n] == 0) {
        return -1;
    }
    if (rxSndXVabOpenSync(arg0->m_vabHandles[n], 0) == 1) {
        return 0;
    }
    D_002DBE98(arg0->m_unk130[n]);
    arg0->m_unk130[n] = 0;
    return 1;
}

extern "C" int func_00180B30(SndMan *arg0, int n)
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

extern "C" void func_00180B9C(SndMan *arg0, SndSlot *arg1)
{
    arg1->m_unk00 = 8;
    arg1->m_mpeg.m_unk18 = 0x41;
    arg1->m_unk0C = 0;
    arg1->m_unk10 = 0;
    arg1->m_unk14 = -1;
    arg1->m_mpeg.m_unk1C = -1;
    arg1->m_mpeg.m_leftVolume = 0x80;
    arg1->m_mpeg.m_reverb = 0;
    arg1->m_mpeg.m_unk20 = -1;
    arg1->m_mpeg.m_rightVolume = 0x80;
    arg1->m_mpeg.m_pitch = 1.0f;
}

extern "C" int func_00180BE4(SndMan *arg0, int arg1, int arg2, int arg3)
{
    if (arg0->m_vabHandles[arg1] < 0) {
        return -1;
    }

    int s1 = func_0017F9AC(arg0, 1);
    if (s1 < 0) {
        return -1;
    }

    SndSlot *s0 = func_0017FB5C(arg0);
    if (s0 == 0) {
        return -1;
    }

    func_00180B9C(arg0, s0);
    s0->m_mpeg.m_unk18 = arg1;
    s0->m_mpeg.m_unk1C = arg2;
    s0->m_mpeg.m_unk20 = arg3;
    func_0017FA90(arg0, s1);
    s0->m_unk04 = s1;
    return s1;
}

extern "C" int func_00180CA8(SndMan *arg0, int arg1)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p != 0 && p->m_unk00 == 8) {
        return p->m_unk10;
    }
    return -1;
}

extern "C" int func_00180CE0(SndMan *arg0, int arg1, int arg2, int arg3, float fparg0, int arg4)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 8) {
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
    int v = p->m_unk10;
    if (v != 0) {
        if (v == 2) {
            p->m_unk10 = 3;
        }
    }
    return 0;
}

extern "C" int func_00180D94(SndMan *arg0, int arg1, int arg2)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 8) {
        return -1;
    }
    if (arg2 != -0x400) {
        p->m_mpeg.m_reverb = arg2;
    }
    int v = p->m_unk10;
    if (v != 0) {
        if (v == 2) {
            p->m_unk10 = 3;
        }
    }
    return 0;
}

extern "C" int func_00180E00(SndMan *arg0, int arg1)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 8) {
        return -1;
    }
    if (p->m_unk10 == 2) {
        p->m_unk10 = 4;
    }
    return 0;
}

extern "C" int func_00180E54(SndMan *arg0, int arg1)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 8) {
        return -1;
    }
    if (p->m_unk10 == 5) {
        p->m_unk10 = 6;
    }
    return 0;
}

extern "C" int func_00180EA8(SndMan *arg0, int arg1)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p != 0) {
        if (p->m_unk00 == 8) {
            p->m_unk10 = 7;
            return 0;
        }
    }
    return -1;
}

extern "C" int func_00180EEC(SndMan *arg0, int arg1, int arg2)
{
    SndSlot *p = func_0017F584(arg0, arg1);
    if (p == 0) {
        return -1;
    }
    if (p->m_unk00 != 8) {
        return -1;
    }
    if (arg2 == 0) {
        p->m_unk0C = 0;
    } else {
        p->m_unk0C = 1;
    }
    return 0;
}

extern "C" int func_00180F44(SndMan *arg0, SndSlot *arg1)
{
    int ret = 0;
    if (arg1->m_unk14 < 0) {
        if (arg1->m_unk10 == 0) {
            arg1->m_unk14 = rxSndSePlay(arg0->m_vabHandles[arg1->m_mpeg.m_unk18], arg1->m_mpeg.m_unk1C, arg1->m_mpeg.m_unk20, arg1->m_mpeg.m_leftVolume, arg1->m_mpeg.m_rightVolume, 1);
            rxSndSeSetPitch(arg1->m_unk14, arg1->m_mpeg.m_pitch);
            rxSndSeSetReverb(arg1->m_unk14, arg1->m_mpeg.m_reverb);
            arg1->m_unk10 = 2;
        }
        if (arg1->m_unk14 < 0) {
            goto end;
        }
    }

    switch (arg1->m_unk10) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 8:
    case 9:
        break;
    case 3:
        rxSndSeSetVolume(arg1->m_unk14, arg1->m_mpeg.m_leftVolume, arg1->m_mpeg.m_rightVolume);
        rxSndSeSetPitch(arg1->m_unk14, arg1->m_mpeg.m_pitch);
        rxSndSeSetReverb(arg1->m_unk14, arg1->m_mpeg.m_reverb);
        arg1->m_unk10 = 2;
        break;
    case 4:
        arg1->m_unk10 = 5;
        if (rxSndSeGetStatus(arg1->m_unk14) != 8) {
            rxSndSePause(arg1->m_unk14, 1, 0);
        }
        break;
    case 6:
        arg1->m_unk10 = 2;
        if (rxSndSeGetStatus(arg1->m_unk14) == 8) {
            rxSndSePause(arg1->m_unk14, 0, 0);
        }
        break;
    case 7:
        if (arg1->m_unk14 >= 0) {
            rxSndSeStop(arg1->m_unk14, 1);
        }
        arg1->m_unk14 = -1;
        ret = -1;
        break;
    }

    if (arg1->m_unk14 >= 0) {
        if (rxSndSeGetStatus(arg1->m_unk14) & 4) {
            rxSndSeStop(arg1->m_unk14, 1);
            arg1->m_unk14 = -1;
            switch (arg1->m_unk0C) {
            case 1:
                arg1->m_unk10 = 0;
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
extern "C" int func_001810F4(RxMpegPlayer *arg0)
{
    int r = 0x180;
    arg0->m_height = r;
    arg0->m_unk28 = 0xE00;
    arg0->m_width = 0x200;
    arg0->m_unk00 = 0;
    arg0->m_unk04 = 0;
    arg0->m_volume = 0x80;
    arg0->m_unk18 = 0x80;
    arg0->m_unk1C = 0x80;
    return r;
}

extern "C" void func_00181128(void *self, int theFlags)
{
    if (theFlags & 1) {
        return operator delete(self);
    }
}

extern "C" void func_00181150(RxMpegPlayer *arg0)
{
    arg0->m_unk00 = 1;
    arg0->m_unk28 = 0xE00;
    arg0->m_unk04 = 0;
    arg0->m_unk10 = 0;
    arg0->m_unk08 = 0;
    func_001828C4();
    func_00182FDC(0);
    func_00182FC8(0);
    func_00182F3C(0);
    arg0->m_unk24 = 0;
    arg0->m_unk34 = 0;
}

extern "C" void func_001811B0(RxMpegPlayer *arg0)
{
    if (arg0->m_unk00 == 1) {
        arg0->m_unk00 = 0;
        arg0->m_unk28 = 0xE00;
    }
}


extern "C" void func_001811D0(RxMpegPlayer *arg0, int arg1)
{
    arg0->m_unk28 = 0xE00;
    func_0018210C(arg1);
}


extern "C" void func_001811F4(RxMpegPlayer *arg0, int arg1)
{
    arg0->m_unk38 = (int) (arg0->m_unk38 + arg1);
}


extern "C" void func_00181204(RxMpegPlayer *arg0, int arg1)
{
    arg0->m_unk3C = arg1;
}


extern "C" void func_0018120C(RxMpegPlayer *arg0)
{
    if (arg0->m_unk00 == 1) {
        if (arg0->m_unk10 != 0) {
            if (arg0->m_unk14 < 0) {
                func_001830DC(1);
            } else if (func_00182BE8() == arg0->m_unk14) {
                func_001830DC(0);
            } else {
                func_001830DC(1);
                arg0->m_unk14 = -1;
            }
        }
        func_00182FEC(arg0->m_volume);
        func_00182C08();
    }
}


extern "C" void func_001812A8(RxMpegPlayer *self, I3dRenderStage *theStage)
{
    int w = self->m_width;
    int h = func_00182F58();
    if (h == 0) {
        return;
    }
    int y = (h < 0x1C0) << 9;
    int base;
    if (w < 0x201) {
        base = self->m_unk3C ? 0 : 0xE00;
    } else {
        base = self->m_unk3C ? 0 : 0x12C0;
    }
    int image = func_00182F64();
    func_0018173C(self);
    self->m_unk40 = image;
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


extern "C" int func_001814AC(RxMpegPlayer *arg0, const char *arg1, int arg2, int arg3)
{
    arg0->m_width = arg2;
    arg0->m_height = arg3;
    return func_001814CC(arg0, arg1);
}

extern "C" int func_001814CC(RxMpegPlayer *arg0, const char *arg1)
{
    int ret = -1;
    int s3 = arg0->m_unk00;
    if (s3 != 1) {
        return -1;
    }
    arg0->m_unk40 = 0;
    if (func_001830F0() != 0) {
        func_00182928();
        ret = func_0018294C(arg1);
        if (ret >= 0) {
            arg0->m_unk04 = s3;
        }
    }
    return ret;
}

extern "C" int func_0018154C(RxMpegPlayer *arg0, const char *arg1, int arg2, int arg3)
{
    arg0->m_width = arg2;
    arg0->m_height = arg3;
    return func_0018156C(arg0, (int)arg1);
}

extern "C" int func_0018156C(RxMpegPlayer *arg0, int arg1)
{
    int ret = -1;
    if (arg0->m_unk00 != 1) {
        return -1;
    }

    GamMan *obj = &D_007812C0;
    int *pC4 = &arg0->m_unkC4;
    func_001C6CCC(obj, 0x10, pC4);
    int val = *pC4;
    func_001C9C1C(obj, 0, (5 - val) / 2 + val);
    arg0->m_unk40 = 0;

    do {
        if (func_001830F0() != 0) {
            func_00182928();
            ret = func_00182A6C((const char *)arg1);
            if (ret < 0) {
                continue;
            }
            arg0->m_unk04 = 1;
        }
    } while (ret < 0);

    return ret;
}

extern "C" int func_00181644(RxMpegPlayer *arg0)
{
    if (arg0->m_unk04 == 1) {
        if (D_007B2060->m_flags & 0x08000000) {
            func_00131184(&MagSystem::m_current_system->m_scene, 0x1E, 7, 0);
        }
        func_00182B7C();
        return 0;
    }
    return -1;
}

extern "C" int func_001816B0(RxMpegPlayer *arg0)
{
    if (func_0018173C(arg0) < 0) {
        return -1;
    }

    arg0->m_unk04 = 0;
    arg0->m_unk00 = 0;
    func_00182BB4();
    func_001C9C1C(&D_007812C0, 0, arg0->m_unkC4);
    arg0->m_width = 0x200;
    arg0->m_height = 0x180;
    return 0;
}

extern "C" int func_00181714(RxMpegPlayer *arg0)
{
    int temp_v0;

    temp_v0 = arg0->m_unk10 == 0;
    arg0->m_unk10 = temp_v0;
    if (temp_v0 != 0) {
        arg0->m_unk14 = -1;
    }
    return arg0->m_unk10;
}


extern "C" int func_00181734()
{
    return 0;
}


extern "C" int func_0018173C(RxMpegPlayer *arg0)
{
    if (arg0->m_unk00 != 1) {
        return -1;
    }
    return func_001830F0();
}

extern "C" int func_0018176C(RxMpegPlayer *)
{
    return func_00182BFC();
}


extern "C" int func_00181780(RxMpegPlayer *arg0)
{
    if ((func_00182A60() != 0) && (arg0->m_unk34 == 0)) {
        // the 4 and the 1 are set a block before their use (locals, or
        // arguments of inline helpers): each lands in a branch delay slot
        int four = 4;
        if (D_007B2060->m_flags & 0x08000000) {
            MagSystem *p = &D_006E9840;
            int r = func_00131550(&p->m_scene);
            int one = 1;
            if (r != four && r != 6) {
                arg0->m_unk34 = one;
                func_001311BC(&MagSystem::m_current_system->m_scene, 0x1E, 7, 0);
            }
        }
    }
    return func_00182A60();
}

extern "C" int func_0018182C(int arg0, int arg1, void *arg2, int arg3, int, int)
{
    return rxSndPcmOpen(arg0, arg2, arg3);
}

extern "C" int func_00181848(int arg0, int arg1, void *arg2, int arg3, int arg4, int arg5)
{
    return rxSndAdpcmOpen(arg0, arg1, arg2, arg3, arg4, arg5);
}


extern "C" void func_0018185C(int arg0)
{
    RxMpegAudioStream *temp_v0 = &D_006E9288[arg0];
    temp_v0->m_unk00 = arg0;
    temp_v0->m_unk08 = -1;
    temp_v0->m_unk0C = 0x80;
    temp_v0->m_unk04 = -1;
    temp_v0->m_unk10 = 0x80;
    temp_v0->m_unk14 = 0;
    memset(temp_v0->m_unk18, 0, 0x20);
}

extern "C" void func_001818B4(int arg0)
{
    RxMpegAudioStream *temp_s0 = &D_006E9288[arg0];
    func_00183194(temp_s0->m_unk14);
    temp_s0->m_unk00 = arg0;
    temp_s0->m_unk08 = -1;
    temp_s0->m_unk04 = -1;
    temp_s0->m_unk0C = 0x80;
    temp_s0->m_unk10 = 0x80;
    memset(temp_s0->m_unk18, 0, 0x20);
}

extern "C" void func_00181920(int arg0)
{
    RxMpegAudioStream *elem = &D_006E9288[arg0];
    if (elem->m_unk08 < 0) {
        int idx = elem->m_unk04;
        if (idx != -1) {
            elem->m_unk08 = D_00298F68[idx](elem->m_unk18[4] >= 2, elem->m_unk18[3], 0, 8, 0, 8);
        }
    }
}

extern "C" void func_00181998(int arg0)
{
    RxMpegAudioStream *elem = &D_006E9288[arg0];
    int val = elem->m_unk08;
    if (val >= 0) {
        D_00298F70[elem->m_unk04](val);
        elem->m_unk08 = -1;
    }
}

extern "C" int func_001819F4(int arg0)
{
    int var_v1;
    RxMpegAudioStream *temp_a0;

    temp_a0 = &D_006E9288[arg0];
    var_v1 = 0;
    if (temp_a0->m_unk08 >= 0) {
        var_v1 = ~temp_a0->m_unk04 != 0;
    }
    return var_v1;
}


extern "C" void func_00181A24(int arg0)
{
    RxMpegAudioStream *elem = &D_006E9288[arg0];
    elem->m_unk14 = func_001830FC(0x20000);
    func_001818B4(arg0);
}

extern "C" void func_00181A70(int arg0)
{
    MsgQueue *temp_v0;
    RxMpegAudioStream *temp_s0;

    temp_s0 = &D_006E9288[arg0];
    temp_v0 = temp_s0->m_unk14;
    if (temp_v0 != 0) {
        func_0018316C(temp_v0);
        temp_s0->m_unk14 = 0;
    }
}


extern "C" void func_00181AB4(int arg0)
{
    RxMpegAudioStream *elem = &D_006E9288[arg0];
    if (func_001819F4(arg0) == 0) {
        return;
    }
    int len = elem->m_unk18[5];
    MsgQueue *q = elem->m_unk14;
    int kind = elem->m_unk04;
    int h = elem->m_unk08;
    int ch = elem->m_unk18[4];
    for (;;) {
        int size = len * ch;
        if (func_001831C4(q) < size) {
            break;
        }
        if (D_00298F78[kind](h) < size) {
            break;
        }
        register char *left PS2_REG("$5") = func_001832A4(q);
        char *right = left + len;
        if (ch < 2) {
            right = 0;
        }
        register RxMpegAudioWrite w PS2_REG("$2") = D_00298F80[kind];
        w(h, left, (int)right, size);
        func_001832B8(q, size);
    }
    D_00298F88[kind](h, D_00298F14);
    D_00298F90[kind](h, elem->m_unk0C, elem->m_unk10);
}

extern "C" void func_00181BF4()
{
    D_006E9278 = 0;
    D_006E927C = 0;
    D_006E9280 = 2;
}

extern "C" void func_00181C14()
{
    D_006E9278 = 0;
    D_006E927C = 0;
    D_006E9280 = 2;
#line 374
    D_00298F40 = (int)D_006E9800.alloc(D_00298F58 * D_00298F5C * 8 + 0x40, __FILE__, __LINE__, 0, 2);
#line 376
    RXMPEG_CHECK(D_00298F40, "voData");
#line 380
    ASSERT_S(D_00298F40, "voData");
}

extern "C" void func_00181CE4()
{
    heapFree((void *)D_00298F40);
    D_00298F40 = 0;
}


extern "C" int func_00181D14()
{
    return ((D_00298F40 + 0x3F) & ~0x3F) + (D_006E9278 * (D_00298F5C * D_00298F58) * 4);
}


extern "C" int func_00181D54(void *arg0, const RxMpegPacket *arg1, MsgQueue *arg2)
{
    int temp_s1;
    const char *temp_s2;
    int var_s3;

    var_s3 = 1;
    temp_s1 = arg1->m_size;
    temp_s2 = arg1->m_data;
    func_0024A8C8();
    if (func_001831CC(arg2) < temp_s1) {
        var_s3 = 0;
    } else {
        func_001831F8(arg2, temp_s2, temp_s1);
    }
    func_0024A958();
    return var_s3;
}


extern "C" int func_00181DD4(void *arg0, const RxMpegPacket *arg1, int arg2)
{
    RxMpegAudioStream *elem = &D_006E9288[arg2];
    int ret = 1;
    int size = arg1->m_size - 4;
    MsgQueue *q = elem->m_unk14;
    const char *data = arg1->m_data + 4;
    if (q->m_unk0C == 0) {
        memcpy(elem->m_unk18, data, 0x20);
        memcpy(elem->m_unk38, data + 0x20, 8);
        elem->m_unk04 = elem->m_unk18[2] >= 0x10;
        size = arg1->m_size - 0x2C;
        data = arg1->m_data + 0x2C;
        q->m_unk0C = 1;
    }
    func_0024A8C8();
    if (func_001831CC(q) < size) {
        ret = 0;
    } else {
        func_001831F8(q, data, size);
    }
    func_0024A958();
    return ret;
}

extern "C" int func_00181EEC()
{
    return 1;
}


extern "C" void func_00181EF4(int arg0)
{
    DIntr();
    volatile int *f520 = (volatile int *)0x1000F520;
    volatile int *f590 = (volatile int *)0x1000F590;
    volatile int *b400 = (volatile int *)0x1000B400;

    *f590 = *f520 | 0x10000;
    *b400 = arg0;
    *f590 = *f520 & 0xFFFEFFFF;
    EIntr();
}

extern "C" int func_00181F5C()
{
    func_0024A8C8();
    if (D_00298F24 == 0) {
        return 0;
    }
    int size;
    MsgQueue *q = D_00298F2C;
    func_001832B8(q, D_00298F28);
    size = func_001831A8(q) / 0x800 << 11;
#ifdef TARGET_PC
    // The port's decoder keeps what it is given: one sector at a time.
    size = size > 0x800 ? 0x800 : size;
#else
    size = size > 0x80000 ? 0x80000 : size;
#endif
    if (size > 0) {
        FlushCache(0);
        *(volatile int *)0x1000B420 = size >> 4;
        *(volatile int *)0x1000B410 = (int)func_001832A4(q) & 0x0FFFFFFF;
        func_00181EF4(0x101);
    } else if (D_00298F08 < 5) {
        FlushCache(0);
        *(volatile int *)0x1000B420 = 1;
        *(volatile int *)0x1000B410 = (int)D_00298FC0 & 0x0FFFFFFF;
        func_00181EF4(0x101);
    }
    D_00298F28 = size;
    func_0024A958();
    return 1;
}

extern "C" int func_00182094()
{
    func_0024A8C8();
    D_00298F24 = 0;
    sceIpuStopDMA(&D_006E9248);
    func_0024A958();
    return 1;
}


extern "C" int func_001820D0()
{
    func_0024A8C8();
    sceIpuRestartDMA(&D_006E9248);
    D_00298F24 = 1;
    func_0024A958();
    return 1;
}


extern "C" void func_0018210C(int arg0)
{
    D_00298FE0 = arg0;
}


extern "C" void func_00182118(int arg0)
{
    D_00298FD0 = arg0;
}


extern "C" int func_00182124()
{
    return D_00298FD0;
}


extern "C" int func_00182130()
{
    return D_00298F64;
}


extern "C" int func_0018213C()
{
    return D_00298FD4;
}


extern "C" void func_00182148(int arg0)
{
    D_00298FD4 = arg0;
}


extern "C" void func_00182154()
{
    while (*(volatile int *)&D_00298F44 == 0) {
        if (D_00298F38 == 1) {
            while (D_006E9280 >= 2 && func_001831C4(D_00298F2C) >= 0x801) {
                D_00298F64 = 1;
                int a5 = D_00298F5C * D_00298F58;
                int a2 = (D_00298F58 / 16) * D_00298F5C;
                int a3 = (D_006E9278 * a5) * 4;
                int a1 = ((D_00298F40 + 0x3F) & -0x40) + a3;
                int ret = sceMpegGetPicture(&D_006E9200, (void *)a1, a2 / 16);
                D_00298FD8 = ret;
                D_00298F60++;
                if (ret >= 0) {
                    func_0024A8C8();
                    D_006E9280--;
                    int rem = (D_006E9278 + 3) % 2;
                    D_006E9278 = rem;
                    func_0024A958();
                }
            }
            D_00298F64 = 0;
        }
    }
}

extern "C" void func_001822C4()
{
    if (*(volatile int *)&D_00298F44 == 0 && D_00298F38 == 1) {
        while (D_006E9280 >= 2 && func_001831C4(D_00298F2C) >= 0x801) {
            D_00298F64 = 1;
            int a5 = D_00298F5C * D_00298F58;
            int a2 = (D_00298F58 / 16) * D_00298F5C;
            int a3 = (D_006E9278 * a5) * 4;
            int a1 = ((D_00298F40 + 0x3F) & -0x40) + a3;
            int ret = sceMpegGetPicture(&D_006E9200, (void *)a1, a2 / 16);
            D_00298FDC = ret;
            if (ret >= 0) {
                func_0024A8C8();
                D_006E9280--;
                int rem = (D_006E9278 + 3) % 2;
                D_006E9278 = rem;
                func_0024A958();
            }
        }
        D_00298F64 = 0;
    }
}

extern "C" int func_0018240C()
{
    return 1;
}


extern "C" void func_00182414()
{
    *(volatile int *)&D_00298F44 = 1;
    while (func_00249DE0() > 0) {
        func_0024AE60(func_0018240C, 0, 0, 0);
        func_0024A508();
    }
    *(volatile int *)&D_00298F44 = 0;
}

extern "C" void func_0018247C()
{
    *(volatile int *)&D_00298F44 = 0;
    rxThAddBgFunc(func_00182154, 0, 0, 0);
}

extern "C" void func_001824B4(int arg0, int arg1)
{
    D_00298F58 = arg0;
    D_00298F5C = arg1;
}


extern "C" void func_001824C8()
{
    D_00298F08 = 0;
    func_00182414();
    if (D_00298F04 >= 0) {
        rxFileClose(D_00298F04);
        D_00298F08 = 0;
        D_00298F04 = -1;
    }
    func_00181998(0);
}


extern "C" void func_0018252C()
{
    if (D_00298F30 != 0) {
        // set before the first call: it stays in $s0 for both stores
        int one = 1;
        func_001824C8();
        D_00298F54 = 0;
        D_00298F18 = one;
        D_00298F1C = 0;
        D_00298F48 = 0;
        sceMpegReset(&D_006E9200);
        func_001818B4(0);
        func_00183194(D_00298F2C);
        func_00181EF4(1);
        D_00298F24 = one;
        D_00298F28 = 0;
        D_006E926C = 0;
        D_006E9270 = 0;
        D_006E9274 = 0;
        D_00298F14 = 0;
        D_00298F10 = 0x80;
        func_00181BF4();
    }
}

extern "C" void func_001825E4()
{
    int *open = &D_00298F30;
    if (*open != 0) {
        return;
    }
    *open = 1;
    D_00298F54 = 0;
#line 1149
    int *p00 = &D_00298F00;
    *p00 = D_002DBE8C(0x60040);
    RXMPEG_CHECK(*p00, "gBuffer");
#line 1155
    int *p20 = &D_00298F20;
    *p20 = D_002DBE8C(D_00298F58 * D_00298F5C * 9 / 2 + 0x2840);
    RXMPEG_CHECK(*p20, "gMpegWork");
    func_00181C14();
    func_00181A24(0);
    D_00298F2C = func_001830FC(0x80000);
    sceMpegCreate(&D_006E9200, (void *)((D_00298F20 + 0x3F) & ~0x3F), D_00298F58 * D_00298F5C * 9 / 2 + 0x2800);
    sceMpegSetBuffType(&D_006E9200, 1);
    sceMpegAddStrCallback(&D_006E9200, 0, 0, func_00181D54, D_00298F2C);
    sceMpegAddStrCallback(&D_006E9200, 2, 0, (SceMpegStrCallback)func_00181DD4, 0);
    sceMpegAddStrCallback(&D_006E9200, 3, 0, (SceMpegStrCallback)func_00181DD4, 0);
    sceMpegAddCallback(&D_006E9200, 0, func_00181EEC, 0);
    sceMpegAddCallback(&D_006E9200, 1, func_00181F5C, 0);
    sceMpegAddCallback(&D_006E9200, 2, func_00182094, 0);
    sceMpegAddCallback(&D_006E9200, 3, func_001820D0, 0);
    D_00298F04 = -1;
}

extern "C" void func_00182818()
{
    int *p30 = (int *)&D_00298F30;
    if (*p30 != 0) {
        *p30 = 0;
        SceMpeg *p_6e9200 = &D_006E9200;
        sceMpegReset(p_6e9200);
        sceMpegDelete(p_6e9200);
        MsgQueue **p2c = &D_00298F2C;
        func_0018316C(*p2c);
        *p2c = 0;
        func_00181A70(0);
        func_00181CE4();
        int *p20 = (int *)&D_00298F20;
        D_002DBE98(*p20);
        *p20 = 0;
        int *p00 = (int *)&D_00298F00;
        D_002DBE98(*p00);
        *p00 = 0;
    }
}

extern "C" void func_001828C4()
{
    D_00298F3C = 0;
    D_00298F30 = 0;
    D_00298F10 = 0x80;
    D_00298F54 = 0;
    D_00298F2C = 0;
    D_00298F34 = 0;
    D_00298F50 = 0;
    sceMpegInit();
    func_0018185C(0);
}

extern "C" void func_00182920(void) {
}

extern "C" void func_00182928()
{
    func_001825E4();
    func_0018252C();
}


extern "C" int func_0018294C(const char *theName)
{
    char path[0x80];
    D_00298F54 = 0;
    D_00298F60 = 0;
    utlStrJoin(path, sizeof(path), "movie/", theName);
    int size = func_001BE768(path);
    if (size < 0) {
        return -1;
    }
    utlStrJoin(path, sizeof(path), "movie/", theName);
    int fd = rxFileOpenStr(path, (void *)((D_00298F00 + 0x3F) & ~0x3F), 0x60000, 0x30000);
    D_00298F04 = fd;
    if (fd < 0) {
        return -1;
    }
    D_00298F08 = size;
    D_00298F0C = D_00298F08;
    rxFilePauseStr(fd, 0);
    D_00298F18 = 0;
    D_00298F1C = 0;
    D_00298F48 = 0;
    D_00298F38 = 1;
    func_0018247C();
    return D_00298F04;
}

extern "C" int func_00182A60()
{
    return D_00298F54;
}


extern "C" int func_00182A6C(const char *theName)
{
    char path[0x80];
    D_00298F54 = 0;
    D_00298F60 = 0;
    utlStrJoin(path, sizeof(path), "movie/", theName);
    int size = func_001BE768(path);
    if (size < 0) {
        return -1;
    }
    utlStrJoin(path, sizeof(path), "movie/", theName);
    int fd = rxFileOpenStr(path, (void *)((D_00298F00 + 0x3F) & ~0x3F), 0x60000, 0x30000);
    D_00298F04 = fd;
    if (fd < 0) {
        return -1;
    }
    D_00298F08 = size;
    D_00298F18 = 0;
    D_00298F1C = 0;
    D_00298F48 = 0;
    D_00298F0C = D_00298F08;
    rxFilePauseStr(fd, 0);
    D_00298F38 = 0;
    func_0018247C();
    return D_00298F04;
}

extern "C" void func_00182B7C()
{
    if (D_00298F04 >= 0) {
        D_00298F38 = 1;
        rxFilePauseStr(D_00298F04, 0);
    }
}


extern "C" void func_00182BB4()
{
    func_0018252C();
    func_00182818();
    D_00298F3C = 0;
    D_00298F38 = 0;
}


extern "C" int func_00182BE8()
{
    return D_006E9200.m_unk08 < 0 ? 0 : D_006E9200.m_unk08;
}

extern "C" int func_00182BFC()
{
    return D_00298F3C;
}


// The next of the two picture buffers.
static inline int nextBuffer(int theNo)
{
    return (theNo + 3) % 2;
}

// Per frame: feeds the demuxer from the stream and, once two pictures are
// decoded, shows them in turn. The loops run once: there is one movie.
extern "C" void func_00182C08()
{
    int count;
    int size;

    func_00182148(0);
    if (D_00298F04 >= 0 && (D_00298F48 != 0 || rxFileGetStrLeft(D_00298F04) > 0x2FFFF)) {
        D_00298F3C = 1;
        if (D_00298F38 != 1) {
            rxFilePauseStr(D_00298F04, 1);
            return;
        }
        count = 0;
loop:
        size = rxFileGetStrLeft(D_00298F04) < 0x4000 ? rxFileGetStrLeft(D_00298F04) : 0x4000;
        size = size < rxFileGetStrBufferSize(D_00298F04) - rxFileGetStrPtrOffset(D_00298F04)
            ? size
            : rxFileGetStrBufferSize(D_00298F04) - rxFileGetStrPtrOffset(D_00298F04);
        size = sceMpegDemuxPss(&D_006E9200, rxFileGetStrPtr(D_00298F04), size);
        func_00244028(D_00298F04, size);
        if (size > 0) {
            func_00182148(1);
        }
        count++;
        D_00298F08 -= size;
        if (size > 0) {
            if (count < 2) {
                goto loop;
            }
        }
        if (D_00298F48 == 0 && D_006E9280 < 2) {
            for (count = 0; count < 1; count++) {
                func_00181920(count);
            }
            D_00298F48 = 1;
        }
        if (D_00298F38 == 1 && D_00298F48 != 0) {
            if (D_00298F08 < 0x2800) {
                D_00298F54 = D_00298F38;
            }
            if (D_006E926C == 0 && D_00298F14 == 0) {
                D_00298F1C += 1;
                if (D_006E9280 < 2) {
                    D_006E9280 += 1;
                    D_006E927C = nextBuffer(D_006E927C);
                    D_006E9270 = 0;
                    D_006E9274 = D_00298F38;
                } else {
                    D_00298F18 |= D_00298F08 < 5;
                }
            }
            D_006E926C ^= 1;
            D_006E9270 ^= 1;
            for (count = 0; count < 1; count++) {
                func_00181AB4(count);
            }
        }
    }
}

extern "C" int func_00182EF4()
{
    return D_00298F48;
}


extern "C" int func_00182F00()
{
    int temp_v0;

    temp_v0 = D_006E9274;
    D_006E9274 = 0;
    return temp_v0;
}


extern "C" int func_00182F14()
{
    return D_006E9270 ^ D_00298F4C ^ 1;
}


extern "C" int func_00182F30()
{
    return D_00298F4C;
}


extern "C" void func_00182F3C(int arg0)
{
    D_00298F4C = arg0 != 0;
}


extern "C" int func_00182F4C()
{
    return D_006E9200.m_width;
}


extern "C" int func_00182F58()
{
    return D_006E9200.m_height;
}

extern "C" int func_00182F64()
{
    int mod = (*(int *)&D_006E927C + 1) % 2;
    int size = (*(int *)&D_00298F5C) * (*(int *)&D_00298F58);
    int base = ((*(int *)&D_00298F40) + 0x3F) & ~0x3F;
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


extern "C" void func_00182FEC(int arg0)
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
    D_00298F10 = var_v1;
}

extern "C" int func_00183018(int arg0)
{
    int var_v0;

    var_v0 = -1;
    if (arg0 == 0) {
        var_v0 = D_006E9288[0].m_unk08;
    }
    return var_v0;
}


extern "C" int func_00183030(int arg0)
{
    int var_v0;

    var_v0 = -1;
    if (arg0 == 0) {
        var_v0 = D_006E9288[0].m_unk04;
    }
    return var_v0;
}


extern "C" int func_00183048(int arg0)
{
    int var_v0;

    var_v0 = 0;
    if (arg0 == 0) {
        var_v0 = D_006E9288[0].m_unk18[3];
    }
    return var_v0;
}


extern "C" int func_00183060(int arg0)
{
    int var_v0;

    var_v0 = 0;
    if (arg0 == 0) {
        var_v0 = D_006E9288[0].m_unk18[4];
    }
    return var_v0;
}

extern "C" void func_00183078(int arg0, int arg1, int arg2)
{
    if (arg0 == 0) {
        RxMpegAudioStream *p = &D_006E9288[0];
        p->m_unk0C = arg1;
        p->m_unk10 = arg2;
    }
}

extern "C" int func_00183094(int arg0)
{
    int var_v0;

    var_v0 = 0;
    if (arg0 == 0) {
        var_v0 = D_006E9288[0].m_unk0C;
    }
    return var_v0;
}


extern "C" int func_001830AC(int arg0)
{
    int var_v0;

    var_v0 = 0;
    if (arg0 == 0) {
        var_v0 = D_006E9288[0].m_unk10;
    }
    return var_v0;
}

extern "C" int func_001830C4()
{
    return D_00298F10;
}


extern "C" int func_001830D0()
{
    return D_00298F04;
}


extern "C" int func_001830DC(int arg0)
{
    int temp_v0;

    temp_v0 = D_00298F14;
    D_00298F14 = arg0;
    return temp_v0;
}


extern "C" int func_001830F0()
{
    return D_00298F18;
}

// The file's data, in link order.
int D_00298F00 = 0;
int D_00298F04 = -1;
volatile int D_00298F08 = 0;
int D_00298F0C = 0;
int D_00298F10 = 0x80;
int D_00298F14 = 0;
int D_00298F18 = 1;
int D_00298F1C = 0;
int D_00298F20 = 0;
int D_00298F24 = 1;
int D_00298F28 = 0;
MsgQueue *D_00298F2C = 0;
int D_00298F30 = 0;
int D_00298F34 = 0;
int D_00298F38 = 0;
int D_00298F3C = 0;
int D_00298F40 = 0;
int D_00298F44 = 0;
int D_00298F48 = 0;
int D_00298F4C = 0;
int D_00298F50 = 0;
int D_00298F54 = 0;
int D_00298F58 = 0x200;
int D_00298F5C = 0x180;
int D_00298F60 = 0;
int D_00298F64 = 0;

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
RxMpegAudioOpen D_00298F68[2] = { func_0018182C, func_00181848 };
RxMpegAudioClose D_00298F70[2] = { rxSndPcmClose, rxSndAdpcmClose };
RxMpegAudioFree D_00298F78[2] = { rxSndPcmGetFreeSize, func_0023E240 };
RxMpegAudioWrite D_00298F80[2] = { rxSndPcmWrite, func_0023EB10 };
RxMpegAudioPause D_00298F88[2] = { rxSndPcmPause, rxSndAdpcmPause };
RxMpegAudioVolume D_00298F90[2] = { rxSndPcmSetVolume, rxSndAdpcmSetVolume };

// Four MPEG sequence end codes (00 00 01 B7), sent to the IPU after the movie.
int D_00298FC0[4] ALIGNED(64) = { (int)0xB7010000, (int)0xB7010000, (int)0xB7010000, (int)0xB7010000 };
int D_00298FD0 = 0;
int D_00298FD4 = 0;
int D_00298FD8 = 0;
int D_00298FDC = 0;
int D_00298FE0 = 0;
