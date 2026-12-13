// unk/001BE2CC.h: FileReader / FileReadReq (utl/filereader.h) and font canvas
// structures for unk/001BE2CC.cpp.
#ifndef UNK_001BE2CC_H
#define UNK_001BE2CC_H

#include "target.h"
#include "utl/filereader.h"
#include "utl/fntcanvas.h"

STATIC_ASSERT(sizeof(FileReadReq) == 0x24, FileReadReq_size);
STATIC_ASSERT(sizeof(FileReader) == 0x08, FileReader_size);

#endif // UNK_001BE2CC_H
