// The decoded picture goes out: its times, its size, and the copy to the caller's buffer.
// C, reconstructed from the game's machine code.
#include "mpeglocal.h"

// How many fields a picture lasts, by its flags: top field first, repeat first field,
// progressive sequence (ISO 13818-2, 6.3.10).
static unsigned int s_fields[16] = {2, 0, 2, 0, 2, 3, 2, 3, 0, 0, 0, 0, 2, 4, 0, 6};

#define SPR_WAIT(chcr) \
    while (*(chcr) & 0x100) { \
    }

// Copies the picture as it is, a row of macroblocks at a time, through the scratchpad.
static void _cpr8(sceMpegSys *sys, RefImage *image) {
    int parts;
    unsigned int from = PHYSICAL(image->m_data);
    unsigned int to = PHYSICAL(sys->m_image);
    unsigned int nextFrom;
    unsigned int nextTo;
    unsigned int out;
    int fromStep;
    int toStep;
    int qwc;
    int i;
    int j;
    int on;

    if (sys->m_pictureStructure == FRAME_PICTURE || sys->m_imageHeight == 0) {
        fromStep = image->m_mbHeight * 0x180;
        qwc = fromStep >> 4;
        toStep = sys->m_imageHeight ? (sys->m_imageHeight >> 4) * 0x180 : fromStep;
        parts = 1;
    } else {
        fromStep = (image->m_mbHeight >> 1) * 0x180;
        toStep = (sys->m_imageHeight >> 4) * 0xC0;
        parts = 2;
        qwc = fromStep >> 4;
    }
    for (i = 0; i < parts; i++) {
        out = to;
        for (j = 0; j < image->m_mbWidth; j++) {
            on = DIntr();
            *D9_SADR = 0;
            *D9_MADR = from;
            *D9_QWC = qwc;
            *D9_CHCR = 0x101;
            if (on) {
                EIntr();
            }
            nextFrom = from + fromStep;
            nextTo = out + toStep;
            SPR_WAIT(D9_CHCR)
            on = DIntr();
            *D8_SADR = 0;
            *D8_MADR = out;
            *D8_QWC = qwc;
            *D8_CHCR = 0x100;
            if (on) {
                EIntr();
            }
            SPR_WAIT(D8_CHCR)
            while (*D8_QWC) {
            }
            out = nextTo;
            from = nextFrom;
        }
        to += sys->m_imageBlocks * 0xC0;
    }
}

// How much later a picture is than one that lasts so many fields.
static __inline__ int _fieldsTime(long gap, int fields, int halfGaps) {
    long oddFields = fields & 1;
    long oddHalf = halfGaps & 1;
    long oddGap = gap & 1;
    int half = oddFields & oddHalf & oddGap;

    return (int)(gap * fields >> 1) + half;
}

// A picture without its own time is some fields later than the last one.
static __inline__ void _setPts(sceMpegSys *sys, RefImage *image, long *to) {
    if (sys->m_hasPtsGap) {
        if (image->m_pts < 0 && sys->m_lastPts >= 0) {
            int fields = sys->m_lastFields;

            *to = sys->m_lastPts + _fieldsTime(sys->m_ptsGap, fields, sys->m_halfGaps);
            if (fields & 1 & sys->m_ptsGap) {
                sys->m_halfGaps++;
            }
            return;
        }
    }
    *to = image->m_pts;
}

// The time that _sceMpegSetPtm gave.
#define SET_PTM(sys, to) \
    if (sys->m_ptmState == 2 && sys->m_ptm >= 0) { \
        *to = sys->m_ptm; \
        sys->m_ptmState = 0; \
        sys->m_ptm = -1; \
    }

#define FLAGS(image) \
    ((long)image->m_progressiveSequence << 8 \
     | (long)image->m_progressiveFrame << 7 \
     | (long)image->m_topFieldFirst << 6 \
     | (long)image->m_repeatFirstField << 5 \
     | (long)image->m_structure << 3 \
     | (long)image->m_type)

static __inline__ int _fits(sceMpegSys *sys, RefImage *image) {
    int fits;
    char message[0x100];

    if (sys->m_imageHeight) {
        fits = sys->m_imageWidth >= image->m_width && sys->m_imageHeight >= image->m_height;
    } else {
        fits = sys->m_imageBlocks >= image->m_mbWidth * image->m_mbHeight;
    }
    if (!fits) {
        sceSnprintf(message, sizeof(message), "Too small buffer size for %dx%d picture\n", image->m_width,
                    image->m_height);
        _sceMpegError(sys, message);
    }
    return fits;
}

static void _dispRefImage(sceMpegSys *sys, RefImage *image, int number) {
    long *pts = &sys->m_mpeg->pts;
    long *dts = &sys->m_mpeg->dts;
    unsigned long *flags = &sys->m_mpeg->flags;

    _setPts(sys, image, pts);
    SET_PTM(sys, pts)
    *dts = image->m_dts;
    *flags = FLAGS(image);
    sys->m_lastPts = sys->m_mpeg->pts;
    sys->m_lastFields = s_fields[(int)(sys->m_mpeg->flags >> 5) & 0xF];
    sys->m_dispWidth = image->m_dispWidth;
    sys->m_dispHeight = image->m_dispHeight;
    sys->m_center[0] = image->m_centerX[0];
    sys->m_center[1] = image->m_centerX[1];
    sys->m_center[2] = image->m_centerX[2];
    sys->m_center[3] = image->m_centerY[0];
    sys->m_center[4] = image->m_centerY[1];
    sys->m_center[5] = image->m_centerY[2];
    if (_fits(sys, image) && image->m_decoded == 1) {
        if (sys->m_toRgb) {
            _sceMpegCscStoreRefImage(sys, image);
        } else {
            _cpr8(sys, image);
        }
        if (sys->m_state != 2) {
            sys->m_state = 2;
            sys->m_firstShown = sys->m_frameNumber;
        }
        sys->m_pictureReady = 1;
    }
}

static void _dispRefImageField(sceMpegSys *sys, RefImage *top, RefImage *bottom, int number) {
    int isBottomFirst;
    RefImage *first;
    RefImage *second;
    long *pts;
    long *dts;
    unsigned long *flags;
    long *pts2nd;
    long *dts2nd;
    unsigned long *flags2nd;

    isBottomFirst = 0;
    if (sys->m_pictureStructure == BOTTOM_FIELD) {
        first = top;
        second = bottom;
        isBottomFirst = 0x40;
    } else {
        first = bottom;
        second = top;
    }
    pts = &sys->m_mpeg->pts;
    dts = &sys->m_mpeg->dts;
    flags = &sys->m_mpeg->flags;
    _setPts(sys, first, pts);
    SET_PTM(sys, pts)
    pts2nd = &sys->m_mpeg->pts2nd;
    dts2nd = &sys->m_mpeg->dts2nd;
    flags2nd = &sys->m_mpeg->flags2nd;
    *dts = first->m_dts;
    *flags = FLAGS(first);
    sys->m_lastPts = sys->m_mpeg->pts;
    sys->m_lastFields = 1;
    _setPts(sys, second, pts2nd);
    SET_PTM(sys, pts2nd)
    *dts2nd = second->m_dts;
    *flags2nd = FLAGS(second);
    sys->m_lastPts = sys->m_mpeg->pts2nd;
    sys->m_lastFields = 1;
    sys->m_mpeg->flags |= isBottomFirst;
    sys->m_mpeg->flags2nd |= isBottomFirst;
    sys->m_dispWidth = first->m_dispWidth;
    sys->m_dispHeight = first->m_dispHeight;
    sys->m_center[0] = first->m_centerX[0];
    sys->m_center[1] = second->m_centerX[1];
    sys->m_center[3] = first->m_centerY[0];
    sys->m_center[4] = second->m_centerY[1];
    if (_fits(sys, top) && top->m_decoded == 1 && bottom->m_decoded == 1) {
        top->m_mbHeight *= 2;
        if (sys->m_toRgb) {
            _sceMpegCscStoreRefImage(sys, top);
        } else {
            _cpr8(sys, top);
        }
        top->m_mbHeight >>= 1;
        if (sys->m_state != 2) {
            sys->m_state = 2;
            sys->m_firstShown = sys->m_frameNumber;
        }
        sys->m_pictureReady = 1;
    }
}

// Shows the picture that is still kept, at the end of the stream.
int _sceMpegFlush(sceMpeg *mp) {
    sceMpegSys *sys = mp->sys;
    int shown = 0;

    if (sys->m_shown && sys->m_state) {
        int number = sys->m_frameNumber;

        if (sys->m_secondField) {
            _sceMpegError(sys, "the second field is missing");
        } else {
            if (sys->m_pictureStructure == FRAME_PICTURE) {
                _dispRefImage(sys, sys->m_frames[1], number - 1);
            } else {
                _dispRefImageField(sys, sys->m_topFields[1], sys->m_bottomFields[1], number - 1);
            }
        }
        shown = 1;
        sys->m_secondField = 0;
        mp->frameCount = sys->m_frameNumber - sys->m_firstShown;
        sys->m_shown = 0;
    }
    return shown;
}

void _sceMpegOutputFrame(sceMpegSys *sys, int number, int show) {
    if (show) {
        if (sys->m_pictureStructure == FRAME_PICTURE) {
            _dispRefImage(sys, sys->m_pictureType == B_TYPE ? sys->m_frames[3] : sys->m_frames[0], number - 1);
        } else {
            RefImage *top;
            RefImage *bottom;

            if (sys->m_pictureType == B_TYPE) {
                top = sys->m_topFields[3];
                bottom = sys->m_bottomFields[3];
            } else {
                top = sys->m_topFields[0];
                bottom = sys->m_bottomFields[0];
            }
            _dispRefImageField(sys, top, bottom, number - 1);
        }
    }
    if (sys->m_ptmState == 1) {
        sys->m_ptmState = 2;
    }
}
