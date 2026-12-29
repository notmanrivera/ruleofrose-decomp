// The headers of an MPEG video stream: the sequence, the group of pictures, the picture, its
// extensions and the slice (ISO 13818-2, 6.2). C, reconstructed from the game's machine code.
#include "mpeglocal.h"

#define PICTURE_START_CODE 0x100
#define USER_DATA_START_CODE 0x1B2
#define SEQUENCE_HEADER_CODE 0x1B3
#define EXTENSION_START_CODE 0x1B5
#define SEQUENCE_END_CODE 0x1B7
#define GROUP_START_CODE 0x1B8

#define IPU_SETIQ_INTRA 0x50000000
#define IPU_SETIQ_NON_INTRA 0x58000000

// The default quantiser matrices, in the zigzag order.
static unsigned int s_intraMatrix[16] = {
    0x13101008, 0x16161310, 0x16161616, 0x1B1A181A,
    0x1A1A1B1B, 0x1B1B1A1A, 0x1D1D1D1B, 0x1D222222,
    0x1B1B1D1D, 0x20201D1D, 0x26252222, 0x22232325,
    0x28262623, 0x30302828, 0x38382E2E, 0x5345453A,
};
static unsigned int s_nonIntraMatrix[16] = {
    0x10101010, 0x10101010, 0x10101010, 0x10101010,
    0x10101010, 0x10101010, 0x10101010, 0x10101010,
    0x10101010, 0x10101010, 0x10101010, 0x10101010,
    0x10101010, 0x10101010, 0x10101010, 0x10101010,
};

static void _initSeq(sceMpeg *mp);
static void _sequenceHeader(sceMpegSys *sys);
static void _groupOfPicturesHeader(sceMpegSys *sys);
static void _pictureHeader(sceMpegSys *sys);
static void _sequenceExtension(sceMpegSys *sys);
static void _quantMatrixExtension(sceMpegSys *sys);
static void _sequenceScalableExtension(sceMpegSys *sys);
static void _unknown_extension(sceMpegSys *sys);
static void _pictureCodingExtension(sceMpegSys *sys);
static void _pictureSpatialScalableExtension(sceMpegSys *sys);
static void _pictureTemporalScalableExtension(sceMpegSys *sys);
static void _extensionAndUserData(sceMpegSys *sys);
static void _waitIpuIdle(sceMpegSys *sys);
static void flushBuf(sceMpegSys *sys, int bits);
static void flushBuf32(sceMpegSys *sys);
static void flushByteBoundary(sceMpegSys *sys);
static void _sequenceDisplayExtension(sceMpegSys *sys);
static void _copyrightExtension(sceMpegSys *sys);
static void _pictureDisplayExtension(sceMpegSys *sys);

// Goes to the next start code.
#define NEXT_START_CODE(sys) \
    flushByteBoundary(sys); \
    while (_sceMpegPeepBit(sys, 24) != 1 && sys->m_aborted == 0) { \
        flushBuf(sys, 8); \
    }

// 0: the slice's first macroblock is ready, 1: an error, 2: there are no more slices.
int _sceMpegSliceA0(sceMpegSys *sys, int unused, int *address, int *increment, int *vectors) {
    unsigned int code;
    int first;

    sys->m_error = 0;
    NEXT_START_CODE(sys)
    code = _sceMpegPeepBit(sys, 32);
    if (code < 0x101 || code > 0x1AF) {
        _sceMpegError1(sys, "slice_start_code(0x%08x) out of range", code);
        return 2;
    }
    flushBuf32(sys);
    sys->m_quantiserScale = _sceMpegNextBit(sys, 5);
    if (_sceMpegNextBit(sys, 1)) {
        _sceMpegNextBit(sys, 1);
        flushBuf(sys, 7);
        while (_sceMpegNextBit(sys, 1)) {
            flushBuf(sys, 8);
        }
    }
    first = _sceMpegMbAddressIncrement(sys);
    *increment = first;
    if (sys->m_error) {
        _sceMpegError(sys, "_sceMpegSliceA0(): error happens");
        return 1;
    }
    *address = ((code & 0xFF) - 1) * sys->m_mbWidth + first - 1;
    *increment = 1;
    sys->m_sliceStart = 1;
    vectors[0] = vectors[1] = vectors[4] = vectors[5] = 0;
    vectors[2] = vectors[3] = vectors[6] = vectors[7] = 0;
    return 0;
}

static __inline__ void _setImageSize(RefImage *image, int width, int height) {
    image->m_width = width;
    image->m_height = height;
    image->m_mbWidth = width >> 4;
    image->m_mbHeight = height >> 4;
}

static void _initSeq(sceMpeg *mp) {
    sceMpegSys *sys = mp->sys;
    int width;
    int height;
    int size;
    int line;

    if (sys->m_isMpeg2 == 0) {
        sys->m_progressiveSequence = 1;
        sys->m_chromaFormat = 1;
        sys->m_progressiveFrame = 1;
        sys->m_pictureStructure = FRAME_PICTURE;
        sys->m_framePredFrameDct = 1;
        sys->m_matrixCoefficients = 5;
    }
    sys->m_mbWidth = (sys->m_horizontalSize + 15) >> 4;
    sys->m_mbHeight = sys->m_isMpeg2 && !sys->m_progressiveSequence ? ((sys->m_verticalSize + 31) >> 5) * 2
                                                                    : (sys->m_verticalSize + 15) >> 4;
    height = sys->m_mbHeight * 16;
    width = sys->m_mbWidth * 16;
    if (width == mp->width && height == mp->height) {
        return;
    }
    mp->width = width;
    mp->height = height;
    line = height * 0x180;
    size = (unsigned int)(width * line) / 256;
    _alalcFree(&sys->m_alalc);
    sys->m_buffers[0] = _alalcAlloc(sys, &sys->m_alalc, size, 64);
    sys->m_buffers[1] = _alalcAlloc(sys, &sys->m_alalc, size, 64);
    sys->m_buffers[2] = _alalcAlloc(sys, &sys->m_alalc, size, 64);
    if (sys->m_buffType == 0) {
        sys->m_images[0].m_data = (unsigned char *)UNCACHED(sys->m_buffers[0]);
        sys->m_images[1].m_data = (unsigned char *)UNCACHED(sys->m_buffers[1]);
        sys->m_images[2].m_data = (unsigned char *)UNCACHED(sys->m_buffers[2]);
        sys->m_images[3].m_data = (unsigned char *)UNCACHED(sys->m_buffers[0]);
        sys->m_images[4].m_data = (unsigned char *)UNCACHED(sys->m_buffers[1]);
        sys->m_images[5].m_data = (unsigned char *)UNCACHED(sys->m_buffers[2]);
        sys->m_images[6].m_data = (unsigned char *)UNCACHED(sys->m_buffers[0]) + mp->width * mp->height / 512 * 0x180;
        sys->m_images[7].m_data = (unsigned char *)UNCACHED(sys->m_buffers[1]) + mp->width * mp->height / 512 * 0x180;
        sys->m_images[8].m_data = (unsigned char *)UNCACHED(sys->m_buffers[2]) + mp->width * mp->height / 512 * 0x180;
    } else if (sys->m_buffType == 1) {
        sys->m_images[0].m_data = sys->m_buffers[0];
        sys->m_images[1].m_data = sys->m_buffers[1];
        sys->m_images[2].m_data = sys->m_buffers[2];
        sys->m_images[3].m_data = sys->m_buffers[0];
        sys->m_images[4].m_data = sys->m_buffers[1];
        sys->m_images[5].m_data = sys->m_buffers[2];
        sys->m_images[6].m_data = sys->m_buffers[0] + mp->width * mp->height / 512 * 0x180;
        sys->m_images[7].m_data = sys->m_buffers[1] + mp->width * mp->height / 512 * 0x180;
        sys->m_images[8].m_data = sys->m_buffers[2] + mp->width * mp->height / 512 * 0x180;
    }
    _setImageSize(&sys->m_images[0], width, height);
    _setImageSize(&sys->m_images[1], width, height);
    _setImageSize(&sys->m_images[2], width, height);
    _setImageSize(&sys->m_images[3], width, height / 2);
    _setImageSize(&sys->m_images[4], width, height / 2);
    _setImageSize(&sys->m_images[5], width, height / 2);
    _setImageSize(&sys->m_images[6], width, height / 2);
    _setImageSize(&sys->m_images[7], width, height / 2);
    _setImageSize(&sys->m_images[8], width, height / 2);
}

// The IPU takes a matrix from the stream.
#define READ_MATRIX(sys, command) \
    _waitIpuIdle(sys); \
    _ipuCommand(sys, command); \
    _waitIpuIdle(sys);

// The IPU takes a matrix from memory, with the stream's DMA stopped.
#define SEND_MATRIX(sys, command, matrix) \
    { \
        sceMpegCbData data; \
        unsigned int *from = matrix; \
        unsigned int code; \
        int on; \
        data.type = sceMpegCbStopDMA; \
        _sceMpegDispatchMpegCallback(sys->m_mpeg, &data); \
        code = command; \
        _waitIpuIdle(sys); \
        *IPU_CMD = 0; \
        _waitIpuIdle(sys); \
        on = DIntr(); \
        *D4_MADR = PHYSICAL(from); \
        *D4_QWC = 4; \
        *D4_CHCR = 0x101; \
        if (on) { \
            EIntr(); \
        } \
        _ipuCommand(sys, code); \
        _waitIpuIdle(sys); \
        data.type = sceMpegCbRestartDMA; \
        _sceMpegDispatchMpegCallback(sys->m_mpeg, &data); \
    }

static void _sequenceHeader(sceMpegSys *sys) {
    unsigned int bits;

    sys->m_firstStructure = 0;
    bits = _sceMpegNextBit(sys, 32);
    sys->m_horizontalSize = bits >> 20;
    sys->m_verticalSize = (bits >> 8) & 0xFFF;
    if (sys->m_verticalSize > 2800) {
        _sceMpegError(sys, "vertical size > 2800");
    }
    bits = _sceMpegNextBit(sys, 30);
    sys->m_bitRate = bits >> 12;
    sys->m_vbvBufferSize = (bits >> 1) & 0x3FF;
    if ((sys->m_loadIntraMatrix = _sceMpegNextBit(sys, 1))) {
        READ_MATRIX(sys, IPU_SETIQ_INTRA)
    } else {
        SEND_MATRIX(sys, IPU_SETIQ_INTRA, s_intraMatrix)
    }
    if ((sys->m_loadNonIntraMatrix = _sceMpegNextBit(sys, 1))) {
        READ_MATRIX(sys, IPU_SETIQ_NON_INTRA)
    } else {
        SEND_MATRIX(sys, IPU_SETIQ_NON_INTRA, s_nonIntraMatrix)
    }
    _extensionAndUserData(sys);
    _initSeq(sys->m_mpeg);
}

static void _groupOfPicturesHeader(sceMpegSys *sys) {
    sys->m_brokenLink = 0;
    sys->m_gopStart = 1;
    sys->m_orderBase = sys->m_orderLast + 1;
    _sceMpegNextBit(sys, 1);    // drop_frame_flag
    _sceMpegNextBit(sys, 5);    // hours
    _sceMpegNextBit(sys, 6);    // minutes
    _sceMpegNextBit(sys, 1);    // marker
    _sceMpegNextBit(sys, 6);    // seconds
    _sceMpegNextBit(sys, 6);    // pictures
    sys->m_closedGop = _sceMpegNextBit(sys, 1);
    sys->m_gopBrokenLink = _sceMpegNextBit(sys, 1);
    _extensionAndUserData(sys);
}

static void _pictureHeader(sceMpegSys *sys) {
    int reference = _sceMpegNextBit(sys, 10);
    int wrapped;
    int last;

    sys->m_pictureType = _sceMpegNextBit(sys, 3);
    _sceMpegNextBit(sys, 16);   // vbv_delay
    if (sys->m_pictureType == P_TYPE || sys->m_pictureType == B_TYPE) {
        sys->m_fullPelForward = _sceMpegNextBit(sys, 1);
        sys->m_forwardFCode = _sceMpegNextBit(sys, 3);
    }
    if (sys->m_pictureType == B_TYPE) {
        sys->m_fullPelBackward = _sceMpegNextBit(sys, 1);
        sys->m_backwardFCode = _sceMpegNextBit(sys, 3);
    }
    while (_sceMpegNextBit(sys, 1)) {
        flushBuf(sys, 8);
    }
    _extensionAndUserData(sys);
    wrapped = 0;
    last = 0;
    if (sys->m_pictureType != B_TYPE && reference != 0) {
        if (reference < 0) {
            wrapped = sys->m_gopStart == 0;
        }
        sys->m_gopStart = 0;
        last = reference;
    }
    sys->m_displayOrder = sys->m_orderBase + reference;
    if (wrapped && last >= reference) {
        sys->m_displayOrder += 0x400;
    }
    sys->m_orderLast = sys->m_orderLast < sys->m_displayOrder ? sys->m_displayOrder : sys->m_orderLast;
}

static void _sequenceExtension(sceMpegSys *sys) {
    unsigned int bits;
    int profile;
    int widthHigh;
    int heightHigh;
    int bitRateHigh;
    int vbvHigh;

    sys->m_isMpeg2 = 1;
    *IPU_CTRL &= ~0x800000;
    bits = _sceMpegNextBit(sys, 28);
    bitRateHigh = (bits >> 1) & 0xFFF;
    heightHigh = (bits >> 13) & 3;
    widthHigh = (bits >> 15) & 3;
    sys->m_chromaFormat = (bits >> 17) & 3;
    if (sys->m_chromaFormat != 1) {
        _sceMpegError(sys, "_chroma_format needs to be 1: 420");
    }
    sys->m_progressiveSequence = (bits >> 19) & 1;
    profile = bits >> 20;
    vbvHigh = _sceMpegNextBit(sys, 16) >> 8;
    if (profile != 0x48 && profile != 0x58 && profile != 0x44) {
        _sceMpegError(sys, "Unsupported profile/level");
    }
    sys->m_horizontalSize = widthHigh << 12 | (sys->m_horizontalSize & 0xFFF);
    sys->m_verticalSize = heightHigh << 12 | (sys->m_verticalSize & 0xFFF);
    sys->m_bitRate += bitRateHigh << 18;
    sys->m_vbvBufferSize += vbvHigh << 10;
}

static void _quantMatrixExtension(sceMpegSys *sys) {
    if ((sys->m_loadIntraMatrix = _sceMpegNextBit(sys, 1))) {
        READ_MATRIX(sys, IPU_SETIQ_INTRA)
    }
    if ((sys->m_loadNonIntraMatrix = _sceMpegNextBit(sys, 1))) {
        READ_MATRIX(sys, IPU_SETIQ_NON_INTRA)
    }
    if (_sceMpegNextBit(sys, 1)) {
        _sceMpegError(sys, "load_chroma_intra_quantizer_matrix == 1");
    }
    if (_sceMpegNextBit(sys, 1)) {
        _sceMpegError(sys, "load_chroma_non_intra_quantizer_matrix == 1");
    }
}

static void _sequenceScalableExtension(sceMpegSys *sys) {
    _sceMpegError(sys, "_sequenceScalableExtension() is not implemented");
}

static void _unknown_extension(sceMpegSys *sys) {
    _sceMpegError(sys, "Unknown Extension");
}

static void _pictureCodingExtension(sceMpegSys *sys) {
    int vAxis;
    int fieldSequence;
    int subCarrier;
    int burstAmplitude;
    int subCarrierPhase;

    sys->m_fCode[0][0] = _sceMpegNextBit(sys, 4);
    sys->m_fCode[0][1] = _sceMpegNextBit(sys, 4);
    sys->m_fCode[1][0] = _sceMpegNextBit(sys, 4);
    sys->m_fCode[1][1] = _sceMpegNextBit(sys, 4);
    *IPU_CTRL = (*IPU_CTRL & ~0x30000) | _sceMpegNextBit(sys, 2) << 16; // intra_dc_precision
    sys->m_pictureStructure = _sceMpegNextBit(sys, 2);
    if (sys->m_firstStructure == 0) {
        sys->m_firstStructure = sys->m_pictureStructure;
    }
    sys->m_topFieldFirst = _sceMpegNextBit(sys, 1);
    sys->m_framePredFrameDct = _sceMpegNextBit(sys, 1);
    sys->m_concealmentVectors = _sceMpegNextBit(sys, 1);
    *IPU_CTRL = (*IPU_CTRL & ~0x400000) | _sceMpegNextBit(sys, 1) << 22; // q_scale_type
    *IPU_CTRL = (*IPU_CTRL & ~0x200000) | _sceMpegNextBit(sys, 1) << 21; // intra_vlc_format
    *IPU_CTRL = (*IPU_CTRL & ~0x100000) | _sceMpegNextBit(sys, 1) << 20; // alternate_scan
    sys->m_repeatFirstField = _sceMpegNextBit(sys, 1);
    _sceMpegNextBit(sys, 1);    // chroma_420_type
    sys->m_progressiveFrame = _sceMpegNextBit(sys, 1);
    if (_sceMpegNextBit(sys, 1)) {
        vAxis = _sceMpegNextBit(sys, 1);
        fieldSequence = _sceMpegNextBit(sys, 3);
        subCarrier = _sceMpegNextBit(sys, 1);
        burstAmplitude = _sceMpegNextBit(sys, 7);
        subCarrierPhase = (unsigned char)_sceMpegNextBit(sys, 8);
    }
}

static void _pictureSpatialScalableExtension(sceMpegSys *sys) {
    _sceMpegError(sys, "_pictureSpatialScalableExtension is not supported");
}

static void _pictureTemporalScalableExtension(sceMpegSys *sys) {
    _sceMpegError(sys, "_pictureTemporalScalableExtension is not supported");
}

static void _extensionAndUserData(sceMpegSys *sys) {
    void (*extensions[])(sceMpegSys *) = {
        _unknown_extension,
        _sequenceExtension,
        _sequenceDisplayExtension,
        _quantMatrixExtension,
        _copyrightExtension,
        _sequenceScalableExtension,
        _unknown_extension,
        _pictureDisplayExtension,
        _pictureCodingExtension,
        _pictureSpatialScalableExtension,
        _pictureTemporalScalableExtension,
    };
    unsigned int code;
    unsigned int id;

    NEXT_START_CODE(sys)
    while ((code = _sceMpegPeepBit(sys, 32)) == EXTENSION_START_CODE || code == USER_DATA_START_CODE) {
        if (code == EXTENSION_START_CODE) {
            flushBuf32(sys);
            id = _sceMpegNextBit(sys, 4);
            id = id > 10 ? 0 : id;
            extensions[id](sys);
            NEXT_START_CODE(sys)
        } else {
            flushBuf32(sys);
            NEXT_START_CODE(sys)
        }
    }
}

static void _waitIpuIdle(sceMpegSys *sys) {
    if ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        _sceMpegWaitIpuIdle(sys);
    }
}

static void flushBuf(sceMpegSys *sys, int bits) {
    _sceMpegFlushBuf(sys, bits);
}

// Reads headers until a picture's: its type, 0 at the end of the sequence, -1 if it was aborted.
int _sceMpegNextHeader(sceMpegSys *sys) {
    sceMpegCbDataTimeStamp data;

    while (1) {
        if (sys->m_aborted) {
            return -1;
        }
        NEXT_START_CODE(sys)
        switch (_sceMpegNextBit(sys, 32)) {
        case SEQUENCE_HEADER_CODE:
            _sequenceHeader(sys);
            break;
        case GROUP_START_CODE:
            _groupOfPicturesHeader(sys);
            break;
        case PICTURE_START_CODE:
            _pictureHeader(sys);
            data.type = sceMpegCbTimeStamp;
            data.pts = -1;
            data.dts = -1;
            _sceMpegDispatchMpegCallback(sys->m_mpeg, (sceMpegCbData *)&data);
            sys->m_pts = data.pts;
            sys->m_dts = data.dts;
            return sys->m_pictureType;
        case SEQUENCE_END_CODE:
            return 0;
        }
    }
}

static void flushBuf32(sceMpegSys *sys) {
    flushBuf(sys, 32);
}

static void flushByteBoundary(sceMpegSys *sys) {
    int bits;

    _waitIpuIdle(sys);
    bits = -(*IPU_BP & 7) & 7;
    if (bits) {
        flushBuf(sys, bits);
    }
}

static void _sequenceDisplayExtension(sceMpegSys *sys) {
    _sceMpegNextBit(sys, 3);        // video_format
    if (_sceMpegNextBit(sys, 1)) {
        _sceMpegNextBit(sys, 8);    // colour_primaries
        _sceMpegNextBit(sys, 8);    // transfer_characteristics
        sys->m_matrixCoefficients = _sceMpegNextBit(sys, 8);
    }
    sys->m_displayWidth = _sceMpegNextBit(sys, 14);
    _sceMpegNextBit(sys, 1);
    sys->m_displayHeight = _sceMpegNextBit(sys, 14);
}

static void _copyrightExtension(sceMpegSys *sys) {
    int flag;
    int identifier;
    int original;
    int number1;
    int number2;
    int number3;

    flag = _sceMpegNextBit(sys, 1);
    identifier = _sceMpegNextBit(sys, 8);
    original = _sceMpegNextBit(sys, 1);
    _sceMpegNextBit(sys, 7);
    _sceMpegNextBit(sys, 1);
    number1 = _sceMpegNextBit(sys, 20);
    _sceMpegNextBit(sys, 1);
    number2 = _sceMpegNextBit(sys, 22);
    _sceMpegNextBit(sys, 1);
    number3 = (unsigned char)_sceMpegNextBit(sys, 22);
}

static void _pictureDisplayExtension(sceMpegSys *sys) {
    int count;
    int i;

    if (sys->m_progressiveSequence) {
        if (sys->m_repeatFirstField) {
            count = sys->m_topFieldFirst ? 3 : 2;
        } else {
            count = 1;
        }
    } else if (sys->m_pictureStructure != FRAME_PICTURE) {
        count = 1;
    } else {
        count = sys->m_repeatFirstField ? 3 : 2;
    }
    for (i = 0; i < count; i++) {
        sys->m_frameCenterX[i] = _sceMpegNextBit(sys, 16);
        _sceMpegNextBit(sys, 1);
        sys->m_frameCenterY[i] = _sceMpegNextBit(sys, 16);
        _sceMpegNextBit(sys, 1);
    }
}
