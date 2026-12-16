#include "snd/rxmpeg.h"
#include "game/gamflags.h"
#include "game/gamman.h"
#include "include_asm.h"
#include "mag/magsystem.h"
#include "msg/msgman.h"
#include "sdk/string.h"
#include "snd/sndman.h"

struct SceMpeg {
    int m_width;
    int m_height;
    int m_unk08;
};
struct IpuDmaEnv;

extern "C" int DIntr();
extern "C" int EIntr();
extern "C" void func_00131184(MagScene *, int, int, int);
extern "C" void func_001311BC(MagScene *, int, int, int);
extern "C" int func_00131550(MagScene *);
extern "C" MsgQueue *func_001830FC(int);
extern "C" void func_0018316C(MsgQueue *);
extern "C" void func_00183194(MsgQueue *);
extern "C" int func_001831C4(MsgQueue *);
extern "C" int func_001831CC(MsgQueue *);
extern "C" void func_001831F8(MsgQueue *, const char *, int);
extern "C" void func_001C6CCC(GamMan *, int, void *);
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
extern "C" int func_00182A6C(int);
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
typedef int (*RxMpegAudioOpen)(int, int, void *, int, int, int);
extern RxMpegAudioOpen D_00298F68[];
typedef void (*RxMpegAudioClose)(int);
extern RxMpegAudioClose D_00298F70[];
void heapFree(void *);

extern int D_00298F00;
extern int D_00298F04;
extern int D_00298F08;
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
extern int D_00298FC0;
extern int D_00298FD0;
extern int D_00298FD4;
extern int D_00298FD8;
extern int D_00298FDC;
extern int D_00298FE0;
extern int D_002DBE98;
extern int D_002F3228;
extern SceMpeg D_006E9200;
extern IpuDmaEnv D_006E9248;
extern int D_006E926C;
extern int D_006E9270;
extern int D_006E9274;
extern int D_006E9278;
extern int D_006E927C;
extern int D_006E9280;
extern RxMpegAudioStream D_006E9288[];
extern int D_006E9800;

static inline int rxBad(const int &n) { return n >= 0x41; }
static inline int &rxAt(int s, const int &n) { return *(int *)(n * 4 + s + 0x20); }

INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_001809D8);

INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_00180A90);

extern "C" int func_00180B30(int arg0, int n)
{
    int s = arg0 + 0xC;
    if (rxBad(n)) {
        return -1;
    }
    if (rxAt(s, n) < 0) {
        return -1;
    }
    rxSndXVabClose(rxAt(s, n), 1);
    rxAt(s, n) = -1;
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

extern "C" int func_00180CE0(SndMan *arg0, int arg1, int arg2, int arg3, int arg4, float fparg0)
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


INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_001812A8);

extern "C" void func_00181494(void) {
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

extern "C" int func_0018154C(RxMpegPlayer *arg0, int arg1, int arg2, int arg3)
{
    arg0->m_width = arg2;
    arg0->m_height = arg3;
    return func_0018156C(arg0, arg1);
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
            ret = func_00182A6C(arg1);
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

extern "C" int func_0018176C()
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


INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_00181AB4);

extern "C" void func_00181BF4()
{
    D_006E9278 = 0;
    D_006E927C = 0;
    D_006E9280 = 2;
}

INCLUDE_RODATA("asm/nonmatchings/snd/rxmpeg", D_002F3228);

INCLUDE_RODATA("asm/nonmatchings/snd/rxmpeg", D_002F3230);

INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_00181C14);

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


INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_00181DD4);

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

INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_00181F5C);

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

INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_001825E4);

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
        ((DestructorFn)D_002DBE98)(*p20);
        *p20 = 0;
        int *p00 = (int *)&D_00298F00;
        ((DestructorFn)D_002DBE98)(*p00);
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


INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_0018294C);

extern "C" int func_00182A60()
{
    return D_00298F54;
}


INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_00182A6C);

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


// NON_MATCHING: 97/184 differ, 18 relocs differ (size 0x2E0, game 0x2EC), 39 edits
#ifdef NON_MATCHING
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
            func_00181920(0);
            D_00298F48 = 1;
        }
        if (D_00298F38 == 1 && D_00298F48 != 0) {
            int *remain = &D_00298F08;
            if (*remain < 0x2800) {
                D_00298F54 = D_00298F38;
            }
            if (D_006E926C == 0 && D_00298F14 == 0) {
                D_00298F1C += 1;
                if (D_006E9280 < 2) {
                    D_006E9280 += 1;
                    D_006E927C = (D_006E927C + 3) % 2;
                    D_006E9274 = D_00298F38;
                    D_006E9270 = 0;
                } else {
                    D_00298F18 |= *remain < 5;
                }
            }
            D_006E926C ^= 1;
            D_006E9270 ^= 1;
            func_00181AB4(0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/snd/rxmpeg", func_00182C08);
#endif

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


INCLUDE_RODATA("asm/nonmatchings/snd/rxmpeg", D_002F3258);
