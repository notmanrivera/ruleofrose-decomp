// The decoder's calls: its work area, its settings, and a picture at a time.
// C, reconstructed from the game's machine code.
#include "include_asm.h"
#include "mpeglocal.h"

// C .data/.bss: all of it is explained; only some functions are still asm.

char g_mpegVersion[16] = "PsIIlibmpeg 3000";

static int _decPicture(sceMpegSys *sys);
static int _decodeOrSkip(sceMpeg *mp, int count, int limit);
static int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit);
static int _decodeOrSkipField(sceMpeg *mp, int count, int limit);

// Where the decoder's buffers are, by the caller's choice.
// NON_MATCHING: 2 words, the order of two constants.
#ifdef NON_MATCHING
static void _clearOnce(sceMpegSys *sys) {
    *IPU_CTRL = (*IPU_CTRL & ~0x800000) | 0x800000;
    if (sys->m_buffType == 0) {
        sys->m_vectors = (void *)0x70003600;
        sys->m_mbBuffers[0].m_picture = (void *)0x70000000;
        sys->m_mbBuffers[0].m_reference = (void *)0x70001800;
        sys->m_mbBuffers[1].m_picture = (void *)0x70001B00;
        sys->m_mbBuffers[1].m_reference = (void *)0x70003300;
        sys->m_mbSide = 0;
    } else if (sys->m_buffType == 1) {
        sys->m_vectors = sys->m_unkE80;
        sys->m_mbBuffers[0].m_picture = 0;
        sys->m_mbBuffers[0].m_reference = (void *)ACCELERATED(sys->m_blocks0);
        sys->m_mbBuffers[1].m_picture = 0;
        sys->m_mbBuffers[1].m_reference = (void *)ACCELERATED(sys->m_blocks1);
        sys->m_mbSide = 0;
    } else {
        _sceMpegError(sys, "Unknown buff type.");
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpeg", _clearOnce);
#endif

static __inline__ int _checkAlignment(sceMpegSys *sys) {
    int rest;

    rest = (unsigned int)sys->m_bsTags & 0x3F;
    if (rest) {
        _sceMpegError1(sys, "internal alignment error. _bstag:%d", rest);
        return 0;
    }
    rest = (unsigned int)sys->m_blocks0 & 0x3F;
    if (rest) {
        _sceMpegError1(sys, "internal alignment error. _idct:%d", rest);
        return 0;
    }
    return 1;
}

int sceMpegCreate(sceMpeg *mp, unsigned char *work, int size) {
    sceMpegSys *sys;
    int rest;

    memset(work, 0, size);
    sys = (sceMpegSys *)(((unsigned int)work + 3) / 4 * 4);
    rest = size - ((unsigned int)sys - (unsigned int)work);
    if (rest < (int)sizeof(sceMpegSys)) {
        _sceMpegError(sys, "The size of work area is too small");
        return 0;
    }
    mp->sys = sys;
    _alalcInit(&sys->m_alalc, (unsigned int)(sys + 1), rest - sizeof(sceMpegSys));
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2nd = -1;
    mp->dts2nd = -1;
    mp->flags2nd = 0;
    sys->m_center[0] = 0;
    sys->m_center[1] = 0;
    sys->m_center[2] = 0;
    sys->m_center[3] = 0;
    sys->m_center[4] = 0;
    sys->m_center[5] = 0;
    sys->m_dispWidth = 0;
    sys->m_dispHeight = 0;
    sys->m_firstStructure = 0;
    sys->m_image = 0;
    sys->m_imageWidth = 0;
    sys->m_imageHeight = 0;
    sys->m_imageBlocks = 0;
    sys->m_brokenLink = 0;
    sys->m_ptm = -1;
    sys->m_ptmState = 0;
    sys->m_handlers[0].m_function = 0;
    sys->m_handlers[1].m_function = 0;
    sys->m_handlers[2].m_function = _sceMpegDefStopDMA;
    sys->m_handlers[3].m_function = _sceMpegDefRestartDMA;
    sys->m_handlers[4].m_function = 0;
    sys->m_handlers[5].m_function = 0;
    sys->m_handlers[6].m_function = 0;
    sys->m_refTags = _alalcAlloc(sys, &sys->m_alalc, 0x800, 8);
    sys->m_unk64 = 0;
    sys->m_buffers[0] = 0;
    sys->m_buffers[1] = 0;
    sys->m_buffers[2] = 0;
    sys->m_hasPtsGap = 0;
    sys->m_ptsGap = 0;
    sys->m_lastPts = -1;
    sys->m_lastFields = 0;
    sys->m_halfGaps = 0;
    sys->m_firstShown = 0;
    sys->m_toRgb = 1;
    sys->m_decodeI = -1;
    sys->m_decodeP = -1;
    sys->m_decodeB = -1;
    sys->m_mpeg = mp;
    _clearOnce(sys);
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);
    sys->m_frames[0] = &sys->m_images[0];
    sys->m_frames[1] = &sys->m_images[1];
    sys->m_frames[3] = &sys->m_images[2];
    sys->m_topFields[0] = &sys->m_images[3];
    sys->m_topFields[1] = &sys->m_images[4];
    sys->m_topFields[3] = &sys->m_images[5];
    sys->m_bottomFields[0] = &sys->m_images[6];
    sys->m_bottomFields[1] = &sys->m_images[7];
    sys->m_bottomFields[3] = &sys->m_images[8];
    _alalcMark(&sys->m_alalc);
    sys->m_orderBase = 0;
    sys->m_orderLast = -1;
    sys->m_gopStart = 0;
    if (!_checkAlignment(sys)) {
        return 0;
    }
    return 1;
}

// Hand-written `sync` between the tags.
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpeg", _sendDataToIPU);

static void _clearEach(sceMpegSys *sys) {
    int on;

    sys->m_ipuDone = 1;
    sys->m_sliceStart = 0;
    on = DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = 0;
    *D4_CHCR = 0;
    *D9_CHCR = 0;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    if (on) {
        EIntr();
    }
    *D3_QWC = 0;
    *D4_QWC = 0;
    *D9_QWC = 0;
    *IPU_CTRL = 0x40000000;
    sceIpuSync(0, 0);
}

static int _getpic(sceMpeg *mp) {
    sceMpegSys *sys = mp->sys;
    int decoded = 0;
    int type = 1;

    sys->m_ended = 0;
    if ((unsigned int)sys->m_image & 0x3F) {
        _sceMpegError1(sys, "image buffer needs to be aligned to 64byte boundary(0x%08x)", (int)sys->m_image);
        return -1;
    }
    if (sys->m_aborted) {
        scePrintf("Need to re-setup libipu since sceMpegGetPicture was aborted\n");
        return -1;
    }
    sys->m_pictureReady = 0;
    do {
        if (decoded != -1) {
            do {
                type = _sceMpegNextHeader(sys);
                if (type < 0) {
                    return -1;
                }
            } while (type && sys->m_pictureStructure != sys->m_firstStructure && sys->m_isMpeg2);
        }
        switch (type) {
        case 0:
            _sceMpegFlush(mp);
            sys->m_ended = 1;
            break;
        case I_TYPE:
            sys->m_countB = 0;
            sys->m_countP = 0;
            sys->m_countI = 0;
            decoded = _decodeOrSkip(mp, sys->m_countI, sys->m_decodeI);
            sys->m_countI++;
            break;
        case P_TYPE:
            decoded = _decodeOrSkip(mp, sys->m_countP, sys->m_decodeP);
            sys->m_countP++;
            break;
        case B_TYPE:
        case 4:
            decoded = _decodeOrSkip(mp, sys->m_countB, sys->m_decodeB);
            sys->m_countB++;
            break;
        }
        if (sys->m_aborted) {
            scePrintf("sceMpegGetPicture is aborted\n");
            return -1;
        }
        if (sys->m_pictureReady) {
            return 1;
        }
    } while (!sys->m_ended);
    return 1;
}

// Which images a picture is decoded from and to; whether those it needs are there.
// NON_MATCHING: 2 words, the order of two zeros.
#ifdef NON_MATCHING
static int _updateRefImage(sceMpegSys *sys, int second) {
    int needed = sys->m_pictureStructure == FRAME_PICTURE ? 2 : 4;
    int ready = 0;
    RefImage *image = 0;
    RefImage *other;

    if (sys->m_pictureType == B_TYPE) {
        sys->m_frames[2] = sys->m_frames[3];
        sys->m_topFields[2] = sys->m_topFields[3];
        sys->m_bottomFields[2] = sys->m_bottomFields[3];
        if (sys->m_countI + sys->m_countP >= needed) {
            sys->m_brokenLink = 0;
            sys->m_gopBrokenLink = 0;
            sys->m_closedGop = 0;
        }
        if ((sys->m_brokenLink || sys->m_gopBrokenLink) && !sys->m_closedGop) {
            sys->m_frames[0]->m_decoded = 0;
            sys->m_topFields[0]->m_decoded = 0;
            sys->m_bottomFields[0]->m_decoded = 0;
        }
        sys->m_brokenLink = 0;
        sys->m_gopBrokenLink = 0;
        if (sys->m_pictureStructure == FRAME_PICTURE) {
            if ((sys->m_frames[0]->m_decoded == 1 || sys->m_closedGop) && sys->m_frames[1]->m_decoded == 1) {
                ready = 1;
            }
        } else {
            if (((sys->m_topFields[0]->m_decoded == 1 && sys->m_bottomFields[0]->m_decoded == 1) || sys->m_closedGop)
                && sys->m_topFields[1]->m_decoded == 1 && sys->m_bottomFields[1]->m_decoded == 1) {
                ready = 1;
            }
        }
    } else {
        if (!second) {
            RefImage *last;

            last = sys->m_frames[0];
            sys->m_frames[0] = sys->m_frames[1];
            sys->m_frames[1] = last;
            last = sys->m_topFields[0];
            sys->m_topFields[0] = sys->m_topFields[1];
            sys->m_topFields[1] = last;
            last = sys->m_bottomFields[0];
            sys->m_bottomFields[0] = sys->m_bottomFields[1];
            sys->m_bottomFields[1] = last;
        }
        sys->m_frames[2] = sys->m_frames[1];
        sys->m_topFields[2] = sys->m_topFields[1];
        sys->m_bottomFields[2] = sys->m_bottomFields[1];
        if (sys->m_pictureStructure == FRAME_PICTURE) {
            if (sys->m_pictureType != P_TYPE || sys->m_frames[0]->m_decoded == 1) {
                ready = 1;
            }
        } else {
            other = sys->m_pictureStructure == TOP_FIELD ? sys->m_bottomFields[1] : sys->m_topFields[1];
            if (sys->m_pictureType != P_TYPE || (second && other->m_decoded == 1)
                || (sys->m_topFields[0]->m_decoded == 1 && sys->m_bottomFields[0]->m_decoded == 1)) {
                ready = 1;
            }
        }
    }
    switch (sys->m_pictureStructure) {
    case TOP_FIELD:
        image = sys->m_topFields[2];
        break;
    case BOTTOM_FIELD:
        image = sys->m_bottomFields[2];
        break;
    case FRAME_PICTURE:
        image = sys->m_frames[2];
        break;
    }
    image->m_decoded = 0;
    image->m_pts = sys->m_pts;
    image->m_type = sys->m_pictureType;
    image->m_dts = sys->m_dts;
    image->m_structure = sys->m_pictureStructure;
    image->m_progressiveSequence = sys->m_progressiveSequence;
    image->m_progressiveFrame = sys->m_progressiveFrame;
    image->m_topFieldFirst = sys->m_topFieldFirst;
    image->m_repeatFirstField = sys->m_repeatFirstField;
    image->m_centerX[0] = sys->m_frameCenterX[0];
    image->m_centerX[1] = sys->m_frameCenterX[1];
    image->m_centerX[2] = sys->m_frameCenterX[2];
    image->m_centerY[0] = sys->m_frameCenterY[0];
    image->m_centerY[1] = sys->m_frameCenterY[1];
    image->m_centerY[2] = sys->m_frameCenterY[2];
    image->m_dispWidth = sys->m_displayWidth;
    image->m_dispHeight = sys->m_displayHeight;
    return ready;
}
#else
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpeg", _updateRefImage);
#endif

// These two call back with the caller's $gp, which no C sets.
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpeg", _decodeOrSkipFrame);

INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpeg", _decodeOrSkipField);

int sceMpegInit(void) {
    int on = DIntr();

    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = *D3_CHCR & ~0x100;
    *D4_CHCR = *D4_CHCR & ~0x100;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    if (on) {
        EIntr();
    }
    *D3_QWC = 0;
    *D4_QWC = 0;
    sceIpuInit();
    return 1;
}

int sceMpegDelete(sceMpeg *mp) {
    return 1;
}

int sceMpegAddBs(sceMpeg *mp, void *stream, int size) {
    _sendDataToIPU(mp->sys, stream, (size + 0x13) / 16 * 16);
    return 1;
}

int sceMpegGetPicture(sceMpeg *mp, void *image, int blocks) {
    sceMpegSys *sys = mp->sys;

    sys->m_toRgb = 1;
    sys->m_image = (unsigned char *)UNCACHED(image);
    sys->m_imageBlocks = blocks;
    sys->m_imageHeight = 0;
    sys->m_imageWidth = 0;
    return _getpic(mp);
}

int sceMpegGetPictureRAW8(sceMpeg *mp, void *image, int blocks) {
    sceMpegSys *sys = mp->sys;

    sys->m_toRgb = 0;
    sys->m_image = (unsigned char *)UNCACHED(image);
    sys->m_imageBlocks = blocks;
    sys->m_imageHeight = 0;
    sys->m_imageWidth = 0;
    return _getpic(mp);
}

void sceMpegGetPictureAbort(sceMpeg *mp) {
    mp->sys->m_aborted = 1;
}

int sceMpegReset(sceMpeg *mp) {
    sceMpegSys *sys = mp->sys;

    sys->m_aborted = 0;
    sys->m_ended = 0;
    sys->m_shown = 0;
    sys->m_state = 0;
    mp->frameCount = 0;
    sys->m_firstShown = 0;
    sys->m_lastPts = -1;
    _clearEach(sys);
    sys->m_frameNumber = 0;
    sys->m_isMpeg2 = 0;
    *IPU_CTRL = (*IPU_CTRL & ~0x800000) | 0x800000;
    return 1;
}

int sceMpegIsEnd(sceMpeg *mp) {
    return mp->sys->m_ended;
}

int sceMpegIsRefBuffEmpty(sceMpeg *mp) {
    return mp->sys->m_shown == 0;
}

void sceMpegSetDecodeMode(sceMpeg *mp, int i, int p, int b) {
    sceMpegSys *sys = mp->sys;

    sys->m_decodeI = i;
    sys->m_decodeP = p;
    sys->m_decodeB = b;
}

void sceMpegGetDecodeMode(sceMpeg *mp, int *i, int *p, int *b) {
    sceMpegSys *sys = mp->sys;

    *i = sys->m_decodeI;
    *p = sys->m_decodeP;
    *b = sys->m_decodeB;
}

// Keeps the caller's $gp.
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpeg", sceMpegAddCallback);

int sceMpegSetBuffType(sceMpeg *mp, int type) {
    sceMpegSys *sys = mp->sys;

    if (type != 0 && type != 1) {
        return -1;
    }
    sys->m_buffType = type;
    _clearOnce(sys);
    return 1;
}

int sceMpegGetBuffType(sceMpeg *mp) {
    return mp->sys->m_buffType;
}

// These two call back with the caller's $gp.
INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpeg", _sceMpegDispatchMpegCallback);

INCLUDE_ASM("asm/nonmatchings/sdk/libmpeg/mpeg", _sceMpegDispatchMpegCbNodata);

static int _decodeOrSkip(sceMpeg *mp, int count, int limit) {
    if (mp->sys->m_pictureStructure != FRAME_PICTURE) {
        return _decodeOrSkipField(mp, count, limit);
    }
    return _decodeOrSkipFrame(mp, count, limit);
}

int sceMpegClearRefBuff(sceMpeg *mp) {
    sceMpegSys *sys = mp->sys;

    if (sys->m_frames[0]) {
        sys->m_frames[0]->m_decoded = 0;
    }
    if (sys->m_topFields[0]) {
        sys->m_topFields[0]->m_decoded = 0;
    }
    if (sys->m_bottomFields[0]) {
        sys->m_bottomFields[0]->m_decoded = 0;
    }
    if (sys->m_frames[1]) {
        sys->m_frames[1]->m_decoded = 0;
    }
    if (sys->m_topFields[1]) {
        sys->m_topFields[1]->m_decoded = 0;
    }
    if (sys->m_bottomFields[1]) {
        sys->m_bottomFields[1]->m_decoded = 0;
    }
    return 1;
}

int sceMpegGetPictureRAW8xy(sceMpeg *mp, void *image, int width, int height) {
    sceMpegSys *sys = mp->sys;

    sys->m_toRgb = 0;
    sys->m_image = (unsigned char *)UNCACHED(image);
    sys->m_imageBlocks = width * height;
    sys->m_imageWidth = width * 16;
    sys->m_imageHeight = height * 16;
    return _getpic(mp);
}

int sceMpegSetDefaultPtsGap(sceMpeg *mp, long gap) {
    sceMpegSys *sys = mp->sys;

    sys->m_hasPtsGap = 1;
    sys->m_ptsGap = gap;
    return 1;
}

int sceMpegResetDefaultPtsGap(sceMpeg *mp) {
    sceMpegSys *sys = mp->sys;

    sys->m_hasPtsGap = 0;
    sys->m_ptsGap = 0;
    return 1;
}

int sceMpegSetImageBuff(sceMpeg *mp, void *image) {
    mp->sys->m_image = (unsigned char *)image;
    return 1;
}

int sceMpegDispWidth(sceMpeg *mp) {
    return mp->sys->m_dispWidth;
}

int sceMpegDispHeight(sceMpeg *mp) {
    return mp->sys->m_dispHeight;
}

int *sceMpegDispCenterOffX(sceMpeg *mp) {
    return mp->sys->m_center;
}

// The same address as the X offsets: so in the original.
int *sceMpegDispCenterOffY(sceMpeg *mp) {
    return mp->sys->m_center;
}

int _sceMpegSetBrokenLink(sceMpeg *mp, int broken) {
    sceMpegSys *sys = mp->sys;
    int last = sys->m_brokenLink;

    sys->m_brokenLink = broken;
    return last;
}

int _sceMpegSetPtm(sceMpeg *mp, long ptm) {
    sceMpegSys *sys = mp->sys;

    sys->m_ptm = ptm;
    sys->m_ptmState = 1;
    return 1;
}

static int _decPicture(sceMpegSys *sys) {
    RefImage *image;
    int decoded;

    if (sys->m_pictureStructure == FRAME_PICTURE && sys->m_secondField) {
        _sceMpegError(sys, "odd number of field pictures");
        sys->m_secondField = 0;
    }
    switch (sys->m_pictureStructure) {
    case FRAME_PICTURE:
        image = sys->m_frames[2];
        break;
    case TOP_FIELD:
        image = sys->m_topFields[2];
        break;
    case BOTTOM_FIELD:
        image = sys->m_bottomFields[2];
        break;
    default:
        image = sys->m_frames[2];
        _sceMpegError(sys, "unknown picture sutructure");
        break;
    }
    decoded = _sceMpegPictureData0(sys);
    if (decoded) {
        image->m_decoded = 1;
    }
    return decoded;
}
