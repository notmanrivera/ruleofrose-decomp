// utl/utltm2.cpp: TIM2 ("TM2") images in memory: finds a picture and tints
// its pixels or its palette (grey value times a colour; DogTexInfo passes
// the colour). Matching decompilation. The asserts sit on lines 125, 147-149,
// 270, 292 and 336 (#line places them). Names are ours except theN, h and
// Pictures (assert string) and theR, theG, theB (inline tint function).
// asm .data/.bss: the 0xF0 bytes of .bss after the three tint factors are
// used by no decompiled code.

#include "ror.h"
#include "utl/utltm2.h"
#include "include_asm.h"

extern int g_tmTintRedFactor;      // tint factors (16.16): red,
extern int g_tmTintGreenFactor;      // green
extern int g_tmTintBlueFactor;      // and blue

extern "C" {
void tm2TintPixels16(unsigned short *thePixels, int theNum);
void tm2TintPixels24(unsigned char *thePixels, int theNum);
void tm2TintPixels32(unsigned char *thePixels, int theNum);
void tm2TintPicture16(Tm2Picture *thePic);
void tm2TintPicture24(Tm2Picture *thePic);
void tm2TintPicture32(Tm2Picture *thePic);
void tm2TintClut4(Tm2Picture *thePic);
void tm2TintClut8(Tm2Picture *thePic);
}

// 0x00104E1C: the offset after the last picture, i.e. the file's size.
extern "C" int tm2GetSize(Tm2Header *h)
{
    int off;
    if (h->FormatID == 0) off = 0x10; else off = 0x80;
    int n = h->Pictures;
    for (int i = 0; i < n; i++) {
        off += *(int *)((char *)h + off);
    }
    return off;
}

// 0x00104E5C
extern "C" int tm2GetFormat(Tm2Header *h)
{
    return h->FormatID;
}

// 0x00104E64: picture theN of the file, or 0 when theN is negative.
extern "C" Tm2Picture *tm2GetPicture(Tm2Header *h, int theN)
{
    int off;
    if (h->FormatID == 0) off = 0x10; else off = 0x80;
#line 125
    ASSERT(theN < h->Pictures);
    char *p = 0;
    if (theN >= 0) {
        int i = theN + 1;
        do {
            p = (char *)h + off;
            i--;
            off += *(int *)p;
        } while (i != 0);
    }
    return (Tm2Picture *)p;
}

// The grey value of a pixel (77, 150, 29 over 256) times each tint factor.
static inline void tint(int &theR, int &theG, int &theB)
{
    int grey = theR * 77 + theG * 150 + theB * 29;
    theR = (g_tmTintRedFactor * grey) >> 16;
    theG = (g_tmTintGreenFactor * grey) >> 16;
    theB = (g_tmTintBlueFactor * grey) >> 16;
#line 147
    ASSERT(theR >= 0 && theR < 256);
    ASSERT(theG >= 0 && theG < 256);
    ASSERT(theB >= 0 && theB < 256);
}

// 0x00104EF8: 16 bit pixels (5-5-5).
extern "C" void tm2TintPixels16(unsigned short *thePixels, int theNum)
{
    unsigned short *p = thePixels;
    for (int i = 0; i < theNum; i++) {
        int r5 = *p & 0x1F;
        int g5 = (*p >> 5) & 0x1F;
        int b5 = (*p >> 10) & 0x1F;
        int r = r5 * 8 + (r5 >> 2);
        int g = g5 * 8 + (g5 >> 2);
        int b = b5 * 8 + (b5 >> 2);
        tint(r, g, b);
        *p = (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10);
        p++;
    }
}

// 0x001050B0
extern "C" void tm2TintPicture16(Tm2Picture *thePic)
{
    tm2TintPixels16((unsigned short *)((char *)thePic + thePic->HeaderSize), thePic->ImageSize / 2);
}

// 0x001050E0: 24 bit pixels (R, G, B).
extern "C" void tm2TintPixels24(unsigned char *thePixels, int theNum)
{
    unsigned char *p = thePixels;
    for (int i = 0; i < theNum; i++) {
        int r = p[0];
        int g = p[1];
        int b = p[2];
        tint(r, g, b);
        p[0] = r;
        p[1] = g;
        p[2] = b;
        p += 3;
    }
}

// 0x00105254
extern "C" void tm2TintPicture24(Tm2Picture *thePic)
{
    int bytes = 3;
    tm2TintPixels24((unsigned char *)thePic + thePic->HeaderSize, thePic->ImageSize / bytes);
}

// 0x0010528C: 32 bit pixels (R, G, B, A).
extern "C" void tm2TintPixels32(unsigned char *thePixels, int theNum)
{
    unsigned char *p = thePixels;
    for (int i = 0; i < theNum; i++) {
        int r = p[0];
        int g = p[1];
        int b = p[2];
        tint(r, g, b);
        p[0] = r;
        p[1] = g;
        p[2] = b;
        p += 4;
    }
}

// 0x00105400
extern "C" void tm2TintPicture32(Tm2Picture *thePic)
{
    tm2TintPixels32((unsigned char *)thePic + thePic->HeaderSize, thePic->ImageSize / 4);
}

// 0x00105434: the palette of a 4 bit picture.
extern "C" void tm2TintClut4(Tm2Picture *thePic)
{
    unsigned char *clut = (unsigned char *)thePic + thePic->HeaderSize + thePic->ImageSize;
    switch (thePic->ClutType & 0x3F) {
    case 1:
        return tm2TintPixels16((unsigned short *)clut, thePic->ClutColors);
    case 2:
        return tm2TintPixels24(clut, thePic->ClutColors);
    case 3:
        return tm2TintPixels32(clut, thePic->ClutColors);
    default:
#line 270
        ASSERT(0);
    }
}

// 0x001054E8: the palette of an 8 bit picture.
extern "C" void tm2TintClut8(Tm2Picture *thePic)
{
    unsigned char *clut = (unsigned char *)thePic + thePic->HeaderSize + thePic->ImageSize;
    switch (thePic->ClutType & 0x3F) {
    case 1:
        return tm2TintPixels16((unsigned short *)clut, thePic->ClutColors);
    case 2:
        return tm2TintPixels24(clut, thePic->ClutColors);
    case 3:
        return tm2TintPixels32(clut, thePic->ClutColors);
    default:
#line 292
        ASSERT(0);
    }
}

// 0x0010559C: tints the file's first picture (and its palette).
extern "C" void tm2Tint(Tm2Header *h, int theR, int theG, int theB)
{
    g_tmTintRedFactor = theR;
    g_tmTintGreenFactor = theG;
    g_tmTintBlueFactor = theB;
    Tm2Picture *p = tm2GetPicture(h, 0);
    switch (p->ImageType) {
    case 1:
        return tm2TintPicture16(p);
    case 2:
        return tm2TintPicture24(p);
    case 3:
        return tm2TintPicture32(p);
    case 4:
        return tm2TintClut4(p);
    case 5:
        return tm2TintClut8(p);
    default:
#line 336
        ASSERT(0);
    }
}
