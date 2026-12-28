// unk/001BE2CC.h: FileReader / FileReadReq (utl/filereader.h) and font canvas
// structures for unk/001BE2CC.cpp.
#ifndef UNK_001BE2CC_H
#define UNK_001BE2CC_H

#include "target.h"
#include "utl/filereader.h"
#include "utl/fntcanvas.h"

STATIC_ASSERT(sizeof(FileReadReq) == 0x24, FileReadReq_size);
STATIC_ASSERT(sizeof(FileReader) == 0x08, FileReader_size);

extern "C" int fntFindGlyph(FntCanvas *self, int arg1);

extern "C" int fntGetGlyphLeft(FntCanvas *self, int arg1);

extern "C" int fntSjisToGlyph(FntCanvas *self, unsigned int arg1);

extern "C" int fntGetCharWidth(FntCanvas *self, int arg1);

extern "C" void fntSetFont(FntCanvas *self, FntDataHdr *theFnt);

extern "C" int fntSetBuffer(FntCanvas *self, unsigned char *theBuf, int theW, int theH, int theBpp);

extern "C" int clear__9FntCanvas(FntCanvas *self);

extern "C" void fntScroll(FntCanvas *self, int theY);

extern "C" void fntSetBgColor(FntCanvas *self, int theA);

extern "C" void fntSetAlphaFlag(FntCanvas *self, int theA);

extern "C" void fntSetTextColor(FntCanvas *self, int theA);

extern "C" int fntGetTextWidth(FntCanvas *self, const unsigned char *theText);

extern "C" void fntDrawGlyph(FntCanvas *self, int theX, int theY, int theCode);

extern "C" void fntGetCharMetrics(FntCanvas *self, int theCode, int *theA, int *theB, int *theC);

#endif // UNK_001BE2CC_H
