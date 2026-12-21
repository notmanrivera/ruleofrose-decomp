// Font data and canvas shared by the menu sprite renderer and font routines.
#ifndef UTL_FNTCANVAS_H
#define UTL_FNTCANVAS_H

#include "target.h"

struct FntDataHdr {
    int m_unk00;                        // +0x00
    int m_unk04;                        // +0x04
    union {                             // +0x08: read as a word (func_001BFFCC) and
        unsigned int m_flags;           // its top byte alone (func_001BEBEC)
        unsigned char m_flagBytes[4];
    };
    unsigned short m_glyphCount;        // +0x0C
    unsigned char m_cellW;              // +0x0E
    unsigned char m_cellH;              // +0x0F
    unsigned char m_bpp;                // +0x10
    unsigned char m_pad11[3];           // +0x11..+0x13
    int m_codeTblOff;                   // +0x14
    int m_unk18;                        // +0x18
    int m_metricTblOff;                 // +0x1C
    int m_bmpTblOff;                    // +0x20
}; // size 0x24

struct FntCanvas {
    int m_unk00;                        // +0x00
    int m_ownBuf;                       // +0x04
    int m_unk08;                        // +0x08
    unsigned char *m_buf;               // +0x0C
    int m_width;                        // +0x10
    int m_height;                       // +0x14
    int m_bpp;                          // +0x18
    int m_bufSize;                      // +0x1C
    int m_unk20;                        // +0x20
    int m_hasMetrics;                   // +0x24
    int m_useProp;                      // +0x28
    int m_fgColor;                      // +0x2C
    int m_fixedStep;                    // +0x30
    int m_propStep;                     // +0x34
    int m_cellW;                        // +0x38
    int m_cellH;                        // +0x3C
    int m_fntBpp;                       // +0x40
    int m_glyphCount;                   // +0x44
    int m_totalBmpSize;                 // +0x48
    int m_rowBytes;                     // +0x4C
    int m_glyphBytes;                   // +0x50
    FntDataHdr *m_fnt;                  // +0x54
    int m_codeTbl;                      // +0x58
    int m_metricTbl;                    // +0x5C
    int m_bmpTbl;                       // +0x60
    int m_bgColor;                      // +0x64
    int m_alphaFlag;                    // +0x68

    ~FntCanvas() asm("func_001BEBC4");
    // Names: Duet 2026-12 (unk/001BE2CC.cpp). clear (0x001BEEB4) stays
    // extern "C" there: as a fifth member here it changed matched code (63c098ca).
    int getCharWidth(int);
    int getGlyphWidth(int);
    int isHalfWidth(int);
    int isSjisLead(int);
}; // size 0x6C

STATIC_ASSERT(sizeof(FntDataHdr) == 0x24, FntDataHdr_size);
STATIC_ASSERT(sizeof(FntCanvas) == 0x6C, FntCanvas_size);

#endif
