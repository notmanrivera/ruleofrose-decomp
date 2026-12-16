#include "include_asm.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "unk/001BE2CC.h"
#include "ror.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/gamstat.h"
#include "game/gamflags.h"
#include "mag/magsystem.h"
#include "unk/001D1BEC.h"
#include "mnu/mnucommon.h"
class EffMan;
class GamUnq200;
class GamUnqMan;
class MnuSelectLanguage;
class MnuRpk;
class HfmObj3;
class HfmRect3;
class WrdRoom;
class WrdSrv;
class GamMapObj;
class GamTrgMan;
class ACHRstat;
class S2dMes;
class SysNowLoadingCtor;
extern "C" int func_001BEE8C(FntCanvas *);
extern int D_002B8DA8[];
extern "C" void func_001D3588(GamMan *);
extern "C" void func_0017756C(EffMan *, int);
extern "C" void func_001C7A4C(GamMan *, unsigned short);
extern "C" void func_001C9784(GamMan *, unsigned short);
extern "C" GamUnq200 *func_001DBFA0(GamUnqMan *, unsigned short);
extern "C" void func_0017F200(void *);
extern "C" void rxGsVSync(int);
extern "C" int func_001C8A28(void *, int, int);
extern "C" int func_001BFFCC(FntCanvas *, int);
extern "C" int func_001C020C(FntCanvas *, int);
extern "C" int func_001BE084(MnuSelectLanguage *);
extern "C" void func_001BDC54(MnuSelectLanguage *);
extern "C" void func_0018BC18(MnuRpk *, int);
extern "C" void func_00183B24(MnuMsgWin *, int);
extern "C" void func_0017762C(EffMan *);
extern "C" void func_00143D7C(HfmObj3 *, HfmRect3 *, int);
extern "C" int func_001C6FE0(GamMan *, int, int, int);
extern "C" void func_001CC250(GamMan *, int, int, int, int, int);
extern "C" int func_001CFBE4(int, unsigned int, int);
extern "C" WrdRoom *func_0017EA44(WrdSrv *, int);
extern "C" int func_001DB8E8(GamMapObj *, unsigned int, int);
extern char D_00298EE0[];
extern char D_006E9640[];
extern "C" int func_001D2B10(GamMan *, int);
extern "C" void func_001D89C4(ObjStat *, float *);
extern "C" void func_001DB7CC(ObjStat *, float *);
extern "C" void func_001331F4(MagScene *, int, int, int, int, int, float);
extern "C" char vtbl_GamMan[] asm("_vt$6GamMan");
extern "C" void GamSndMan__vfunc_01(void *, int);
extern "C" void func_001DD3EC(GamTrgMan *, int);
extern "C" float func_0010A650__8DogActor(void *);
extern "C" void *bsearch(const void *, const void *, unsigned int, unsigned int, int (*)(const void *, const void *));
extern "C" int func_001C0534(FntCanvas *, unsigned int);
int cmpU16(unsigned short *, unsigned short *);
extern "C" int func_001D966C(int);
extern "C" void func_001CCC30(void *, unsigned int);
extern "C" int func_001C0148(FntCanvas *, int);
extern "C" void func_00176CC8(void *, void *);
extern "C" void func_001CBA0C(GamMan *, void *, int);
extern const char *D_002B8C90[];
extern "C" int func_00191D20(S2dMes *, int, int);
extern "C" int func_00191D74(S2dMes *, int, int);
extern "C" int func_001E7D7C(GamTaskMan *, int);
extern "C" int isWindowOpen__8MagScenei(void *, int);
extern "C" void func_001DC48C(void *, int, int, int *);
extern "C" int func_001DD00C(GamUnqMan *, int, int);
extern int D_002B8870;
extern "C" int func_00191BA8(S2dMes *, int, int, int);
extern "C" int func_00191C64(S2dMes *, int, int, int);
extern "C" void setActorLight__9MagSystemii(void *, int, int);
extern "C" void ror_assert(const char *, int, const char *);
extern "C" void func_001CB01C(GamMan *, int);
extern "C" void func_001CDF5C(GamMan *, int, int);
extern "C" int func_0018BD94(MnuRpk *);
extern "C" int rxFileSeek(int, int, int);
void operator delete(void *);
extern "C" int func_001BE564(FileReader *, int);
extern "C" float func_00217F10(float, float);
extern const char D_002FB330[];
extern const char D_002FB350[];
extern MnuRpkEntry D_002B89E0[];
extern int D_006FE04C;
extern int D_00727BD0;
extern "C" int func_001C02F8(FntCanvas *, const unsigned char *);
extern "C" int func_00243788(const char *, int);
extern "C" int rxFileClose(int);
extern "C" int rxFileRead(int, void *, int);
extern "C" int rxFileSync(int, int);
extern "C" int func_00247EB8();
extern "C" int func_00247F00();
extern "C" int func_00247F10();
extern int D_002B8A10[];
extern MnuRpkInitEnt D_002B8BF0[];
extern int D_002B8F50;
extern int D_007B2140;
extern int D_007B2580;
// Translated mechanically from m2c drafts: only what matches byte for byte.

static inline void *gamSub22220() {
    void *p = (void *)&D_007812C0;
    return (char *)p + 0x22220;
}

extern "C" void __10FileReader(FileReader *arg0)
{
    arg0->m_req = 0;
    arg0->m_unk04 = -1;
}

FileReader::~FileReader()
{
    if (m_unk04 >= 0) {
        close();
    }
}

int FileReader::open(const char *arg1)
{
    m_unk04 = func_00243788(arg1, 0x8001);
    return 0;
}

extern "C" int func_001BE36C(FileReader *arg0, int arg1, void *arg2, int arg3)
{
    return rxFileRead(arg1, arg2, arg3);
}

int FileReader::read(void *arg1, int arg2)
{
    int temp_v1;

    temp_v1 = m_unk04;
    if (temp_v1 < 0) {
        return -1;
    }
    return func_001BE36C(this, temp_v1, arg1, arg2);
}

extern "C" int func_001BE3C4(FileReader *arg0, int arg1)
{
    if (arg1 == arg0->m_unk04) {
        rxFileClose(arg1);
        arg0->m_unk04 = -1;
        return 1;
    }
    rxFileClose(arg1);
    return 2;
}

int FileReader::close()
{
    int temp_v1;

    temp_v1 = m_unk04;
    if (temp_v1 < 0) {
        return -1;
    }
    return func_001BE3C4(this, temp_v1);
}

extern "C" int func_001BE444(FileReader *theA, int theB, int theC, int theD)
{
    int mode = 0;

    switch (theD) {
    case 0:
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    }
    return rxFileSeek(theB, theC, mode);
}

extern "C" int func_001BE490(FileReader *arg0, int arg1, int arg2)
{
    int temp_v1;

    temp_v1 = arg0->m_unk04;
    if (temp_v1 < 0) {
        return -1;
    }
    return func_001BE444(arg0, temp_v1, arg1, arg2);
}

extern "C" int func_001BE4C8(FileReader *arg0, int arg1, int *arg2)
{
    int temp_v0;
    int var_v1;

    var_v1 = 0;
    temp_v0 = arg0->m_unk04;
    if (temp_v0 >= 0) {
        var_v1 = rxFileSync(temp_v0, 1);
    }
    if (arg2 != 0) {
        *arg2 = arg0->m_unk04;
    }
    return var_v1 == 0;
}

extern "C" void func_001BE524__10FileReaderP11FileReadReqi(FileReader *self, FileReadReq *theReq, int theA)
{
    self->m_req = theReq;
    theReq->m_unk04 = 0;
    return (void)func_001BE564(self, theA);
}

extern "C" void func_001BE548(FileReader *theOut, FileReadReq *theA, int theB)
{
    theOut->m_req = theA;
    return (void)func_001BE564(theOut, theB);
}

struct SysNowLoading;
extern "C" void func_002051CC(SysNowLoading *);
extern SysNowLoadingCtor *D_002D8FFC;
extern "C" int func_001BE564(FileReader *self, int arg1)
{
    while (1) {
        while ((self->m_req->m_unk04 & 1) == 0) {
            FileReadReq *req = self->m_req;
            int state = req->m_unk04;
            switch (state >> 1) {
            case 0:
                if (req->m_name != 0) {
                    self->open(req->m_name);
                    register FileReadReq *r PS2_REG("$3") = self->m_req;
                    r->m_unk00 = self->m_unk04;
                    self->m_req->m_name = 0;
                    goto inc_state;
                }
                req->m_unk04 = state + 2;
                continue;
            case 1:
                if (req->m_unk14 >= 0) {
                    func_001BE444(self, req->m_unk00, req->m_offset, req->m_unk14);
                    self->m_req->m_unk14 = -1;
                    goto inc_state;
                }
                req->m_unk04 = state + 2;
                continue;
            case 2:
                if (req->m_size > 0) {
                    func_001BE36C(self, req->m_unk00, req->m_buf, req->m_size);
                    self->m_req->m_size = 0;
                    goto inc_state;
                }
                req->m_unk04 = state + 2;
                continue;
            case 3:
                if (req->m_unk20 != 0) {
                    func_001BE3C4(self, req->m_unk00);
                    self->m_req->m_unk20 = 0;
                inc_state:
                    self->m_req->m_unk04++;
                    continue;
                }
                req->m_unk04 = state + 2;
                return 0;
            default:
                return 0;
            }
        }

        if (arg1 == 0) {
            do {
                if (D_002D8FFC != 0) {
                    func_002051CC((SysNowLoading *)D_002D8FFC);
                } else {
                    rxGsVSync(1);
                    func_0017F200(&D_007B2580);
                }
            } while (func_001BE4C8(self, 0, 0) != 1);
        } else {
            int r = func_001BE4C8(self, 0, 0);
            if (r < 0) {
                return -100;
            }
            if (r == 0) {
                return 1;
            }
        }
        self->m_req->m_unk04++;
    }
}

extern "C" void __11FileReadReq(FileReadReq *arg0)
{
    memset((void *)arg0, 0, 0x24);
    arg0->m_unk00 = -1;
}

extern "C" int func_001BE768(const char *theName)
{
    int fd = func_00243788(theName, 0x8001);
    if (fd < 0) {
        return fd;
    }

    while (rxFileSync(fd, 1) != 0) {
        rxGsVSync(1);
        func_0017F200(&D_007B2580);
    }

    int size = rxFileSeek(fd, 0, 2);

    while (rxFileSync(fd, 1) != 0) {
        rxGsVSync(1);
        func_0017F200(&D_007B2580);
    }

    rxFileClose(fd);

    while (rxFileSync(fd, 1) != 0) {
        rxGsVSync(1);
        func_0017F200(&D_007B2580);
    }

    return size;
}

int fileExists(const char *theName)
{
    int r = func_00243788(theName, 1);

    if (r < 0) {
        return 0;
    }
    rxFileClose(r);
    return 1;
}

extern "C" int func_001BE880()
{
    return func_00247EB8();
}

extern "C" int func_001BE894()
{
    return func_00247F00();
}

extern "C" int func_001BE8A8()
{
    return func_00247F10();
}

extern "C" int func_001BE8BC(const unsigned char *arg0, int *arg1, int *arg2, int *arg3)
{
    int yearDays = 0;
    int leap = 0;
    int days = 0;
    int i;

    *arg1 = 0;
    *arg2 = 0;
    if ((unsigned char)(arg0[6] - 1) >= 12) {
        return 0;
    }

    unsigned char year = arg0[7];
    if ((year & 3) == 0) {
        leap = 1;
        if ((year % 100U) == 0) {
            leap = ((int)year % 400 == 0);
        }
    }

    for (i = 0; i < 12; i++) {
        yearDays += D_002B8DA8[i];
        if (i == 1) {
            yearDays += leap;
        }
    }

    int yearSec = yearDays * 0x15180;
    *arg3 = yearSec;

    for (i = 0; i < arg0[6] - 1; i++) {
        days += D_002B8DA8[i];
        if (i == 1) {
            days += leap;
        }
    }

    days += arg0[5];
    int sec = (((days * 24 + arg0[3]) * 60 + arg0[2]) * 60) + arg0[1];
    *arg1 = sec;
    *arg2 = yearSec - sec;
    return 1;
}

// NON_MATCHING: 51/83 differ (size 0x14C, game 0x158), 13 edits
#ifdef NON_MATCHING
extern "C" int X_func_001BE8BC(const unsigned char *, int *, int *, int *) asm("func_001BE8BC");
extern "C" int func_001BEA18(const unsigned char *arg0, const unsigned char *arg1, int *arg2, int *arg3)
{
    int a0 = 0;
    int a1 = 0;
    int a2 = 0;
    int b0 = 0;
    int b1 = 0;
    int b2 = 0;

    *arg2 = 0;
    *arg3 = 0;

    int ok = X_func_001BE8BC(arg0, &a0, &a1, &a2);
    if (ok != 1) {
        return 0;
    }
    if (X_func_001BE8BC(arg1, &b0, &b1, &b2) != ok) {
        return 0;
    }

    int y1 = arg1[7];
    int prev;
    if (y1 == 0) {
        prev = 99;
    } else {
        prev = y1 - 1;
    }
    int diff;
    if (arg0[7] == y1) {
        diff = b0 - a0;
    } else if (arg0[7] == prev) {
        diff = a1 + b0;
    } else {
        diff = 0x57E04;
    }

    int h = diff / 3600;
    *arg2 = h;
    if (h >= 100) {
        *arg2 = 99;
        *arg3 = 59;
        return 1;
    }
    *arg3 = diff % 3600;
    *arg3 /= 60;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001BE2CC", func_001BEA18);
#endif

extern "C" void func_001BEB70(FntCanvas *arg0)
{
    register int state PS2_REG("$2") = 2;
    register int mode PS2_REG("$3") = 4;
    arg0->m_bpp = mode;
    arg0->m_propStep = state;
    arg0->m_bgColor = 0x80;
    arg0->m_alphaFlag = 1;
    arg0->m_ownBuf = 0;
    arg0->m_buf = 0;
    arg0->m_width = 0;
    arg0->m_height = 0;
    arg0->m_bufSize = 0;
    arg0->m_fgColor = 0;
    arg0->m_cellW = 0;
    arg0->m_cellH = 0;
    arg0->m_glyphCount = 0;
    arg0->m_fnt = 0;
    arg0->m_fixedStep = 0;
    arg0->m_unk00 = 0;
}

extern "C" void func_001BEBC4(void *self, int theFlags)
{
    if (theFlags & 1) {
        return operator delete(self);
    }
}

// NON_MATCHING: 18/113 differ, 18 edits
#ifdef NON_MATCHING
extern "C" void X_func_001C0078(FntCanvas *, int, int *, int *, int *) asm("func_001C0078");
extern "C" void func_001BEBEC(FntCanvas *arg0, FntDataHdr *arg1)
{
    if (arg1 == 0) {
        return;
    }

    arg0->m_fnt = arg1;
    arg0->m_cellW = arg1->m_cellW;
    arg0->m_cellH = arg1->m_cellH;
    arg0->m_fntBpp = arg1->m_bpp;
    int count = arg1->m_glyphCount;
    arg0->m_glyphCount = count;
    if (arg1->m_flags0B & 2) {
        arg0->m_glyphCount = count - 0x1130;
    }
    FntDataHdr *p = arg0->m_fnt;
    if (p->m_flags0B & 4) {
        arg0->m_glyphCount = arg0->m_glyphCount - 0xDE0;
    }
    arg0->m_codeTbl = 0;
    arg0->m_metricTbl = 0;
    arg0->m_bmpTbl = 0;
    arg0->m_useProp = 0;
    arg0->m_hasMetrics = 0;

    if (p->m_codeTblOff != 0) {
        register long off PS2_REG("$5") = p->m_codeTblOff;
        arg0->m_codeTbl = (int)(off + (int)arg0->m_fnt + 4);
    }
    if (p->m_metricTblOff != 0) {
        register long off PS2_REG("$5") = p->m_metricTblOff;
        arg0->m_metricTbl = (int)(off + (int)arg0->m_fnt + 4);
        arg0->m_useProp = 1;
        arg0->m_hasMetrics = 1;
    }
    if (p->m_bmpTblOff != 0) {
        register long off PS2_REG("$5") = p->m_bmpTblOff;
        arg0->m_bmpTbl = (int)(off + (int)arg0->m_fnt + 4);
    }

    int a = 0;
    int b = 0;
    int c = 0;
    X_func_001C0078(arg0, 'A', &a, &b, &c);
    X_func_001C0078(arg0, 'Z', &a, &b, &c);
    X_func_001C0078(arg0, 'a', &a, &b, &c);
    X_func_001C0078(arg0, 'z', &a, &b, &c);

    int bits = arg0->m_cellW * arg0->m_fntBpp;
    int stride = (bits >> 3) + ((bits & 7) != 0);
    int glyphSize = stride * arg0->m_cellH;
    arg0->m_rowBytes = stride;
    arg0->m_glyphBytes = glyphSize;
    arg0->m_totalBmpSize = glyphSize * count;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001BE2CC", func_001BEBEC);
#endif

extern "C" int func_001BEDB0()
{
    return 1;
}

extern "C" int func_001BEDB8()
{
    return 1;
}

extern "C" int func_001BEDC0(FntCanvas *arg0, unsigned char *arg1, int arg2, int arg3, int arg4)
{
    func_001BEE8C(arg0);
    arg0->m_width = arg2 & 0xFF80;
    int w;
    if (arg4 == 4) {
        arg0->m_height = arg3 & 0xFF80;
    } else {
        if (arg4 != 8) {
            goto invalid;
        }
        arg0->m_height = arg3 & 0xFFC0;
    }

    w = arg0->m_width;
    if (w == 0) {
    invalid:
        return 0;
    }
    int h = arg0->m_height;
    if (h == 0) {
        return 0;
    }

    int size = w * h;
    arg0->m_bpp = arg4;
    switch (arg4) {
    case 4:
        size >>= 1;
    case 8:
        break;
    default:
        return 0;
    }
    arg0->m_buf = arg1;
    arg0->m_bufSize = size;
    arg0->m_ownBuf = 0;
    return 1;
}

extern "C" int func_001BEE8C(FntCanvas *arg0)
{
    if (arg0->m_ownBuf == 1) {
        if (arg0->m_buf == 0) {
            return 0;
        }
        arg0->m_ownBuf = 0;
        arg0->m_buf = 0;
    } else {
        if (arg0->m_buf == 0) {
            return 0;
        }
        arg0->m_ownBuf = 0;
        arg0->m_buf = 0;
    }
    return 1;
}

// FntCanvas::clear keeps extern "C" under its GCC 2 mangled name: with it
// as a fifth member of FntCanvas (utl/fntcanvas.h), ee-gcc 2.96 compiled
// TskMtnMove::isMotionDone (matched) differently on main 63c098ca. The
// other four are real members.
extern "C" int clear__9FntCanvas(FntCanvas *self)
{
    void *p = self->m_buf;

    if (p == 0) {
        return 0;
    }
    memset((void *)p, self->m_bgColor, self->m_bufSize);
    return 1;
}

int FntCanvas::getCharWidth(int theA)
{
    if (isHalfWidth(theA) == 1) {
        return m_cellW >> 1;
    }
    return m_cellW;
}

extern "C" int func_001BEF24(FntCanvas *arg0, int arg1, int arg2, int arg3, int arg4)
{
    unsigned char *buf = arg0->m_buf;
    if (buf == 0) {
        return 0;
    }

    int pitch = arg0->m_width;
    int x, y;
    unsigned char *p;
    if (arg0->m_bpp == 4) {
        int c = arg0->m_bgColor & 0xF;
        unsigned char color = c | (c << 4);
        unsigned char *row = buf + (arg1 >> 1) + ((pitch >> 1) * arg2);
        int w = arg3 >> 1;
        for (y = 0; y < arg4; y++) {
            p = row + (arg0->m_width >> 1) * y;
            if (w > 0) {
                x = w;
                do {
                    --x;
                    *p++ = color;
                } while (x != 0);
            }
        }
    } else {
        unsigned char *row = buf + arg1 + (pitch * arg2);
        for (y = 0; y < arg4; y++) {
            p = row + arg0->m_width * y;
            if (arg3 > 0) {
                x = arg3;
                do {
                    --x;
                    *p++ = (unsigned char)arg0->m_bgColor;
                } while (x != 0);
            }
        }
    }

    return 1;
}

INCLUDE_ASM("asm/nonmatchings/unk/001BE2CC", func_001BF024);

// NON_MATCHING: 316/344 differ (size 0x560, game 0x56C), 333 edits
#ifdef NON_MATCHING
extern "C" void func_001BF8C4(FntCanvas *arg0, int arg1, int arg2, int arg3)
{
    int xShift = 0;
    int nibbleShift = 0;
    int is8bpp = 1;

    if (arg0->m_buf == 0) {
        return;
    }

    int bpp = arg0->m_bpp;
    int w = arg0->m_width;
    if (bpp == 4) {
        nibbleShift = 4;
        xShift = 1;
        is8bpp = 0;
    }

    int fg = arg0->m_fgColor;
    int pitch = (bpp == 4) ? (w >> 1) : w;
    int idx = func_001BFFCC(arg0, arg3);
    if (idx < 0) {
        return;
    }

    int fntBpp = arg0->m_fntBpp;
    unsigned char *src = (unsigned char *)(arg0->m_bmpTbl + arg0->m_glyphBytes * idx);
    unsigned char *dst = arg0->m_buf + (arg1 >> xShift) + arg2 * (arg0->m_width >> xShift);
    int x, y;

    if (is8bpp == 0) {
        if (fntBpp == 1) {
            fg |= 3;
            for (y = 0; y < arg0->m_cellH; y++) {
                unsigned char *p = dst + pitch * y;
                unsigned char *s = src + arg0->m_rowBytes * y;
                for (x = 0; x < arg0->m_rowBytes; x++) {
                    int c = s[x];
                    unsigned int b0 = (unsigned char)c >> 7;
                    int b1 = (c >> 6) & 1;
                    int t = b0 ? (b0 | fg) : b0;
                    unsigned char *q = p;
                    *p++ = t;
                    int prev = p[-1];
                    if (b1 != 0) {
                        prev |= (b1 | fg) << nibbleShift;
                    }
                    *q = prev;

                    int b2 = (c >> 5) & 1;
                    int b3 = (c >> 4) & 1;
                    t = b2 ? (b2 | fg) : b2;
                    q = p;
                    *p++ = t;
                    prev = p[-1];
                    if (b3 != 0) {
                        prev |= (b3 | fg) << nibbleShift;
                    }
                    *q = prev;

                    int b4 = (c >> 3) & 1;
                    int b5 = (c >> 2) & 1;
                    t = b4 ? (b4 | fg) : b4;
                    q = p;
                    *p++ = t;
                    prev = p[-1];
                    if (b5 != 0) {
                        prev |= (b5 | fg) << nibbleShift;
                    }
                    *q = prev;

                    int b6 = (c >> 1) & 1;
                    int b7 = c & 1;
                    t = b6 ? (b6 | fg) : b6;
                    q = p;
                    *p++ = t;
                    prev = p[-1];
                    if (b7 != 0) {
                        prev |= (b7 | fg) << nibbleShift;
                    }
                    *q = prev;
                }
            }
        } else if (fntBpp == 2) {
            for (y = 0; y < arg0->m_cellH; y++) {
                unsigned char *p = dst + pitch * y;
                unsigned char *s = src + arg0->m_rowBytes * y;
                for (x = 0; x < arg0->m_rowBytes; x++) {
                    int c = s[x];
                    unsigned int b0 = (unsigned char)c >> 6;
                    int b1 = (c >> 4) & 3;
                    int b2 = (c >> 2) & 3;
                    int b3 = c & 3;
                    int t0 = b0 ? (b0 | fg) : b0;
                    unsigned char *q0 = p;
                    *p++ = t0;
                    int prev0 = p[-1];
                    if (b1 != 0) {
                        prev0 |= (b1 | fg) << nibbleShift;
                    }
                    *q0 = prev0;

                    int t1 = b2 ? (b2 | fg) : b2;
                    unsigned char *q1 = p;
                    *p++ = t1;
                    int prev1 = p[-1];
                    if (b3 != 0) {
                        prev1 |= (b3 | fg) << nibbleShift;
                    }
                    *q1 = prev1;
                }
            }
        }
    } else {
        if (fntBpp == 1) {
            fg |= 3;
            for (y = 0; y < arg0->m_cellH; y++) {
                int outIdx = pitch * y;
                unsigned char *s = src + arg0->m_rowBytes * y;
                for (x = 0; x < arg0->m_rowBytes; x++) {
                    int c = s[x];
                    unsigned int b0 = (unsigned char)c >> 7;
                    int b1 = (c >> 6) & 1;
                    int t0 = b0 ? (b0 | fg) : b0;
                    int t1 = b1 ? ((b1 | fg) << nibbleShift) : 0;
                    dst[outIdx++] = t0;
                    dst[outIdx++] = t1;

                    int b2 = (c >> 5) & 1;
                    int b3 = (c >> 4) & 1;
                    t0 = b2 ? (b2 | fg) : b2;
                    t1 = b3 ? ((b3 | fg) << nibbleShift) : 0;
                    dst[outIdx++] = t0;
                    dst[outIdx++] = t1;

                    int b4 = (c >> 3) & 1;
                    int b5 = (c >> 2) & 1;
                    t0 = b4 ? (b4 | fg) : b4;
                    t1 = b5 ? ((b5 | fg) << nibbleShift) : 0;
                    dst[outIdx++] = t0;
                    dst[outIdx++] = t1;

                    int b6 = (c >> 1) & 1;
                    int b7 = c & 1;
                    t0 = b6 ? (b6 | fg) : b6;
                    t1 = b7 ? ((b7 | fg) << nibbleShift) : 0;
                    dst[outIdx++] = t0;
                    dst[outIdx++] = t1;
                }
            }
        } else if (fntBpp == 2) {
            for (y = 0; y < arg0->m_cellH; y++) {
                int outIdx = pitch * y;
                unsigned char *s = src + arg0->m_rowBytes * y;
                for (x = 0; x < arg0->m_rowBytes; x++) {
                    int c = s[x];
                    unsigned int b0 = (unsigned char)c >> 6;
                    int b1 = (c >> 4) & 3;
                    int b2 = (c >> 2) & 3;
                    int b3 = c & 3;
                    int t0 = b0 ? (b0 | fg) : b0;
                    int t1 = b1 ? ((b1 | fg) << nibbleShift) : 0;
                    dst[outIdx++] = t0;
                    dst[outIdx++] = t1;

                    int t2 = b2 ? (b2 | fg) : b2;
                    int t3 = b3 ? ((b3 | fg) << nibbleShift) : 0;
                    dst[outIdx++] = t2;
                    dst[outIdx++] = t3;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001BE2CC", func_001BF8C4);
#endif

// NON_MATCHING: 63/64 differ, 4 relocs differ (size 0x100, game 0xF8), 40 edits
#ifdef NON_MATCHING
extern "C" void *X_memmove(void *, const void *, unsigned int) asm("memmove");
extern "C" void *X_memset(void *, int, unsigned int) asm("memset");
extern "C" void func_001BFE30(FntCanvas *arg0, int arg1)
{
    int temp_v1 = arg0->m_height;
    if (arg1 >= temp_v1 || arg1 < -temp_v1) {
        return;
    }

    int abs_arg1;
    if (arg1 >= 0) {
        abs_arg1 = arg1;
    } else {
        abs_arg1 = -arg1;
    }

    int size = arg0->m_width * abs_arg1;
    int fill = 0;
    switch (arg0->m_bpp) {
    case 4:
        size >>= 1;
        fill = (arg0->m_bgColor & 0xF) | ((arg0->m_bgColor & 0xF) << 4);
        break;
    case 8:
        fill = arg0->m_bgColor;
        break;
    }

    unsigned char *buf = arg0->m_buf;
    int total = arg0->m_bufSize;
    if (arg1 < 0) {
        X_memmove(buf, buf + size, total - size);
        X_memset(arg0->m_buf + (arg0->m_bufSize - size), fill, size);
    } else {
        X_memmove(buf + size, buf, total - size);
        X_memset(arg0->m_buf, fill, size);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001BE2CC", func_001BFE30);
#endif

extern "C" void func_001BFF28(FntCanvas *self, int theA)
{
    self->m_bgColor = theA;

    switch (self->m_bpp) {
    case 4:
        break;
    case 8:
        if (self->m_alphaFlag != 0) {
            self->m_bgColor = theA | 0x80;
        }
        break;
    }
}

extern "C" void func_001BFF5C(FntCanvas *arg0, int arg1)
{
    arg0->m_alphaFlag = arg1;
}

extern "C" void func_001BFF64(FntCanvas *self, int theA)
{
    switch (self->m_bpp) {
    case 4:
        self->m_fgColor = theA & 0xF;
        break;
    case 8:
        self->m_fgColor = theA & 0xFF;
        if (self->m_alphaFlag != 0) {
            self->m_fgColor = (theA & 0xFF) | 0x80;
        }
        break;
    }
}

int cmpU16(unsigned short *theA, unsigned short *theB)
{
    int a = *theA;
    int b = *theB;

    if (a < b) {
        return -1;
    }
    return b < a;
}

extern "C" int func_001BFFCC(FntCanvas *arg0, int arg1)
{
    short key = arg1;

    if (*(int *)&arg0->m_fnt->m_unk08[0] & 0x06000000) {
        if ((unsigned short)arg1 > 0x813F) {
            int ret = func_001C0534(arg0, (unsigned short)arg1);
            if (ret >= 0) {
                ret += arg0->m_glyphCount;
            }
            return ret;
        }
    }

    void *found = bsearch(&key, (void *)arg0->m_codeTbl, arg0->m_glyphCount, 2, (int (*)(const void *, const void *))cmpU16);
    if (found == 0) {
        return -1;
    }
    return ((int)found - arg0->m_codeTbl) / 2;
}

extern "C" void func_001C0078(FntCanvas *arg0, int arg1, int *arg2, int *arg3, int *arg4)
{
    if (arg1 < 0x20) {
        *arg2 = 0;
        *arg3 = 0;
        *arg4 = 0;
        return;
    }

    if (arg0->m_hasMetrics != 0) {
        int temp = func_001BFFCC(arg0, arg1);
        if (temp < 0) {
            *arg2 = 0;
            *arg3 = arg0->m_cellW;
            *arg4 = 0;
            return;
        }

        *arg2 = func_001C020C(arg0, temp);
        *arg3 = arg0->getGlyphWidth(temp);

        register int var_a0 PS2_REG("$4");
        if (arg0->m_hasMetrics != 0) {
            var_a0 = arg0->m_propStep;
        } else {
            var_a0 = arg0->m_fixedStep;
        }
        *arg4 = var_a0;
        return;
    }

    *arg2 = 0;
    *arg3 = func_001C0148(arg0, arg1);
    *arg4 = 0;
}

extern "C" int func_001C0148(FntCanvas *arg0, int arg1)
{
    register int one PS2_REG("$18") = 1;
    register int var_v0 PS2_REG("$2");
    int flag = 0;

    if (arg0->m_hasMetrics == one) {
        flag = arg0->m_useProp == one;
    }
    if (flag == one) {
        var_v0 = 6;
        if (arg1 != 0x20 && arg1 != 0x8140) {
            return arg0->getGlyphWidth(func_001BFFCC(arg0, arg1));
        }
    } else if (arg0->isHalfWidth(arg1) == one) {
        var_v0 = arg0->m_cellW / 2;
    } else {
        var_v0 = 0;
        if (arg1 >= 0x21) {
            var_v0 = arg0->m_cellW;
        }
    }
    return var_v0;
}

extern "C" int func_001C020C(FntCanvas *arg0, int arg1)
{
    register int one PS2_REG("$3") = 1;
    int flag = 0;

    if (arg0->m_hasMetrics == one) {
        flag = (arg0->m_useProp == one);
    }
    if (flag == one) {
        if (arg1 < 0) {
            return arg0->m_cellW;
        }
        return *(unsigned char *)((arg1 * 2) + arg0->m_metricTbl);
    }
    return 0;
}

int FntCanvas::getGlyphWidth(int theA)
{
    int r = m_cellW;

    if (m_hasMetrics != 0 && m_useProp != 0 && theA >= 0) {
        r = *(unsigned char *)(m_metricTbl + ((theA << 1) + 1 & 0xFF));
    }
    return r;
}

int FntCanvas::isHalfWidth(int arg1)
{
    if ((unsigned int)(arg1 - 0x20) < 0x60U) {
        return 1;
    }
    return (unsigned int)(arg1 - 0xA0) < 0x40U;
}

int FntCanvas::isSjisLead(int arg1)
{
    int v = arg1 & 0xFF00;

    if ((unsigned int)(v - 0x8000) < 0x1F01U) {
        return 1;
    }
    return (unsigned int)(v - 0xE000) < 0xA01U;
}

extern "C" int func_001C02E4(FntCanvas *arg0, int arg1)
{
    return (unsigned int) (arg1 - 0x20) < 0xE0U;
}

extern "C" int func_001C02F0()
{
    return 0;
}

// NON_MATCHING: 37/53 differ, 1 reloc differs (size 0xD4, game 0xD8), 21 edits
#ifdef NON_MATCHING
extern "C" int func_001C02F8(FntCanvas *arg0, const unsigned char *arg1)
{
    const unsigned char *p = arg1;
    int total = 0;
    int c;

    while ((c = *p++) != 0) {
        int width;
        if (arg0->isHalfWidth(c) != 1) {
            c <<= 8;
            c |= *p;
            if (arg0->isSjisLead(c) == 1) {
                p++;
                width = 0x12;
                if (c != 0x8164) {
                    width = 0xA;
                    if (c != 0x8149) {
                        goto call_148;
                    }
                }
                goto add_total;
            }
        } else {
        call_148:
            width = func_001C0148(arg0, c);
        add_total:
            total += width;
            if (arg0->m_hasMetrics != 0) {
                total += arg0->m_propStep;
            } else {
                total += arg0->m_fixedStep;
            }
        }
    }
    return total;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001BE2CC", func_001C02F8);
#endif

extern "C" int func_001C03D0(FntCanvas *arg0, const unsigned char *arg1)
{
    int total = 0;
    int c;
    const unsigned char *p = arg1;

    while ((c = *p++) != 0) {
        if (func_001C02E4(arg0, c) == 1) {
            int width;
            if (c == 0x8164) {
                width = 0x12;
            } else if (c == 0x8149) {
                width = 0xA;
            } else {
                width = func_001C0148(arg0, c);
            }
            total += width;
            if (arg0->m_hasMetrics != 0) {
                total += arg0->m_propStep;
            } else {
                total += arg0->m_fixedStep;
            }
        }
    }
    return total;
}

extern "C" int func_001C047C(FntCanvas *arg0, const unsigned char *arg1)
{
    return func_001C02F8(arg0, arg1);
}

extern "C" int func_001C0490(FntCanvas *arg0, const unsigned char *arg1)
{
    int total = 0;
    int c;
    const unsigned char *p = arg1;

    while ((c = *p++) != 0) {
        if (arg0->isHalfWidth(c) == 1) {
            goto do_add;
        }
        c <<= 8;
        c |= *p;
        if (arg0->isSjisLead(c) == 1) {
            p++;
do_add:
            total += func_001C0148(arg0, c);
        }
    }
    return total;
}

// NON_MATCHING: 32/32 differ, 2 relocs differ (size 0x80, game 0x8C), 31 edits
#ifdef NON_MATCHING
struct C0534Entry { unsigned short m_start; unsigned short m_unk02; unsigned short m_num; unsigned short m_unk06; };
extern C0534Entry D_002B8DE8[] asm("D_002B8DE8");
extern "C" int func_001C0534(FntCanvas *arg0, unsigned int arg1)
{
    unsigned int key = arg1 & 0xFFFF;
    int total = 0;

    if (D_002B8DE8[1].m_start != 0) {
        int i = 1;
        do {
            if (key >= D_002B8DE8[i].m_start) {
                unsigned short start = D_002B8DE8[i].m_start;
                if ((int)key < start + D_002B8DE8[i].m_num) {
                    return total + (key - start);
                }
            }
            total = (total + D_002B8DE8[i].m_num) & 0xFFFF;
            i++;
        } while (D_002B8DE8[i].m_start != 0);
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/001BE2CC", func_001C0534);
#endif

INCLUDE_ASM("asm/nonmatchings/unk/001BE2CC", func_001C05C0);

// GamMan's destructor (vtable slot 1), named through an asm label (GCC 2.96
// cannot compile a definition whose name starts with _$_)
extern "C" void dtor_6GamMan(GamMan *self, int arg1) asm("_$_6GamMan");
extern "C" void dtor_6GamMan(GamMan *self, int arg1)
{
    char *arg0 = (char *)self;
    char *vec = arg0 + 0x1A6C0;
    *(void **)(arg0 + 0x22AB4) = vtbl_GamMan;
    char *finish = *(char **)(vec + 4);
    char *start = *(char **)vec;
    if (start != finish) {
        do {
            start += 0x10;
        } while (start != finish);
    }
    GamSndMan__vfunc_01(arg0 + 0x18E00, 2);
    func_001DD3EC(reinterpret_cast<GamTrgMan *>(arg0 + 0x40), 2);
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/001BE2CC", D_002FB398);

INCLUDE_RODATA("asm/nonmatchings/unk/001BE2CC", D_002FB3A0);

INCLUDE_RODATA("asm/nonmatchings/unk/001BE2CC", D_002FB3A8);

INCLUDE_RODATA("asm/nonmatchings/unk/001BE2CC", D_002FB3B0);
