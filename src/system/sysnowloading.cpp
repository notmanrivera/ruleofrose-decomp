#include "sysnowloading.h"
#include "sdk/vu0copy.h"
#include "include_asm.h"
#include "bed/bedmemory.h"
#include "dog/dogcamera.h"
#include "game/gamflags.h"
#include "game/gamman.h"
#include "game/gamsnd.h"
#include "game/gamtrg.h"
#include "mag/maghit.h"
#include "mag/magsystem.h"
#include "sdk/stddef.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "spr/sprtexture.h"
#include "unk/0020ED9C.h"
#include "unk/TskMsgMan.h"
#include "unk/TskSnd.h"
#include "unk/DwfMain.h"
#include "unk/DisplayMessage.h"
#include "snd/sndman.h"
#include "emy/emy.h"

struct EmyManager;
struct SndMan;
class TskCamera;

// Three floats passed by address from script commands (position, rotation).
struct SnVec3 {
    float m_x;
    float m_y;
    float m_z;
};

extern "C" int func_00131608(MagScene *);
extern "C" void func_001333C0(MagScene *, int, float);
extern "C" void func_0013D240(MagScene *, float);
extern "C" int func_00144AE0(int *);
extern "C" void func_00162AFC(EmyManager *, int, int);
extern "C" int func_00163B20(EmyManager *, int);
extern "C" int func_00163B80(EmyManager *, int);
extern "C" void func_00163BB8(EmyManager *, int);
extern "C" int func_00164078(EmyManager *, int);
extern "C" int func_00182BE8();
extern "C" int func_00190D90(S2dCineSco *, int);
extern "C" int func_00190E98(S2dCineSco *, int);
extern "C" void func_001C143C(GamMan *);
extern "C" void func_001C4F70(GamMan *, int);
extern "C" void func_001C53E0(GamMan *, int);
extern "C" void func_001C541C(GamMan *, int);
extern "C" void func_001C5A5C(GamMan *, int);
extern "C" void func_001C5FFC(GamMan *);
extern "C" void func_001C621C(GamMan *);
extern "C" void func_001C65E8(GamMan *, int);
extern "C" void func_001C6F08(GamMan *, int, void *);
extern "C" void func_001C7210(GamMan *, unsigned int, unsigned short, int);
extern "C" int func_001C7DA8(GamMan *, int);
extern "C" int func_001C98C0(GamMan *, int);
extern "C" int func_001C9920(GamMan *, int, int, void *, void *);
extern "C" void func_001CAA14(GamMan *, unsigned short, unsigned int, int);
extern "C" void func_001CABD4(GamMan *, unsigned short, void *, unsigned int, int);
extern "C" void func_001CB01C(GamMan *, int);
extern "C" void func_001CB24C(GamMan *, int);
extern "C" int func_001CB384(GamMan *, int);
extern "C" void func_001CB424(GamMan *, int);
extern "C" void func_001CC044(GamMan *, int, unsigned int, int, unsigned short, void *);
extern "C" void func_001CC250(GamMan *, int, int, int, int, int);
extern "C" void func_001CC970(GamMan *, int);
extern "C" void func_001CEA44(GamMan *, int);
extern "C" void func_001CF6BC(GamMan *, int, int *);
extern "C" void func_001CF7D0(GamMan *, const GamMsgRect *);
extern "C" void func_001CF95C(GamMan *);
extern "C" int func_001D1C80(GamMan *, unsigned int, int, void *);
extern "C" void func_001D2724(GamMan *, unsigned int, int);
extern "C" ObjStat *func_001D2D00(GamMan *, unsigned int);
extern "C" int func_001D2D7C(GamMan *, int, int);
extern "C" void func_001D3A38(GamMan *, int);
extern "C" void func_001DB1B8(ACHRstat *, float);
extern "C" void func_001DB520(FCHRstat *, int, void *);
extern "C" void func_001DBA3C(GamMapObj *, unsigned int, float *, int);
extern "C" void func_001DDC80(GamTrgMan *);
extern "C" void func_001DE4E4(GamTrgMan *);
extern "C" void func_001DE6FC(GamTrgMan *, int, unsigned int);
extern "C" void func_001F0F9C(unsigned int, float, float);
extern "C" void func_001F184C(TskFrameFunc *, int, void *, int);
extern "C" void func_001F438C(TskMovie *, const char *);
extern "C" int func_001F6B8C(float, float);
extern "C" int func_001FBC0C(TskCamera *, int, void *);
extern "C" int func_0020F140(ScrMan *);
extern "C" void func_0020F1A8(ScrMan *);
extern "C" int func_00211318(ScrMan *, int);
extern "C" void func_002113A4(ScrMan *, int);
extern "C" void func_002120AC(ScrMan *, int, int, int, int, int, const char *);
extern "C" void func_00212920(ScrMan *, int, int);
extern "C" void func_002129B8(ScrMan *, unsigned int, int, int);
extern "C" void func_00212A5C(ScrMan *, unsigned int, int, int);
extern "C" void func_00212D08(ScrMan *, int, int);
extern "C" void func_00212E64(ScrMan *, const char *);

extern int D_007A3574;
extern int D_007A3208;
extern unsigned int D_007A320C;
extern int D_007A3210;
extern MagScene D_006FBD80;
extern float D_002D9900[3];
extern int D_007A3580;
extern int D_007A3898;
extern GamTaskMan D_007A3D80;
// Translated mechanically from m2c drafts: only what matches byte for byte.
extern const float D_002FF8F0[4];
extern const float D_002FF900[4];
extern int D_007A3294;
extern "C" int rand(void);
extern "C" void func_00204A00(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, int *);
extern const char D_002FF8D0[];
extern const unsigned int D_002FF8C0[4];
extern void *D_002D90A8[];
extern int D_002D90E8;
extern BedMemory D_006E9800;

extern "C" void func_00204BF8()
{
    int i;

    if (D_002D90E8 != 0) {
        return;
    }
    D_002D90E8 = 1;
    for (i = 1; i < 8; i++) {
        D_002D90A8[i] = SetDebugHandler(i, (void *)func_00204A00);
    }
    for (i = 10; i < 14; i++) {
        D_002D90A8[i] = SetDebugHandler(i, (void *)func_00204A00);
    }
}

extern "C" void func_00204CA4()
{
    int i;

    if (D_002D90E8 == 0) {
        return;
    }
    D_002D90E8 = 0;
    for (i = 1; i < 8; i++) {
        SetDebugHandler(i, D_002D90A8[i]);
    }
    for (i = 10; i < 14; i++) {
        SetDebugHandler(i, D_002D90A8[i]);
    }
}

extern "C" void func_00204D38(SysNowLoading *self)
{
    char path[32] = "cdrom0:\\DATA\\CMNTEX\\LOADING.BIN";
    sceGsLoadImage img;
    int fd;
    register unsigned char *tex PS2_REG("$16");

    fd = sceOpen(path, 1);
    sceRead(fd, self->m_texBuf, 0x20000);
    sceClose(fd);

    *(SysNowLoadTex64K *)self->m_texBuf = *(SysNowLoadTex64K *)self->m_texBuf;

    tex = (unsigned char *)self->m_texBuf;
    sceGsSetDefLoadImage(&img, 0x1F40, 1, 0, 0, 0, 16, 16);
    tex += 0x10000;
    FlushCache(0);
    sceGsExecLoadImage(&img, tex);
    sceGsSyncPath(0, 0);
}

extern "C" void func_00204E68(SysNowLoading *self, unsigned int *dst, float u, float v)
{
    dst[0] = *(unsigned int *)&u;
    dst[1] = *(unsigned int *)&v;
    dst[2] = 0x3F800000;
    dst[3] = 0;
}

extern "C" void func_00204E98(SysNowLoading *self, int idx);
#ifdef TARGET_PS2
static inline void zeroQuad(void *p) { *(u_long128 *)p = 0; }
#else
static inline void zeroQuad(void *p) { u_long128 z = {{0, 0, 0, 0}}; *(u_long128 *)p = z; }
#endif

static inline void setDmaTag(void *p, unsigned int tag)
{
    zeroQuad(p);
    *(unsigned int *)p = tag;
}

static inline void setGifAD(void *p, unsigned long addr, unsigned long val)
{
    unsigned long *q = (unsigned long *)p;
    q[1] = addr;
    q[0] = val;
}

// The same quadword written low half first: GIF tags and plain registers.
static inline void setGifTag(void *p, unsigned long val, unsigned long addr)
{
    unsigned long *q = (unsigned long *)p;
    q[0] = val;
    q[1] = addr;
}

static inline void setXYZ2(void *p, unsigned int x, unsigned int y, unsigned int z)
{
    unsigned int *q = (unsigned int *)p;
    q[0] = x;
    q[1] = y;
    q[2] = z;
    q[3] = 0;
}

extern "C" void func_00204E98(SysNowLoading *self, int idx)
{
    SysNowLoadQuad col = *(const SysNowLoadQuad *)D_002FF8C0;
    SysNowLoadQuad *p = (SysNowLoadQuad *)self->m_dmaBuf;
    int n = 0;

    setDmaTag(p + n, 0x1000000D);
    n++;
    setGifTag(p + n, 0x1000000000000005ULL, 0xE);
    n++;
    setGifAD(p + n, 0x3F, 0);
    n += 2;
    setGifAD(p + n, 0x6, 0x2003E80E21311A40ULL);
    n++;
    setGifTag(p + n, 0x60, 0x14);
    n++;
    setGifTag(p + n, 0x5, 0x8);
    n++;
    setGifTag(p + n, 0x600B400000008001ULL, 0x412412);
    n++;

    func_00204E68(self, p[n].m_w, 0.0f, (float)idx * 0.25f);
    n++;
    *(u_long128 *)&p[n] = *(u_long128 *)&col;
    n++;
    setXYZ2(p + n, 0x8200, 0x8980, 0x10);
    n++;

    func_00204E68(self, p[n].m_w, 1.0f, (float)(idx + 1) * 0.25f);
    n++;
    *(u_long128 *)&p[n] = *(u_long128 *)&col;
    n++;
    setXYZ2(p + n, 0x8E00, 0x8C80, 0x10);
    n++;

    setDmaTag(p + n, 0x70000000);
    n++;
}

extern "C" void func_00205078(SysNowLoading *self)
{
    sceGsLoadImage *img = &self->m_loadImage;

    sceGsSetDefLoadImage(img, 0x1A40, 4, 0x13, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecLoadImage(img, self->m_texBuf);
    sceGsSyncPath(0, 0);
}

extern "C" void func_002050E8(SysNowLoading *self)
{
    void *buf;
    unsigned int i;

    buf = D_006E9800.alloc(0x100000, D_002FF8D0, 0xF6, 0, 2);
    memset(buf, 0, 0x100000);
    for (i = 0; i < 16; i++) {
        sceGsSetDefLoadImage(&self->m_loadImage, (short)(i << 10), 4, 0, 0, 0, 0x100, 0x100);
        FlushCache(0);
        sceGsExecLoadImage(&self->m_loadImage, buf);
        sceGsSyncPath(0, 0);
    }
    D_006E9800.free(buf);
}

extern "C" void func_002051CC(SysNowLoading *self)
{
    int odd;

    func_00205078(self);
    odd = (sceGsSyncV(0) == 0);
    sceGsSetHalfOffset((self->m_frame & 1) ? &self->m_dbuff.draw1 : &self->m_dbuff.draw0,
                    0x800, 0x800, odd);
    FlushCache(0);
    sceGsSwapDBuff(&self->m_dbuff, self->m_frame & 1);
    sceGsSyncPath(0, 0);
    FlushCache(0);
    sceDmaSend(self->m_dmaChan, self->m_dmaBuf);
    self->m_frame++;
    sceGsSyncPath(0, 0);
    if ((self->m_frame % 8) == 0) {
        func_00204E98(self, (self->m_frame / 8) % 4);
    }
}

extern "C" void func_002052AC(SysNowLoading *self)
{
    self->m_texBuf = D_006E9800.alloc(0x100000, D_002FF8D0, 0x130, 0, 2);
    self->m_dmaBuf = D_006E9800.alloc(0x4000, D_002FF8D0, 0x131, 0, 2);
    self->m_dmaChan = sceDmaGetChan(2);
    sceGsSetDefDBuff(&self->m_dbuff, 0, 0x200, 0x1C0, 2, 0x3A, 1);
    *(unsigned long *)&self->m_dbuff.clear0.rgbaq = 0x3F80000000000000ULL;
    *(unsigned long *)&self->m_dbuff.clear1.rgbaq = 0x3F80000000000000ULL;
    func_00204E98(self, 0);
    func_002050E8(self);
    func_00204D38(self);
    *T0_MODE = 0x83;
}

extern "C" void func_00205394(SysNowLoading *self)
{
    void *texBuf;
    void *dmaBuf;

    func_002050E8(self);
    texBuf = self->m_texBuf;
    if (texBuf != 0) {
        D_006E9800.free(texBuf);
        self->m_texBuf = 0;
    }
    dmaBuf = self->m_dmaBuf;
    if (dmaBuf != 0) {
        D_006E9800.free(dmaBuf);
        self->m_dmaBuf = 0;
    }
}


extern "C" int func_002053F4(int arg0, int arg1)
{
    func_002113A4(&D_007A4440, arg1);
    return 0xCCCCCCCE;
}


extern "C" int func_0020541C()
{
    func_0020F1A8(&D_007A4440);
    func_001C143C(&D_007812C0);
    return 0;
}


struct SysNowLoadVec4 {
    float m_v[4];
};

extern "C" int func_0020544C()
{
    MagScene *scene = &D_006FBD80;
    float c0[4];
    float c1[4];

    *(int *)scene->m_unk022B4 = 0;
    memcpy(c0, D_002FF8F0, sizeof(c0));
    memcpy(c1, D_002FF900, sizeof(c1));
    D_006E9840.func_00117F80(1, 1, 1, 1, 1, 1, 0);
    scene->func_0013F980(0, 0, 2, c0, 0);
    scene->func_0013F980(1, 0, 1, c1, 0);
    scene->func_0013F980(1, 0, 2, c0, 0);
    func_001D2724(&D_007812C0, 1, 0);
    return 0;
}

extern "C" int func_00205564()
{
    return 0xCCCCCCCD;
}


INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", D_002FF8C0);

INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", D_002FF8D0);

INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", D_002FF8F0);

INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", D_002FF900);

extern "C" int func_001330F4(MagScene *, int);
extern "C" int func_001CB1C0(GamMan *);
extern "C" int func_001CF9D4(GamMan *);
extern "C" int func_00213D00(ScrMan *, unsigned int, int);
extern "C" int func_00213E78(ScrMan *, const char *);
extern DogActor D_006FE6A0[];
extern BedPad *D_00781280;
extern int D_007A353C;
extern int D_007A3564;
extern int D_007A356C;
extern int D_007A3578;
extern int D_007A357C;
extern "C" int func_00205570(unsigned int arg0, unsigned int arg1, int arg2)
{
    int taskID;

    switch (arg0) {
    case 0:
        if (arg1 == 0) {
            return 0;
        }
        return (func_00211318(&D_007A4440, arg1) == 0) ? 0 : 0xCCCCCCCC;
    case 1:
        return (func_001CB1C0(&D_007812C0) == 0) ? 0 : 0xCCCCCCCC;
    case 2:
        if (func_001D046C(&D_007812C0, arg1) != 0) {
            int id = func_001CBE38(&D_007812C0, arg1);
            return ((func_001330F4(D_006E9840.getScene(), id) ^ arg2) != 0) ? 0 : 0xCCCCCCCC;
        }
        return 0;
    case 3:
        func_001D1C80(&D_007812C0, arg1, 0x19, &taskID);
        return (func_001E7D7C(&D_007A3D80, taskID) == 0) ? 0 : 0xCCCCCCCC;
    case 4:
        return (func_00213D00(&D_007A4440, arg1, 0) == 0) ? 0 : 0xCCCCCCCC;
    case 5:
        if (func_001D046C(&D_007812C0, arg1) != 0) {
            if (D_007812C0.getACHRstat(arg1)->m_actionTaskID == -1) {
                return 0;
            }
            return 0xCCCCCCCC;
        }
        return 0;
    case 6:
        if (func_00211318(&D_007A4440, 0x11U) != 0) {
            return 0xCCCCCCCC;
        }
        return (D_007812C0.func_001D1A48() == 0) ? 0 : 0xCCCCCCCC;
    case 7:
        return (func_001CF9D4(&D_007812C0) == 0) ? 0 : 0xCCCCCCCC;
    case 8:
        return (func_001E7D7C(&D_007A3D80, D_007A356C) == 0) ? 0 : 0xCCCCCCCC;
    case 9: {
        BedPad *pad = D_00781280;
        int bit = 1;
        if (arg1 < 0x11U) {
            int mask = bit << arg1;
            return ((pad->m_press & mask) == mask) ? 0 : 0xCCCCCCCC;
        }
        int mask = bit << (arg1 - 0x10);
        return ((pad->m_trigger & mask) == mask) ? 0 : 0xCCCCCCCC;
    }
    case 10:
        return (func_001E7D7C(&D_007A3D80, D_007A3564) == 0) ? 0 : 0xCCCCCCCC;
    case 11:
        return (func_001E7D7C(&D_007A3D80, D_007A3574) == 0) ? 0 : 0xCCCCCCCC;
    case 12:
        if (func_001D046C(&D_007812C0, arg1) != 0) {
            if (D_007812C0.getACHRstat(arg1)->m_rotTaskID == -1) {
                return 0;
            }
            return 0xCCCCCCCC;
        }
        return 0;
    case 13:
        return (func_001E7D7C(&D_007A3D80, D_007A3578) == 0) ? 0 : 0xCCCCCCCC;
    case 14:
        return (func_001E7D7C(&D_007A3D80, D_007A357C) == 0) ? 0 : 0xCCCCCCCC;
    case 15:
        return (D_006E9840.getScene()->isWindowOpen(D_007A353C) == 0) ? 0 : 0xCCCCCCCC;
    case 16:
        return (func_00213E78(&D_007A4440, (const char *)arg1) == 0) ? 0 : 0xCCCCCCCC;
    case 17:
        if (func_001D046C(&D_007812C0, arg1) != 0) {
            return (D_006FE6A0[func_001CBE38(&D_007812C0, arg1)].func_0010A834() == 0) ? 0 : 0xCCCCCCCC;
        }
        return 0;
    case 18:
        return (D_007B2060->m_flags & 0x40000000) ? 0 : 0xCCCCCCCC;
    default:
        return 0;
    }
}

extern "C" unsigned int func_002058F0(int arg0, unsigned int arg1)
{
    unsigned int mod = (arg1 != 0) ? arg1 : 1;
    return (unsigned int)rand() % mod;
}

extern "C" int func_00205928(int arg0, int arg1, int arg2)
{
    int temp_v0;
    GamMan *base;
    int var_a0;
    unsigned char *var_v1;

    switch (arg0) {
    case 1:
        var_a0 = 0;
        var_v1 = (unsigned char *)arg1;
        while (*var_v1++ && var_a0++ < 0x200) {}
        if (var_a0 >= 0x1FE) {
            var_v1[0] = 0;
            var_v1[1] = 0;
        }
        func_001CF854(&D_007812C0, (const char *)arg1, 0, 0xB4);
        break;
    case 2:
        func_001CF854(&D_007812C0, (const char *)arg1, arg2, 0xB4);
        break;
    case 3:
        func_001CFA5C(&D_007812C0, arg1, -1, -1, -1, -1);
        break;
    case 4:
        (*(int *)&D_007A3898) = arg1;
        break;
    case 5:
        func_001CF854(&D_007812C0, (const char *)arg1, 0, arg2);
        break;
    case 10:
        func_001CF6BC(&D_007812C0, 1, (int *)arg1);
        break;
    case 11:
        func_001CF6BC(&D_007812C0, 0, (int *)arg1);
        break;
    case 20:
        base = &D_007812C0;
        base->m_sysFlg2 = (int) (base->m_sysFlg2 | 0x80000);
        temp_v0 = (int)operator new(0x80);
        func_001F184C((TskFrameFunc *)temp_v0, 0x15, 0, 0);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)temp_v0, 0, &base->m_itemUseTaskID, 0x11);
        break;
    case 21:
        return (func_001E7D7C(&D_007A3D80, (*(int *)&D_007A3580)) == 0) ? 0 : 0xCCCCCCCC;
    }
    return 0;
}

extern "C" int func_00205B18(int arg0, const GamMsgRect *arg1)
{
    if (arg0 == 1) {
        func_001CF7D0(&D_007812C0, arg1);
    }
    return 0;
}


extern "C" int func_00205B44(int arg0)
{
    if (arg0 == 1) {
        func_001CF95C(&D_007812C0);
    }
    return 0;
}


extern "C" int func_00205B70()
{
    return 0;
}


extern "C" int func_00205B78()
{
    return 0;
}


extern "C" int func_00205B80()
{
    return 0;
}


extern "C" void func_001C6470(GamMan *);
extern "C" void func_001C651C(GamMan *);
extern "C" void func_001D2494(GamMan *, int);
extern "C" void func_001D25E4(GamMan *, int);
extern "C" void func_00143D7C(MagScene *, MagFogParam *, int);
extern "C" void func_001F5244(TskAttach *, unsigned int, int, const char *);

static inline MagFogParam *curFog(MagScene *theScene) { return &theScene->m_fogBlock.m_cur; }

// Script command: the scene's lights and fog (theCmd picks which).
extern "C" int func_00205B88(unsigned int theCmd, float *theVal, int theVal2, const char *theName, int, int theNo)
{
    switch (theCmd) {
    case 0:
        break;
    case 1:
        D_006E9840.getScene()->func_0013F980(0, 0, 2, theVal, 0);
        break;
    case 10:
        D_006E9840.getScene()->func_0013F980(1, theNo, 1, theVal, 0);
        break;
    case 11:
        D_006E9840.getScene()->func_0013F980(1, theNo, 2, theVal, 0);
        break;
    case 20:
        D_006E9840.getScene()->func_0013F980(2, theNo, 0, theVal, 0);
        break;
    case 21:
        D_006E9840.getScene()->func_0013F980(2, theNo, 2, theVal, 0);
        break;
    case 30:
        D_006E9840.getScene()->func_0013F980(3, theNo, 1, theVal, 0);
        break;
    case 31:
        D_006E9840.getScene()->func_0013F980(3, theNo, 0, theVal, 0);
        break;
    case 32:
        D_006E9840.getScene()->func_0013F980(3, theNo, 2, theVal, 0);
        break;
    case 33:
        D_006E9840.getScene()->func_0013F980(3, theNo, 5, theVal, 0);
        break;
    case 40:
        D_006E9840.getScene()->func_0013F980(4, theNo, 1, theVal, 0);
        break;
    case 41:
        D_006E9840.getScene()->func_0013F980(4, theNo, 2, theVal, 0);
        break;
    case 42:
        D_006E9840.getScene()->func_0013F980(4, theNo, 3, theVal, 0);
        break;
    case 50:
        D_006E9840.getScene()->func_0013F980(5, theNo, 0, theVal, 0);
        break;
    case 51:
        D_006E9840.getScene()->func_0013F980(5, theNo, 2, theVal, 0);
        break;
    case 52:
        D_006E9840.getScene()->func_0013F980(5, theNo, 4, theVal, 0);
        break;
    case 70:
        D_006E9840.getScene()->func_0013F980(0, 0, 2, theVal, theVal2);
        break;
    case 71:
        D_006E9840.getScene()->func_0013F980(1, theNo, 1, theVal, theVal2);
        break;
    case 72:
        D_006E9840.getScene()->func_0013F980(1, theNo, 2, theVal, theVal2);
        break;
    case 73:
        D_006E9840.getScene()->func_0013F980(2, theNo, 0, theVal, theVal2);
        break;
    case 74:
        D_006E9840.getScene()->func_0013F980(2, theNo, 2, theVal, theVal2);
        break;
    case 75:
        D_006E9840.getScene()->func_0013F980(3, theNo, 1, theVal, theVal2);
        break;
    case 76:
        D_006E9840.getScene()->func_0013F980(3, theNo, 0, theVal, theVal2);
        break;
    case 77:
        D_006E9840.getScene()->func_0013F980(3, theNo, 2, theVal, theVal2);
        break;
    case 78:
        D_006E9840.getScene()->func_0013F980(3, theNo, 5, theVal, theVal2);
        break;
    case 79:
        D_006E9840.getScene()->func_0013F980(4, theNo, 1, theVal, theVal2);
        break;
    case 80:
        D_006E9840.getScene()->func_0013F980(4, theNo, 2, theVal, theVal2);
        break;
    case 81:
        D_006E9840.getScene()->func_0013F980(4, theNo, 3, theVal, theVal2);
        break;
    case 82:
        D_006E9840.getScene()->func_0013F980(5, theNo, 0, theVal, theVal2);
        break;
    case 83:
        D_006E9840.getScene()->func_0013F980(5, theNo, 2, theVal, theVal2);
        break;
    case 84:
        D_006E9840.getScene()->func_0013F980(5, theNo, 4, theVal, theVal2);
        break;
    case 100:
        D_006E9840.getScene()->func_0013FA50(0, 0, 2, theVal, 0);
        break;
    case 110:
        D_006E9840.getScene()->func_0013FA50(1, theNo, 1, theVal, 0);
        break;
    case 111:
        D_006E9840.getScene()->func_0013FA50(1, theNo, 2, theVal, 0);
        break;
    case 120:
        D_006E9840.getScene()->func_0013FA50(2, theNo, 0, theVal, 0);
        break;
    case 121:
        D_006E9840.getScene()->func_0013FA50(2, theNo, 2, theVal, 0);
        break;
    case 130:
        D_006E9840.getScene()->func_0013FA50(3, theNo, 1, theVal, 0);
        break;
    case 131:
        D_006E9840.getScene()->func_0013FA50(3, theNo, 0, theVal, 0);
        break;
    case 132:
        D_006E9840.getScene()->func_0013FA50(3, theNo, 2, theVal, 0);
        break;
    case 133:
        D_006E9840.getScene()->func_0013FA50(3, theNo, 5, theVal, 0);
        break;
    case 140:
        D_006E9840.getScene()->func_0013FA50(4, theNo, 1, theVal, 0);
        break;
    case 141:
        D_006E9840.getScene()->func_0013FA50(4, theNo, 2, theVal, 0);
        break;
    case 142:
        D_006E9840.getScene()->func_0013FA50(4, theNo, 3, theVal, 0);
        break;
    case 150:
        D_006E9840.getScene()->func_0013FA50(5, theNo, 0, theVal, 0);
        break;
    case 151:
        D_006E9840.getScene()->func_0013FA50(5, theNo, 2, theVal, 0);
        break;
    case 152:
        D_006E9840.getScene()->func_0013FA50(5, theNo, 4, theVal, 0);
        break;
    case 160:
        D_006E9840.getScene()->func_0013FA50(0, 0, 2, theVal, theVal2);
        break;
    case 300:
        D_006E9840.setActorLight(func_001CBE38(&D_007812C0, (unsigned int)theVal), theVal2);
        break;
    case 400:
        func_001C6470(&D_007812C0);
        break;
    case 401:
        func_001C651C(&D_007812C0);
        break;
    case 402: {
        MagScene *scene = &D_006FBD80;
        const MagFogParam *cur = &scene->m_fogBlock.m_cur;
        theVal[0] = cur->m_color[0];
        theVal[1] = cur->m_color[1];
        theVal[2] = cur->m_color[2];
        theVal[3] = cur->m_color[3];
        theVal[4] = cur->m_near;
        theVal[5] = cur->m_min;
        theVal[6] = cur->m_far;
        theVal[7] = cur->m_max;
        break;
    }
    case 403: {
        MagFogParam fog;
        float v;
        v = theVal[0];
        fog.m_color[0] = v;
        v = theVal[1];
        fog.m_color[1] = v;
        v = theVal[2];
        fog.m_color[2] = v;
        v = theVal[3];
        fog.m_color[3] = v;
        v = theVal[4];
        fog.m_near = v;
        v = theVal[5];
        fog.m_min = v;
        v = theVal[6];
        fog.m_far = v;
        v = theVal[7];
        fog.m_max = v;
        if (theVal2 == 0) {
            func_00143D7C(D_006E9840.getScene(), &fog, 0);
        } else {
            TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
            func_001F184C(task, 0xC, &fog, theVal2);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, 0, 1);
        }
        break;
    }
    case 404: {
        MagFogParam fog = *curFog(&D_006FBD80);
        fog.m_near = theVal[0];
        fog.m_min = *(float *)theVal2;
        func_00143D7C(&D_006FBD80, &fog, 0);
        break;
    }
    case 405: {
        MagFogParam fog = *curFog(&D_006FBD80);
        fog.m_far = theVal[0];
        fog.m_max = *(float *)theVal2;
        func_00143D7C(&D_006FBD80, &fog, 0);
        break;
    }
    case 60: {
        TskAttach *task = (TskAttach *)operator new(sizeof(TskAttach));
        func_001F5244(task, (unsigned int)theVal, theVal2, theName);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, 0, 1);
        break;
    }
    case 200:
        if (theVal != 0) {
            D_006FBD80.m_unk2AA84 = 1;
        } else {
            D_006FBD80.m_unk2AA84 = 0;
        }
        break;
    case 201:
        func_001D2724(&D_007812C0, (unsigned int)theVal, theVal2);
        break;
    case 202:
        func_001D2494(&D_007812C0, 2);
        break;
    case 203:
        func_001D25E4(&D_007812C0, 2);
        break;
    case 204:
        func_001D2494(&D_007812C0, 1);
        break;
    case 205:
        func_001D25E4(&D_007812C0, 1);
        break;
    case 206:
        func_001D2494(&D_007812C0, 0);
        break;
    case 207:
        func_001D25E4(&D_007812C0, 0);
        break;
    case 500: {
        const int *arg = (const int *)theVal;
        D_006E9840.func_00117F80(arg[0], arg[1], arg[2], arg[3], arg[4], arg[5], 0);
        break;
    }
    }
    return 0;
}

extern "C" int func_0020660C()
{
    return 0;
}


extern "C" int func_00206614(int arg0, int arg1)
{
    switch (arg0) {
    case 0:
        break;
    case 1:
        D_00725410[0].hide = (arg1 == 0);
        break;
    }
    return 0;
}

extern "C" int func_00206638()
{
    return 0;
}


extern "C" int func_00206640(unsigned int arg0, int arg1, int arg2)
{
    float var_f12;
    register int base4 PS2_REG("$4");
    register int base11 PS2_REG("$11");
    int *field;
    int temp_v0_4;
    int var_a2;
    register int temp_s0 PS2_REG("$16");
    register int temp_v0 PS2_REG("$2");
    register int temp_v0_2 PS2_REG("$2");
    register int temp_v0_3 PS2_REG("$2");

    switch (arg0) {
    case 0x1:
        temp_v0 = (int)&D_006FBD80;
        temp_v0 += offsetof(MagScene, m_camera);
        ((DogEntityEx *)temp_v0)->m_pos.m_x = (float) ((SnVec3 *)arg1)->m_x;
        ((DogEntityEx *)temp_v0)->m_pos.m_y = (float) ((SnVec3 *)arg1)->m_y;
        ((DogEntityEx *)temp_v0)->m_pos.m_z = (float) ((SnVec3 *)arg1)->m_z;
        ((DogEntityEx *)temp_v0)->m_dirty = 1;
        break;
    case 0x2:
        temp_s0 = (int)&D_006FBD80;
        temp_s0 += offsetof(MagScene, m_camera);
        ((DogEntityEx *)temp_s0)->m_rot.m_x = (float) ((SnVec3 *)arg1)->m_x;
        ((DogEntityEx *)temp_s0)->m_rot.m_y = (float) ((SnVec3 *)arg1)->m_y;
        ((DogEntityEx *)temp_s0)->m_rot.m_z = (float) ((SnVec3 *)arg1)->m_z;
        ((DogEntityEx *)temp_s0)->normalizeRot();
        ((DogEntityEx *)temp_s0)->m_dirty = 1;
        break;
    case 0x3:
        temp_v0_2 = (int)&D_006FBD80;
        temp_v0_2 += offsetof(MagScene, m_camera);
        ((SnVec3 *)arg1)->m_x = (float) ((DogEntityEx *)temp_v0_2)->m_pos.m_x;
        ((SnVec3 *)arg1)->m_y = (float) ((DogEntityEx *)temp_v0_2)->m_pos.m_y;
        ((SnVec3 *)arg1)->m_z = (float) ((DogEntityEx *)temp_v0_2)->m_pos.m_z;
        break;
    case 0x4:
        temp_v0_3 = (int)&D_006FBD80;
        temp_v0_3 += offsetof(MagScene, m_camera);
        ((SnVec3 *)arg1)->m_x = (float) ((DogEntityEx *)temp_v0_3)->m_rot.m_x;
        ((SnVec3 *)arg1)->m_y = (float) ((DogEntityEx *)temp_v0_3)->m_rot.m_y;
        ((SnVec3 *)arg1)->m_z = (float) ((DogEntityEx *)temp_v0_3)->m_rot.m_z;
        break;
    case 0x5:
        base4 = (int)&D_006FBD80;
        ((MagScene *)base4)->getCamera()->func_0010FC08(((SnVec3 *)arg1)->m_x);
        break;
    case 0x6:
        base4 = (int)&D_006FBD80;
        ((SnVec3 *)arg1)->m_x = ((MagScene *)base4)->getCamera()->func_0010FBD4();
        break;
    case 0x7:
        if (!((*(int *)&D_007A3208) & 0x20000)) {
            var_f12 = (float)(unsigned int)arg1;
            base4 = (int)&D_006E9840;
            func_0013D240(((MagSystem *)base4)->getScene(), var_f12);
        }
        break;
    case 0x8:
        temp_s0 = (int)&D_007812C0;
        ((GamMan *)temp_s0)->m_cameraTarget = func_001CBE38((GamMan *)temp_s0, (unsigned int) arg1);
        break;
    case 0xA:
        var_a2 = 0;
        func_001C7210(&D_007812C0, arg1, var_a2, 0);
        break;
    case 0xB:
        var_a2 = arg2 & 0xFFFF;
        func_001C7210(&D_007812C0, arg1, var_a2, 0);
        break;
    case 0x14:
        func_001C5FFC(&D_007812C0);
        break;
    case 0x15:
        func_001C621C(&D_007812C0);
        break;
    case 0x32:
        temp_v0_4 = (int)operator new(0xC0);
        func_001FBC0C((TskCamera *)temp_v0_4, arg2, (void *)arg1);
        base11 = (int)&D_007812C0;
        base11 += offsetof(GamMan, m_camTaskID);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)temp_v0_4, 0, (int *)base11, 0x11);
        break;
    case 0x33:
        temp_v0 = (int)&D_007812C0;
        field = &((GamMan *)temp_v0)->m_camTaskID;
        if (func_001E7D7C(&D_007A3D80, *field) != 0) {
            func_001E7724(&D_007A3D80, *field);
            *field = -1;
        }
        break;
    case 0: default: break;
    }
    return 0;
}

extern "C" int func_00206944()
{
    return 0;
}


struct GamScriptBlock;
extern "C" void func_001C5BF4(GamMan *, int);
extern "C" void func_001C98B8(GamMan *);
extern "C" void func_001357B0(MagScene *, int, int);
extern "C" void func_001E17B4(GamSndMan *, int);
extern "C" void func_001C82F8(GamMan *, unsigned short, int);
extern "C" void func_001CFB38(GamMan *, int);
extern "C" void func_001CBDFC(GamMan *, int, GamScriptBlock *);
extern "C" void func_00131184(MagScene *, int, int, int);
extern "C" void func_001C3D38(GamMan *);
extern "C" void func_001DEAAC(GamTrgMan *);
extern "C" void func_001DEA40(GamTrgMan *);
extern "C" int func_001E7D7C(GamTaskMan *, int);
extern "C" void func_001E7724(GamTaskMan *, int);
extern "C" void func_001F4184(TskSysFunc *, int, int, int);
extern "C" int func_001C8F7C(GamMan *, unsigned short, int);
extern "C" void func_001C8598(GamMan *, unsigned short, int);
extern "C" int func_001C8AE8(GamMan *, unsigned short, int);
extern "C" void func_001C7A4C(GamMan *, unsigned short);
extern "C" int func_001F83F4(const char *, int *, int);
extern "C" void func_001F8CEC(const char *);
extern "C" void func_001CD404(GamMan *);
extern "C" void func_00135CAC(MagScene *, const char *);
extern "C" void func_00135D58(MagScene *, float, int);
extern "C" void func_00135DCC(MagScene *);
extern int D_00727BD0;
extern int D_007A3624;
extern int D_007B2048[];

// Accessors: the game works these addresses out from the GamMan each time.
static inline int *seqEvtTaskID(GamMan *g) { return &g->m_seqEvtTaskID; }
static inline int *sysTaskID(GamMan *g) { return &g->m_sysTaskID; }
static inline void setPCPosAMJ(GamMan *g, const float *pos) { vu0CopyVector(g->m_pcPosAMJ, pos); }
// Script command to the system: change map (1-9, 22), items (10-13, 60-68),
// the script hooks (50-53), scenes (70-72), vibration (90), the frame effects.
extern "C" int func_0020694C(unsigned int theCmd, int theArg1, int theArg2, int theArg3)
{
    int param[16];
    int fade[4];

    switch (theCmd) {
    case 0:
        break;
    case 1:
        if (D_007812C0.func_001D1A48()) return 0;
        func_001C6A40(&D_007812C0, 0x100000);
        D_007812C0.m_sysFlg |= 0x400;
        func_001C5BF4(&D_007812C0, 1);
        func_001357B0(D_006E9840.getScene(), 0x10000, 0);
        break;
    case 2:
        if (D_007812C0.func_001D1A48()) return 0;
        func_001C6A40(&D_007812C0, 0x100000);
        D_007812C0.m_sysFlg |= 0x400;
        func_001C98B8(&D_007812C0);
        func_001C5BF4(&D_007812C0, 2);
        func_001357B0(D_006E9840.getScene(), 0x10001, 0);
        break;
    case 3:
        if (D_007812C0.func_001D1A48()) return 0;
        func_001C6A40(&D_007812C0, 0x100000);
        D_007812C0.m_sysFlg |= 0x400;
        func_001C5BF4(&D_007812C0, 1);
        func_001357B0(D_006E9840.getScene(), 0x10003, 0);
        break;
    case 4:
        if (D_007812C0.func_001D1A48()) return 0;
        func_001C6A40(&D_007812C0, 0x100000);
        D_007812C0.m_sysFlg |= 0x400;
        func_001357B0(D_006E9840.getScene(), 0x10004, 0);
        break;
    case 5:
        if (D_007812C0.func_001D1A48()) return 0;
        func_001C6A40(&D_007812C0, 0x100000);
        D_007812C0.m_sysFlg |= 0x400;
        func_001C5BF4(&D_007812C0, 1);
        func_001357B0(D_006E9840.getScene(), 0x10002, 0);
        break;
    case 6:
        if (D_007812C0.func_001D1A48()) return 0;
        func_001C6A40(&D_007812C0, 0x100000);
        D_007812C0.m_sysFlg |= 0x400;
        func_001357B0(D_006E9840.getScene(), 0x10006, 0);
        break;
    case 7:
        if (!(theArg1 > 0x20000 && theArg1 < 0x800000)) return 0;
        if (D_007812C0.func_001D1A48()) return 0;
        func_001C6A40(&D_007812C0, 0x100000);
        D_007812C0.m_sysFlg |= 0x400;
        func_001E17B4(D_007812C0.getGamSnd(), 0);
        func_001357B0(D_006E9840.getScene(), theArg1, 0);
        break;
    case 9:
        if (D_007812C0.func_001D1A48()) return 0;
        func_001C6A40(&D_007812C0, 0x100000);
        D_007812C0.m_sysFlg |= 0x400;
        func_001357B0(D_006E9840.getScene(), theArg1, 0);
        break;
    case 10:
        func_001C7E40(&D_007812C0, (unsigned short)theArg1, 0);
        break;
    case 12:
        return func_001C8A28(&D_007812C0, (unsigned short)theArg1, 0);
    case 11:
        func_001C82F8(&D_007812C0, theArg1, 1);
        break;
    case 13:
        func_001C82F8(&D_007812C0, theArg1, 0);
        break;
    case 14:
        return D_007812C0.func_001D1A48() != 0;
    case 15:
        if (D_007B205C->m_unk5C != 0) return D_007B205C->m_unk5C;
        return D_00727BD0;
    case 16: {
        unsigned short uid = theArg1;
        func_001C7E40(&D_007812C0, uid, 0);
        param[0] = uid;
        func_001CFB38(&D_007812C0, D_006E9840.getScene()->func_0013F280(0x11, param, 1));
        break;
    }
    case 17:
        func_001C7E40(&D_007812C0, (unsigned short)theArg1, theArg2);
        break;
    case 19:
        func_001C8414(&D_007812C0, (unsigned short)theArg1);
        break;
    case 18: {
        fade[0] = theArg1;
        fade[1] = theArg2;
        fade[2] = theArg3;
        TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
        func_001F184C(task, 0x13, fade, 0);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, seqEvtTaskID(&D_007812C0), 0x11);
        break;
    }
    case 20:
        func_001CBDFC(&D_007812C0, theArg1, (GamScriptBlock *)theArg2);
        break;
    case 21:
        D_007A3624 = theArg1;
        break;
    case 8:
    case 22:
        func_00131184(D_006E9840.getScene(), 0, 7, 0);
        func_001357B0(D_006E9840.getScene(), 0x10005, 0);
        break;
    case 25:
        return func_001C8A28(&D_007812C0, (unsigned short)theArg1, 1);
    case 30:
        D_007B2048[theArg1] = theArg2;
        break;
    case 31:
        func_001C3D38(&D_007812C0);
        break;
    case 33:
        func_001DEAAC(D_007812C0.getTrgMan());
        break;
    case 34: {
        if (func_0017EA44(&D_00298EE0, theArg1)) {
            if (!D_007812C0.chkSysFlg2(0x2000)) {
                if (D_007812C0.chkSysFlg2(0x4000)) {
                    D_007812C0.unsetSysFlg2(0x4000);
                } else {
                    int *taskID = sysTaskID(&D_007812C0);
                    if (func_001E7D7C(&D_007A3D80, *taskID)) {
                        func_001E7724(&D_007A3D80, *taskID);
                        *taskID = -1;
                    }
                }
            }
        }
        TskSysFunc *task = (TskSysFunc *)operator new(sizeof(TskSysFunc));
        func_001F4184(task, 1, 0, theArg1);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, sysTaskID(&D_007812C0), 0x11);
        break;
    }
    case 41:
        func_001DEA40(D_007812C0.getTrgMan());
        break;
    case 42: {
        int mot = D_007812C0.m_pcLastMot;
        if (mot == func_001330F4(D_006E9840.getScene(), D_007812C0.getPcChrNo())) return 0xCCCCCCCC;
        func_001C65E8(&D_007812C0, 4);
        break;
    }
    case 50:
        D_007812C0.m_callBackMenu[1] = theArg1;
        D_007812C0.m_callBackMenu[0] = theArg2;
        break;
    case 51:
        D_007812C0.m_callBackSeqEvt[1] = theArg1;
        D_007812C0.m_callBackSeqEvt[0] = theArg2;
        break;
    case 52:
        D_007812C0.m_jumpAreaAct[1] = theArg1;
        D_007812C0.m_jumpAreaAct[0] = theArg2;
        break;
    case 53:
        D_007812C0.m_callBackEhon[1] = theArg1;
        D_007812C0.m_callBackEhon[0] = theArg2;
        D_007B205C->m_unk190 = theArg3;
        break;
    case 60:
        return func_001C8CA4(&D_007812C0, 0, theArg1);
    case 62:
        return func_001C8F7C(&D_007812C0, theArg1, theArg2);
    case 61:
        return func_001C8F7C(&D_007812C0, theArg1, 0);
    case 63:
        return func_001C94D8(&D_007812C0, theArg1, 1);
    case 64:
        return func_001C94D8(&D_007812C0, theArg1, 0);
    case 65:
        func_001C8598(&D_007812C0, theArg1, theArg2);
        break;
    case 66:
        return func_001C8AE8(&D_007812C0, theArg1, 1);
    case 67:
        func_001C7A4C(&D_007812C0, 0xA00);
        break;
    case 68:
        func_001C7A4C(&D_007812C0, D_007812C0.getPcEquipItem());
        break;
    case 70:
        return func_001F83F4((const char *)theArg1, (int *)theArg2, 1);
    case 71:
        func_001F83F4((const char *)theArg1, (int *)theArg2, 0);
        break;
    case 72:
        func_001F8CEC((const char *)theArg1);
        break;
    case 80:
        func_001C6CCC(&D_007812C0, theArg1, (void *)theArg2);
        break;
    case 90:
        if ((unsigned int)theArg1 <= 60) D_006E9840.vibrate(theArg1);
        else D_006E9840.vibrate(15);
        break;
    case 101: {
        TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
        func_001F184C(task, 7, (void *)theArg1, 0);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, seqEvtTaskID(&D_007812C0), 0x11);
        break;
    }
    case 102:
        func_001CD404(&D_007812C0);
        break;
    case 103:
        setPCPosAMJ(&D_007812C0, (const float *)theArg1);
        break;
    case 200:
        func_00135CAC(D_006E9840.getScene(), (const char *)theArg1);
        break;
    case 201:
        func_00135D58(D_006E9840.getScene(), *(float *)theArg1, theArg2);
        break;
    case 202:
        func_00135DCC(D_006E9840.getScene());
        break;
    case 300: {
        TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
        func_001F184C(task, 0xF, (void *)theArg1, 0x1E);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, seqEvtTaskID(&D_007812C0), 0x11);
        break;
    }
    case 301: {
        TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
        func_001F184C(task, 0x10, 0, 0x1E);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, seqEvtTaskID(&D_007812C0), 0x11);
        break;
    }
    case 32:
    case 40:
    case 302:
        break;
    case 999: {
        int *taskID = seqEvtTaskID(&D_007812C0);
        if (func_001E7D7C(&D_007A3D80, *taskID)) {
            func_001E7724(&D_007A3D80, *taskID);
            *taskID = -1;
        }
        break;
    }
    }
    return 0;
}

static inline unsigned short loadingPadBit(unsigned short value, int bit) { return (value >> bit) & 1; }
extern "C" unsigned int func_002076CC(unsigned int arg0, int arg1, int *arg2)
{
    float x, y;
    MagSystem *sys = &D_006E9840;
    MagSystemPad *ref = &sys->m_pad_ref[0];
    ref->m_pad->getStick(&x, &y);
    BedPad *pad = ref->m_pad;
    int state = pad->m_dpadRepeat;
    switch (arg0) {
    case 0: return (pad->m_press >> 0) & 1;
    case 1: return (pad->m_press >> 1) & 1;
    case 2: return (pad->m_press >> 2) & 1;
    case 3: return (pad->m_press >> 3) & 1;
    case 8: return (pad->m_press >> 8) & 1;
    case 9: return (pad->m_press >> 9) & 1;
    case 10: return (pad->m_press >> 10) & 1;
    case 11: return (pad->m_press >> 11) & 1;
    case 12: return (pad->m_press >> 12) & 1;
    case 13: return (pad->m_press >> 14) & 1;
    case 14: return (pad->m_press >> 13) & 1;
    case 15: return (pad->m_press >> 15) & 1;
    case 16: return (pad->m_repeat >> 0) & 1;
    case 17: return (pad->m_repeat >> 1) & 1;
    case 18: return (pad->m_repeat >> 2) & 1;
    case 19: return (pad->m_repeat >> 3) & 1;
    case 24: return (pad->m_repeat >> 8) & 1;
    case 25: return (pad->m_repeat >> 9) & 1;
    case 26: return (pad->m_repeat >> 10) & 1;
    case 27: return (pad->m_repeat >> 11) & 1;
    case 28: return (pad->m_repeat >> 12) & 1;
    case 29: return (pad->m_repeat >> 14) & 1;
    case 30: return (pad->m_repeat >> 13) & 1;
    case 31: return (pad->m_repeat >> 15) & 1;
    case 4: return x < -0.5f;
    case 5: return y > 0.5f;
    case 6: return x > 0.5f;
    case 7: return y < -0.5f;
    case 20: return (state >> 4) & 1;
    case 21: return (state >> 5) & 1;
    case 22: return (state >> 6) & 1;
    case 23: return (state >> 7) & 1;
    case 64: return (pad->m_press & arg1) == arg1;
    case 65: return (pad->m_trigger & arg1) == arg1;
    case 66: {
        unsigned short press = pad->m_press;
        unsigned int bits;
        if (loadingPadBit(press, 0) || loadingPadBit(bits = press, 1) || loadingPadBit(bits, 2) || loadingPadBit(bits, 3) || loadingPadBit(bits, 4) || loadingPadBit(bits, 5) || loadingPadBit(bits, 6) || loadingPadBit(bits, 7) || loadingPadBit(bits, 8) || loadingPadBit(bits, 9) || loadingPadBit(bits, 10) || loadingPadBit(bits, 11) || loadingPadBit(bits, 12) || loadingPadBit(bits, 14) || loadingPadBit(bits, 13) || loadingPadBit(bits, 15)) {
            return 1;
        }
        return 0;
    }
    case 128:
        if (arg1 == 0) {
            if (arg2 != 0) {
                register float scale PS2_REG("$f2") = 128.0f;
                arg2[0] = (int)(x * scale);
                arg2[1] = (int)(y * scale);
            }
        } else {
            arg2[0] = (int)pad->getRightX() << 7;
            arg2[1] = (int)ref->m_pad->getRightY() << 7;
        }
        if (arg2[0] || arg2[1]) {
            return 1;
        }
        return 0;
    default:
        return 0;
    }
    return 0;
}

// NON_MATCHING: 8/393 differ, 8 edits (the second vector's x store in cases 51, 52, 54, 55)
#ifdef NON_MATCHING
extern "C" float func_0026CB00(float, float);   // atan2f
extern "C" float func_0026CB18(float, float);   // fmodf
extern "C" int rand();

// A vector for the VU0 library calls, made from a script's three floats.
struct ALIGNED(8) ScrVec {
    float x;
    float y;
    float z;
    float w;
};

static inline ScrVec makeScrVec(int theSrc)
{
    ScrVec v;
    v.x = ((const float *)theSrc)[0];
    v.y = ((const float *)theSrc)[1];
    v.z = ((const float *)theSrc)[2];
    *(int *)&v.w = 0;
    return v;
}

static inline ScrVec randScrVec()
{
    ScrVec v;
    v.x = (float)rand() - 1073741760.0f;
    v.y = (float)rand() - 1073741760.0f;
    v.z = (float)rand() - 1073741760.0f;
    v.w = 0.0f;
    return v;
}

static inline void storeScrVec(float *theDst, const ScrVec &theSrc)
{
    theDst[0] = theSrc.x;
    theDst[1] = theSrc.y;
    theDst[2] = theSrc.z;
    theDst[3] = theSrc.w;
}

// Script command: arithmetic on floats and vectors (theCmd picks which).
// theOut is where the result goes, or the angle of the sine and cosine.
extern "C" int func_00207AE8(unsigned int theCmd, int theOut, int theA, int theB, int theC)
{
    switch (theCmd) {
    case 0:
        break;
    case 1:
        *(float *)theA = sinf(*(float *)&theOut * 3.1415926535897932384626433832795 / 180.0);
        break;
    case 2:
        *(float *)theA = cosf(*(float *)&theOut * 3.1415926535897932384626433832795 / 180.0);
        break;
    case 3:
        *(float *)theA = sinf(*(float *)&theOut);
        break;
    case 4:
        *(float *)theA = cosf(*(float *)&theOut);
        break;
    case 5:
        *(float *)theOut = func_0026CB00(*(float *)theA, *(float *)theB);
        break;
    case 10:
        *(float *)theOut = *(float *)theA + *(float *)theB;
        break;
    case 11:
        *(float *)theOut = *(float *)theA - *(float *)theB;
        break;
    case 12:
        *(float *)theOut = *(float *)theA / *(float *)theB;
        break;
    case 13:
        *(float *)theOut = *(float *)theA * *(float *)theB;
        break;
    case 20:
        *(int *)theOut = (int)*(float *)theA;
        break;
    case 21:
        *(float *)theOut = (float)*(int *)theA;
        break;
    case 30:
        *(float *)theOut = sqrtf(*(float *)theA + *(float *)theB);
        break;
    case 50: {
        float *out = (float *)theOut;
        ScrVec v;
        float angle = *(float *)theC;
        v.x = cosf(angle) * ((float *)theB)[0] + sinf(angle) * ((float *)theB)[2] + ((float *)theA)[0];
        v.y = ((float *)theB)[1] + ((float *)theA)[1];
        v.z = -sinf(angle) * ((float *)theB)[0] + cosf(angle) * ((float *)theB)[2] + ((float *)theA)[2];
        out[0] = v.x;
        out[1] = v.y;
        out[2] = v.z;
        break;
    }
    case 51: {
        float *out = (float *)theOut;
        ScrVec unused;
        ScrVec v;
        ScrVec a = makeScrVec(theA);
        ScrVec b = makeScrVec(theB);
        sceVu0AddVector(&v.x, &a.x, &b.x);
        out[0] = v.x;
        out[1] = v.y;
        out[2] = v.z;
        out[3] = v.w;
        break;
    }
    case 52: {
        float *out = (float *)theOut;
        ScrVec v;
        ScrVec a = makeScrVec(theA);
        ScrVec b = makeScrVec(theB);
        sceVu0SubVector(&v.x, &a.x, &b.x);
        out[0] = v.x;
        out[1] = v.y;
        out[2] = v.z;
        out[3] = v.w;
        break;
    }
    case 53: {
        float *out = (float *)theOut;
        ScrVec v;
        ScrVec a = makeScrVec(theA);
        sceVu0Normalize(&v.x, &a.x);
        out[0] = v.x;
        out[1] = v.y;
        out[2] = v.z;
        out[3] = v.w;
        break;
    }
    case 54: {
        ScrVec a = makeScrVec(theOut);
        ScrVec b = makeScrVec(theA);
        *(float *)theOut = sceVu0InnerProduct(&a.x, &b.x);
        break;
    }
    case 55: {
        float *out = (float *)theOut;
        ScrVec v;
        ScrVec a = makeScrVec(theA);
        ScrVec b = makeScrVec(theB);
        sceVu0OuterProduct(&v.x, &a.x, &b.x);
        out[0] = v.x;
        out[1] = v.y;
        out[2] = v.z;
        out[3] = v.w;
        break;
    }
    case 56: {
        float *out = (float *)theOut;
        *out = sqrtf(((float *)theA)[0] * ((float *)theA)[0] + ((float *)theA)[1] * ((float *)theA)[1] + ((float *)theA)[2] * ((float *)theA)[2]);
        break;
    }
    case 57: {
        float *out = (float *)theOut;
        ScrVec v;
        ScrVec a = makeScrVec(theA);
        sceVu0ScaleVectorXYZ(&v.x, &a.x, *(float *)theB);
        out[0] = v.x;
        out[1] = v.y;
        out[2] = v.z;
        out[3] = v.w;
        break;
    }
    case 58: {
        float *out = (float *)theOut;
        out[0] = ((float *)theA)[0];
        out[1] = ((float *)theA)[1];
        out[2] = ((float *)theA)[2];
        out[3] = ((float *)theA)[3];
        break;
    }
    case 59: {
        float *out = (float *)theOut;
        out[0] = ((float *)theA)[0];
        out[1] = ((float *)theB)[0];
        out[2] = ((float *)theC)[0];
        out[3] = 0.0f;
        break;
    }
    case 60: {
        float *out = (float *)theOut;
        *out = func_0026CB18(*(float *)theA, 6.2831852f);
        break;
    }
    case 61: {
        float *out = (float *)theOut;
        ScrVec v = randScrVec();
        sceVu0Normalize(&v.x, &v.x);
        out[0] = v.x;
        out[1] = v.y;
        out[2] = v.z;
        out[3] = v.w;
        break;
    }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/system/sysnowloading", func_00207AE8);
#endif

INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", D_00300598);

INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", D_003005A0);

INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", D_003005A8);

INCLUDE_RODATA("asm/nonmatchings/system/sysnowloading", D_003005B0);

extern "C" int func_0020810C(unsigned int arg0, unsigned int arg1, int arg2)
{
    struct { unsigned int sp0; } stack;
    register GamMan *base4 PS2_REG("$4");
    register GamMan *base3 PS2_REG("$3");
    register GamMan *base2 PS2_REG("$2");
    register unsigned int mask4 PS2_REG("$4");
    int temp_v1;
    int temp_v1_2;
    register int var_v0 PS2_REG("$2");
    int var_v1;
    ObjStat *var_v0_2;

    stack.sp0 = arg1;
    switch (arg0) {
    case 1:
        func_001C65E8(&D_007812C0, stack.sp0);
        break;
    case 2:
        func_001C6A40(&D_007812C0, stack.sp0);
        if (stack.sp0 == 0x100000) {
            return 0xCCCCCCCD;
        }
        break;
    case 4:
        func_001CB384(&D_007812C0, stack.sp0);
        break;
    case 5:
        func_001CB424(&D_007812C0, stack.sp0);
        break;
    case 3:
    case 6:
        func_001CB24C(&D_007812C0, stack.sp0);
        break;
    case 7:
        temp_v1 = ((stack.sp0 >> 5) * sizeof(D_007B2060->m_words[0])) + (int)D_007B2060->m_words;
        (*(int *)temp_v1) |= 1 << (stack.sp0 & 0x1F);
        break;
    case 8:
        temp_v1_2 = ((stack.sp0 >> 5) * sizeof(D_007B2060->m_words[0])) + (int)D_007B2060->m_words;
        (*(int *)temp_v1_2) &= ~(1 << (stack.sp0 & 0x1F));
        break;
    case 9:
        D_007B205C->m_unk174 = stack.sp0;
        func_001C6F08(&D_007812C0, 0x1B, &stack);
        break;
    case 10:
        var_v0 = (*(int *)&D_007A3208);
        return (var_v0 & stack.sp0) != 0;
    case 11:
        return (*(int *)&D_007A3210);
    case 12:
        base2 = &D_007812C0;
        mask4 = stack.sp0;
        base2->m_sysFlg2 = (int) (base2->m_sysFlg2 | mask4);
        break;
    case 13:
        base4 = &D_007812C0;
        base4->m_sysFlg2 = (int) (base4->m_sysFlg2 & ~stack.sp0);
        break;
    case 14:
        var_v0 = (int)D_007A320C;
        return (var_v0 & stack.sp0) != 0;
    case 20:
        func_001C53E0(&D_007812C0, stack.sp0);
        break;
    case 21:
        base3 = &D_007812C0;
        base3->m_pcCostume = stack.sp0;
        base3->m_pcCostume2 = arg2;
        base3->m_sysFlg2 = (int) (base3->m_sysFlg2 | 0x10000000);
        break;
    case 30:
        var_v1 = 0;
        var_v0_2 = D_007A3350;
        goto block_21;
    case 31:
        var_v1 = 0;
        var_v0_2 = D_007A3354;
block_21:
        if (var_v0_2 != 0) {
            var_v1 = var_v0_2->m_oid;
        }
        return var_v1;
    case 0: default: break;
    }
    return 0;
}

extern "C" int func_00208394()
{
    return 0;
}



extern "C" int func_0020839C(unsigned int arg0, GamTrgElem *arg1, unsigned int arg2)
{
    register GamMan *gm PS2_REG("$4");

    switch (arg0) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5: {
        int flg = arg1->m_flg | 0x3000000;
        arg1->m_flg = flg;
        if (flg & 0x103) {
            if (arg1->m_minX > arg1->m_maxX) {
                float tmp = arg1->m_minX;
                arg1->m_minX = arg1->m_maxX;
                arg1->m_maxX = tmp;
            }
            if (arg1->m_minZ > arg1->m_maxZ) {
                float tmp = arg1->m_minZ;
                arg1->m_minZ = arg1->m_maxZ;
                arg1->m_maxZ = tmp;
            }
        }
        switch (arg0) {
        case 1:
            gm = &D_007812C0;
            func_001DD5E8((GamTrgMan *)gm->m_trg, arg1, 0, -1);
            break;
        case 2:
            gm = &D_007812C0;
            func_001DD5E8((GamTrgMan *)gm->m_trg, arg1, 1, -1);
            break;
        case 3:
            gm = &D_007812C0;
            func_001DD5E8((GamTrgMan *)gm->m_trg, arg1, 1, 0);
            break;
        case 4:
            gm = &D_007812C0;
            func_001DD5E8((GamTrgMan *)gm->m_trg, arg1, 1, 1);
            break;
        case 5:
            gm = &D_007812C0;
            func_001DD5E8((GamTrgMan *)gm->m_trg, arg1, 1, 2);
            break;
        }
        break;
    }
    case 10:
        gm = &D_007812C0;
        func_001DE4E4((GamTrgMan *)gm->m_trg);
        break;
    case 11:
        gm = &D_007812C0;
        func_001DDC80((GamTrgMan *)gm->m_trg);
        break;
    case 30:
        gm = &D_007812C0;
        func_001DE6FC((GamTrgMan *)gm->m_trg, (int)arg1, arg2);
        break;
    case 0:
    default:
        break;
    }
    return 0;
}

extern "C" int func_00208508()
{
    return 0;
}


extern "C" int func_00208510()
{
    return 0;
}


extern "C" int func_00208518(unsigned int arg0, int arg1, int arg2, int arg3, int arg4)
{
    register int base11 PS2_REG("$11");

    switch (arg0) {
    case 1: {
        int params[4];
        int p;
        params[0] = arg1;
        params[1] = arg2;
        params[2] = arg3;
        params[3] = arg4;
        p = (int)operator new(0x80);
        func_001F184C((TskFrameFunc *)p, 8, (void *)((int)params), 0);
        base11 = (int)&D_007812C0;
        base11 += 0x222AC;
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)p, 0, (int *)base11, 0x11);
        break;
    }
    case 2: {
        int params[4];
        int p;
        params[0] = arg1;
        params[1] = arg2;
        params[2] = arg3;
        params[3] = arg4;
        p = (int)operator new(0x80);
        func_001F184C((TskFrameFunc *)p, 8, (void *)((int)params), 0);
        base11 = (int)&D_007812C0;
        base11 += 0x222A4;
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)p, 0, (int *)base11, 0x11);
        break;
    }
    case 0:
    case 3:
    case 4:
    case 5:
    default:
        break;
    }
    return 0;
}

void printFreeMem();                    // unk/TskCamera.cpp
extern "C" int func_00208640(unsigned int arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5)
{
    printFreeMem();
    switch (arg0) {
    case 2:
        func_001CA0D4(&D_007812C0, arg1, 2);
        break;
    case 3:
        func_001CA8E8(&D_007812C0, arg1, arg2, 0xFFFF, 0, -1, 1);
        break;
    case 4: {
        GamMan *man = &D_007812C0;
        unsigned int uid = arg1 & 0xFFFF;
        unsigned short oid;
        func_001DC48C(man->getUnqMan(), uid, 0xF, &oid);
        if (oid != 0xFFFF) {
            func_001CA8E8(man, oid, arg2, uid, 0, -1, 1);
        } else {
            func_001CC250(man, -1, arg2, uid, 0, 0);
        }
        break;
    }
    case 5: {
        GamMan *man = &D_007812C0;
        unsigned int uid = arg1 & 0xFFFF;
        unsigned short oid;
        func_001DC48C(man->getUnqMan(), uid, 0xF, &oid);
        if (oid != 0xFFFF) {
            func_001CA8E8(man, oid, arg2, uid, arg3, -1, 1);
        } else {
            func_001CC250(man, -1, arg2, uid, arg3, 0);
        }
        break;
    }
    case 6: {
        GamMan *man = &D_007812C0;
        unsigned int uid = arg1 & 0xFFFF;
        unsigned short oid;
        func_001DC48C(man->getUnqMan(), uid, 0xF, &oid);
        if (oid != 0xFFFF) {
            func_001CA8E8(man, oid, arg2, uid, arg4, arg3, 1);
        } else {
            func_001CC250(man, -1, arg2, uid, arg4, arg3);
        }
        break;
    }
    case 7: {
        GamMan *man = &D_007812C0;
        unsigned int uid = arg1 & 0xFFFF;
        unsigned short oid;
        func_001DC48C(man->getUnqMan(), uid, 0xF, &oid);
        if (arg3 != 0xFFFF) {
            func_001CA8E8(man, oid, arg2, uid, arg5, arg4, 1);
        } else {
            func_001CC250(man, -1, arg2, uid, arg5, arg4);
        }
        break;
    }
    case 8: {
        GamMan *man = &D_007812C0;
        unsigned int uid = arg1 & 0xFFFF;
        unsigned short oid;
        SysNowLoadSpawnArgs *args = (SysNowLoadSpawnArgs *)arg5;
        func_001DC48C(man->getUnqMan(), uid, 0xF, &oid);
        func_001CC560(man, oid, arg2, args->m_args[0], args->m_args[1], args->m_args[2], args->m_args[3], args->m_args[4], (float)args->m_unk1C, args->m_unk18, uid, (const float *)arg4, args->m_unk00);
        break;
    }
    case 9:
        func_001CA72C(&D_007812C0, arg1, (const char *)arg2, -1, arg3, 0xFFFF, arg4, -1);
        break;
    case 10:
        func_001CA0D4(&D_007812C0, arg1, 3);
        break;
    case 12:
        func_001CA0DC(&D_007812C0, (const char *)arg1, arg2, 2);
        break;
    case 13:
        func_001CA0DC(&D_007812C0, (const char *)arg1, arg2, 3);
        break;
    case 14:
        func_001CAD88(&D_007812C0, arg1 & 0xFFFF, arg2, arg3, 1);
        break;
    case 15:
        func_001CAD88(&D_007812C0, arg1 & 0xFFFF, 0, arg2, 1);
        break;
    case 20:
        func_001C4F38(&D_007812C0, arg1);
        break;
    case 35:
        func_001CA72C(&D_007812C0, arg5, (const char *)arg1, 9, arg3, arg2, 0, -1);
        break;
    case 36: {
        GamMan *man = &D_007812C0;
        unsigned int uid = arg2 & 0xFFFF;
        unsigned short oid;
        func_001DC48C(man->getUnqMan(), uid, 0xF, &oid);
        func_001CA8E8(man, oid, arg3, uid, arg4, D_007B205C->m_unkB8, 1);
        break;
    }
    case 50:
        func_001CA8E8(&D_007812C0, arg1, arg2, arg3, 0, -1, 1);
        break;
    case 100: {
        GamMan *man = &D_007812C0;
        if (func_001E7D7C(&D_007A3D80, man->m_bgLoadTaskID) == 0) {
            func_001CD7C0(man, arg1);
        }
        break;
    }
    case 200: {
        GamMan *man = &D_007812C0;
        unsigned int oid = func_001CA72C(man, arg1, (const char *)arg2, arg1 >> 10, 0, 0xFFFF, arg3, -1);
        D_007B205C->m_unk188 = oid;
        if (arg4 != 0) {
            func_001D024C(man, oid, *(float *)arg4);
        }
        break;
    }
    case 0:
    case 204:
    default:
        return 0;
    }
    return 0;
}

extern "C" int func_00208B10(unsigned int arg0, int arg1)
{
    switch (arg0) {
    case 0:
        break;
    case 1:
        func_001CB01C(&D_007812C0, 2);
        break;
    case 2:
        func_001CB01C(&D_007812C0, 3);
        break;
    case 3:
        func_001CCC30(&D_007812C0, arg1);
        break;
    case 10:
        func_001CB01C(&D_007812C0, 0);
        break;
    case 20:
        func_001C4F70(&D_007812C0, arg1);
        break;
    case 30:
        break;
    }
    return 0;
}

extern "C" void func_001CD044(GamMan *, int, int, int, int, int);

// The change of area a frame task is asked to make (func_001F184C, kind 11).
struct ScrJumpArg {
    int m_area;                         // +0x00
    int m_act;                          // +0x04
    int m_unk08;                        // +0x08
    int m_unk0C;                        // +0x0C
};

// Script command: change the area (theCmd picks how).
extern "C" int func_00208B98(unsigned int theCmd, int theArg, int theArg2)
{
    unsigned int *act;
    switch (theCmd) {
    case 0:
        break;
    case 1: {
        if (D_007812C0.chkSysFlg(0x800) && func_001E7D7C(&D_007A3D80, D_007812C0.m_bgLoadTaskID) != 0) {
            return 0xCCCCCCCC;
        }
        GamMan *man = &D_007812C0;
        act = man->m_jumpAreaAct;
        if (act[1] != 0) {
            ScrJumpArg arg;
            arg.m_area = act[0];
            arg.m_act = act[1];
            arg.m_unk08 = theArg;
            arg.m_unk0C = 0xCCCCCCCC;
            TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
            func_001F184C(task, 0xB, &arg, 0);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, 0, 1);
        } else {
            func_001CD044(man, 2, theArg, 0, -1, 0xCCCCCCCC);
        }
        break;
    }
    case 2: {
        if (D_007812C0.chkSysFlg(0x800) && func_001E7D7C(&D_007A3D80, D_007812C0.m_bgLoadTaskID) != 0) {
            return 0xCCCCCCCC;
        }
        GamMan *man = &D_007812C0;
        act = man->m_jumpAreaAct;
        if (act[1] != 0) {
            ScrJumpArg arg;
            arg.m_area = act[0];
            arg.m_act = act[1];
            arg.m_unk08 = theArg;
            arg.m_unk0C = theArg2;
            TskFrameFunc *task = (TskFrameFunc *)operator new(sizeof(TskFrameFunc));
            func_001F184C(task, 0xB, &arg, 0);
            func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, 0, 1);
        } else {
            func_001CD044(man, 2, theArg, 0, -1, theArg2);
        }
        break;
    }
    case 10:
        func_001CD044(&D_007812C0, 1, -1, -1, theArg, 0xCCCCCCCC);
        break;
    }
    return 0xCCCCCCCA;
}

extern "C" int func_00208DB4()
{
    return 0;
}


extern "C" int func_00208DBC()
{
    return 0;
}


extern "C" int func_00208DC4(int arg0, unsigned char *arg1)
{
    if (arg0 == 10 && (unsigned int)arg1 <= 0x7FFFFFFU) {
        int n = 0;
        while (*arg1++ && n++ < 0x200) {}
        if (n >= 0x1FE) {
            arg1[0] = 0;
            arg1[1] = 0;
        }
    }
    return 0;
}

extern "C" int func_00208E24(unsigned int arg0, int arg1)
{
    struct { int sp10; } stack;
    int var_a1;
    register int data6 PS2_REG("$6");
    register int base2 PS2_REG("$2");
    register int base4 PS2_REG("$4");
    register int base11 PS2_REG("$11");
    float var_f1;
    int temp_v0;
    int temp_v0_2;
    int var_v0;
    MagScene *temp_s1;
    MagScene *temp_s1_2;

    switch (arg0) {
    case 1:
        base2 = (int)&D_006E9840;
        temp_s1 = ((MagSystem *)base2)->getScene();
        temp_v0 = func_00131550(temp_s1);
        if ((temp_v0 != 3) && (temp_v0 != 5) && (temp_v0 != 0)) {
            func_00131184(temp_s1, arg1, 7, 0);
            return 1;
        }
        break;
    case 2:
        base2 = (int)&D_006E9840;
        temp_s1_2 = ((MagSystem *)base2)->getScene();
        temp_v0_2 = func_00131550(temp_s1_2);
        if ((temp_v0_2 != 4) && (temp_v0_2 != 6)) {
            func_001311BC(temp_s1_2, arg1, 7, 0);
            return 1;
        }
        break;
    case 3:
        base4 = (int)&D_006E9840;
        return func_00131608(((MagSystem *)base4)->getScene()) - 1;
    case 4:
        base4 = (int)&D_006E9840;
        return (unsigned int) (func_00131550(((MagSystem *)base4)->getScene()) - 3) < 2U;
    case 5:
        func_001D3A38(&D_007812C0, (int)((float)(unsigned int)arg1 * 0.5f));
        break;
    case 6:
        base4 = (int)&D_006FBD80;
        func_00190D90(&((MagScene *)base4)->m_cineSco, arg1);
        break;
    case 7:
        base4 = (int)&D_006FBD80;
        func_00190E98(&((MagScene *)base4)->m_cineSco, arg1);
        break;
    case 10:
        stack.sp10 = arg1;
        var_v0 = (int)operator new(0x80);
        var_a1 = 2;
        goto block_21;
    case 11:
        stack.sp10 = arg1;
        var_v0 = (int)operator new(0x80);
        var_a1 = 3;
        goto block_21;
    case 12:
        stack.sp10 = arg1;
        var_v0 = (int)operator new(0x80);
        var_a1 = 4;
        goto block_21;
    case 13:
        stack.sp10 = arg1;
        var_v0 = (int)operator new(0x80);
        var_a1 = 5;
block_21:
        data6 = (int)&stack.sp10;
        func_001F184C((TskFrameFunc *)var_v0, var_a1, (void *)data6, 0);
        base11 = (int)&D_007812C0;
        base11 += 0x222AC;
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, (CmnITask *)var_v0, 0, (int *)base11, 0x11);
        break;
    case 0: default: break;
    }
    return 0;
}

extern "C" int func_00209090()
{
    return 0;
}


extern "C" int func_00209098()
{
    return 0;
}


extern "C" int func_002090A0(int arg0)
{
    switch (arg0) {
    case 0:
        break;
    case 1:
        return func_0020F140(&D_007A4440);
    }
    return 0;
}

extern "C" int func_002090D8()
{
    return 0;
}



extern "C" int func_002090E0(unsigned int arg0, int arg1, int arg2, int *arg3)
{
    switch (arg0) {
    case 1:
        func_001C9920(&D_007812C0, arg1, 0, &arg2, 0);
        break;
    case 2:
        func_001C9920(&D_007812C0, arg1, 1, &arg2, 0);
        break;
    case 3:
        return func_001C9920(&D_007812C0, arg1, 2, &arg2, 0);
    case 4:
        func_001C9920(&D_007812C0, arg1, 4, &arg2, 0);
        break;
    case 5: {
        int ret;
        func_001C9920(&D_007812C0, arg1, 5, &ret, 0);
        return ret;
    }
    case 6:
        func_001C9920(&D_007812C0, arg1, 9, &arg2, 0);
        break;
    case 10:
        func_001C9920(&D_007812C0, arg1, 11, (void *)arg2, 0);
        break;
    case 11: {
        int out[4];
        func_001C9920(&D_007812C0, arg1, 12, out, 0);
        *(int *)arg2 = out[0];
        *arg3 = out[1];
        break;
    }
    case 12:
        func_001C9920(&D_007812C0, arg1, 13, (void *)arg2, 0);
        break;
    case 13:
        func_001C9920(&D_007812C0, arg1, 14, (void *)arg2, 0);
        break;
    case 14:
        func_001C9920(&D_007812C0, arg1, 15, (void *)arg2, 0);
        break;
    case 15:
        func_001C9920(&D_007812C0, arg1, 16, (void *)arg2, 0);
        break;
    case 99:
        func_001C9920(&D_007812C0, arg1, 5, &arg2, arg3);
        break;
    case 0:
    default:
        break;
    }
    return 0;
}

extern "C" int func_00209270(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    if (arg0 == 0x65716473) {
        if (arg1 != 0) {
            D_007812C0.setSysFlg2(0x4000000);
        } else {
            D_007812C0.unsetSysFlg2(0x4000000);
        }
    }
    switch (arg0) {
    case 100:
        func_001C541C(&D_007812C0, arg1);
        return 0;
    case 101:
        return D_007A3294;
    default: {
        int args[6];
        args[0] = arg0;
        args[1] = arg1;
        args[2] = arg2;
        args[3] = arg3;
        args[4] = arg4;
        args[5] = arg5;
        return func_00144AE0(args);
    }
    }
}

extern "C" int func_00209344()
{
    return 0xCCCCCCCA;
}


extern "C" int func_00209350()
{
    return 0;
}


extern "C" int func_00209358()
{
    return 0;
}


extern "C" int func_00209360()
{
    return 0;
}


extern "C" int func_00209368()
{
    return 0;
}


extern "C" int func_00209370()
{
    return 0;
}


extern "C" int func_00209378()
{
    return 0;
}


extern "C" int func_00209380()
{
    return 0;
}


extern "C" int func_00209388()
{
    return 0;
}


extern "C" int func_00209390()
{
    return 0;
}


extern "C" int func_00209398()
{
    return 0;
}


extern "C" int func_002093A0()
{
    return 0;
}


extern "C" int func_002093A8()
{
    return 0;
}


extern "C" int func_002093B0()
{
    return 0;
}


extern "C" int func_002093B8()
{
    return 0;
}


extern "C" int func_002093C0()
{
    return 0;
}


extern "C" int func_002093C8()
{
    return 0;
}


extern "C" int func_002093D0()
{
    return 0;
}


extern "C" int func_002093D8()
{
    return 0;
}


extern "C" int func_002093E0()
{
    return 0;
}


extern "C" int func_002093E8()
{
    return 0;
}


extern "C" int func_002093F0()
{
    return 0;
}


extern "C" int func_002093F8()
{
    return 0;
}


extern "C" int func_00209400()
{
    return 0;
}


extern "C" int func_00209408()
{
    return 0;
}


extern "C" int func_00209410()
{
    return 0;
}


extern "C" int func_00209418()
{
    return 0;
}


extern "C" int func_00209420()
{
    return 0;
}


extern "C" int func_00209428()
{
    return 0;
}


extern "C" int func_00209430()
{
    return 0;
}


extern "C" int func_00209438()
{
    return 0;
}


extern "C" int func_00209440()
{
    return 0;
}


extern "C" int func_00209448()
{
    return 0;
}


extern "C" int func_00209450()
{
    return 0;
}


extern "C" int func_00209458()
{
    return 0;
}


extern "C" int func_00209460()
{
    return 0;
}


extern "C" int func_00209468()
{
    return 0;
}


extern "C" int func_00209470()
{
    return 0;
}


extern "C" int func_00209478()
{
    return 0;
}


extern "C" int func_00209480()
{
    return 0;
}


extern "C" int func_00209488()
{
    return 0;
}


extern "C" int func_00209490()
{
    return 0;
}


extern "C" int func_00209498()
{
    return 0;
}


extern "C" int func_002094A0()
{
    return 0;
}


extern "C" int func_002094A8()
{
    return 0;
}


extern "C" int func_002094B0()
{
    return 0;
}


extern "C" int func_002094B8()
{
    return 0;
}


extern "C" int func_002094C0()
{
    return 0;
}


extern "C" int func_002094C8()
{
    return 0;
}


extern "C" int func_002094D0()
{
    return 0;
}


extern "C" int func_002094D8()
{
    return 0;
}


extern "C" int func_002094E0()
{
    return 0;
}


extern "C" int func_002094E8()
{
    return 0;
}


extern "C" int func_002094F0()
{
    return 0;
}


extern "C" int func_002094F8()
{
    return 0;
}


extern "C" int func_00209500()
{
    return 0;
}


extern "C" int func_00209508()
{
    return 0;
}


extern "C" int func_00209510()
{
    return 0;
}


extern "C" int func_00209518()
{
    return 0;
}


extern "C" int func_00209520()
{
    return 0;
}


extern "C" void func_00133144(MagScene *, int, int, int, int, int, float);
extern "C" void func_00133324(MagScene *, int, const char *, int, int, int, float);
extern "C" float func_001333E4(MagScene *, int, int);
extern "C" void func_001F61EC(unsigned int);
extern "C" void func_001F6308(int, int, int, int, unsigned int, float, const char *);
extern "C" int func_00209528(unsigned int arg0, unsigned int arg1, int arg2, int arg3, int arg4, int arg5)
{
    float stack;
    int temp_s1;
    int temp_v0;
    register float *weight PS2_REG("$19") = (float *)arg4;
    register int mode PS2_REG("$20") = arg3;

    if (func_001D046C(&D_007812C0, arg1) != 0) {
        temp_s1 = func_001CBE38(&D_007812C0, arg1);
        int flags = (arg5 << 7) & 0x100;
        switch (arg0) {
        case 2:
            func_001F61EC(arg1);
            func_00133144(D_006E9840.getScene(), temp_s1, arg2, mode, flags, 0, 0.016666695f);
            break;
        case 4:
            if (((arg1 >> 0x1C) & 3) == 1) {
                func_001D0758(&D_007812C0, arg1, &stack);
                func_001F59B4(arg1, arg2, mode, flags, 0, *weight, stack);
            } else {
                goto block_16;
            }
            break;
        case 5:
            func_001F6308(temp_s1, 0, mode, flags, arg1, *weight, (const char *)arg2);
            break;
        case 6:
            if (((arg1 >> 0x1C) & 3) == 1) {
                func_001D0758(&D_007812C0, arg1, &stack);
                func_001F59B4(arg1, 0, mode, flags, (const char *)arg2, *weight, stack);
            } else {
                func_001F61EC(arg1);
                func_00133324(D_006E9840.getScene(), temp_s1, (const char *)arg2, mode, flags, arg1, *weight);
            }
            break;
        case 7:
            func_001D0758(&D_007812C0, arg1, &stack);
            func_001F5D90(arg1, (const char *)arg2, mode, flags, *weight, stack);
            break;
        case 8: {
            int ret = 0;
            temp_v0 = func_001CBE38(&D_007812C0, arg1);
            if (temp_v0 != -1) {
                ret = D_006FE6A0[temp_v0].func_0010AA5C((const char *)arg2);
            }
            return ret;
        }
        case 9:
            if (((arg1 >> 0x1C) & 3) == 1) {
                func_001D0758(&D_007812C0, arg1, &stack);
                func_001F5BDC(arg1, arg2, mode, flags, 0, *weight, stack);
            } else {
                goto block_16;
            }
            break;
        case 3:
block_16:
            func_001F6308(temp_s1, arg2, mode, flags, arg1, *weight, 0);
            break;
        case 1:
        case 10:
        case 12:
            func_001F61EC(arg1);
            func_00133144(D_006E9840.getScene(), temp_s1, arg2, 0, flags, 0, 0.016666695f);
            break;
        case 30:
            return func_001330F4(D_006E9840.getScene(), temp_s1);
        case 31:
            *(float *)arg2 = D_006FE6A0[temp_s1].func_0010D9EC();
            break;
        case 32:
            *(float *)arg2 = func_001333E4(D_006E9840.getScene(), temp_s1, -1);
            break;
        case 0:
        default:
            break;
        }
        return 0;
    }
    return 0;
}

extern "C" int func_002098B8()
{
    return 0;
}


extern "C" int func_002098C0()
{
    return 0;
}


extern "C" int func_002098C8()
{
    return 0;
}


extern "C" int func_002098D0()
{
    return 0;
}


extern "C" int func_002098D8()
{
    return 0;
}



extern "C" int func_002098E0(unsigned int arg0, int arg1, float *arg2)
{
    if (func_001D046C(&D_007812C0, arg1) == 0) {
        return 0;
    }
    ACHRstat *obj = (ACHRstat *)D_007812C0.getACHRstat(arg1);
    register MagSystem *sys PS2_REG("$4") = &D_006E9840;
    MagScene *scene = sys->getScene();
    switch (arg0) {
    case 0:
        break;
    case 1:
        func_001333C0(scene, obj->m_chrID, *arg2);
        break;
    case 2:
        func_001DB1B8(obj, *arg2);
        break;
    }
    return 0;
}

extern "C" int func_002099A4()
{
    return 0;
}


extern "C" int func_002099AC()
{
    return 0;
}


extern "C" int func_002099B4()
{
    return 0;
}


extern "C" int func_002099BC(unsigned int arg0, unsigned int arg1, unsigned int arg2, int arg3)
{
    struct { unsigned short sp0; } stack;
    int var_a6;
    register int base PS2_REG("$4");
    int var_a3_2;
    int var_a3;
    unsigned int var_a1;
    unsigned int var_a2;

    switch (arg0) {
    case 0x1:
        func_002120AC(&D_007A4440, (int) arg2, arg1, 0, 0, 0, "none");
        break;
    case 0x2:
        var_a1 = arg1;
        var_a2 = arg2;
        var_a3 = 0xFFFF;
        func_001CC250(&D_007812C0, var_a1, var_a2, var_a3, 0U, 0);
        break;
    case 0x3:
        var_a2 = arg1;
        var_a1 = -1U;
        var_a3 = 0xC00;
        func_001CC250(&D_007812C0, var_a1, var_a2, var_a3, 0U, 0);
        break;
    case 0x4:
        if (arg1 != 0xFFFF) {
            base = (int)&D_007812C0;
            func_001DC48C(((GamMan *)base)->getUnqMan(), arg1 & 0xFFFF, (int) 0xF, &stack);
        } else {
            stack.sp0 = -1U;
        }
        func_001CC044((GamMan *)&D_007812C0, stack.sp0, (int) arg2, arg3, arg1 & 0xFFFF, 0);
        break;
    case 0xB:
        func_00212920(&D_007A4440, (int) arg2, arg1);
        break;
    case 0xD:
        var_a3_2 = 0;
        func_002129B8(&D_007A4440, arg1, 0, var_a3_2);
        return 0xCCCCCCCD;
    case 0xE:
        var_a3_2 = 1;
        func_002129B8(&D_007A4440, arg1, 0, 1);
        return 0xCCCCCCCD;
    case 0xF:
        func_00212A5C(&D_007A4440, arg1, 0, 1);
        return 0xCCCCCCC9;
    case 0x14:
        var_a1 = arg1;
        var_a2 = arg2;
        var_a3 = arg3 & 0xFFFF;
        func_001CC250(&D_007812C0, var_a1, var_a2, var_a3, 0U, 0);
        break;
    case 0x15:
        D_002D9900[0] = ((const SnVec3 *)arg2)->m_x;
        D_002D9900[1] = ((const SnVec3 *)arg2)->m_y;
        D_002D9900[2] = ((const SnVec3 *)arg2)->m_z;
        func_001CC250(&D_007812C0, -1U, arg1, 0x1200, (unsigned int)D_002D9900, 0);
        break;
    case 0x1E:
        var_a6 = (int) arg3;
        func_002120AC(&D_007A4440, (int)arg2, arg1, 0, 0, 0, (const char *)arg3);
        break;
    case 0x1F:
        func_00212E64(&D_007A4440, (const char *)arg1);
        break;
    case 0x63:
        func_00212D08(&D_007A4440, (int) arg2, 0);
        break;
    case 0: default: break;
    }
    return 0;
}

extern "C" int func_00209C0C()
{
    return 0;
}


extern "C" int func_00209C14()
{
    return 0;
}


extern "C" int func_00209C1C()
{
    return 0;
}


extern "C" int func_00209C24()
{
    return 0;
}


extern "C" int func_00209C2C()
{
    return 0;
}


extern "C" int func_00209C34()
{
    return 0;
}


extern "C" int func_00209C3C()
{
    return 0;
}


extern "C" int func_00209C44()
{
    return 0;
}


extern "C" int func_00209C4C()
{
    return 0;
}


extern "C" int func_00209C54()
{
    return 0;
}


extern "C" int func_00209C5C()
{
    return 0;
}


extern "C" int func_00209C64()
{
    return 0;
}


extern "C" int func_00209C6C()
{
    return 0;
}


extern "C" int func_00209C74()
{
    return 0;
}


extern "C" int func_00209C7C()
{
    return 0;
}


extern "C" int func_00209C84()
{
    return 0;
}


extern "C" int func_00209C8C()
{
    return 0;
}


extern "C" int func_00209C94()
{
    return 0;
}


extern "C" int func_00209C9C()
{
    return 0;
}


extern "C" int func_00209CA4()
{
    return 0;
}


extern "C" int func_00209CAC()
{
    return 0;
}


extern "C" int func_00209CB4()
{
    return 0;
}


extern "C" int func_00209CBC()
{
    return 0;
}


extern "C" int func_00209CC4()
{
    return 0;
}


extern "C" int func_00209CCC()
{
    return 0;
}


extern "C" int func_00209CD4()
{
    return 0;
}


extern "C" int func_00209CDC()
{
    return 0;
}


extern "C" int func_00209CE4()
{
    return 0;
}


extern "C" int func_00209CEC()
{
    return 0;
}


extern "C" int func_00209CF4()
{
    return 0;
}


extern "C" int func_00209CFC()
{
    return 0;
}


extern "C" int func_00209D04()
{
    return 0;
}


extern "C" int func_00209D0C()
{
    return 0;
}


extern "C" int func_00209D14()
{
    return 0;
}


extern "C" int func_00209D1C()
{
    return 0;
}


extern "C" int func_00209D24()
{
    return 0;
}


extern "C" int func_00209D2C()
{
    return 0;
}


extern "C" int func_00209D34()
{
    return 0;
}


extern "C" int func_00209D3C()
{
    return 0;
}


extern "C" int func_00209D44()
{
    return 0;
}


// NON_MATCHING: 10/391 differ, 10 edits (only $f8/$f9 of the box's centre swapped)
#ifdef NON_MATCHING
struct GamColliQuad;
extern "C" int func_001D1D5C(GamMan *, unsigned int, int, void *);
extern "C" void func_001D1E88(GamMan *, unsigned int, float);
extern "C" void func_001D1F74(GamMan *, unsigned int, int, int);
extern "C" void func_001D1FD8(GamMan *, unsigned int, int, int);
extern "C" int func_001D2270(GamMan *, unsigned int, int, int);
extern "C" int func_001D2334(GamMan *, unsigned int, int, int);
extern "C" void func_001D2428(GamMan *, unsigned int, int);
extern "C" void func_001D480C(GamMan *, unsigned int);
extern "C" float func_001D4A3C(GamMan *, unsigned int, int *);
extern "C" void func_001D5BC8(GamMan *, int, unsigned int);
extern "C" void func_001D091C(GamMan *, unsigned int, float *);
extern "C" void func_001D0C64(GamMan *, unsigned int, GamColliQuad *);
extern "C" void func_001D1838(GamMan *, unsigned int, unsigned int);
extern "C" void func_001D18C4(GamMan *, unsigned int, unsigned int);
extern "C" void func_001DCE30(GamUnqMan *, unsigned short, unsigned int);
extern "C" void func_001DD118(GamUnqMan *, unsigned short, int, int);
extern "C" void func_001DD154(GamUnqMan *, unsigned short, int, int);

// The box a script gives for an actor's collision (func_001D091C's floats).
struct ScrColliBox {
    float m_x;                          // +0x00
    float m_y;                          // +0x04
    float m_z;                          // +0x08
    float m_width;                      // +0x0C
    float m_height;                     // +0x10
    float m_depth;                      // +0x14
    float m_angle;                      // +0x18
    float m_unk1C;                      // +0x1C
};

// Script command: change the actor theOid, or an item (theCmd picks which).
extern "C" int func_00209D4C(unsigned int theCmd, int theArg, int theArg2, int theArg3, int theArg4, unsigned int theOid)
{
    if (func_001D046C(&D_007812C0, theOid) == 0) {
        return 0;
    }
    switch (theCmd) {
    case 0:
        break;
    case 1:
    case 6:
        func_001CFBE4(&D_007812C0, theOid, (float *)theArg);
        break;
    case 2:
        func_001CFE78(&D_007812C0, theOid, (float *)theArg);
        break;
    case 3:
        func_001D1E88(&D_007812C0, theOid, *(float *)&theArg);
        break;
    case 5:
        func_001D024C(&D_007812C0, theOid, *(float *)theArg);
        break;
    case 10:
        func_001D1D5C(&D_007812C0, theOid, theArg, (void *)theArg2);
        break;
    case 11:
        func_001D1F74(&D_007812C0, theOid, theArg, theArg2);
        break;
    case 12:
        func_001D10D0(&D_007812C0, theOid, theArg);
        break;
    case 13:
        func_001D1410(&D_007812C0, theOid, theArg);
        break;
    case 15:
        func_001DC070(D_007812C0.getUnqMan(), theOid, theArg, (void *)theArg2);
        break;
    case 16: {
        unsigned short uid = theOid;
        if (theArg == 0) {
            func_001DCD38(D_007812C0.getUnqMan(), uid, theArg2);
        } else {
            func_001DD118(D_007812C0.getUnqMan(), uid, (unsigned short)theArg, theArg2);
        }
        break;
    }
    case 17: {
        unsigned short uid = theOid;
        if (theArg == 0) {
            func_001DCE30(D_007812C0.getUnqMan(), uid, theArg2);
        } else {
            func_001DD154(D_007812C0.getUnqMan(), uid, (unsigned short)theArg, theArg2);
        }
        break;
    }
    case 18:
        func_001D1838(&D_007812C0, theOid, theArg);
        break;
    case 19:
        func_001D18C4(&D_007812C0, theOid, theArg);
        break;
    case 20:
        func_001CFDA4(&D_007812C0, theOid, theArg);
        break;
    case 25:
        func_001D1FD8(&D_007812C0, theArg & 0xFFFF, theArg2, 1);
        break;
    case 26:
        func_001D1FD8(&D_007812C0, theArg & 0xFFFF, theArg2, 0);
        break;
    case 30:
        func_001D2270(&D_007812C0, theOid, theArg, theArg2);
        break;
    case 31:
        func_001D2334(&D_007812C0, theOid, theArg, theArg2);
        break;
    case 40:
        if (theArg != 0) {
            func_001D10D0(&D_007812C0, theOid, 1);
        } else {
            func_001D1410(&D_007812C0, theOid, 1);
        }
        break;
    case 41:
        func_001D2428(&D_007812C0, theOid, theArg);
        break;
    case 42:
        D_006FE6A0[func_001CBE38(&D_007812C0, theOid)].setBillboard(theArg);
        break;
    case 50: {
        tagColParam::Quad col;
        func_001D1C80(&D_007812C0, theOid, 0x18, &col);
        col.m_count = theArg;
        func_001D1D5C(&D_007812C0, theOid, 0x18, &col);
        break;
    }
    case 51: {
        tagColParam::Quad col;
        func_001D1C80(&D_007812C0, theOid, 0x18, &col);
        col.m_count = theArg;
        if (theArg == 4) {
            col.m_size = *(float *)&theArg2;
        }
        func_001D1D5C(&D_007812C0, theOid, 0x18, &col);
        break;
    }
    case 52:
        func_001D1D5C(&D_007812C0, theOid, 0x18, (void *)theArg);
        if (*(int *)theArg == 1) {
            func_001D480C(&D_007812C0, theOid);
        }
        break;
    case 53: {
        tagColParam::Quad *col = (tagColParam::Quad *)theArg;
        ScrColliBox box = *(ScrColliBox *)theArg2;
        float pts[4][2];
        col->m_count = 4;
        col->m_size = (box.m_width + box.m_height + box.m_depth) / 3.0f;
        func_001D1D5C(&D_007812C0, theOid, 0x18, col);
        float half = 0.5f;
        float c = cosf(box.m_angle);
        float w = box.m_width;
        float s = sinf(box.m_angle);
        w *= half;
        float d = box.m_depth * half;
        float cnw = c * -w;
        float cw = c * w;
        float cd = c * d;
        float sd = s * d;
        float snd = s * -d;
        float nsw = -s * w;
        float cnd = c * -d;
        float sw = s * w;
        pts[0][0] = cnw + snd + box.m_x;
        pts[0][1] = sw + cnd + box.m_z;
        pts[1][0] = cw + snd + box.m_x;
        pts[1][1] = nsw + cnd + box.m_z;
        pts[3][0] = cnw + sd + box.m_x;
        pts[3][1] = sw + cd + box.m_z;
        pts[2][0] = cw + sd + box.m_x;
        pts[2][1] = nsw + cd + box.m_z;
        func_001D1D5C(&D_007812C0, theOid, 0x1003, pts);
        func_001CFBE4(&D_007812C0, theOid, &box.m_x);
        func_001D5BC8(&D_007812C0, 0, theOid);
        break;
    }
    case 54:
        *(float *)theArg = func_001D4A3C(&D_007812C0, theOid, 0);
        break;
    case 55:
        func_001D080C(&D_007812C0, theOid, theArg);
        break;
    case 56:
        func_001D091C(&D_007812C0, theOid, (float *)theArg);
        break;
    case 57:
        func_001D0C64(&D_007812C0, theOid, (GamColliQuad *)theArg);
        break;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/system/sysnowloading", func_00209D4C);
#endif

extern "C" void func_001D1A5C(GamMan *, unsigned int, unsigned int, const char *);
extern "C" int func_001D217C(GamMan *, unsigned int, int);
extern "C" int func_001DD194(GamUnqMan *, unsigned short, int, int);
extern "C" void detachActor__6GamManUiUi(GamMan *, unsigned int, unsigned int);
void vecMoveByYaw(float *thePos, float theAngle, float theDist);   // unk/DisplayMessage.h

// theAngle, brought into -pi..pi.
static inline float wrapScrAngle(float theAngle)
{
    if (theAngle < -3.14159265358979323846) {
        theAngle += 2.0 * 3.14159265358979323846;
    }
    if (theAngle > 3.14159265358979323846) {
        theAngle -= 2.0 * 3.14159265358979323846;
    }
    return theAngle;
}

// Script command: where the actor theOid is, and its items (theCmd picks
// which; 25 and 26 take an item's id instead of an actor's).
extern "C" int func_0020A368(unsigned int theCmd, int theArg, int theArg2, int theArg3, int theArg4, unsigned int theOid)
{
    int no = 0;
    if (theCmd != 25 && theCmd != 26) {
        if (func_001D046C(&D_007812C0, theOid) == 0) {
            return 0;
        }
        no = func_001CBE38(&D_007812C0, theOid);
    }
    switch (theCmd) {
    case 0:
        break;
    case 1: {
        float *out = (float *)theArg;
        DogActor *act = &D_006FE6A0[no];
        out[0] = act->m_pos.m_x;
        out[1] = act->m_pos.m_y;
        out[2] = act->m_pos.m_z;
        break;
    }
    case 2: {
        float *out = (float *)theArg;
        DogActor *act = &D_006FE6A0[no];
        out[0] = act->m_rot.m_x;
        out[1] = act->m_rot.m_y;
        out[2] = act->m_rot.m_z;
        break;
    }
    case 3: {
        float *out = (float *)theArg;
        DogActor *act = &D_006FE6A0[theOid];
        out[0] = act->m_scale.m_x;
        out[1] = act->m_scale.m_y;
        out[2] = act->m_scale.m_z;
        break;
    }
    case 20:
        func_001D1C80(&D_007812C0, theOid, theArg, (void *)theArg2);
        break;
    case 21:
        return func_001D1720(&D_007812C0, theOid, theArg);
    case 22:
        return func_001D17C8(&D_007812C0, theOid, theArg2);
    case 25:
        func_001DC48C(D_007812C0.getUnqMan(), theOid & 0xFFFF, theArg, (void *)theArg2);
        break;
    case 26: {
        unsigned short uid = theOid;
        if (theArg == 0) {
            return func_001DD00C(D_007812C0.getUnqMan(), uid, theArg2);
        }
        return func_001DD194(D_007812C0.getUnqMan(), uid, theArg & 0xFFFF, theArg2);
    }
    case 30:
        return func_001D217C(&D_007812C0, theOid, theArg);
    case 40: {
        float *out = (float *)theArg;
        DogActor *act = &D_006FE6A0[no];
        float pos[4];
        float rot[4];
        float *p = pos;
        p[0] = act->m_pos.m_x;
        p[1] = act->m_pos.m_y;
        p[2] = act->m_pos.m_z;
        rot[0] = act->m_pos.m_x;
        rot[1] = act->m_pos.m_y;
        rot[2] = act->m_pos.m_z;
        rot[1] = wrapScrAngle(rot[1] + 3.14159265358979323846);
        vecMoveByYaw(pos, rot[1], *(float *)&theArg2);
        out[0] = pos[0];
        out[1] = pos[1];
        out[2] = pos[2];
        out[3] = 1.0f;
        break;
    }
    case 41: {
        float *out = (float *)theArg;
        DogActor *act = &D_006FE6A0[no];
        float pos[4];
        float rot[4];
        float *p = pos;
        p[0] = act->m_pos.m_x;
        p[1] = act->m_pos.m_y;
        p[2] = act->m_pos.m_z;
        rot[0] = act->m_pos.m_x;
        rot[1] = act->m_pos.m_y;
        rot[2] = act->m_pos.m_z;
        vecMoveByYaw(pos, rot[1], *(float *)&theArg2);
        out[0] = pos[0];
        out[1] = pos[1];
        out[2] = pos[2];
        out[3] = 1.0f;
        break;
    }
    case 42: {
        float *out = (float *)theArg;
        DogActor *act = &D_006FE6A0[no];
        float pos[4];
        float *p = pos;
        p[0] = act->m_pos.m_x;
        p[1] = act->m_pos.m_y;
        p[2] = act->m_pos.m_z;
        vecMoveByYaw(pos, *(float *)&theArg2, *(float *)&theArg3);
        out[0] = pos[0];
        out[1] = pos[1];
        out[2] = pos[2];
        out[3] = 1.0f;
        break;
    }
    case 43:
        func_001D1A5C(&D_007812C0, theOid, theArg, (const char *)theArg2);
        break;
    case 44:
        detachActor__6GamManUiUi(&D_007812C0, theOid, theArg);
        break;
    case 50:
        return func_00213E78(&D_007A4440, (const char *)theArg);
    }
    return 0;
}

extern "C" int func_0020A7C0()
{
    return 0;
}


extern "C" int func_0020A7C8()
{
    return 0;
}


extern "C" int func_0020A7D0(unsigned int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    struct { int sp0, sp4, sp8, spC, sp10, sp14; } stack;
    int temp_v0;
    int temp_v0_2;
    int var_v0;
    int temp_v0_3;
    int temp_s0;
    unsigned short tid;
    int base;
    int base20;
    register int p8 PS2_REG("$20");
    register int p14 PS2_REG("$21");
    register int base4 PS2_REG("$4");
    register int value2 PS2_REG("$18") = arg2;
    register int value3 PS2_REG("$19") = arg3;
    register int value5 PS2_REG("$17") = arg5;
    stack.sp0 = arg1;
    stack.sp4 = arg4;
    switch (arg0) {
    case 1:
        func_001DB520((FCHRstat *)func_001D2D00(&D_007812C0, value5), stack.sp0, (void *)value2);
        break;
    case 2:
        base = (int)&D_007812C0;
        if (func_001D2D00((GamMan *)base, value2) == 0) {
            func_001CC044((GamMan *)base, -1U, value2, stack.sp4, value3 & 0xFFFF, (void *)value5);
            func_001DB520((FCHRstat *)func_001D2D00((GamMan *)base, value2), (int)0x1000, &stack);
        }
        break;
    case 3:
        base = (int)&D_007812C0;
        var_v0 = 0;
        if (func_001D2D00((GamMan *)base, value2) == 0) {
            func_001CC044((GamMan *)base, -1U, value2, (*(int *)stack.sp4), value3 & 0xFFFF, (void *)value5);
            temp_v0 = (int)func_001D2D00((GamMan *)base, value2);
            func_001DB520((FCHRstat *)temp_v0, (int)0x1000, &stack);
            func_001DB520((FCHRstat *)temp_v0, (int)0x40, (void *)(stack.sp4 + 4));
            break;
        }
        /* Duplicate return node #25. Try simplifying control flow for better match */
        return var_v0;
    case 4:
        base = (int)&D_007812C0;
        if ((func_001D2D00((GamMan *)base, value2) == 0) && (func_001C7DA8((GamMan *)base, value2) == 0)) {
            var_v0 = func_001C98C0((GamMan *)base, value3);
            if (var_v0 != 0) {
                p8 = (int)&stack.sp8;
                func_001DC48C(((GamMan *)base)->getUnqMan(), (int) (unsigned short) stack.sp0, (int)0xF, (void *)p8);
                if ((int) stack.sp8 == 0xFFFF) {
                    stack.sp8 = 0x800;
                }
                func_001CC044((GamMan *)base, -1U, value2, value3, (unsigned short) stack.sp0, (void *)value5);
                func_001C6CCC((GamMan *)base, (int)5, &stack.spC);
                if (value3 == stack.spC) {
                    func_001CAA14((GamMan *)base, (unsigned short)stack.sp8, value2, value5);
                    func_001D1C80((GamMan *)base, (unsigned int) value2, 3, &stack.sp10);
                }
                temp_v0_2 = (int)func_001D2D00((GamMan *)base, value2);
                func_001DB520((FCHRstat *)temp_v0_2, (int)0x1000, (void *)p8);
                func_001DB520((FCHRstat *)temp_v0_2, (int)0x40, &stack.sp4);
                break;
            }
        } else {
            break;
        }
        /* Duplicate return node #25. Try simplifying control flow for better match */
        return var_v0;
    case 5:
        base20 = (int)&D_007812C0;
        tid = (unsigned short)stack.sp0;
        p14 = (int)&stack.sp14;
        temp_s0 = (int)((GamMan *)base20)->getUnqMan();
        stack.sp10 = value2;
        func_001DC48C((GamUnqMan *)temp_s0, tid, (int)0xF, (void *)p14);
        func_001DC48C((GamUnqMan *)temp_s0, tid, (int)0xB, &stack.spC);
        temp_v0_3 = func_001C6FE0((GamMan *)base20, 0, 5, value3);
        func_001CC044((GamMan *)base20, -1U, temp_v0_3, stack.sp10, tid, (void *)((int) stack.sp4));
        func_001C6CCC((GamMan *)base20, (int)5, &stack.sp10);
        if (value2 == stack.sp10) {
            func_001CABD4((GamMan *)base20, (unsigned short)stack.sp14, (void *)(stack.spC), temp_v0_3, stack.sp4);
        }
        func_001DB520((FCHRstat *)func_001D2D00((GamMan *)base20, temp_v0_3), (int)0x1000, (void *)p14);
        break;
    case 10:
        func_001CEA44((GamMan *)&D_007812C0, 0);
        break;
    case 11:
        func_001CC970((GamMan *)&D_007812C0, value2);
        break;
    case 20:
        base4 = (int)&D_007812C0;
        func_001DBA3C((GamMapObj *)((GamMan *)base4)->getMapObjPtr(), 1, (float *)value2, stack.sp0);
        break;
    case 21:
        base4 = (int)&D_007812C0;
        func_001DBA3C((GamMapObj *)((GamMan *)base4)->getMapObjPtr(), 0, (float *)value2, stack.sp0);
        break;
    case 22:
        base4 = (int)&D_007812C0;
        func_001DBA3C((GamMapObj *)((GamMan *)base4)->getMapObjPtr(), 2, (float *)(stack.sp0), 0);
        break;
    case 23:
        return func_001D2D7C(&D_007812C0, 2, stack.sp0);
    case 0: default: break;
    }
    return 0;
}

// Script command: does a way meet the map? 1: from theArg1 to theArg2;
// 2: from theArg1 along the angle theArg2, theArg3 long; 3: ahead of the
// object theArg1, theArg2 long. theArg3, when given, gets what it met.
extern "C" int func_0020ABFC(unsigned int theCmd, int theArg1, int theArg2, int theArg3)
{
    float rate;

    switch (theCmd) {
    case 1: {
        DogModelHit hit;
        hit.m_node = -1;
        rate = hitMap(&hit, (float *)theArg1, (float *)theArg2);
        if (theArg3) memcpy((void *)theArg3, &hit, sizeof(hit));
        return rate >= 0.0f && rate <= 1.0f ? 1 : 0;
    }
    case 2: {
        TskVec4 from, to;
        DogModelHit hit;
        hit.m_node = -1;
        vu0CopyVector(from.f, (float *)theArg1);
        from.f[1] -= 10.0f;
        vu0CopyVector(to.f, from.f);
        to.f[0] += sinf(*(float *)theArg2) * *(float *)theArg3;
        to.f[1] += cosf(*(float *)theArg2) * *(float *)theArg3;
        rate = hitMap(&hit, from.f, to.f);
        memcpy((void *)theArg3, &hit, sizeof(hit));
        return rate >= 0.0f && rate <= 1.0f ? 1 : 0;
    }
    case 3: {
        TskVec4 from, to, rot;
        DogModelHit hit;
        hit.m_node = -1;
        func_001D05F4(&D_007812C0, (unsigned int)theArg1, from.f);
        func_001D06B8(&D_007812C0, (unsigned int)theArg1, rot.f);
        from.f[1] -= -10.0f;
        vu0CopyVector(to.f, from.f);
        to.f[0] += sinf(rot.f[1]) * *(float *)theArg2;
        to.f[1] += cosf(rot.f[1]) * *(float *)theArg2;
        rate = hitMap(&hit, from.f, to.f);
        if (theArg3) memcpy((void *)theArg3, &hit, sizeof(hit));
        return rate >= 0.0f && rate <= 1.0f ? 1 : 0;
    }
    case 0:
    default:
        return 0;
    }
}

extern "C" int func_0020B268()
{
    return 0;
}


extern "C" int func_0020B270()
{
    return 0;
}


extern "C" int func_0020B278()
{
    return 0;
}


extern "C" int func_0020B280()
{
    return 0;
}


extern "C" int func_0020B288()
{
    return 0;
}


extern "C" int func_0020B290()
{
    return 0;
}


extern "C" int func_0020B298()
{
    return 0;
}


extern "C" int func_0020B2A0()
{
    return 0;
}


extern "C" int func_0020B2A8()
{
    return 0;
}


extern "C" int func_0020B2B0()
{
    return 0;
}


extern "C" int func_0020B2B8()
{
    return 0;
}


extern "C" int func_0020B2C0()
{
    return 0;
}


extern "C" int func_0020B2C8()
{
    return 0;
}


extern "C" int func_0020B2D0()
{
    return 0;
}


extern "C" int func_0020B2D8()
{
    return 0;
}


extern "C" int func_0020B2E0()
{
    return 0;
}


extern "C" int func_0020B2E8()
{
    return 0;
}


extern "C" int func_0020B2F0()
{
    return 0;
}


extern "C" int func_0020B2F8()
{
    return 0;
}


extern "C" int func_0020B300()
{
    return 0;
}


extern "C" int func_0020B308()
{
    return 0;
}


extern "C" int func_0020B310()
{
    return 0;
}


extern "C" int func_0020B318()
{
    return 0;
}


extern "C" int func_0020B320()
{
    return 0;
}


extern "C" int func_0020B328()
{
    return 0;
}


extern "C" int func_0020B330()
{
    return 0;
}


extern "C" int func_0020B338()
{
    return 0;
}


extern "C" int func_0020B340()
{
    return 0;
}


extern "C" int func_0020B348()
{
    return 0;
}


extern "C" int func_0020B350()
{
    return 0;
}


extern "C" int func_0020B358()
{
    return 0;
}


extern "C" int func_0020B360()
{
    return 0;
}


extern "C" int func_0020B368()
{
    return 0;
}


extern "C" int func_0020B370()
{
    return 0;
}


extern "C" int func_0020B378()
{
    return 0;
}


extern "C" int func_0020B380()
{
    return 0;
}


extern "C" int func_0020B388()
{
    return 0;
}


extern "C" int func_0020B390()
{
    return 0;
}


extern "C" int func_0020B398()
{
    return 0;
}


extern "C" int func_0020B3A0()
{
    return 0;
}


extern "C" int func_0020B3A8()
{
    return 0;
}


extern "C" int func_0020B3B0()
{
    return 0;
}


extern "C" int func_0020B3B8()
{
    return 0;
}



extern "C" int func_0020B3C0(unsigned int arg0, int arg1, float *arg2, float *arg3)
{
    if (func_001D046C(&D_007812C0, arg1) == 0) {
        return 0;
    }
    switch (arg0) {
    case 1:
        func_001F0E90(arg1, *arg2, 0);
        break;
    case 2: {
        float v = *arg2;
        func_001F0E90(arg1, v, func_001F6B8C(v, *arg3));
        break;
    }
    case 3:
        func_001F0E90(arg1, *arg2, (int)arg3);
        break;
    case 4:
        func_001F0F9C(arg1, *arg2, *arg3);
        break;
    case 5:
        func_001F10A4(arg1, *arg2, (int)arg3);
        break;
    case 6:
        func_001F0F9C(arg1, func_001CFB48(&D_007812C0, arg1, (unsigned int)arg2), *arg3);
        break;
    case 7:
        func_001F10A4(arg1, func_001CFB48(&D_007812C0, arg1, (unsigned int)arg2), (int)arg3);
        break;
    case 0:
    default:
        break;
    }
    return 0;
}

extern "C" int func_0020B520()
{
    return 0;
}


static inline GamSysWork *scrWork(ScrMan *theMan)
{
    return reinterpret_cast<GamSysWork *>(theMan->m_varBufA);
}

// Ends the task in theSlot, if it runs.
static inline void killTask(int *theSlot)
{
    if (func_001E7D7C(&D_007A3D80, *theSlot) != 0) {
        func_001E7724(&D_007A3D80, *theSlot);
        *theSlot = -1;
    }
}


static inline float wrapAngle(float theAngle)
{
    if (theAngle < -3.1415926535897932384626433832795) {
        theAngle += 6.283185307179586476925286766559;
    }
    if (theAngle > 3.1415926535897932384626433832795) {
        theAngle -= 6.283185307179586476925286766559;
    }
    return theAngle;
}

// Script command: moves the object theOid (theCmd picks how).
extern "C" int func_0020B528(unsigned int theCmd, unsigned int theOid, int theArg, unsigned int theSpeed, int theMode)
{
    if (func_001D046C(&D_007812C0, theOid) == 0) {
        return 0;
    }
    ACHRstat *achr = D_007812C0.getACHRstat(theOid);
    int *slot = &achr->m_moveTaskID;
    int kind = 0;
    if (achr->m_flg & 0x200000) {
        kind = 8;
    }
    switch (theCmd) {
    case 0:
        break;
    case 1:
        func_001D2A14(&D_007812C0, theOid, (GamVec3 *)theArg);
        break;
    case 2: {
        float rot[4];
        float vel[4];
        func_001D06B8(&D_007812C0, theOid, rot);
        vel[0] = sinf(wrapAngle(rot[1])) * *(float *)&theArg;
        vel[1] = 0.0f;
        vel[2] = cosf(wrapAngle(rot[1])) * *(float *)&theArg;
        func_001D2A14(&D_007812C0, theOid, (GamVec3 *)vel);
        break;
    }
    case 10: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind, theArg, 2, (float)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 11: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 1, theArg, 2, (float)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 12: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 5, theArg, 2, *(float *)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 13: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 3, theArg, 2, *(float *)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 14: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 4, theArg, 2, *(float *)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 20: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 2, theArg, 0, (float)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 21: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 1, theArg, 0, (float)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 22: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 6, theArg, 0, (float)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 23: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 5, theArg, 0, *(float *)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 24: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 3, theArg, 0, *(float *)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 25: {
        killTask(slot);
        TskMoveTypeGen *task = new TskMoveTypeGen(theOid, kind + 4, theArg, theMode, *(float *)theSpeed, 0.016666666f);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    }
    return 0;
}

extern "C" int func_0020BCC8()
{
    return 0;
}


extern "C" int func_0020BCD0()
{
    return 0;
}


extern "C" int func_0020BCD8()
{
    return 0;
}


extern "C" int func_0020BCE0()
{
    return 0;
}


extern "C" int func_0020BCE8()
{
    return 0;
}


extern "C" int func_0020BCF0()
{
    return 0;
}


extern "C" int func_0020BCF8()
{
    return 0;
}


extern "C" int func_0020BD00()
{
    return 0;
}



// Script command: walks the object theOid around a target, along points or
// through sectas (theCmd picks which).
extern "C" int func_0020BD08(unsigned int theCmd, unsigned int theOid, int theNum, int theArg, int theArg2, int theLast)
{
    if (func_001D046C(&D_007812C0, theOid) == 0) {
        return 0;
    }
    ACHRstat *achr = D_007812C0.getACHRstat(theOid);
    int *slot = &achr->m_moveTaskID;
    int turn = scrWork(&D_007A4440)->m_unk34;
    float step = scrWork(&D_007A4440)->m_unk38 / 10000.0f;
    int kind = scrWork(&D_007A4440)->m_unk3C;
    if (step == 0.0f) {
        step = 0.016666666f;
        turn = 2;
        kind = 0;
    }
    int type;
    switch (theCmd) {
    case 0:
        break;
    case 10: {
        type = kind * 2;
        killTask(slot);
        TskMoveTypeRound *task = new TskMoveTypeRound(theOid, type, theNum, turn, *(float *)&theArg, *(float *)&theArg2, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 11: {
        type = kind * 2 + 1;
        killTask(slot);
        TskMoveTypeRound *task = new TskMoveTypeRound(theOid, type, theNum, turn, *(float *)&theArg, *(float *)&theArg2, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 20: {
        type = kind * 4;
        killTask(slot);
        TskMovePointPath *task = new TskMovePointPath(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 21: {
        type = kind * 4 + 1;
        killTask(slot);
        TskMovePointPath *task = new TskMovePointPath(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 22: {
        type = kind * 4 + 2;
        killTask(slot);
        TskMovePointPath *task = new TskMovePointPath(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 23: {
        type = kind * 4 + 3;
        killTask(slot);
        TskMovePointPath *task = new TskMovePointPath(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 30: {
        type = kind;
        killTask(slot);
        TskMoveSectaFindPath *task = new TskMoveSectaFindPath(theOid, theNum, 0, turn, type, 0x7F, *(float *)&theArg2, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 40: {
        type = kind * 6;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 41: {
        type = kind * 6 + 1;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 42: {
        type = kind * 6 + 2;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 43: {
        type = kind * 6 + 3;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, theNum, theArg, *(float *)&theArg2, turn, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 50: {
        type = kind * 6 + 4;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, 0, theArg, *(float *)&theArg2, turn, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 51: {
        type = kind * 6 + 5;
        killTask(slot);
        TskMoveSecta *task = new TskMoveSecta(theOid, type, theLast, theArg, *(float *)&theArg2, turn, step);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, reinterpret_cast<CmnITask *>(task), 0, slot, 0x11);
        break;
    }
    case 800:
        func_001DA07C(achr);
        break;
    }
    return 0;
}

extern "C" int func_0020C4C8(unsigned int arg0, int arg1, int arg2)
{
    switch (arg0) {
    case 10:
        func_0016366C(&D_007B2140, arg1, arg2 != 0);
        break;
    case 20:
        return func_00163B20(&D_007B2140, arg1);
    case 21:
        func_00163B48(&D_007B2140, arg1, arg2);
        break;
    case 22:
        return func_00163B80(&D_007B2140, arg1);
    case 23:
        func_00163BB8(&D_007B2140, arg1);
        break;
    case 24:
        D_007B2294[arg1].m_anim = arg2;
        break;
    case 30:
        func_00162AFC(&D_007B2140, arg1, arg2 != 0);
        break;
    case 40:
        return func_00164078(&D_007B2140, arg1) != 0;
    case 50:
        func_001C5A5C(&D_007812C0, arg1 != 0);
        break;
    case 0:
    default:
        break;
    }
    return 0;
}

extern "C" int func_0020C5C4()
{
    return 0;
}


extern "C" int func_0020C5CC()
{
    return 0;
}


extern "C" int func_0020C5D4()
{
    return 0;
}


extern "C" int func_0020C5DC()
{
    return 0;
}


extern "C" int func_0020C5E4()
{
    return 0;
}


extern "C" int func_0020C5EC()
{
    return 0;
}


extern "C" int func_0020C5F4()
{
    return 0;
}


extern "C" int func_0020C5FC()
{
    return 0;
}


extern "C" int func_0020C604()
{
    return 0;
}


extern "C" int func_0020C60C()
{
    return 0;
}


extern "C" int func_0020C614()
{
    return 0;
}


extern "C" int func_0020C61C()
{
    return 0;
}


extern "C" int func_0020C624()
{
    return 0;
}


extern "C" int func_0020C62C()
{
    return 0;
}


extern "C" int func_0020C634()
{
    return 0;
}


extern "C" int func_0020C63C()
{
    return 0;
}


extern "C" int func_0020C644()
{
    return 0;
}


extern "C" int func_0020C64C()
{
    return 0;
}


extern "C" int func_0020C654()
{
    return 0;
}


extern "C" int func_0020C65C()
{
    return 0;
}


extern "C" int func_0020C664()
{
    return 0;
}


extern "C" int func_0020C66C()
{
    return 0;
}


extern "C" int func_0020C674()
{
    return 0;
}


extern "C" int func_0020C67C()
{
    return 0;
}


extern "C" int func_0020C684()
{
    return 0;
}


extern "C" int func_0020C68C()
{
    return 0;
}


extern "C" int func_0020C694()
{
    return 0;
}


extern "C" int func_0020C69C()
{
    return 0;
}


extern "C" int func_0020C6A4()
{
    return 0;
}


extern "C" int func_0020C6AC()
{
    return 0;
}


extern "C" int func_0020C6B4()
{
    return 0;
}


extern "C" int func_0020C6BC()
{
    return 0;
}


extern "C" int func_0020C6C4()
{
    return 0;
}


extern "C" int func_0020C6CC()
{
    return 0;
}


extern "C" int func_0020C6D4()
{
    return 0;
}


extern "C" int func_0020C6DC()
{
    return 0;
}


extern "C" int func_0020C6E4()
{
    return 0;
}


extern "C" int func_0020C6EC()
{
    return 0;
}


extern "C" int func_0020C6F4()
{
    return 0;
}


extern "C" int atoi(const char *);
extern "C" void func_001E1620(GamSndMan *, int, int, int);
extern "C" void func_001E4CC4(GamSndMan *, int, int, int);
extern "C" void func_001E5DE4(GamSndMan *, int, int, int, int, int);
extern "C" void func_001E5540(GamSndMan *, int, int, int, int, int);
extern "C" void func_001E239C(GamSndMan *, unsigned int, EffVec3 *, int, int);
extern "C" void func_001E2704(GamSndMan *, unsigned int, int, int);
extern "C" void func_001E2C40(GamSndMan *, int);
extern "C" void func_001E4540(GamSndMan *, char *, int);
extern "C" void func_001E2DB4(GamSndMan *, unsigned int, EffVec3 *, int, int);
extern "C" void func_001E3138(GamSndMan *, unsigned int, unsigned int, int);
extern "C" void func_001E3698(GamSndMan *, int);
extern "C" int func_001E6CAC(GamSndMan *);
extern "C" int func_001E5BE0(GamSndMan *, int);
extern "C" int func_001C6C28(GamMan *);
extern "C" void func_001C7500(GamMan *, int);
extern "C" void func_001C75BC(GamMan *, int);
extern "C" void func_001C766C(GamMan *);
extern "C" void func_001C76CC(GamMan *);

// The first fields of a GamSndMessage, all these requests set.
struct GamSndArg {
    int m_unk00;                        // +0x00
    int m_unk04;                        // +0x04
    float m_unk08;                      // +0x08
    int m_unk0C;                        // +0x0C
    int m_unk10;                        // +0x10
    int m_unk14[3];                     // +0x14
};

// Script command: sound (theCmd picks which; 40s and up are streams).
extern "C" int func_0020C6FC(unsigned int theCmd, int theArg, int theArg2, int theArg3, int theArg4, int theArg5)
{
    GamSndArg arg;
    GamSndMessage req;
    switch (theCmd) {
    case 0:
        break;
    case 1:
        func_001E6734(D_007812C0.getGamSnd(), 0xD, theArg, theArg2, 0, -1);
        break;
    case 2:
        func_001E6734(D_007812C0.getGamSnd(), 0xD, theArg, theArg2, theArg3, -1);
        break;
    case 3:
        D_007812C0.getGamSnd()->m_mode = theArg != 0;
        break;
    case 4: {
        GamSndMan *snd = D_007812C0.getGamSnd();
        func_001E1620(snd, 1, 0, -1);
        func_001E6734(snd, 0x11, 0x40, 0x40, 0, -1);
        break;
    }
    case 5:
        func_001E6734(D_007812C0.getGamSnd(), 0x12, 0x40, 0x40, 0, -1);
        break;
    case 6:
        func_001E6734(D_007812C0.getGamSnd(), 0xE, theArg, theArg2, theArg3, -1);
        break;
    case 7:
        func_001E6734(D_007812C0.getGamSnd(), 0xF, theArg, theArg2, theArg3, -1);
        break;
    case 8:
        func_001E4CC4(D_007812C0.getGamSnd(), theArg, theArg2, theArg3);
        break;
    case 40:
        func_001E5DE4(D_007812C0.getGamSnd(), theArg, theArg2, theArg3, theArg4, theArg5);
        break;
    case 41:
        func_001E5540(D_007812C0.getGamSnd(), theArg, theArg2, theArg3, theArg4, theArg5);
        break;
    case 42:
        func_001E6734(D_007812C0.getGamSnd(), 0x1C, theArg, 0x40, 0, -1);
        break;
    case 43:
        func_001E6734(D_007812C0.getGamSnd(), 0x1D, theArg, 0x40, 0, -1);
        break;
    case 44:
        func_001E6734(D_007812C0.getGamSnd(), 0x1E, theArg, 0x40, 0, -1);
        break;
    case 10:
        if (func_001E7D7C(&D_007A3D80, D_007812C0.m_movieTaskID) == 0) {
            func_001E4EBC(D_007812C0.getGamSnd(), theArg, 1, 0, 0);
        }
        break;
    case 11: {
        GamSndMan *snd = D_007812C0.getGamSnd();
        func_001E1620(snd, 1, theArg, -1);
        func_001E5E58(snd, theArg, 1, 0);
        break;
    }
    case 12:
        if (func_001E7D7C(&D_007A3D80, D_007812C0.m_movieTaskID) == 0) {
            func_001E4EBC(D_007812C0.getGamSnd(), theArg, 0, (EffVec4 *)theArg2, 0);
        }
        break;
    case 13:
        if (func_001E7D7C(&D_007A3D80, D_007812C0.m_movieTaskID) == 0) {
            func_001E4EBC(D_007812C0.getGamSnd(), theArg, 1, 0, 0);
        }
        break;
    case 14:
        if (func_001E7D7C(&D_007A3D80, D_007812C0.m_movieTaskID) == 0) {
            func_001E50C8(D_007812C0.getGamSnd(), theArg, theArg2, theArg3, *(float *)&theArg4, theArg5, 0, 0);
        }
        break;
    case 15: {
        GamSndMan *snd = D_007812C0.getGamSnd();
        func_001E1620(snd, 1, theArg, -1);
        func_001E5E58(snd, theArg, 8, 0);
        break;
    }
    case 16: {
        arg.m_unk00 = theArg2;
        arg.m_unk04 = theArg3;
        arg.m_unk08 = *(float *)theArg4;
        arg.m_unk10 = theArg5;
        func_001E5E58(D_007812C0.getGamSnd(), theArg, 5, (GamSndMessage *)&arg);
        break;
    }
    case 17: {
        arg.m_unk00 = theArg2;
        arg.m_unk04 = theArg3;
        arg.m_unk08 = *(float *)theArg4;
        arg.m_unk10 = theArg5;
        func_001E5E58(D_007812C0.getGamSnd(), theArg, 0xB, (GamSndMessage *)&arg);
        break;
    }
    case 18: {
        GamSndMessage msg;
        msg.m_unk04 = theArg2;
        msg.m_unk08 = theArg3;
        msg.m_unk14 = theArg4;
        msg.m_unk00 = theArg;
        func_001E5E58(D_007812C0.getGamSnd(), theArg, 0x13, &msg);
        break;
    }
    case 19:
        func_001E239C(D_007812C0.getGamSnd(), theArg, (EffVec3 *)theArg2, theArg3, 0);
        break;
    case 20:
        func_001E2704(D_007812C0.getGamSnd(), theArg, theArg2, 0);
        break;
    case 21:
        func_001E2AA0(D_007812C0.getGamSnd(), theArg, theArg2);
        break;
    case 22:
        func_001E2C40(D_007812C0.getGamSnd(), theArg);
        break;
    case 23: {
        EffVec3 *pos = (EffVec3 *)theArg2;
        int scene = func_001C6C28(&D_007812C0);
        func_001E239C(D_007812C0.getGamSnd(), theArg, pos, scene, 4);
        break;
    }
    case 25:
        return func_001E5E58(D_007812C0.getGamSnd(), theArg, 0x16, 0);
    case 26:
        func_001E5E58(D_007812C0.getGamSnd(), theArg, 6, (GamSndMessage *)&theArg2);
        break;
    case 27:
        func_001E5E58(D_007812C0.getGamSnd(), theArg, 0xC, (GamSndMessage *)&theArg2);
        break;
    case 28:
        return func_001E4D04(D_007812C0.getGamSnd(), (const char *)theArg);
    case 29:
        func_001E5E58(D_007812C0.getGamSnd(), theArg, 4, (GamSndMessage *)theArg2);
        break;
    case 30: {
        req.m_unk00 = theArg;
        req.m_unk14 = theArg2;
        TskSnd *task = new TskSnd(6, &req);
        func_001E71FC(&D_007A3D80, 1, -1, 1, 0, task, 0, 0, 1);
        break;
    }
    case 31:
        func_001E239C(D_007812C0.getGamSnd(), theArg, (EffVec3 *)theArg2, theArg3, 0x20);
        break;
    case 32:
        func_001E2704(D_007812C0.getGamSnd(), theArg, theArg2, 0x20);
        break;
    case 45:
        func_001E4540(D_007812C0.getGamSnd(), (char *)theArg, 0);
        break;
    case 46:
        func_001E4540(D_007812C0.getGamSnd(), (char *)theArg, 1);
        break;
    case 47: {
        const char *text = reinterpret_cast<const char *>(theArg);
        char num[3];
        num[0] = text[0];
        num[1] = text[1];
        num[2] = 0;
        int n = atoi(num);
        func_001E6734(D_007812C0.getGamSnd(), 0x19, 0, 0, 0, n);
        break;
    }
    case 48:
        func_001C7500(&D_007812C0, theArg);
        break;
    case 100:
        func_001C75BC(&D_007812C0, theArg);
        break;
    case 101:
        func_001C766C(&D_007812C0);
        break;
    case 102:
        func_001C76CC(&D_007812C0);
        break;
    case 52:
        return func_001E5250(D_007812C0.getGamSnd(), theArg, 1, 0, 0, 0);
    case 53: {
        GamSndMan *snd = D_007812C0.getGamSnd();
        func_001E1620(snd, 2, 0, theArg);
        func_001E5660(snd, theArg, 1, 0);
        break;
    }
    case 54:
        func_001E5428(D_007812C0.getGamSnd(), theArg, theArg2, theArg3, theArg5, -1, 0, *(float *)&theArg4);
        break;
    case 55: {
        GamSndMan *snd = D_007812C0.getGamSnd();
        func_001E1620(snd, 2, 0, theArg);
        func_001E5660(snd, theArg, 8, 0);
        break;
    }
    case 56: {
        arg.m_unk00 = theArg2;
        arg.m_unk04 = theArg3;
        func_001E5660(D_007812C0.getGamSnd(), theArg, 2, (GamSndMessage *)&arg);
        break;
    }
    case 57: {
        arg.m_unk08 = *(float *)&theArg2;
        func_001E5660(D_007812C0.getGamSnd(), theArg, 3, reinterpret_cast<GamSndMessage *>(&arg.m_unk08));
        break;
    }
    case 58:
        func_001E5660(D_007812C0.getGamSnd(), theArg, 4, (GamSndMessage *)theArg2);
        break;
    case 59: {
        arg.m_unk00 = theArg2;
        arg.m_unk04 = theArg3;
        arg.m_unk08 = *(float *)&theArg4;
        func_001E5660(D_007812C0.getGamSnd(), theArg, 5, (GamSndMessage *)&arg);
        break;
    }
    case 60: {
        arg.m_unk00 = theArg2;
        arg.m_unk04 = theArg3;
        arg.m_unk08 = *(float *)&theArg4;
        func_001E5660(D_007812C0.getGamSnd(), theArg, 0xB, (GamSndMessage *)&arg);
        break;
    }
    case 61: {
        GamSndMessage msg;
        msg.m_unk04 = theArg2;
        msg.m_unk08 = theArg3;
        msg.m_unk14 = theArg4;
        msg.m_unk00 = theArg;
        func_001E5660(D_007812C0.getGamSnd(), theArg, 0x13, &msg);
        break;
    }
    case 63:
        func_001E2DB4(D_007812C0.getGamSnd(), theArg, (EffVec3 *)theArg2, theArg3, 0);
        break;
    case 64:
        func_001E3138(D_007812C0.getGamSnd(), theArg, theArg2, 0);
        break;
    case 65:
        func_001E34EC(D_007812C0.getGamSnd(), theArg, theArg2);
        break;
    case 66:
        func_001E3698(D_007812C0.getGamSnd(), theArg);
        break;
    case 67: {
        EffVec3 *pos = (EffVec3 *)theArg2;
        int scene = func_001C6C28(&D_007812C0);
        func_001E2DB4(D_007812C0.getGamSnd(), theArg, pos, scene, 4);
        break;
    }
    case 68:
        return func_001E5250(D_007812C0.getGamSnd(), theArg, theArg2, 0, 0, 0);
    case 69:
        func_001E5428(D_007812C0.getGamSnd(), theArg, theArg2, theArg3, theArg5, -1, 0, *(float *)&theArg4);
        break;
    case 70:
        return func_001E4AB8(D_007812C0.getGamSnd(), (const char *)theArg);
    case 71:
        func_001E5250(D_007812C0.getGamSnd(), theArg, -1, (EffVec4 *)theArg2, 0, 0);
        break;
    case 72:
        func_001E2DB4(D_007812C0.getGamSnd(), theArg, (EffVec3 *)theArg2, theArg3, 0x20);
        break;
    case 73:
        func_001E3138(D_007812C0.getGamSnd(), theArg, theArg2, 0x20);
        break;
    case 80:
        return func_001E5660(D_007812C0.getGamSnd(), theArg, 0x16, 0);
    case 81:
        return func_001E5660(D_007812C0.getGamSnd(), theArg, 0x16, 0) != 0 ? 0 : 0xCCCCCCCC;
    case 82:
        return func_001E5660(D_007812C0.getGamSnd(), theArg, 0x16, 0) == 0 ? 0 : 0xCCCCCCCC;
    case 90:
        return func_001E5250(D_007812C0.getGamSnd(), theArg, 0, 0, 1, 0);
    case 91:
        return func_001E6CAC(D_007812C0.getGamSnd());
    case 92: {
        GamSndMan *snd = D_007812C0.getGamSnd();
        int id = func_001E5BE0(snd, theArg);
        if (id == -1) {
            return 0;
        }
        GamSndMessage msg;
        msg.m_unk04 = theArg2;
        msg.m_unk08 = theArg3;
        msg.m_unk14 = theArg4;
        msg.m_unk00 = id;
        func_001E5660(snd, id, 0x13, &msg);
        break;
    }
    case 200: {
        GamSndMan *snd = D_007812C0.getGamSnd();
        func_001E5250(snd, theArg, 0, 0, 0, 0x100);
        func_001E5660(snd, theArg, 4, (GamSndMessage *)1);
        break;
    }
    }
    return 0;
}


extern "C" int func_0020D428(unsigned int arg0, int arg1)
{
  BedMemoryInfo info;
  int base;
  int *field;
  int *field2;
  int temp_s0;
  int prio;
  int temp_v0;
  D_006E9800.getInfo(&info, 0);
  switch (arg0)
  {
    case 1:
      base = (int) (field2 = (int *)&D_007812C0);
      if (func_001E7D7C(&D_007A3D80, ((GamMan *)base)->m_movieTaskID) == 0)
    {
      field = &((GamMan *)base)->m_movieTaskID;
      func_0017F5E8(&D_007B2580, 1);
      if (func_001E7D7C(&D_007A3D80, *field) == 0)
      {
        temp_v0 = (int)operator new(0x80);
        func_001F438C((TskMovie *)temp_v0, (const char *)arg1);
        prio = -1;
        func_001E71FC(&D_007A3D80, 1, prio, 1, 0, (CmnITask *)temp_v0, 0, field, 0x11);
        return 0xCCCCCCCD;
      }
    }
      break;

    case 2:
      base = (int) (&D_007812C0);
      field2 = &((GamMan *)base)->m_movieTaskID;
      if (func_001E7D7C(&D_007A3D80, *field2) != 0)
    {
      func_001E7724(&D_007A3D80, *field2);
    }
      temp_v0 = func_00211318(&D_007A4440, 5U);
      if (temp_v0 == 0)
    {
      return 0;
    }
      return 0xCCCCCCCC;

    case 3:
      return func_001E7D7C(&D_007A3D80, *((int *) (&D_007A3574)));

    case 4:
      temp_s0 = *((int *) (&D_007A3574));
      if (func_001E7D7C(&D_007A3D80, temp_s0) == 0)
    {
      return ((*((int *) (((char *) func_001E79C0(&D_007A3D80, temp_s0)) + 8))) >= 0x65) ? (0) : (0xCCCCCCCC);
    }
      break;

    case 5:
      return func_00182BE8();

    case 0:

    case 6:

    case 7:

    case 8:

    case 9:

    case 10:
      break;

  }

  return 0;
}
