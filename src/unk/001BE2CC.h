// unk/001BE2CC.h: FileReader / FileReadReq (utl/filereader.h) and font canvas
// structures for unk/001BE2CC.cpp.
#ifndef UNK_001BE2CC_H
#define UNK_001BE2CC_H

#include "target.h"
#include "utl/filereader.h"
#include "utl/fntcanvas.h"

STATIC_ASSERT(sizeof(FileReadReq) == 0x24, FileReadReq_size);
STATIC_ASSERT(sizeof(FileReader) == 0x08, FileReader_size);

extern "C" int func_001BFFCC(FntCanvas *self, int arg1);

extern "C" int func_001C020C(FntCanvas *self, int arg1);

extern "C" int func_001C0534(FntCanvas *self, unsigned int arg1);

extern "C" int func_001C0148(FntCanvas *self, int arg1);

extern "C" void func_001BEBEC(FntCanvas *self, FntDataHdr *theFnt);

extern "C" int func_001BEDC0(FntCanvas *self, unsigned char *theBuf, int theW, int theH, int theBpp);

extern "C" int clear__9FntCanvas(FntCanvas *self);

extern "C" void func_001BFE30(FntCanvas *self, int theY);

extern "C" void func_001BFF28(FntCanvas *self, int theA);

extern "C" void func_001BFF5C(FntCanvas *self, int theA);

extern "C" void func_001BFF64(FntCanvas *self, int theA);

extern "C" int func_001C047C(FntCanvas *self, const unsigned char *theText);

extern "C" void func_001BF024(FntCanvas *self, int theX, int theY, int theCode);

extern "C" void func_001C0078(FntCanvas *self, int theCode, int *theA, int *theB, int *theC);

#endif // UNK_001BE2CC_H
