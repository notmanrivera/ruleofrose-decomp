// A picture's macroblocks: their headers and vectors, the blocks they are predicted from, and
// the waits for the IPU. The names of what the stream holds are those of ISO 13818-2.
// C, reconstructed from the game's machine code.
#include "include_asm.h"
#include "mpeglocal.h"

// asm .data/.bss: only functions that are still asm use them.

// macroblock_type's flags
enum { MB_INTRA = 1, MB_PATTERN = 2, MB_BACKWARD = 4, MB_FORWARD = 8, MB_QUANT = 0x10 };
// The IPU's tables
enum { TABLE_ADDRESS_INCREMENT, TABLE_MB_TYPE, TABLE_MOTION, TABLE_DMV };
// motion_type
enum { MC_FIELD = 1, MC_FRAME = 2, MC_16X8 = 2, MC_DUAL_PRIME = 3 };
// How a slice ended
enum { SLICE_PICTURE_END, SLICE_ERROR, SLICE_BAD, SLICE_END, SLICE_ABORTED };

void _copyRefImage(unsigned int to, void *from);
void _copyAddRefImage(unsigned int to, void *from, void *differences);
void dmaRefImage(sceMpegSys *sys);
static void receiveDataFromIPU(void *to, int size);
void _getRef0(sceMpegSys *sys, RefImage *image, int fromField, int toField, int row, int rows, int x, int y,
                     int vectorX, int vectorY, int byFields, int average);
static int _slice0(sceMpegSys *sys, int total);
static int _decMB0(sceMpegSys *sys, int *mbType, int *motionType, int *dctType, int vectors[2][2][2],
                   int fieldSelect[2][2], int *dmv);
static void _waitIpuIdle(sceMpegSys *sys);
static void _flushBuf(sceMpegSys *sys, int bits);
static int _skipMB0(sceMpegSys *sys, int vectors[2][2][2], int *motionType, int fieldSelect[2][2], int *mbType);

// How a block is copied: averaged with what is there, between two columns, between two rows.
extern RefFunction _sceMpegLumaFunctions[8];
extern RefFunction _sceMpegChromaFunctions[8];

#define MB(sys) ((sys)->m_mbBuffers[(sys)->m_mbSide])

#define WAIT_DMA(chcr) \
    while (*(chcr) >> 8 & 1) { \
    }

// The two vectors that a dual prime macroblock's one gives.
static void _dualPrimeVector(sceMpegSys *sys, int result[2][2], int *dmv, int x, int y) {
    if (sys->m_pictureStructure == FRAME_PICTURE) {
        if (sys->m_topFieldFirst) {
            result[0][0] = ((x + (x > 0)) >> 1) + dmv[0];
            result[0][1] = ((y + (y > 0)) >> 1) + dmv[1] - 1;
            result[1][0] = ((3 * x + (x > 0)) >> 1) + dmv[0];
            result[1][1] = ((3 * y + (y > 0)) >> 1) + dmv[1] + 1;
        } else {
            result[0][0] = ((3 * x + (x > 0)) >> 1) + dmv[0];
            result[0][1] = ((3 * y + (y > 0)) >> 1) + dmv[1] - 1;
            result[1][0] = ((x + (x > 0)) >> 1) + dmv[0];
            result[1][1] = ((y + (y > 0)) >> 1) + dmv[1] + 1;
        }
    } else {
        result[0][0] = ((x + (x > 0)) >> 1) + dmv[0];
        result[0][1] = ((y + (y > 0)) >> 1) + dmv[1];
        if (sys->m_pictureStructure == TOP_FIELD) {
            result[0][1]--;
        } else {
            result[0][1]++;
        }
    }
}

static void _getAllRefs(sceMpegSys *sys, int x, int y, int mbType, int motionType, int vectors[2][2][2],
                        int fieldSelect[2][2], int *dmv) {
    int other[2][2];
    RefImage *fields[2][2];
    int isBottom;
    int isSecond = 1;
    int average = 0;

    MB(sys).m_count = 0;
    if (mbType & MB_FORWARD || sys->m_pictureType == P_TYPE) {
        if (sys->m_pictureStructure == FRAME_PICTURE) {
            if (motionType == MC_FRAME || !(mbType & MB_FORWARD)) {
                _getRef0(sys, sys->m_frames[0], 0, 0, 0, 16, x, y, vectors[0][0][0], vectors[0][0][1], 0, 0);
            } else if (motionType == MC_FIELD) {
                _getRef0(sys, sys->m_frames[0], fieldSelect[0][0], 0, 0, 8, x, y, vectors[0][0][0],
                         vectors[0][0][1] >> 1, 1, 0);
                _getRef0(sys, sys->m_frames[0], fieldSelect[1][0], 1, 0, 8, x, y, vectors[1][0][0],
                         vectors[1][0][1] >> 1, 1, 0);
            } else if (motionType == MC_DUAL_PRIME) {
                _dualPrimeVector(sys, other, dmv, vectors[0][0][0], vectors[0][0][1] >> 1);
                _getRef0(sys, sys->m_frames[0], 0, 0, 0, 8, x, y, vectors[0][0][0], vectors[0][0][1] >> 1, 1, 0);
                _getRef0(sys, sys->m_frames[0], 1, 0, 0, 8, x, y, other[0][0], other[0][1], 1, 1);
                _getRef0(sys, sys->m_frames[0], 1, 1, 0, 8, x, y, vectors[0][0][0], vectors[0][0][1] >> 1, 1, 0);
                _getRef0(sys, sys->m_frames[0], 0, 1, 0, 8, x, y, other[1][0], other[1][1], 1, 1);
            } else {
                _sceMpegError1(sys, "(a) invalid motion_type(%d)-0", motionType);
            }
        } else {
            isBottom = sys->m_pictureStructure == BOTTOM_FIELD;
            fields[0][0] = sys->m_topFields[0];
            fields[0][1] = sys->m_bottomFields[0];
            fields[1][0] = sys->m_topFields[1];
            fields[1][1] = sys->m_bottomFields[1];
            // A second field may be predicted from the first one of its frame.
            if (sys->m_pictureType == P_TYPE && sys->m_secondField && isBottom != fieldSelect[0][0]) {
                isSecond = 1;
            } else {
                isSecond = 0;
            }
            if (motionType == MC_FIELD || !(mbType & MB_FORWARD)) {
                _getRef0(sys, fields[isSecond][fieldSelect[0][0]], 0, 0, 0, 16, x, y, vectors[0][0][0],
                         vectors[0][0][1], 0, 0);
            } else if (motionType == MC_16X8) {
                _getRef0(sys, fields[isSecond][fieldSelect[0][0]], 0, 0, 0, 8, x, y, vectors[0][0][0],
                         vectors[0][0][1], 0, 0);
                if (sys->m_pictureType == P_TYPE && sys->m_secondField && isBottom != fieldSelect[1][0]) {
                    isSecond = 1;
                } else {
                    isSecond = 0;
                }
                _getRef0(sys, fields[isSecond][fieldSelect[1][0]], 0, 0, 8, 8, x, y, vectors[1][0][0],
                         vectors[1][0][1], 0, 0);
            } else if (motionType == MC_DUAL_PRIME) {
                if (sys->m_secondField) {
                    isSecond = 1;
                } else {
                    isSecond = 0;
                }
                _dualPrimeVector(sys, other, dmv, vectors[0][0][0], vectors[0][0][1]);
                _getRef0(sys, fields[0][isBottom], 0, 0, 0, 16, x, y, vectors[0][0][0], vectors[0][0][1], 0, 0);
                _getRef0(sys, fields[isSecond][isBottom ? 0 : 1], 0, 0, 0, 16, x, y, other[0][0], other[0][1], 0, 1);
            } else {
                _sceMpegError1(sys, "(b) invalid motion_type(%d)-1", motionType);
            }
        }
        average = 1;
    }
    if (mbType & MB_BACKWARD) {
        if (sys->m_pictureStructure == FRAME_PICTURE) {
            int byFields = 1;

            if (motionType == MC_FRAME) {
                _getRef0(sys, sys->m_frames[1], 0, 0, 0, 16, x, y, vectors[0][1][0], vectors[0][1][1], 0, average);
            } else {
                _getRef0(sys, sys->m_frames[1], fieldSelect[0][1], 0, 0, 8, x, y, vectors[0][1][0],
                         vectors[0][1][1] >> 1, byFields, average);
                _getRef0(sys, sys->m_frames[1], fieldSelect[1][1], 1, 0, 8, x, y, vectors[1][1][0],
                         vectors[1][1][1] >> 1, byFields, average);
            }
        } else if (motionType == MC_FIELD) {
            _getRef0(sys, fieldSelect[0][1] ? sys->m_bottomFields[1] : sys->m_topFields[1], 0, 0, 0, 16, x, y,
                     vectors[0][1][0], vectors[0][1][1], 0, average);
        } else if (motionType == MC_16X8) {
            _getRef0(sys, fieldSelect[0][1] ? sys->m_bottomFields[1] : sys->m_topFields[1], 0, 0, 0, 8, x, y,
                     vectors[0][1][0], vectors[0][1][1], 0, average);
            _getRef0(sys, fieldSelect[1][1] ? sys->m_bottomFields[1] : sys->m_topFields[1], 0, 0, 8, 8, x, y,
                     vectors[1][1][0], vectors[1][1][1], 0, average);
        } else {
            _sceMpegError1(sys, "(c) invalid motion_type(%d)-2", motionType);
        }
    }
}

static int _motionComp0(sceMpegSys *sys, int address, int increment, int mbType, int motionType,
                        int vectors[2][2][2], int fieldSelect[2][2], int *dmv) {
    int isIntra = mbType & MB_INTRA;
    int row = address / sys->m_mbWidth;
    int column = address % sys->m_mbWidth;
    int y = row * 16;
    int x = column * 16;
    RefImage *image;

    if (isIntra) {
        WAIT_DMA(D9_CHCR)
        MB(sys).m_isPredicted = 0;
    } else {
        if (motionType != MC_FIELD && motionType != MC_FRAME && motionType != MC_DUAL_PRIME) {
            _sceMpegError1(sys, "Invalid modion type -- ignored(%d)", motionType);
            sys->m_error = 1;
            return 0;
        }
        _getAllRefs(sys, x, y, mbType, motionType, vectors, fieldSelect, dmv);
        WAIT_DMA(D9_CHCR)
        dmaRefImage(sys);
        MB(sys).m_isPredicted = 1;
    }
    if (increment == 1 && mbType & MB_PATTERN) {
        MB(sys).m_isPlain = 1;
    } else {
        MB(sys).m_isPlain = 0;
    }
    MB(sys).m_isIntra = isIntra;
    if (sys->m_pictureStructure == FRAME_PICTURE) {
        MB(sys).m_target =
            (unsigned int)sys->m_frames[2]->m_data + (column * sys->m_frames[2]->m_mbHeight + row) * 0x180;
    } else {
        image = sys->m_pictureStructure == BOTTOM_FIELD ? sys->m_bottomFields[2] : sys->m_topFields[2];
        MB(sys).m_target = (unsigned int)image->m_data + (column * image->m_mbHeight + row) * 0x180;
    }
    return 1;
}

// NON_MATCHING: 4 words, the order of two stores and their neighbours.
#ifdef NON_MATCHING
void _getRef0(sceMpegSys *sys, RefImage *image, int fromField, int toField, int row, int rows, int x, int y,
                     int vectorX, int vectorY, int byFields, int average) {
    unsigned char *to = (unsigned char *)sys->m_vectors;
    int side = sys->m_mbSide;
    int count = sys->m_mbBuffers[side].m_count;
    RefBlock *luma = &sys->m_mbBuffers[side].m_luma[count];
    RefBlock *chroma = &sys->m_mbBuffers[side].m_chroma[count];
    int fromX;
    int fromY;
    int mbX;
    int mbY;
    int halfX;
    int halfY;
    int chromaVectorX;
    int chromaVectorY;
    int chromaRow;
    int chromaRows;
    int chromaMbX;
    int chromaMbY;
    unsigned char *from;
    unsigned char *from2;
    unsigned char *base;
    unsigned char *chromaBase;
    int offset;
    int lumaIndex;

    fromX = (vectorX >> 1) + x;
    if (byFields) {
        fromY = (vectorY >> 1) * 2 + (row + fromField) + y;
    } else {
        fromY = (vectorY >> 1) + (row + fromField) + y;
    }
    mbX = fromX >> 4;
    mbY = fromY >> 4;
    from = (unsigned char *)image->m_data + (mbX * image->m_mbHeight + mbY) * 0x180;
    from2 = (unsigned char *)image->m_data + (mbX * image->m_mbHeight + mbY + image->m_mbHeight) * 0x180;
    sys->m_mbBuffers[side].m_from[count] = from;
    sys->m_mbBuffers[side].m_from2[count] = from2;
    halfX = vectorX & 1;
    halfY = vectorY & 1;
    fromY -= mbY * 16;
    luma->m_to = to + (toField + row) * 32;
    luma->m_x = fromX - mbX * 16;
    if (halfY) {
        if (fromY + (rows << byFields) >= 16) {
            luma->m_rows = (16 >> byFields) - (fromY >> byFields) - 1;
            luma->m_rows2 = rows - luma->m_rows;
        } else {
            luma->m_rows = rows;
            luma->m_rows2 = 0;
        }
    } else {
        if (fromY + (rows << byFields) > 16) {
            luma->m_rows = (16 >> byFields) - (fromY >> byFields);
            luma->m_rows2 = rows - luma->m_rows;
        } else {
            luma->m_rows = rows;
            luma->m_rows2 = 0;
        }
    }
    if (sys->m_buffType == 0) {
        base = (unsigned char *)MB(sys).m_picture + count * 0x600;
        luma->m_from = base + fromY * 16;
        luma->m_from2 = base + (fromY * 16 + 0x300);
    } else {
        base = from;
        luma->m_from = from + fromY * 16;
        luma->m_from2 = from2 + fromY * 16;
    }
    luma->m_step = 16 << byFields;
    lumaIndex = average << 2 | halfX << 1 | halfY;
    chromaVectorX = vectorX / 2;
    chromaVectorY = vectorY / 2;
    chromaRow = row >> 1;
    chromaRows = rows >> 1;
    fromX = (chromaVectorX >> 1) + (x >> 1);
    if (byFields) {
        fromY = (chromaVectorY >> 1) * 2 + (chromaRow + fromField) + (y >> 1);
    } else {
        fromY = (chromaVectorY >> 1) + (chromaRow + fromField) + (y >> 1);
    }
    chromaMbX = fromX >> 3;
    chromaMbY = fromY >> 3;
    halfX = chromaVectorX & 1;
    fromY -= chromaMbY * 8;
    halfY = chromaVectorY & 1;
    chroma->m_x = fromX - chromaMbX * 8;
    chroma->m_to = to + ((toField + chromaRow) * 16 + 0x200);
    if (halfY) {
        if (fromY + (chromaRows << byFields) >= 8) {
            chroma->m_rows = (8 >> byFields) - (fromY >> byFields) - 1;
            chroma->m_rows2 = chromaRows - chroma->m_rows;
        } else {
            chroma->m_rows = chromaRows;
            chroma->m_rows2 = 0;
        }
    } else {
        if (fromY + (chromaRows << byFields) > 8) {
            chroma->m_rows = (8 >> byFields) - (fromY >> byFields);
            chroma->m_rows2 = chromaRows - chroma->m_rows;
        } else {
            chroma->m_rows = chromaRows;
            chroma->m_rows2 = 0;
        }
    }
    offset = ((chromaMbX - mbX) * 2 + (chromaMbY - mbY)) * 0x180;
    chromaBase = base + offset;
    if (sys->m_buffType == 0) {
        chroma->m_from = chromaBase + (fromY * 8 + 0x100);
        chroma->m_from2 = chromaBase + (fromY * 8 + 0x400);
    } else {
        int at = fromY * 8 + 0x100;

        if ((unsigned int)(offset + at) <= 0x300) {
            chroma->m_from = from + offset + at;
        } else {
            chroma->m_from = from2 + offset + at - 0x300;
        }
        chroma->m_from2 = from2 + offset + (fromY * 8 + 0x100);
    }
    chroma->m_step = 8 << byFields;
    MB(sys).m_lumaFunctions[count] = _sceMpegLumaFunctions[lumaIndex];
    MB(sys).m_chromaFunctions[count] = _sceMpegChromaFunctions[average << 2 | halfX << 1 | halfY];
    MB(sys).m_count++;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _getRef0);
#endif

static void _doMC(sceMpegSys *sys, int side) {
    int i;

    if (sys->m_mbBuffers[side].m_isPredicted) {
        for (i = 0; i < sys->m_mbBuffers[side].m_count; i++) {
            sys->m_mbBuffers[side].m_lumaFunctions[i](&sys->m_mbBuffers[side].m_luma[i]);
            sys->m_mbBuffers[side].m_chromaFunctions[i](&sys->m_mbBuffers[side].m_chroma[i]);
        }
    }
    if (sys->m_mbBuffers[side].m_isIntra && sys->m_mbBuffers[side].m_isSkipped) {
        _sceMpegError(sys, "intra && skip MB");
    }
    if (sys->m_mbBuffers[side].m_isIntra) {
        _copyRefImage(sys->m_mbBuffers[side].m_target, sys->m_mbBuffers[side].m_reference);
    } else if (sys->m_mbBuffers[side].m_isSkipped) {
        _copyRefImage(sys->m_mbBuffers[side].m_target, sys->m_vectors);
    } else {
        _copyAddRefImage(sys->m_mbBuffers[side].m_target, sys->m_vectors, sys->m_mbBuffers[side].m_reference);
    }
}

// Waits for the last macroblock's blocks; 0 if it is wrong or the caller aborted.
static __inline__ int _waitBlocks(sceMpegSys *sys) {
    int ok = 1;
    unsigned int bp;
    long top;

    _waitIpuIdle(sys);
    while (*D3_QWC && !(*IPU_CTRL & 0x4000)) {
        if (*D4_QWC == 0 && !(*D4_CHCR & 0x100)) {
            _sceMpegDispatchMpegCbNodata(sys->m_mpeg);
        }
        if (sys->m_aborted) {
            _sceMpegStopIpuDma();
            return 0;
        }
    }
    bp = *IPU_BP;
    top = *IPU_TOP;
    sys->m_bits = top;
    if (top < 0) {
        sys->m_bitCount = bp & 0x1F ? 32 - (bp & 0x1F) : 0;
    } else {
        sys->m_bitCount = 32;
    }
    if (*IPU_CTRL & 0x4000) {
        _sceMpegErrorBdec(sys);
        ok = 0;
    }
    return ok;
}

int _sceMpegPictureData0(sceMpegSys *sys) {
    int total;
    int result;

    sys->m_mbSide = 0;
    total = sys->m_mbWidth * sys->m_mbHeight;
    sys->m_unk824 = 0;
    if (sys->m_pictureStructure != FRAME_PICTURE) {
        total >>= 1;
    }
    do {
        result = _slice0(sys, total);
    } while (result == SLICE_ERROR || result == SLICE_END);
    _waitIpuIdle(sys);
    if (!_waitBlocks(sys)) {
        if (sys->m_aborted) {
            return SLICE_ABORTED;
        }
        result = SLICE_BAD;
    }
    WAIT_DMA(D9_CHCR)
    if (result == SLICE_PICTURE_END) {
        _doMC(sys, sys->m_mbSide == 0);
    }
    if (result == SLICE_ERROR || result == SLICE_BAD) {
        _sceMpegError(sys, "= Skip to the next picture =");
    }
    return result == SLICE_PICTURE_END;
}

static int _slice0(sceMpegSys *sys, int total) {
    int vectors[2][2][2];
    int fieldSelect[2][2];
    int dmv[2];
    int address = 0;
    int increment = 0;
    int mbType;
    int motionType;
    int dctType;
    int result;

    result = _sceMpegSliceA0(sys, total, &address, &increment, &vectors[0][0][0]);
    if (result) {
        return result;
    }
    sys->m_error = 0;
    for (;;) {
        if (address >= total) {
            return SLICE_PICTURE_END;
        }
        MB(sys).m_isSkipped = 0;
        if (!_waitBlocks(sys)) {
            return !sys->m_aborted ? SLICE_BAD : SLICE_ABORTED;
        }
        if (increment == 0) {
            if (_sceMpegPeepBit(sys, 23) == 0 || sys->m_error) {
                sys->m_error = 0;
                return SLICE_END;
            }
            increment = _sceMpegMbAddressIncrement(sys);
            if (sys->m_error) {
                sys->m_error = 0;
                return SLICE_ERROR;
            }
        }
        if (address >= total) {
            _sceMpegError(sys, "Too many macroblocks in picture");
            return SLICE_BAD;
        }
        if (increment == 1) {
            if (!_decMB0(sys, &mbType, &motionType, &dctType, vectors, fieldSelect, dmv)) {
                sys->m_error = 0;
                return SLICE_ERROR;
            }
        } else {
            if (!_skipMB0(sys, vectors, &motionType, fieldSelect, &mbType)) {
                sys->m_error = 0;
                return SLICE_BAD;
            }
        }
        if (!_motionComp0(sys, address, increment, mbType, motionType, vectors, fieldSelect, dmv)) {
            sys->m_error = 0;
            return SLICE_BAD;
        }
        if (address) {
            _doMC(sys, sys->m_mbSide ^ 1);
        }
        address++;
        sys->m_mbSide ^= 1;
        increment--;
    }
}

// Keeps the next bits, which the IPU shows after a command.
static __inline__ void _keepBits(sceMpegSys *sys) {
    unsigned int bp = *IPU_BP;
    long top = *IPU_TOP;

    sys->m_bits = top;
    if (top < 0) {
        sys->m_bitCount = (32 - (bp & 0x1F)) & 0x1F;
    } else {
        sys->m_bitCount = 32;
    }
}

// Has the IPU decode a code of one of its tables.
static __inline__ int _decodeCode(sceMpegSys *sys, int table) {
    long value;

    _waitIpuIdle(sys);
    _ipuCommand(sys, 0x30000000 | table << 26);
    value = _sceMpegWaitIpuIdle64(sys);
    _keepBits(sys);
    sys->m_error = (int)value == 0;
    return (short)value;
}

static __inline__ void _addVector(int *vector, int size, int code, int residual, int isFullPel) {
    int limit = 16 << size;
    int value = isFullPel ? *vector >> 1 : *vector;

    if (code > 0) {
        value += ((code - 1) << size) + residual + 1;
        if (value >= limit) {
            value -= limit + limit;
        }
    } else if (code < 0) {
        value -= ((-code - 1) << size) + residual + 1;
        if (value < -limit) {
            value += limit + limit;
        }
    }
    *vector = isFullPel ? value << 1 : value;
}

static void _motionVector(sceMpegSys *sys, int *vector, int *dmv, int sizeX, int sizeY, int hasDmv, int isHalved,
                          int isFullPel) {
    int code;
    int residual;

    code = _decodeCode(sys, TABLE_MOTION);
    residual = sizeX && code ? _sceMpegNextBit(sys, sizeX) : 0;
    _addVector(&vector[0], sizeX, code, residual, isFullPel);
    if (hasDmv) {
        dmv[0] = _decodeCode(sys, TABLE_DMV);
    }
    code = _decodeCode(sys, TABLE_MOTION);
    residual = sizeY && code ? _sceMpegNextBit(sys, sizeY) : 0;
    if (isHalved) {
        vector[1] >>= 1;
    }
    _addVector(&vector[1], sizeY, code, residual, isFullPel);
    if (isHalved) {
        vector[1] <<= 1;
    }
    if (hasDmv) {
        dmv[1] = _decodeCode(sys, TABLE_DMV);
    }
}

static void _motionVectors(sceMpegSys *sys, int vectors[2][2][2], int *dmv, int fieldSelect[2][2], int side, int count,
                           int isFrame, int sizeX, int sizeY, int hasDmv, int isHalved) {
    if (count == 1) {
        if (!isFrame && !hasDmv) {
            fieldSelect[1][side] = fieldSelect[0][side] = _sceMpegNextBit(sys, 1);
        }
        _motionVector(sys, vectors[0][side], dmv, sizeX, sizeY, hasDmv, isHalved, 0);
        vectors[1][side][0] = vectors[0][side][0];
        vectors[1][side][1] = vectors[0][side][1];
    } else {
        fieldSelect[0][side] = _sceMpegNextBit(sys, 1);
        _motionVector(sys, vectors[0][side], dmv, sizeX, sizeY, hasDmv, isHalved, 0);
        fieldSelect[1][side] = _sceMpegNextBit(sys, 1);
        _motionVector(sys, vectors[1][side], dmv, sizeX, sizeY, hasDmv, isHalved, 0);
    }
}

// _skipMB0's, before the next functions' strings: the order of the game's .rodata.
static const char _skippedInI[] = "skiped macroblock in I picure is not allowed";

static int _decMB0(sceMpegSys *sys, int *mbType, int *motionType, int *dctType, int vectors[2][2][2],
                   int fieldSelect[2][2], int *dmv) {
    unsigned int command;
    int count;
    int isFrame;
    int isHalved;
    int hasDmv;

    *IPU_CTRL = (*IPU_CTRL & 0xF8FFFFFF) | sys->m_pictureType << 24;
    *mbType = _decodeCode(sys, TABLE_MB_TYPE);
    if (*mbType == 0) {
        _sceMpegError(sys, "Invalid macroblock_type code: 0");
        sys->m_error = 1;
        return 0;
    }
    if (*mbType & (MB_FORWARD | MB_BACKWARD)) {
        if (sys->m_pictureStructure == FRAME_PICTURE && sys->m_framePredFrameDct) {
            *motionType = MC_FRAME;
        } else {
            *motionType = _sceMpegNextBit(sys, 2);
        }
    } else if (*mbType & MB_INTRA && sys->m_concealmentVectors) {
        *motionType = sys->m_pictureStructure == FRAME_PICTURE ? MC_FRAME : MC_FIELD;
    }
    if (sys->m_pictureStructure == FRAME_PICTURE) {
        count = *motionType == MC_FIELD ? 2 : 1;
        isFrame = *motionType == MC_FRAME;
    } else {
        count = *motionType == MC_16X8 ? 2 : 1;
        isFrame = 0;
    }
    hasDmv = *motionType == MC_DUAL_PRIME;
    isHalved = !isFrame && sys->m_pictureStructure == FRAME_PICTURE;
    *dctType = sys->m_pictureStructure == FRAME_PICTURE && !sys->m_framePredFrameDct
            && *mbType & (MB_PATTERN | MB_INTRA) ? _sceMpegNextBit(sys, 1) : 0;
    if (*mbType & MB_QUANT) {
        sys->m_quantiserScale = _sceMpegNextBit(sys, 5);
    }
    if (*mbType & MB_FORWARD || (*mbType & MB_INTRA && sys->m_concealmentVectors)) {
        if (sys->m_isMpeg2) {
            _motionVectors(sys, vectors, dmv, fieldSelect, 0, count, isFrame, sys->m_fCode[0][0] - 1,
                           sys->m_fCode[0][1] - 1, hasDmv, isHalved);
        } else {
            _motionVector(sys, vectors[0][0], dmv, sys->m_forwardFCode - 1, sys->m_forwardFCode - 1, 0, 0,
                          sys->m_fullPelForward);
        }
    }
    if (sys->m_error) {
        return 0;
    }
    if (*mbType & MB_BACKWARD) {
        if (sys->m_isMpeg2) {
            _motionVectors(sys, vectors, dmv, fieldSelect, 1, count, isFrame, sys->m_fCode[1][0] - 1,
                           sys->m_fCode[1][1] - 1, 0, isHalved);
        } else {
            _motionVector(sys, vectors[0][1], dmv, sys->m_backwardFCode - 1, sys->m_backwardFCode - 1, 0, 0,
                          sys->m_fullPelBackward);
        }
    }
    if (sys->m_error) {
        return 0;
    }
    if (*mbType & MB_INTRA && sys->m_concealmentVectors) {
        _flushBuf(sys, 1);
    }
    if (*mbType & (MB_PATTERN | MB_INTRA)) {
        receiveDataFromIPU(MB(sys).m_reference, 0x300);
        _waitIpuIdle(sys);
        command = sys->m_quantiserScale << 16 | 0x20000000; // BDEC
        _ipuCommand(sys, ((*mbType & MB_INTRA) << 27 | (*dctType << 25 | sys->m_sliceStart << 26)) | command);
    } else {
        MB(sys).m_isSkipped = 1;
    }
    sys->m_sliceStart = 0;
    if (sys->m_error) {
        return 0;
    }
    if (!(*mbType & MB_INTRA)) {
        sys->m_sliceStart = 1;
    }
    if (*mbType & MB_INTRA && !sys->m_concealmentVectors) {
        vectors[0][0][0] = vectors[0][0][1] = vectors[1][0][0] = vectors[1][0][1] = 0;
        vectors[0][1][0] = vectors[0][1][1] = vectors[1][1][0] = vectors[1][1][1] = 0;
    }
    if (sys->m_pictureType == P_TYPE && !(*mbType & (MB_FORWARD | MB_INTRA))) {
        vectors[0][0][0] = vectors[0][0][1] = vectors[1][0][0] = vectors[1][0][1] = 0;
        if (sys->m_pictureStructure == FRAME_PICTURE) {
            *motionType = MC_FRAME;
        } else {
            *motionType = MC_FIELD;
            fieldSelect[0][0] = sys->m_pictureStructure == BOTTOM_FIELD;
        }
    }
    return 1;
}

int _sceMpegMbAddressIncrement(sceMpegSys *sys) {
    int total = 0;
    unsigned int code;
    unsigned int bits;
    int more;

    do {
        code = _decodeCode(sys, TABLE_ADDRESS_INCREMENT);
        switch (code) {
        case 35: // macroblock_escape
            more = 1;
            total += 33;
            break;
        case 0:
            bits = _sceMpegPeepBit(sys, 11);
            if (sys->m_isMpeg2 && bits == 15) {
                _flushBuf(sys, 11);
                more = 1;
                break;
            }
            _sceMpegError1(sys, "Invalid macroblock_address_increment code(0x%08x)", code);
            sys->m_error = 1;
            return 1;
        case 34: // macroblock_stuffing
            more = 1;
            break;
        default:
            total += code;
            more = 0;
            break;
        }
    } while (more);
    return total;
}

// Whether the IPU waits for bits that no transfer brings.
#define IPU_IS_STARVED(sys, left) \
    ((sys->m_ipuCommand == 0x20000000 || sys->m_ipuCommand == 0x30000000 || sys->m_ipuCommand == 0x40000000) \
     && (unsigned int)(left) < 32 && *D4_QWC == 0)

void _sceMpegWaitIpuIdle(sceMpegSys *sys) {
    int count = 0;
    unsigned int bp;
    int left;

    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        bp = *IPU_BP;
        left = ((bp & 0xFF00) >> 1) + ((bp & 0x30000) >> 9) - (bp & 0x7F);
        if (IPU_IS_STARVED(sys, left)) {
            _sceMpegDispatchMpegCbNodata(sys->m_mpeg);
            count = 0;
            if (sys->m_aborted) {
                _sceMpegStopIpuDma();
                break;
            }
        }
        if (count++ > 5000) {
            _sceMpegDispatchMpegCbNodata(sys->m_mpeg);
            count = 0;
            if (sys->m_aborted) {
                _sceMpegStopIpuDma();
                break;
            }
        }
    }
    sys->m_ipuCommand = 0;
}

long _sceMpegWaitIpuIdle64(sceMpegSys *sys) {
    int count = 0;
    unsigned int bp;
    int left;
    long value;

    while ((value = *IPU_CMD64) < 0 && !(*IPU_CTRL & 0x4000)) {
        bp = *IPU_BP;
        left = ((bp & 0xFF00) >> 1) + ((bp & 0x30000) >> 9) - (bp & 0x7F);
        if (IPU_IS_STARVED(sys, left)) {
            _sceMpegDispatchMpegCbNodata(sys->m_mpeg);
            count = 0;
            if (sys->m_aborted) {
                _sceMpegStopIpuDma();
                break;
            }
        }
        if (count++ > 500) {
            _sceMpegDispatchMpegCbNodata(sys->m_mpeg);
            count = 0;
            if (sys->m_aborted) {
                _sceMpegStopIpuDma();
                break;
            }
        }
    }
    sys->m_ipuCommand = 0;
    return value;
}

unsigned int _sceMpegNextBit(sceMpegSys *sys, int bits) {
    unsigned int value;

    _waitIpuIdle(sys);
    if (sys->m_ipuDone || sys->m_bitCount < bits) {
        _ipuCommand(sys, 0x40000000);
        sys->m_bits = _sceMpegWaitIpuIdle64(sys);
    }
    value = (unsigned int)sys->m_bits >> (32 - bits);
    sys->m_bitCount = 32;
    _ipuCommand(sys, bits | 0x40000000);
    sys->m_bits = _sceMpegWaitIpuIdle64(sys);
    return value;
}

unsigned int _sceMpegPeepBit(sceMpegSys *sys, int bits) {
    if (sys->m_ipuDone || sys->m_bitCount < bits) {
        _waitIpuIdle(sys);
        _ipuCommand(sys, 0x40000000);
        sys->m_bits = _sceMpegWaitIpuIdle64(sys);
        sys->m_bitCount = 32;
    }
    return (unsigned int)sys->m_bits >> (32 - bits);
}

void _sceMpegFlushBuf(sceMpegSys *sys, int bits) {
    _waitIpuIdle(sys);
    _ipuCommand(sys, bits | 0x40000000);
    sys->m_bits = _sceMpegWaitIpuIdle64(sys);
    sys->m_bitCount = 32;
}

static void _waitIpuIdle(sceMpegSys *sys) {
    if ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        _sceMpegWaitIpuIdle(sys);
    }
}

static void _flushBuf(sceMpegSys *sys, int bits) {
    _sceMpegFlushBuf(sys, bits);
}

static int _skipMB0(sceMpegSys *sys, int vectors[2][2][2], int *motionType, int fieldSelect[2][2], int *mbType) {
    int ok = 1;

    MB(sys).m_isSkipped = 1;
    sys->m_sliceStart = 1;
    if (sys->m_pictureType == P_TYPE) {
        vectors[0][0][0] = vectors[0][0][1] = vectors[1][0][0] = vectors[1][0][1] = 0;
    }
    if (sys->m_pictureStructure == FRAME_PICTURE) {
        *motionType = MC_FRAME;
    } else {
        *motionType = MC_FIELD;
        fieldSelect[0][0] = fieldSelect[0][1] = sys->m_pictureStructure == BOTTOM_FIELD;
    }
    if (sys->m_pictureType == I_TYPE) {
        _sceMpegError(sys, _skippedInI);
        ok = 0;
    }
    *mbType &= ~MB_INTRA;
    return ok;
}

// By hand in the original: MMI, and dmaRefImage's sync.
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _copyAddRefImage);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _copyRefImage);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", dmaRefImage);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _rix_000);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _ri0_000);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _rix_001);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _ri0_001);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _rix_010);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _ri0_010);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _rix_011);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _ri0_011);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _rix_100);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _ri0_100);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _rix_101);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _ri0_101);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _rix_110);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _ri0_110);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _rix_111);
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpc", _ri0_111);

static void receiveDataFromIPU(void *to, int size) {
    int on = DIntr();
    unsigned int address = (unsigned int)to;

    if (address >> 28 == 7) {
        address = PHYSICAL(address); // the scratchpad
        address |= 0x80000000;
    } else {
        address = PHYSICAL(address);
    }
    *D3_MADR = address;
    *D3_QWC = size >> 4;
    *D3_CHCR = 0x100;
    if (on) {
        EIntr();
    }
}
