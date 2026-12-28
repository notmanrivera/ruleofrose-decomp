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
#include "unk/EffMan.h"
#include "unk/0018BD94.h"
#include "utl/filereader.h"
#include "unk/WrdSrv.h"
#include "snd/sndman.h"
#include "vtable.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
class EffMan;
class GamUnq200;
class GamUnqMan;
class MnuSelectLanguage;
class MnuRpk;
class WrdRoom;
class WrdSrv;
class GamMapObj;
class GamTrgMan;
class ACHRstat;
class S2dMes;
class SysNowLoadingCtor;
extern "C" int fntDropBuffer(FntCanvas *);
extern int s_daysPerMonth[];
extern "C" void gamSetSysFlg40000(GamMan *);
extern "C" void gamEquipItem(GamMan *, unsigned short);
extern "C" void gamSetFindTarget(GamMan *, unsigned short);
extern "C" GamUnq200 *unqGetRecord(GamUnqMan *, unsigned short);
extern "C" void rxGsVSync(int);
extern "C" int selectLanguageClose(MnuSelectLanguage *);
extern "C" void selectLanguageTerm(MnuSelectLanguage *);
extern "C" void gamMakeObject(GamMan *, int, int, int, int, int);
extern "C" int mapGetName(GamMapObj *, unsigned int, int);
extern char g_gamMsgFormatBuf[];
extern "C" int gamHasVFchr(GamMan *, int);
extern "C" void fchrSetPos(ObjStat *, float *);
extern "C" void sceneChangeMotion(MagScene *, int, int, int, int, int, float);
#ifdef TARGET_PC
extern int _vt$6GamMan;
#endif
extern "C" void GamSndMan__vfunc_01(void *, int);
extern "C" void trgManDtor(GamTrgMan *, int);
extern "C" float getCurRotY__8DogActor(void *);
extern "C" void *bsearch(const void *, const void *, unsigned int, unsigned int, int (*)(const void *, const void *));
int cmpU16(unsigned short *, unsigned short *);
extern "C" void gamAddObjectEffect(GamMan *, void *, int);
extern "C" int s2dMesSetShown(S2dMes *, int, int);
extern "C" int s2dMesSetAnimated(S2dMes *, int, int);
extern "C" int taskIsAlive(GamTaskMan *, int);
extern "C" int isWindowOpen__8MagScenei(void *, int);
extern int g_itemMysteryNamePtr;
extern "C" int s2dMesSetOffset(S2dMes *, int, int, int);
extern "C" int s2dMesSetPos(S2dMes *, int, int, int);
extern "C" void setActorLight__9MagSystemii(void *, int, int);
extern "C" void ror_assert(const char *, int, const char *);
extern "C" void gamDropMap(GamMan *, int);
extern "C" void gamDropArea(GamMan *, int, int);
extern "C" int rxFileSeek(int, int, int);
void operator delete(void *);
extern "C" float vecToYaw(float, float);
extern const char D_002FB330[];
extern const char D_002FB350[];
extern int D_006FE04C;
extern int D_00727BD0;
extern "C" int fntGetWidthWithStep(FntCanvas *, const unsigned char *);
extern "C" int func_00243788(const char *, int);
extern "C" int rxFileClose(int);
extern "C" int rxFileRead(int, void *, int);
extern "C" int rxFileSync(int, int);
extern "C" int func_00247EB8();
extern "C" int func_00247F00();
extern "C" int func_00247F10();
extern int D_002B8F50;
// Translated mechanically from m2c drafts: only what matches byte for byte.


extern "C" void __10FileReader(FileReader *self)
{
    self->m_req = 0;
    self->m_fd = -1;
}

FileReader::~FileReader()
{
    if (m_fd >= 0) {
        close();
    }
}

int FileReader::open(const char *fileName)
{
    m_fd = func_00243788(fileName, 0x8001);
    return 0;
}

extern "C" int fileReaderRead(FileReader *self, int fd, void *buf, int size)
{
    return rxFileRead(fd, buf, size);
}

int FileReader::read(void *buf, int size)
{
    int fd;

    fd = m_fd;
    if (fd < 0) {
        return -1;
    }
    return fileReaderRead(this, fd, buf, size);
}

extern "C" int fileReaderClose(FileReader *self, int fd)
{
    if (fd == self->m_fd) {
        rxFileClose(fd);
        self->m_fd = -1;
        return 1;
    }
    rxFileClose(fd);
    return 2;
}

int FileReader::close()
{
    int fd;

    fd = m_fd;
    if (fd < 0) {
        return -1;
    }
    return fileReaderClose(this, fd);
}

extern "C" int fileReaderSeekFd(FileReader *theA, int theB, int theC, int theD)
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

extern "C" int fileReaderSeek(FileReader *self, int offset, int whence)
{
    int fd;

    fd = self->m_fd;
    if (fd < 0) {
        return -1;
    }
    return fileReaderSeekFd(self, fd, offset, whence);
}

extern "C" int fileReaderPoll(FileReader *self, int *arg1, int *outFd)
{
    int fd;
    int syncRes;

    syncRes = 0;
    fd = self->m_fd;
    if (fd >= 0) {
        syncRes = rxFileSync(fd, 1);
    }
    if (outFd != 0) {
        *outFd = self->m_fd;
    }
    return syncRes == 0;
}

extern "C" void beginRead__10FileReaderP11FileReadReqi(FileReader *self, FileReadReq *theReq, int theA)
{
    self->m_req = theReq;
    theReq->m_state = 0;
    return (void)fileReaderRun(self, theA);
}

extern "C" int fileReaderBeginReq(FileReader *theOut, FileReadReq *theA, int theB)
{
    theOut->m_req = theA;
    return fileReaderRun(theOut, theB);
}

struct SysNowLoading;
extern "C" void nowLoadingDraw(SysNowLoading *);
extern SysNowLoadingCtor *g_sysNowLoadingTask;
extern "C" int fileReaderRun(FileReader *self, int nonBlocking)
{
    while (1) {
        while ((self->m_req->m_state & 1) == 0) {
            FileReadReq *req = self->m_req;
            int state = req->m_state;
            switch (state >> 1) {
            case 0:
                if (req->m_name != 0) {
                    self->open(req->m_name);
                    register FileReadReq *r PS2_REG("$3") = self->m_req;
                    r->m_fd = self->m_fd;
                    self->m_req->m_name = 0;
                    goto inc_state;
                }
                req->m_state = state + 2;
                continue;
            case 1:
                if (req->m_seekMode >= 0) {
                    fileReaderSeekFd(self, req->m_fd, req->m_offset, req->m_seekMode);
                    self->m_req->m_seekMode = -1;
                    goto inc_state;
                }
                req->m_state = state + 2;
                continue;
            case 2:
                if (req->m_size > 0) {
                    fileReaderRead(self, req->m_fd, req->m_buf, req->m_size);
                    self->m_req->m_size = 0;
                    goto inc_state;
                }
                req->m_state = state + 2;
                continue;
            case 3:
                if (req->m_closeOnEnd != 0) {
                    fileReaderClose(self, req->m_fd);
                    self->m_req->m_closeOnEnd = 0;
                inc_state:
                    self->m_req->m_state++;
                    continue;
                }
                req->m_state = state + 2;
                return 0;
            default:
                return 0;
            }
        }

        if (nonBlocking == 0) {
            do {
                if (g_sysNowLoadingTask != 0) {
                    nowLoadingDraw((SysNowLoading *)g_sysNowLoadingTask);
                } else {
                    rxGsVSync(1);
                    sndStep(&g_sndMan);
                }
            } while (fileReaderPoll(self, 0, 0) != 1);
        } else {
            int r = fileReaderPoll(self, 0, 0);
            if (r < 0) {
                return -100;
            }
            if (r == 0) {
                return 1;
            }
        }
        self->m_req->m_state++;
    }
}

void FileReadReq::init()
{
    memset(this, 0, sizeof(FileReadReq));
    m_fd = -1;
}

extern "C" int fileGetSize(const char *theName)
{
    int fileDesc = func_00243788(theName, 0x8001);
    if (fileDesc < 0) {
        return fileDesc;
    }

    while (rxFileSync(fileDesc, 1) != 0) {
        rxGsVSync(1);
        sndStep(&g_sndMan);
    }

    int size = rxFileSeek(fileDesc, 0, 2);

    while (rxFileSync(fileDesc, 1) != 0) {
        rxGsVSync(1);
        sndStep(&g_sndMan);
    }

    rxFileClose(fileDesc);

    while (rxFileSync(fileDesc, 1) != 0) {
        rxGsVSync(1);
        sndStep(&g_sndMan);
    }

    return size;
}

int fileExists(const char *theName)
{
    int fileDesc = func_00243788(theName, 1);

    if (fileDesc < 0) {
        return 0;
    }
    rxFileClose(fileDesc);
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

extern "C" int dateToSeconds(const unsigned char *rtcDate, int *outYearSec, int *outRemSec, int *outTotalSec)
{
    int yearDays = 0;
    int leap = 0;
    int days = 0;
    int i;

    *outYearSec = 0;
    *outRemSec = 0;
    if ((unsigned char)(rtcDate[6] - 1) >= 12) {
        return 0;
    }

    unsigned char year = rtcDate[7];
    if ((year & 3) == 0) {
        leap = 1;
        if ((year % 100U) == 0) {
            leap = ((int)year % 400 == 0);
        }
    }

    for (i = 0; i < 12; i++) {
        yearDays += s_daysPerMonth[i];
        if (i == 1) {
            yearDays += leap;
        }
    }

    int yearSec = yearDays * 0x15180;
    *outTotalSec = yearSec;

    for (i = 0; i < rtcDate[6] - 1; i++) {
        days += s_daysPerMonth[i];
        if (i == 1) {
            days += leap;
        }
    }

    days += rtcDate[5];
    int sec = (((days * 24 + rtcDate[3]) * 60 + rtcDate[2]) * 60) + rtcDate[1];
    *outYearSec = sec;
    *outRemSec = yearSec - sec;
    return 1;
}

extern "C" int dateGetDifference(const unsigned char *dateA, const unsigned char *dateB, int *outHours, int *outMins)
{
    int elapsedSecA = 0;
    int remSecA = 0;
    int totalSecA = 0;
    int elapsedSecB = 0;
    int remSecB = 0;
    int totalSecB = 0;

    *outHours = 0;
    *outMins = 0;

    int dateOk = dateToSeconds(dateA, &elapsedSecA, &remSecA, &totalSecA);
    if (dateOk != 1) {
        return 0;
    }
    if (dateToSeconds(dateB, &elapsedSecB, &remSecB, &totalSecB) != dateOk) {
        return 0;
    }

    int prev = dateB[7];
    prev = prev ? prev - 1 : 99;
    int diff;
    if (dateA[7] == dateB[7]) {
        diff = elapsedSecB - elapsedSecA;
    } else if (dateA[7] == prev) {
        diff = remSecA + elapsedSecB;
    } else {
        diff = 0x57E04;
    }

    int hours = diff / 3600;
    *outHours = hours;
    if (hours >= 100) {
        *outHours = 99;
        *outMins = 59;
        return 1;
    }
    *outMins = diff % 3600;
    *outMins /= 60;
    return 1;
}

extern "C" void fntCanvasInit(FntCanvas *self)
{
    register int state PS2_REG("$2") = 2;
    register int mode PS2_REG("$3") = 4;
    self->m_bpp = mode;
    self->m_propStep = state;
    self->m_bgColor = 0x80;
    self->m_alphaFlag = 1;
    self->m_ownBuf = 0;
    self->m_buf = 0;
    self->m_width = 0;
    self->m_height = 0;
    self->m_bufSize = 0;
    self->m_fgColor = 0;
    self->m_cellW = 0;
    self->m_cellH = 0;
    self->m_glyphCount = 0;
    self->m_fnt = 0;
    self->m_fixedStep = 0;
    self->m_unk00 = 0;
}

extern "C" void fntCanvasDtor(void *self, int theFlags)
{
    if (theFlags & 1) {
        return operator delete(self);
    }
}

extern "C" void fntSetFont(FntCanvas *self, FntDataHdr *fontHdr)
{
    if (fontHdr == 0) {
        return;
    }

#ifdef ROR_ENHANCE
    ror_enhance_font(fontHdr);
#endif
    self->m_fnt = fontHdr;
    self->m_cellW = fontHdr->m_cellW;
    self->m_cellH = fontHdr->m_cellH;
    self->m_fntBpp = fontHdr->m_bpp;
    int count = fontHdr->m_glyphCount;
    self->m_glyphCount = count;
    if (fontHdr->m_flagBytes[3] & 2) {
        self->m_glyphCount = count - 0x1130;
    }
    FntDataHdr *fnt = self->m_fnt;
    if (fnt->m_flagBytes[3] & 4) {
        self->m_glyphCount = self->m_glyphCount - 0xDE0;
    }
    long off;
    self->m_codeTbl = 0;
    self->m_metricTbl = 0;
    self->m_bmpTbl = 0;
    self->m_useProp = 0;
    self->m_hasMetrics = 0;

    if (fnt->m_codeTblOff != 0) {
        off = fnt->m_codeTblOff;
        off += (int)self->m_fnt;
        off += 4;
        self->m_codeTbl = (int)off;
    }
    if (fnt->m_metricTblOff != 0) {
        off = fnt->m_metricTblOff;
        off += (int)self->m_fnt;
        off += 4;
        self->m_metricTbl = (int)off;
        self->m_useProp = 1;
        self->m_hasMetrics = 1;
    }
    if (fnt->m_bmpTblOff != 0) {
        off = fnt->m_bmpTblOff;
        off += (int)self->m_fnt;
        off += 4;
        self->m_bmpTbl = (int)off;
    }

    int leftBearing = 0;
    int glyphWidth = 0;
    int stepWidth = 0;
    fntGetCharMetrics(self, 'A', &leftBearing, &glyphWidth, &stepWidth);
    fntGetCharMetrics(self, 'Z', &leftBearing, &glyphWidth, &stepWidth);
    fntGetCharMetrics(self, 'a', &leftBearing, &glyphWidth, &stepWidth);
    fntGetCharMetrics(self, 'z', &leftBearing, &glyphWidth, &stepWidth);

    int bits = self->m_cellW * self->m_fntBpp;
    int stride = (bits >> 3) + ((bits & 7) != 0);
    int glyphSize = stride * self->m_cellH;
    self->m_rowBytes = stride;
    self->m_glyphBytes = glyphSize;
    self->m_totalBmpSize = glyphSize * count;
}

extern "C" int func_001BEDB0()
{
    return 1;
}

extern "C" int func_001BEDB8()
{
    return 1;
}

extern "C" int fntSetBuffer(FntCanvas *self, unsigned char *buf, int width, int height, int bpp)
{
    fntDropBuffer(self);
    self->m_width = width & 0xFF80;
    int alignedW;
    if (bpp == 4) {
        self->m_height = height & 0xFF80;
    } else {
        if (bpp != 8) {
            goto invalid;
        }
        self->m_height = height & 0xFFC0;
    }

    alignedW = self->m_width;
    if (alignedW == 0) {
    invalid:
        return 0;
    }
    int alignedH = self->m_height;
    if (alignedH == 0) {
        return 0;
    }

    int size = alignedW * alignedH;
    self->m_bpp = bpp;
    switch (bpp) {
    case 4:
        size >>= 1;
    case 8:
        break;
    default:
        return 0;
    }
    self->m_buf = buf;
    self->m_bufSize = size;
    self->m_ownBuf = 0;
    return 1;
}

extern "C" int fntDropBuffer(FntCanvas *self)
{
    if (self->m_ownBuf == 1) {
        if (self->m_buf == 0) {
            return 0;
        }
        self->m_ownBuf = 0;
        self->m_buf = 0;
    } else {
        if (self->m_buf == 0) {
            return 0;
        }
        self->m_ownBuf = 0;
        self->m_buf = 0;
    }
    return 1;
}

// FntCanvas::clear keeps extern "C" under its GCC 2 mangled name: with it
// as a fifth member of FntCanvas (utl/fntcanvas.h), ee-gcc 2.96 compiled
// TskMtnMove::isMotionDone (matched) differently on main 63c098ca. The
// other four are real members.
extern "C" int clear__9FntCanvas(FntCanvas *self)
{
    void *buf = self->m_buf;

    if (buf == 0) {
        return 0;
    }
    memset((void *)buf, self->m_bgColor, self->m_bufSize);
    return 1;
}

int FntCanvas::getCharWidth(int theA)
{
    if (isHalfWidth(theA) == 1) {
        return m_cellW >> 1;
    }
    return m_cellW;
}

extern "C" int fntFillRect(FntCanvas *self, int posX, int posY, int width, int height)
{
    unsigned char *buf = self->m_buf;
    if (buf == 0) {
        return 0;
    }

    int pitch = self->m_width;
    int x, y;
    unsigned char *dst;
    if (self->m_bpp == 4) {
        int nibbleColor = self->m_bgColor & 0xF;
        unsigned char color = nibbleColor | (nibbleColor << 4);
        unsigned char *row = buf + (posX >> 1) + ((pitch >> 1) * posY);
        int halfWidth = width >> 1;
        for (y = 0; y < height; y++) {
            dst = row + (self->m_width >> 1) * y;
            if (halfWidth > 0) {
                x = halfWidth;
                do {
                    --x;
                    *dst++ = color;
                } while (x != 0);
            }
        }
    } else {
        unsigned char *row = buf + posX + (pitch * posY);
        for (y = 0; y < height; y++) {
            dst = row + self->m_width * y;
            if (width > 0) {
                x = width;
                do {
                    --x;
                    *dst++ = (unsigned char)self->m_bgColor;
                } while (x != 0);
            }
        }
    }

    return 1;
}

// One glyph pixel over the canvas byte dst[ofs]; v 0 leaves the byte as it
// is.
static inline int mixPixel(unsigned char *dst, int ofs, int pixel, int theColor, int theShift)
{
    int dstByte = dst[ofs];
    int mixed;
    if (pixel) {
        mixed = dstByte | ((pixel | theColor) << theShift);
    } else {
        mixed = dstByte;
    }
    return mixed;
}

// The pixel at ofs, and on to the next one. The original does it in one
// statement: its compiler takes the address of dst[ofs] first, with the old
// ofs, but C++ leaves the order open, and a PC compiler puts the pixel one
// place too far.
#ifdef AVOID_UB
#define MIX_PIXEL_NEXT(dst, ofs, v, color, shift)              \
    do {                                                       \
        dst[ofs] = mixPixel(dst, ofs, v, color, shift);        \
        ofs++;                                                 \
    } while (0)
#else
#define MIX_PIXEL_NEXT(dst, ofs, v, color, shift) dst[ofs] = mixPixel(dst, ofs++, v, color, shift)
#endif

// The same for 1-bit fonts on a 4-bit canvas, whose color already has the
// low bits set.
static inline int mixDot(unsigned char *dst, int ofs, int v, int theColor, int theShift)
{
    int dstByte = dst[ofs];
    int mixed;
    if (v) {
        mixed = dstByte | (theColor << theShift);
    } else {
        mixed = dstByte;
    }
    return mixed;
}

static inline int addDot(unsigned char *dst, int ofs, int pixel, int theColor, int theShift)
{
    int combined = dst[ofs];
    if (pixel) {
        combined |= theColor << theShift;
    }
    return combined;
}

// Draws one glyph on the canvas at (theX, theY): the font's 1- or 2-bit pixels
// become 4- or 8-bit ones, ored with the text color. A 4-bit canvas packs two
// pixels in a byte, so an even and an odd theX take different halves first.
extern "C" void fntDrawGlyph(FntCanvas *self, int theX, int theY, int theCode)
{
    if (self->m_buf == 0) {
        return;
    }
    int color = self->m_fgColor;
    int shift = 0;
    int half = 0;
    int step = 1;
    if (self->m_bpp == 4) {
        shift = 4;
        half = 1;
        step = 0;
    }
    int pitch = self->m_bpp == 4 ? self->m_width >> 1 : self->m_width;
    int glyph = fntFindGlyph(self, theCode);
    if (glyph < 0) {
        return;
    }
    unsigned char *src = (unsigned char *)self->m_bmpTbl + self->m_glyphBytes * glyph;
    unsigned char *dst = self->m_buf + (theX >> half) + theY * (self->m_width >> half);
    int fntBpp = self->m_fntBpp;
    int x;
    int y;
    int ofs;
    int bits;
    int srcOfs;
    if (self->m_bpp == 4) {
        if ((theX & 1) == 0) {
            if (fntBpp == 1) {
                color |= 3;
                for (y = 0; y < self->m_cellH; y++) {
                    ofs = pitch * y;
                    srcOfs = self->m_rowBytes * y;
                    for (x = 0; x < self->m_rowBytes; x++) {
                        bits = *(src + srcOfs + x);
                        dst[ofs] = addDot(dst, ofs, (bits >> 7) & 1, color, 0);
                        dst[ofs] = addDot(dst, ofs, (bits >> 6) & 1, color, 4);
                        ofs++;
                        dst[ofs] = addDot(dst, ofs, (bits >> 5) & 1, color, 0);
                        dst[ofs] = addDot(dst, ofs, (bits >> 4) & 1, color, 4);
                        ofs++;
                        dst[ofs] = addDot(dst, ofs, (bits >> 3) & 1, color, 0);
                        dst[ofs] = addDot(dst, ofs, (bits >> 2) & 1, color, 4);
                        ofs++;
                        dst[ofs] = addDot(dst, ofs, (bits >> 1) & 1, color, 0);
                        dst[ofs] = addDot(dst, ofs, bits & 1, color, 4);
                        ofs++;
                    }
                }
            } else if (fntBpp == 2) {
                for (y = 0; y < self->m_cellH; y++) {
                    ofs = pitch * y;
                    srcOfs = self->m_rowBytes * y;
                    for (x = 0; x < self->m_rowBytes; x++) {
                        bits = *(src + srcOfs + x);
                        dst[ofs] = mixPixel(dst, ofs, (bits >> 6) & 3, color, 0);
                        dst[ofs] = mixPixel(dst, ofs, (bits >> 4) & 3, color, shift);
                        ofs++;
                        dst[ofs] = mixPixel(dst, ofs, (bits >> 2) & 3, color, 0);
                        dst[ofs] = mixPixel(dst, ofs, bits & 3, color, shift);
                        ofs++;
                    }
                }
            }
        } else {
            if (fntBpp == 1) {
                color |= 3;
                for (y = 0; y < self->m_cellH; y++) {
                    ofs = pitch * y;
                    srcOfs = self->m_rowBytes * y;
                    for (x = 0; x < self->m_rowBytes; x++) {
                        bits = *(src + srcOfs + x);
                        dst[ofs] = mixDot(dst, ofs, (bits >> 7) & 1, color, shift);
                        ofs++;
                        dst[ofs] = mixDot(dst, ofs, (bits >> 6) & 1, color, 0);
                        dst[ofs] = mixDot(dst, ofs, (bits >> 5) & 1, color, shift);
                        ofs++;
                        dst[ofs] = mixDot(dst, ofs, (bits >> 4) & 1, color, 0);
                        dst[ofs] = mixDot(dst, ofs, (bits >> 3) & 1, color, shift);
                        ofs++;
                        dst[ofs] = mixDot(dst, ofs, (bits >> 2) & 1, color, 0);
                        dst[ofs] = mixDot(dst, ofs, (bits >> 1) & 1, color, shift);
                        ofs++;
                        dst[ofs] = mixDot(dst, ofs, bits & 1, color, 0);
                    }
                }
            } else if (fntBpp == 2) {
                for (y = 0; y < self->m_cellH; y++) {
                    ofs = pitch * y;
                    srcOfs = self->m_rowBytes * y;
                    for (x = 0; x < self->m_rowBytes; x++) {
                        bits = *(src + srcOfs + x);
                        dst[ofs] = mixPixel(dst, ofs, (bits >> 6) & 3, color, shift);
                        ofs++;
                        dst[ofs] = mixPixel(dst, ofs, (bits >> 4) & 3, color, 0);
                        dst[ofs] = mixPixel(dst, ofs, (bits >> 2) & 3, color, shift);
                        ofs++;
                        dst[ofs] = mixPixel(dst, ofs, bits & 3, color, 0);
                    }
                }
            }
        }
    } else {
        if (fntBpp == 1) {
            color |= 3;
            for (y = 0; y < self->m_cellH; y++) {
                ofs = pitch * y;
                srcOfs = self->m_rowBytes * y;
                for (x = 0; x < self->m_rowBytes; x++) {
                    bits = *(src + srcOfs + x);
                    dst[ofs] = mixPixel(dst, ofs, (bits >> 7) & 1, color, 0);
                    ofs += step;
                    MIX_PIXEL_NEXT(dst, ofs, (bits >> 6) & 1, color, shift);
                    dst[ofs] = mixPixel(dst, ofs, (bits >> 5) & 1, color, 0);
                    ofs += step;
                    MIX_PIXEL_NEXT(dst, ofs, (bits >> 4) & 1, color, shift);
                    dst[ofs] = mixPixel(dst, ofs, (bits >> 3) & 1, color, 0);
                    ofs += step;
                    MIX_PIXEL_NEXT(dst, ofs, (bits >> 2) & 1, color, shift);
                    dst[ofs] = mixPixel(dst, ofs, (bits >> 1) & 1, color, 0);
                    ofs += step;
                    MIX_PIXEL_NEXT(dst, ofs, bits & 1, color, shift);
                }
            }
        } else if (fntBpp == 2) {
            for (y = 0; y < self->m_cellH; y++) {
                ofs = pitch * y;
                srcOfs = self->m_rowBytes * y;
                for (x = 0; x < self->m_rowBytes; x++) {
                    bits = *(src + srcOfs + x);
                    dst[ofs] = mixPixel(dst, ofs, (bits >> 6) & 3, color, 0);
                    ofs += step;
                    MIX_PIXEL_NEXT(dst, ofs, (bits >> 4) & 3, color, shift);
                    dst[ofs] = mixPixel(dst, ofs, (bits >> 2) & 3, color, 0);
                    ofs += step;
                    MIX_PIXEL_NEXT(dst, ofs, bits & 3, color, shift);
                }
            }
        }
    }
}

// A glyph pixel on its own (v 0 is the background, 0), and the same for the
// byte's high half or the next byte.
static inline int ink(int pixel, int theColor)
{
    return pixel ? pixel | theColor : pixel;
}

static inline int inkShifted(int pixel, int theColor, int theShift)
{
    int shifted;
    if (pixel) {
        shifted = (pixel | theColor) << theShift;
    } else {
        shifted = 0;
    }
    return shifted;
}

// fntDrawGlyph for an even theX, overwriting what the canvas had.
extern "C" void fntDrawGlyphOver(FntCanvas *self, int theX, int theY, int theCode)
{
    int half = 0;
    int shift = 0;
    int step = 1;
    if (self->m_buf == 0) {
        return;
    }
    if (self->m_bpp == 4) {
        shift = 4;
        half = 1;
        step = 0;
    }
    int color = self->m_fgColor;
    int canvasWidth = self->m_width;
    int pitch;
    if (self->m_bpp == 4) {
        pitch = canvasWidth >> 1;
    } else {
        pitch = canvasWidth;
    }
    int glyph = fntFindGlyph(self, theCode);
    if (glyph < 0) {
        return;
    }
    unsigned char *src = (unsigned char *)self->m_bmpTbl + self->m_glyphBytes * glyph;
    unsigned char *dst = self->m_buf + (theX >> half) + theY * (self->m_width >> half);
    int fntBpp = self->m_fntBpp;
    int x;
    int y;
    int ofs;
    int bits;
    int srcOfs;
    if (step == 0) {
        if (fntBpp == 1) {
            color |= 3;
            for (y = 0; y < self->m_cellH; y++) {
                ofs = pitch * y;
                srcOfs = self->m_rowBytes * y;
                for (x = 0; x < self->m_rowBytes; x++) {
                    bits = *(src + srcOfs + x);
                    dst[ofs] = ink((bits >> 7) & 1, color);
                    MIX_PIXEL_NEXT(dst, ofs, (bits >> 6) & 1, color, shift);
                    dst[ofs] = ink((bits >> 5) & 1, color);
                    MIX_PIXEL_NEXT(dst, ofs, (bits >> 4) & 1, color, shift);
                    dst[ofs] = ink((bits >> 3) & 1, color);
                    MIX_PIXEL_NEXT(dst, ofs, (bits >> 2) & 1, color, shift);
                    dst[ofs] = ink((bits >> 1) & 1, color);
                    MIX_PIXEL_NEXT(dst, ofs, bits & 1, color, shift);
                }
            }
        } else if (fntBpp == 2) {
            for (y = 0; y < self->m_cellH; y++) {
                ofs = pitch * y;
                srcOfs = self->m_rowBytes * y;
                for (x = 0; x < self->m_rowBytes; x++) {
                    bits = *(src + srcOfs + x);
                    dst[ofs] = ink((bits >> 6) & 3, color);
                    MIX_PIXEL_NEXT(dst, ofs, (bits >> 4) & 3, color, shift);
                    dst[ofs] = ink((bits >> 2) & 3, color);
                    MIX_PIXEL_NEXT(dst, ofs, bits & 3, color, shift);
                }
            }
        }
    } else {
        if (fntBpp == 1) {
            color |= 3;
            for (y = 0; y < self->m_cellH; y++) {
                ofs = pitch * y;
                srcOfs = self->m_rowBytes * y;
                for (x = 0; x < self->m_rowBytes; x++) {
                    bits = *(src + srcOfs + x);
                    dst[ofs++] = ink((bits >> 7) & 1, color);
                    dst[ofs++] = inkShifted((bits >> 6) & 1, color, shift);
                    dst[ofs++] = ink((bits >> 5) & 1, color);
                    dst[ofs++] = inkShifted((bits >> 4) & 1, color, shift);
                    dst[ofs++] = ink((bits >> 3) & 1, color);
                    dst[ofs++] = inkShifted((bits >> 2) & 1, color, shift);
                    dst[ofs++] = ink((bits >> 1) & 1, color);
                    dst[ofs++] = inkShifted(bits & 1, color, shift);
                }
            }
        } else if (fntBpp == 2) {
            for (y = 0; y < self->m_cellH; y++) {
                ofs = pitch * y;
                srcOfs = self->m_rowBytes * y;
                for (x = 0; x < self->m_rowBytes; x++) {
                    bits = *(src + srcOfs + x);
                    dst[ofs++] = ink((bits >> 6) & 3, color);
                    dst[ofs++] = inkShifted((bits >> 4) & 3, color, shift);
                    dst[ofs++] = ink((bits >> 2) & 3, color);
                    dst[ofs++] = inkShifted(bits & 3, color, shift);
                }
            }
        }
    }
}

// Scrolls the canvas theLines lines down (up when negative) and clears the
// lines that come in.
extern "C" void fntScroll(FntCanvas *self, int theLines)
{
    int canvasHeight = self->m_height;
    if (theLines >= canvasHeight || theLines < -canvasHeight) {
        return;
    }
    int size = self->m_width * (theLines >= 0 ? theLines : -theLines);
    int fill = 0;
    switch (self->m_bpp) {
    case 4:
        size >>= 1;
        fill = (self->m_bgColor & 0xF) | ((self->m_bgColor & 0xF) << 4);
        break;
    case 8:
        fill = self->m_bgColor;
        break;
    }
    if (theLines < 0) {
        memmove(self->m_buf, self->m_buf + size, self->m_bufSize - size);
        memset(self->m_buf + (self->m_bufSize - size), fill, size);
    } else {
        memmove(self->m_buf + size, self->m_buf, self->m_bufSize - size);
        memset(self->m_buf, fill, size);
    }
}

extern "C" void fntSetBgColor(FntCanvas *self, int theA)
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

extern "C" void fntSetAlphaFlag(FntCanvas *self, int alphaFlag)
{
    self->m_alphaFlag = alphaFlag;
}

extern "C" void fntSetTextColor(FntCanvas *self, int theA)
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
    int lhs = *theA;
    int rhs = *theB;

    if (lhs < rhs) {
        return -1;
    }
    return rhs < lhs;
}

extern "C" int fntFindGlyph(FntCanvas *self, int chCode)
{
    short key = chCode;

    if (self->m_fnt->m_flags & 0x06000000) {
        if ((unsigned short)chCode > 0x813F) {
            int glyphIdx = fntSjisToGlyph(self, (unsigned short)chCode);
            if (glyphIdx >= 0) {
                glyphIdx += self->m_glyphCount;
            }
            return glyphIdx;
        }
    }

    void *found = bsearch(&key, (void *)self->m_codeTbl, self->m_glyphCount, 2, (int (*)(const void *, const void *))cmpU16);
    if (found == 0) {
        return -1;
    }
    return ((int)found - self->m_codeTbl) / 2;
}

extern "C" void fntGetCharMetrics(FntCanvas *self, int chCode, int *outLeft, int *outWidth, int *outStep)
{
    if (chCode < 0x20) {
        *outLeft = 0;
        *outWidth = 0;
        *outStep = 0;
        return;
    }

    if (self->m_hasMetrics != 0) {
        int temp = fntFindGlyph(self, chCode);
        if (temp < 0) {
            *outLeft = 0;
            *outWidth = self->m_cellW;
            *outStep = 0;
            return;
        }

        *outLeft = fntGetGlyphLeft(self, temp);
        *outWidth = self->getGlyphWidth(temp);

        register int stepSize PS2_REG("$4");
        if (self->m_hasMetrics != 0) {
            stepSize = self->m_propStep;
        } else {
            stepSize = self->m_fixedStep;
        }
        *outStep = stepSize;
        return;
    }

    *outLeft = 0;
    *outWidth = fntGetCharWidth(self, chCode);
    *outStep = 0;
}

extern "C" int fntGetCharWidth(FntCanvas *self, int chCode)
{
    register int one PS2_REG("$18") = 1;
    register int charWidth PS2_REG("$2");
    int flag = 0;

    if (self->m_hasMetrics == one) {
        flag = self->m_useProp == one;
    }
    if (flag == one) {
        charWidth = 6;
        if (chCode != 0x20 && chCode != 0x8140) {
            return self->getGlyphWidth(fntFindGlyph(self, chCode));
        }
    } else if (self->isHalfWidth(chCode) == one) {
        charWidth = self->m_cellW / 2;
    } else {
        charWidth = 0;
        if (chCode >= 0x21) {
            charWidth = self->m_cellW;
        }
    }
    return charWidth;
}

extern "C" int fntGetGlyphLeft(FntCanvas *self, int glyphIdx)
{
    register int one PS2_REG("$3") = 1;
    int flag = 0;

    if (self->m_hasMetrics == one) {
        flag = (self->m_useProp == one);
    }
    if (flag == one) {
        if (glyphIdx < 0) {
            return self->m_cellW;
        }
        return *(unsigned char *)((glyphIdx * 2) + self->m_metricTbl);
    }
    return 0;
}

int FntCanvas::getGlyphWidth(int theA)
{
    int glyphWidth = m_cellW;

    if (m_hasMetrics != 0 && m_useProp != 0 && theA >= 0) {
        glyphWidth = *(unsigned char *)(m_metricTbl + ((theA << 1) + 1 & 0xFF));
#ifdef ROR_ENHANCE
        const char *letter;
        if (theA < 160 && ror_letters(0, &letter))      // the game wraps past its 128th letter
            glyphWidth = *(unsigned char *)(m_metricTbl + theA * 2 + 1);
#endif
    }
    return glyphWidth;
}

int FntCanvas::isHalfWidth(int chCode)
{
    if ((unsigned int)(chCode - 0x20) < 0x60U) {
        return 1;
    }
    return (unsigned int)(chCode - 0xA0) < 0x40U;
}

int FntCanvas::isSjisLead(int chCode)
{
    int hiByte = chCode & 0xFF00;

    if ((unsigned int)(hiByte - 0x8000) < 0x1F01U) {
        return 1;
    }
    return (unsigned int)(hiByte - 0xE000) < 0xA01U;
}

extern "C" int fntIsOneByte(FntCanvas *self, int chCode)
{
    return (unsigned int) (chCode - 0x20) < 0xE0U;
}

extern "C" int func_001C02F0()
{
    return 0;
}

extern "C" int fntGetWidthWithStep(FntCanvas *self, const unsigned char *str)
{
    const unsigned char *cursor = str;
    int total = 0;
    int chCode;

    while ((chCode = *cursor++) != 0) {
        int width;
        if (self->isHalfWidth(chCode) == 1) {
            width = fntGetCharWidth(self, chCode);
        } else {
            chCode <<= 8;
            chCode |= *cursor;
            if (self->isSjisLead(chCode) != 1) {
                continue;
            }
            cursor++;
            int mid = 0x8149;
            if (chCode != 0x8164) {
                width = 0xA;
                if (chCode != mid) {
                    width = fntGetCharWidth(self, chCode);
                }
            } else {
                width = 0x12;
            }
        }
        total += width;
        int step;
        if (self->m_hasMetrics != 0) {
            step = self->m_propStep;
        } else {
            step = self->m_fixedStep;
        }
        total += step;
    }
    return total;
}

extern "C" int fntGetWidthOneByte(FntCanvas *self, const unsigned char *str)
{
    int total = 0;
    int chCode;
    const unsigned char *cursor = str;

    while ((chCode = *cursor++) != 0) {
        if (fntIsOneByte(self, chCode) == 1) {
            int width;
            if (chCode == 0x8164) {
                width = 0x12;
            } else if (chCode == 0x8149) {
                width = 0xA;
            } else {
                width = fntGetCharWidth(self, chCode);
            }
            total += width;
            if (self->m_hasMetrics != 0) {
                total += self->m_propStep;
            } else {
                total += self->m_fixedStep;
            }
        }
    }
    return total;
}

extern "C" int fntGetTextWidth(FntCanvas *self, const unsigned char *str)
{
#ifdef ROR_ENHANCE
    str = (const unsigned char *)ror_text((const char *)str);
#endif
    return fntGetWidthWithStep(self, str);
}

extern "C" int fntGetWidthNoStep(FntCanvas *self, const unsigned char *str)
{
    int total = 0;
    int chCode;
    const unsigned char *cursor = str;

    while ((chCode = *cursor++) != 0) {
        if (self->isHalfWidth(chCode) == 1) {
            goto do_add;
        }
        chCode <<= 8;
        chCode |= *cursor;
        if (self->isSjisLead(chCode) == 1) {
            cursor++;
do_add:
            total += fntGetCharWidth(self, chCode);
        }
    }
    return total;
}

// Runs of character codes that have a glyph, in glyph order; a 0 ends the
// list. The search starts at entry 1.
struct FntCodeRun {
    unsigned short m_start; // +0x00
    unsigned short m_unk02; // +0x02
    unsigned short m_num;   // +0x04
    unsigned short m_unk06; // +0x06
};
extern FntCodeRun s_fntSjisCodeRuns[];

// The glyph index of a character code, or -1.
extern "C" int fntSjisToGlyph(FntCanvas *self, unsigned int theCode)
{
    unsigned short key = theCode;
    unsigned short total = 0;
    for (int i = 1; s_fntSjisCodeRuns[i].m_start != 0; i++) {
        if (key >= s_fntSjisCodeRuns[i].m_start && key < s_fntSjisCodeRuns[i].m_start + s_fntSjisCodeRuns[i].m_num) {
            return total + (key - s_fntSjisCodeRuns[i].m_start);
        }
        total += s_fntSjisCodeRuns[i].m_num;
    }
    return -1;
}

extern "C" void trgManInit(GamTrgMan *);
extern "C" void __9GamSndMan(GamSndMan *);

static inline void mapObjInit(unsigned char *obj)
{
    *(int *)&obj[0x1C4] = 0;
    *(int *)&obj[0x1C8] = 0;
}

static inline void itemHaveInit(GamItemHave *have, GamItem *buf, int max)
{
    do { } while (0);   // something compiled out, as a release build's assert
    have->m_begin = buf;
    have->m_end = buf;
    have->m_max = max;
}

GamMan::GamMan()
    : m_rate(1)
{
    trgManInit(reinterpret_cast<GamTrgMan *>(m_trg));
    mapObjInit(m_mapObj);
    __9GamSndMan(reinterpret_cast<GamSndMan *>(m_snd));
    itemHaveInit(&m_itemHave, m_itemHave.m_buf, 12);
    m_itemStock.init();
    m_maps.init();
    m_achrList.init();
    m_fchrList.init();
    m_vfchrList.init();
    m_avfchrList.init();
    m_mapActors.init();
    m_unk202C0.init();
    m_objEffects.init();
}

// GamMan's destructor (vtable slot 1), named through an asm label (GCC 2.96
// cannot compile a definition whose name starts with _$_)
extern "C" void dtor_6GamMan(GamMan *self, int flags) asm("_$_6GamMan");
extern "C" void dtor_6GamMan(GamMan *self, int flags)
{
    char *rawSelf = (char *)self;
    GamItemHave *vec = &self->m_itemHave;
    SET_VTABLE(self, 0x22AB4, &_vt$6GamMan);
    GamItem *finish = vec->m_end;
    GamItem *start = vec->m_begin;
    if (start != finish) {
        do {
            start++;
        } while (start != finish);
    }
    GamSndMan__vfunc_01(rawSelf + 0x18E00, 2);
    trgManDtor(reinterpret_cast<GamTrgMan *>(rawSelf + 0x40), 2);
    if (flags & 1) {
        return operator delete(rawSelf);
    }
}

INCLUDE_RODATA("asm/nonmatchings/unk/001BE2CC", D_002FB398);

INCLUDE_RODATA("asm/nonmatchings/unk/001BE2CC", D_002FB3A0);

INCLUDE_RODATA("asm/nonmatchings/unk/001BE2CC", D_002FB3A8);

INCLUDE_RODATA("asm/nonmatchings/unk/001BE2CC", D_002FB3B0);
