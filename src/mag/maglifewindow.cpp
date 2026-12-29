#include "ror.h"
#include "include_asm.h"
#include "mag/maglifewindow.h"
#include "mw/i3dpacket.h"
#include "unk/001BE2CC.h"
#include "mw/i3dbuild.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#define ROR_TALL tall
#else
#define ROR_TALL half
#endif

#undef ASSERT_FILE
#define ASSERT_FILE D_002ED328
#define FNTMAN D_002ED340

extern const char D_002ED328[];     // "mag/maglifewindow.cpp"
extern const char D_002ED340[];     // "m_fntman"


extern "C" void keyHoleSet(MagLifeFadeKeyHole *self, int theMode, int theCount)
{
    self->m_no = theMode;
    self->m_frame = 0;
    self->m_data = theCount;
    self->m_count = theCount;
    self->m_param = 0;
    self->m_time = 0;
    self->m_ratio0 = 1.0f;
    self->m_ratio2 = 1.0f;
    self->m_ratio1 = 1.0f;
}


extern "C" void keyHoleSetReq(MagLifeFadeKeyHole *self, MagFadeReq *theReq)
{
    self->m_no = theReq->m_mode;
    self->m_frame = 0;
    self->m_data = theReq->m_count;
    self->m_param = 0;
    self->m_time = 0;
    self->m_count = theReq->m_count;
}


extern "C" void live__18MagLifeFadeKeyHole(MagLifeFadeKeyHole *self)
{
    int mode = self->m_no;
    int done = 0;

    self->m_frame++;
    switch (mode) {
    case 2:
    case 3:
    case 6:
    case 7:
        if (++self->m_time > self->m_count) {
            done = 1;
        }
        break;
    case 4:
    case 5:
        if (++self->m_time >= self->m_count) {
            self->m_ratio0 = self->m_ratio2;
            self->m_count = 0;
            self->m_time = 0;
        } else {
            self->m_ratio0 = self->m_ratio1 + ((self->m_ratio2 - self->m_ratio1) * (float)self->m_time) / (float)self->m_count;
        }
        break;
    }

    if (done) {
        int nextMode;
        self->m_time = 0;
        switch (mode) {
        case 2:
            self->m_no = 3;
            self->m_frame = -1;
            return;
        case 3:
            nextMode = 4;
            break;
        case 6:
            nextMode = 7;
            break;
        case 7:
            nextMode = 8;
            break;
        default:
            return;
        }
        register int restart PS2_REG("$3") = -1;
        self->m_no = nextMode;
        self->m_frame = restart;
    }
}

extern "C" void render__18MagLifeFadeKeyHoleP20tag_I3dRenderStage_s(MagLifeFadeKeyHole *self, tag_I3dRenderStage_s *theStage)
{
    int blue = 0x80;
    int green = 0x80;
    int red = 0x80;
    int alpha = 0;

    switch (self->m_no) {
    case 2:
        if (self->m_count > 0 && self->m_time <= self->m_count) {
            int luma = (self->m_time * 0x80) / self->m_count;
            alpha = 0x80;
            green = red = blue = luma;
        }
        break;
    case 3:
        if (self->m_count > 0 && self->m_time <= self->m_count) {
            alpha = ((self->m_count - self->m_time) * 0x80) / self->m_count;
        }
        break;
    case 6:
        if (self->m_count > 0 && self->m_time <= self->m_count) {
            alpha = (self->m_time * 0x80) / self->m_count;
        }
        break;
    case 7:
        if (self->m_count > 0 && self->m_time <= self->m_count) {
            int luma = ((self->m_count - self->m_time) * 0x80) / self->m_count;
            alpha = 0x80;
            green = red = blue = luma;
        }
        break;
    case 1:
    case 8:
        red = 0;
        green = 0;
        blue = 0;
        alpha = 0x80;
        break;
    }

    Arg223558 renderArg;
    renderArg.unk00 = 1.0f;
    renderArg.unk04 = &self->m_tex;
    renderArg.unk08 = 1;
    renderArg.unk0C = 0;
    renderArg.unk10 = 0;
    renderArg.unk14 = 0;
    I3dRenderNode *tex = i3dRenderStageReserveRenderNode(theStage, &renderArg);
    i3dRenderStageSetRenderNode(theStage, tex);
    unsigned long long *pkt = i3dRenderStageOpenSortedColorPacket(theStage, 0.0f);
    pkt = i3dPackDmaRefGif(pkt, i3dRenderNodeGetPacketSlot(tex, 0));
    int half = (int)(256.0f / self->m_ratio0);
#ifdef ROR_ENHANCE
    const int tall = half;
    half = ror_wide() ? half * 4 / 3 : half;        // the hole stays round
#endif
    int offX = (int)((float)(256 - half) * self->m_panX);
    pkt = i3dPackGsRegWrite(pkt, 0x47, 0x51003ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x3B, (unsigned long long)alpha | ((unsigned long long)0x8000 << 24));
    pkt = i3dPackGsRegWrite(pkt, 0x42, 0x44ULL);
    unsigned long long pos0 = i3dPackXyzWord(0x7000, 0x7200, 0x7FFF0);
    unsigned long long pos1 = i3dPackXyzWord(0x9000, 0x8E00, 0x7FFF0);
    unsigned long long texUv0 = i3dPackUvWord((offX - half + 0x100) << 4, (0x120 - ROR_TALL) << 4);
    unsigned long long texUv1 = i3dPackUvWord((half + offX + 0x100) << 4, (ROR_TALL + 0xE0) << 4);
    unsigned long long rgba = i3dPackRgbaqWord(red, green, blue, 0x80, 1.0f);
    i3dRenderStageCloseColorPacket(theStage, i3dPackSpriteUvRaw(pkt, pos0, pos1, texUv0, texUv1, rgba));
}

extern "C" void keyHoleZoom(MagLifeFadeKeyHole *self, float theMagnify, int theCount)
{
    if (theCount <= 0) {
        self->m_ratio0 = theMagnify;
        self->m_count = 0;
    } else {
        self->m_ratio1 = self->m_ratio0;
        self->m_ratio2 = theMagnify;
        self->m_time = 0;
        self->m_count = theCount;
    }
}


extern "C" void windowGetCharMetrics(MagLifeWindow *self, int ch, int *outOffsetX, int *outWidth, int *outAdvance)
{
#line 43
    ASSERT_S(self->m_fntman, FNTMAN);
    fntGetCharMetrics(self->m_fntman, ch, outOffsetX, outWidth, outAdvance);
}


extern "C" void windowSetProportional(MagLifeWindow *self, int enabled)
{
#line 49
    ASSERT_S(self->m_fntman, FNTMAN);
    self->m_fntman->m_useProp = enabled != 0;
}


extern "C" void windowSetFixedStep(MagLifeWindow *self, int step)
{
#line 55
    ASSERT_S(self->m_fntman, FNTMAN);
    self->m_fntman->m_fixedStep = step;
}


extern "C" void windowSetPropStep(MagLifeWindow *self, int step)
{
#line 61
    ASSERT_S(self->m_fntman, FNTMAN);
    self->m_fntman->m_propStep = step;
}


void MagLifeWindow::initSize(int theW, int theH)
{
    m_buf_w = 0x200;
    m_fade_max = 128.0f;
    m_fade_alpha = 128.0f;
    m_w = theW;
    m_h = theH;
    m_fade_time = -1;
    m_fade_min = 0.0f;
    m_fade_step = 0.0f;
    m_buf_h = 0x200;
}


extern "C" void windowFadeIn(MagLifeWindow *self, int duration, int startAlpha, int endAlpha)
{
    if (0 == duration || duration < 0) {
        duration = 1;
    }
    if (0 > startAlpha) {
        startAlpha = self->m_alpha;
    }
    if (((bool)(endAlpha <= 0))) {
        endAlpha = 1;
    }
    if (startAlpha < 0) {
        startAlpha = 0;
    }
    if (endAlpha > 0x80) {
        endAlpha = 0x80;
    }
    if (startAlpha >= 0x80) {
        startAlpha = 0x7F;
    }
    self->m_fade_time = duration;
    if (endAlpha <= startAlpha) {
        endAlpha = startAlpha + 1;
    }

    float minAlpha = (float)startAlpha;
    float maxAlpha = (float)endAlpha;
    self->m_fade_alpha = minAlpha;
    self->m_fade_max = maxAlpha;
    self->m_fade_min = minAlpha;
    self->m_fade_step = (maxAlpha - minAlpha) / ((float)duration);
}

extern "C" void windowFadeOut(MagLifeWindow *self, int duration, int minAlpha, int startAlpha)
{
    bool durationPositive = duration > 0;
    if (minAlpha < 0) {
        minAlpha = 0;
    }
    if (!durationPositive) {
        duration = 1;
    }
    if (startAlpha < 0) {
        startAlpha = self->m_alpha;
    }
    if (startAlpha <= 0) {
        startAlpha = 1;
    }
    if (minAlpha >= 0x80) {
        minAlpha = 0x7F;
    }
    if (startAlpha > 0x80) {
        startAlpha = 0x80;
    }
    if (minAlpha >= startAlpha) {
        startAlpha = minAlpha + 1;
    }

    float minAlphaF = (float)minAlpha;
    float maxAlphaF = (float)startAlpha;
    self->m_fade_time = duration;
    self->m_fade_min = minAlphaF;
    self->m_fade_alpha = maxAlphaF;
    self->m_fade_max = maxAlphaF;
    self->m_fade_step = (minAlphaF - maxAlphaF) / (float)duration;
}

extern "C" void live__13MagLifeWindow(MagLifeWindow *self)
{
    if (self->m_lifeTimer > 0) {
        self->m_lifeTimer--;
    }
}


extern "C" void render__13MagLifeWindowP20tag_I3dRenderStage_s(MagLifeWindow *self, tag_I3dRenderStage_s *theStage)
{
    if (self->m_font_tex < 0) {
        return;
    }

    int posX = (int)self->m_pos.m_x;
    int posY = (int)self->m_pos.m_y;
    int posZ = (int)self->m_pos.m_z;

    if (self->m_fade_time >= 0) {
        if (self->m_fade_time == 0) {
            float targetAlpha;
            if (self->m_fade_step <= 0.0f) {
                targetAlpha = self->m_fade_min;
            } else {
                targetAlpha = self->m_fade_max;
            }
            self->m_alpha = (int)targetAlpha;
            self->m_fade_alpha = targetAlpha;
            self->m_fade_step = 0.0f;
        } else {
            self->m_fade_alpha += self->m_fade_step;
            if (self->m_fade_alpha < self->m_fade_min) {
                self->m_fade_alpha = self->m_fade_min;
            }
            if (self->m_fade_max < self->m_fade_alpha) {
                self->m_fade_alpha = self->m_fade_max;
            }
            self->m_alpha = (int)self->m_fade_alpha;
        }
        self->m_fade_time--;
    }

    Arg223558 renderArg;
    renderArg.unk00 = 60000.0f;
    renderArg.unk04 = &self->m_font_tex;
    renderArg.unk08 = 1;
    renderArg.unk0C = 0;
    renderArg.unk10 = 0;
    renderArg.unk14 = 0;
    I3dRenderNode *tex = i3dRenderStageReserveRenderNode(theStage, &renderArg);
    i3dRenderStageSetRenderNode(theStage, tex);
    unsigned long long *pkt = i3dRenderStageOpenSortedColorPacket(theStage, 950.0f);
    pkt = i3dPackGsRegWrite(pkt, 0x3B, 0x8000ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x47, 0x31003ULL);
    pkt = i3dPackGsRegWrite(pkt, 0x42, 0x44ULL);
    pkt = i3dPackDmaRefGif(pkt, i3dRenderNodeGetPacketSlot(tex, 0));
    int depthZ = posZ << 4;
    unsigned long long pos0 = i3dPackXyzWord((posX + 0x700) << 4, (posY + 0x720) << 4, depthZ);
    unsigned long long pos1 = i3dPackXyzWord((posX + self->m_w + 0x700) << 4, (posY + self->m_h + 0x720) << 4, depthZ);
#ifdef ROR_ENHANCE
    pos0 = i3dPackXyzWord(ror_wide_x((posX + 0x700) << 4), (posY + 0x720) << 4, depthZ);
    pos1 = i3dPackXyzWord(ror_wide_x((posX + self->m_w + 0x700) << 4), (posY + self->m_h + 0x720) << 4, depthZ);
#endif
    unsigned long long texUv0 = i3dPackUvWord(self->m_tex_u0 << 4, self->m_tex_v0 << 4);
    unsigned long long texUv1 = i3dPackUvWord(self->m_tex_u1 << 4, self->m_tex_v1 << 4);
    unsigned long long rgba = i3dPackRgbaqWord(self->m_red, self->m_green, self->m_blue, self->m_alpha, 1.0f);
    i3dRenderStageCloseColorPacket(theStage, i3dPackSpriteUvRaw(pkt, pos0, pos1, texUv0, texUv1, rgba));
}

extern "C" void windowGetPosXY(MagLifeWindow *self, int *theX, int *theY)
{
    *theX = (int)self->m_pos.m_x;
    *theY = (int)self->m_pos.m_y;
}

extern "C" void windowGetPosXYZ(MagLifeWindow *self, int *theX, int *theY, int *theZ)
{
    *theX = (int)self->m_pos.m_x;
    *theY = (int)self->m_pos.m_y;
    *theZ = (int)self->m_pos.m_z;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifewindow", D_002ED2F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifewindow", D_002ED328);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifewindow", D_002ED340);

extern "C" void windowDrawText(MagLifeWindow *self, int startX, int startY, const char *theStr, int colorIdx)
{
#line 319
    ASSERT_S(self->m_fntman, FNTMAN);
#line 320
    ASSERT_S(self->m_ch_w > 0, "m_ch_w > 0");
#line 321
    ASSERT_S(self->m_ch_h > 0, "m_ch_h > 0");
#line 322
    ASSERT_S(self->m_buf_w > 0, "m_buf_w > 0");
#line 323
    ASSERT_S(self->m_buf_h > 0, "m_buf_h > 0");

    const char *cursor = theStr;
    fntSetTextColor(self->m_fntman, colorIdx * 4);

    int lineOff[10];
    int charOffX, charW, charAdvance;
    int ch;
    int center = (*cursor == 0x11);
    for (int i = 9; i >= 0; i--) {
        lineOff[i] = 0;
    }

    if (center) {
        int byteCh = (unsigned char)*cursor;
        if (*cursor != '\0') {
            int *linePtr = lineOff;
            for (;;) {
                ch = byteCh;
                cursor++;
                if (((unsigned int)(ch - 0x81) < 0x1FU) || ((unsigned int)(ch - 0xE0) < 0x1DU)) {
                    ch = (ch << 8) | (unsigned char)*cursor;
                    cursor++;
                }
                fntGetCharMetrics(self->m_fntman, ch, &charOffX, &charW, &charAdvance);
                byteCh = charOffX + charW;
                if (ch == '\n') {
                    linePtr++;
                } else if (ch != 0x11) {
                    *linePtr += byteCh;
                }
                char nextByte = *cursor;
                byteCh = (unsigned char)*cursor;
                if (nextByte == '\0') {
                    break;
                }
            }
        }
        for (int i = 0; i < 10; i++) {
            lineOff[i] = (self->m_w - lineOff[i]) / 2;
            if (lineOff[i] < 0) {
                lineOff[i] = 0;
            }
        }
    }

    cursor = theStr;
    int drawY = startY;
    int drawX = startX + lineOff[0];
    int byteCh = (unsigned char)*cursor;
    if (*cursor != '\0') {
        int *linePtr = lineOff;
        for (;;) {
            char chByte = byteCh;
            ch = chByte & 0xFF;
            cursor++;
            if (((unsigned int)(ch - 0x81) < 0x1FU) || ((unsigned int)(ch - 0xE0) < 0x1DU)) {
                ch = (ch << 8) | (unsigned char)*cursor;
                cursor++;
            }
            fntGetCharMetrics(self->m_fntman, ch, &charOffX, &charW, &charAdvance);
            int oxVal = charOffX;
            if (ch == '\n') {
                linePtr++;
                drawY += self->m_ch_h;
                drawX = startX + *linePtr;
            } else if (ch == 0x11) {
            } else if (ch >= 0x20) {
                if (self->m_buf_w < drawX + charW + charAdvance) {
                    linePtr++;
                    drawX = *linePtr;
                    drawY += self->m_ch_h;
                }
#line 462
                ASSERT_S(self->m_buf_h > 0, "m_buf_h > 0");
                if (self->m_buf_h < drawY + self->m_ch_h) {
                    fntScroll(self->m_fntman, drawY + self->m_ch_h - self->m_buf_h);
                    drawY -= self->m_ch_h;
                    if (drawY < 0) {
                        drawY = 0;
                    }
                }
                fntDrawGlyph(self->m_fntman, drawX - oxVal, drawY, ch);
                drawX = drawX + charW + charAdvance;
            }
            char nextByte = *cursor;
            byteCh = (unsigned char)*cursor;
            if (nextByte == '\0') {
                break;
            }
        }
    }
    self->m_cursorX = drawX;
    self->m_cursorY = drawY;
}

extern "C" void windowAddText(MagLifeWindow *self, const char *theStr, int colorIdx)
{
#line 503
    ASSERT_S(self->m_fntman, FNTMAN);
    const char *cursor = theStr;
    fntSetTextColor(self->m_fntman, colorIdx * 4);
    int drawX = self->m_cursorX;
    int drawY = self->m_cursorY;
    while (*cursor != '\0') {
        int charW = 0;
        char chByte = *cursor;
        int ch = chByte;
        cursor++;
        if (((unsigned int)(ch - 0x81) < 0x1FU) || ((unsigned int)(ch - 0xE0) < 0x1DU)) {
            charW = self->m_ch_w;
            ch = ((ch & 0xFF) << 8) | (unsigned char)*cursor;
            cursor++;
        } else if (ch == '\n') {
            drawX = 0;
            drawY += self->m_ch_h;
        } else if (ch != '\r') {
            charW = self->m_ch_w / 2;
        }
        if (self->m_buf_w < drawX + charW) {
            drawX = 0;
            drawY += self->m_ch_h;
        }
        if (self->m_buf_h < drawY + self->m_ch_h) {
            int scrollDy = self->m_buf_h - (drawY + self->m_ch_h);
            drawY += scrollDy;
            fntScroll(self->m_fntman, scrollDy);
        }
        if (ch >= 0x20) {
            fntDrawGlyph(self->m_fntman, drawX, drawY, ch);
            drawX += charW;
        }
    }
    self->m_cursorX = drawX;
    self->m_cursorY = drawY;
}

void MagLifeWindow::setFontManager(FntCanvas *thefontManager)
{
#line 578
    ASSERT(thefontManager);
    m_fntman = thefontManager;
    m_ch_w = thefontManager->m_cellW;
#line 582
    ASSERT(m_ch_w);
    m_ch_h = thefontManager->m_cellH;
#line 585
    ASSERT(m_ch_h);
    m_buf_w = thefontManager->m_width;
#line 588
    ASSERT(m_buf_w);
    m_buf_h = thefontManager->m_height;
#line 591
    ASSERT(m_buf_h);
    m_tex_u1 = m_buf_w;
    m_tex_v1 = m_buf_h;
    m_tex_v0 = 0;
    m_tex_u0 = 0;
}


extern "C" int windowGetTextWidth(MagLifeWindow *self, const char *theStr)
{
#line 608
    ASSERT(theStr);
    return fntGetTextWidth(self->m_fntman, (const unsigned char *)theStr);
}

