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

#endif // UNK_001BE2CC_H
