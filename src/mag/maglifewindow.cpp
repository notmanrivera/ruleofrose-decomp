#include "ror.h"
#include "include_asm.h"
#include "mag/maglifewindow.h"
#include "mw/i3dpacket.h"
extern "C" void *func_00223558(tag_I3dRenderStage_s *, Arg223558 *);
extern "C" void func_00223228(tag_I3dRenderStage_s *, void *);
extern "C" void *func_00223298(tag_I3dRenderStage_s *, float);
extern "C" void func_002232F0(tag_I3dRenderStage_s *, void *);
extern "C" void *func_0021B260(void *, int);
extern "C" void *func_0021B4F8(void *, void *);
extern "C" void *func_0021B550(void *, int, unsigned long long);
extern "C" unsigned long long func_0021C940(int, int, int);
extern "C" unsigned long long func_0021C928(int, int);
extern "C" unsigned long long func_0021C8C8(int, int, int, int, float);
extern "C" void *func_0021C1A0(void *, unsigned long long, unsigned long long, unsigned long long, unsigned long long, unsigned long long);
extern "C" void func_001BF024(MagFntMan *theMan, int x, int y, int ch);
extern "C" void func_001BFE30(MagFntMan *theMan, int y);
extern "C" void func_001BFF64(MagFntMan *theMan, int a);

#undef ASSERT_FILE
#define ASSERT_FILE D_002ED328
#define FNTMAN D_002ED340

extern const char D_002ED328[];     // "mag/maglifewindow.cpp"
extern const char D_002ED340[];     // "m_fntman"

extern "C" void func_001C0078(MagFntMan *theMan, int ch, int *outA, int *outB, int *outC);
extern "C" void func_001C047C(MagFntMan *theMan, const char *theStr);

extern "C" void func_0012F7F4(MagLifeFadeKeyHole *self, int theMode, int theCount)
{
    self->m_unk00 = theMode;
    self->m_unk04 = 0;
    self->m_unk08 = theCount;
    self->m_count = theCount;
    self->m_unk0C = 0;
    self->m_time = 0;
    self->m_ratio0 = 1.0f;
    self->m_ratio2 = 1.0f;
    self->m_ratio1 = 1.0f;
}


extern "C" void func_0012F824(MagLifeFadeKeyHole *self, MagFadeReq *theReq)
{
    self->m_unk00 = theReq->m_mode;
    self->m_unk04 = 0;
    self->m_unk08 = theReq->m_count;
    self->m_unk0C = 0;
    self->m_time = 0;
    self->m_count = theReq->m_count;
}


extern "C" void MagLifeFadeKeyHole__vfunc_02(MagLifeFadeKeyHole *self)
{
    int mode = self->m_unk00;
    int done = 0;

    self->m_unk04++;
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
            self->m_unk00 = 3;
            self->m_unk04 = -1;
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
        self->m_unk00 = nextMode;
        self->m_unk04 = restart;
    }
}

extern "C" void MagLifeFadeKeyHole__vfunc_06(MagLifeFadeKeyHole *self, tag_I3dRenderStage_s *theStage)
{
    int b = 0x80;
    int g = 0x80;
    int r = 0x80;
    int alpha = 0;

    switch (self->m_unk00) {
    case 2:
        if (self->m_count > 0 && self->m_time <= self->m_count) {
            int v = (self->m_time * 0x80) / self->m_count;
            alpha = 0x80;
            g = r = b = v;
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
            int v = ((self->m_count - self->m_time) * 0x80) / self->m_count;
            alpha = 0x80;
            g = r = b = v;
        }
        break;
    case 1:
    case 8:
        r = 0;
        g = 0;
        b = 0;
        alpha = 0x80;
        break;
    }

    Arg223558 q;
    q.unk00 = 1.0f;
    q.unk04 = &self->m_tex;
    q.unk08 = 1;
    q.unk0C = 0;
    q.unk10 = 0;
    q.unk14 = 0;
    void *tex = func_00223558(theStage, &q);
    func_00223228(theStage, tex);
    void *pkt = func_00223298(theStage, 0.0f);
    pkt = func_0021B4F8(pkt, func_0021B260(tex, 0));
    int half = (int)(256.0f / self->m_ratio0);
    int offX = (int)((float)(256 - half) * self->m_unk50);
    pkt = func_0021B550(pkt, 0x47, 0x51003ULL);
    pkt = func_0021B550(pkt, 0x3B, (unsigned long long)alpha | ((unsigned long long)0x8000 << 24));
    pkt = func_0021B550(pkt, 0x42, 0x44ULL);
    unsigned long long v0 = func_0021C940(0x7000, 0x7200, 0x7FFF0);
    unsigned long long v1 = func_0021C940(0x9000, 0x8E00, 0x7FFF0);
    unsigned long long uv0 = func_0021C928((offX - half + 0x100) << 4, (0x120 - half) << 4);
    unsigned long long uv1 = func_0021C928((half + offX + 0x100) << 4, (half + 0xE0) << 4);
    unsigned long long rgba = func_0021C8C8(r, g, b, 0x80, 1.0f);
    func_002232F0(theStage, func_0021C1A0(pkt, v0, v1, uv0, uv1, rgba));
}

extern "C" void func_0012FC80(MagLifeFadeKeyHole *self, float theMagnify, int theCount)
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


extern "C" void func_0012FCA8(MagLifeWindow *self, int ch, int *b, int *c, int *d)
{
#line 43
    ASSERT_S(self->m_fntman, FNTMAN);
    func_001C0078(self->m_fntman, ch, b, c, d);
}


extern "C" void func_0012FD30(MagLifeWindow *self, int a)
{
#line 49
    ASSERT_S(self->m_fntman, FNTMAN);
    self->m_fntman->m_unk28 = a != 0;
}


extern "C" void func_0012FD88(MagLifeWindow *self, int a)
{
#line 55
    ASSERT_S(self->m_fntman, FNTMAN);
    self->m_fntman->m_unk30 = a;
}


extern "C" void func_0012FDDC(MagLifeWindow *self, int a)
{
#line 61
    ASSERT_S(self->m_fntman, FNTMAN);
    self->m_fntman->m_unk34 = a;
}


void MagLifeWindow::func_0012FE30(int theW, int theH)
{
    m_buf_w = 0x200;
    m_unkB4 = 128.0f;
    m_unkBC = 128.0f;
    m_w = theW;
    m_h = theH;
    m_unkAC = -1;
    m_unkB8 = 0.0f;
    m_unkB0 = 0.0f;
    m_buf_h = 0x200;
}


extern "C" void func_0012FE68(MagLifeWindow *self, int a1, int a2, int a3)
{
    if (0 == a1 || a1 < 0) {
        a1 = 1;
    }
    if (0 > a2) {
        a2 = self->m_unkA8;
    }
    if (((bool)(a3 <= 0))) {
        a3 = 1;
    }
    if (a2 < 0) {
        a2 = 0;
    }
    if (a3 > 0x80) {
        a3 = 0x80;
    }
    if (a2 >= 0x80) {
        a2 = 0x7F;
    }
    self->m_unkAC = a1;
    if (a3 <= a2) {
        a3 = a2 + 1;
    }

    float f1 = (float)a2;
    float f2 = (float)a3;
    self->m_unkBC = f1;
    self->m_unkB4 = f2;
    self->m_unkB8 = f1;
    self->m_unkB0 = (f2 - f1) / ((float)a1);
}

// NON_MATCHING: 2/35 differ, 2 edits
#ifdef NON_MATCHING
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
extern "C" void func_0012FEF8(MagLifeWindow *self, int a1, int a2, int a3)
{
    register int durationPositive PS2_REG("$3") = a1 > 0;
#ifdef TARGET_PS2
    asm("" : "+r"(durationPositive));
#endif
    if (!durationPositive) {
        a1 = 1;
    }
    if (a2 < 0) {
        a2 = 0;
    }
    if (a3 < 0) {
        a3 = self->m_unkA8;
    }
    if (a3 <= 0) {
        a3 = 1;
    }
    if (a2 >= 0x80) {
        a2 = 0x7F;
    }
    if (a3 > 0x80) {
        a3 = 0x80;
    }
    if (a2 >= a3) {
        a3 = a2 + 1;
    }

    float f1 = (float)a2;
    float f0 = (float)a3;
    self->m_unkAC = a1;
    self->m_unkB8 = f1;
    self->m_unkBC = f0;
    self->m_unkB4 = f0;
    self->m_unkB0 = (f1 - f0) / (float)a1;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifewindow", func_0012FEF8);
#endif

extern "C" void live__13MagLifeWindow(MagLifeWindow *self)
{
    if (self->m_unk80 > 0) {
        self->m_unk80--;
    }
}


extern "C" void render__13MagLifeWindowP20tag_I3dRenderStage_s(MagLifeWindow *self, tag_I3dRenderStage_s *theStage)
{
    if (self->m_font_tex < 0) {
        return;
    }

    int x = (int)self->m_pos.m_x;
    int y = (int)self->m_pos.m_y;
    int z = (int)self->m_pos.m_z;

    if (self->m_unkAC >= 0) {
        if (self->m_unkAC == 0) {
            float v;
            if (self->m_unkB0 <= 0.0f) {
                v = self->m_unkB8;
            } else {
                v = self->m_unkB4;
            }
            self->m_unkA8 = (int)v;
            self->m_unkBC = v;
            self->m_unkB0 = 0.0f;
        } else {
            self->m_unkBC += self->m_unkB0;
            if (self->m_unkBC < self->m_unkB8) {
                self->m_unkBC = self->m_unkB8;
            }
            if (self->m_unkB4 < self->m_unkBC) {
                self->m_unkBC = self->m_unkB4;
            }
            self->m_unkA8 = (int)self->m_unkBC;
        }
        self->m_unkAC--;
    }

    Arg223558 q;
    q.unk00 = 60000.0f;
    q.unk04 = &self->m_font_tex;
    q.unk08 = 1;
    q.unk0C = 0;
    q.unk10 = 0;
    q.unk14 = 0;
    void *tex = func_00223558(theStage, &q);
    func_00223228(theStage, tex);
    void *pkt = func_00223298(theStage, 950.0f);
    pkt = func_0021B550(pkt, 0x3B, 0x8000ULL);
    pkt = func_0021B550(pkt, 0x47, 0x31003ULL);
    pkt = func_0021B550(pkt, 0x42, 0x44ULL);
    pkt = func_0021B4F8(pkt, func_0021B260(tex, 0));
    int iz = z << 4;
    unsigned long long v0 = func_0021C940((x + 0x700) << 4, (y + 0x720) << 4, iz);
    unsigned long long v1 = func_0021C940((x + self->m_w + 0x700) << 4, (y + self->m_h + 0x720) << 4, iz);
    unsigned long long uv0 = func_0021C928(self->m_unk84 << 4, self->m_unk88 << 4);
    unsigned long long uv1 = func_0021C928(self->m_unk8C << 4, self->m_unk90 << 4);
    unsigned long long rgba = func_0021C8C8(self->m_unk9C, self->m_unkA0, self->m_unkA4, self->m_unkA8, 1.0f);
    func_002232F0(theStage, func_0021C1A0(pkt, v0, v1, uv0, uv1, rgba));
}

extern "C" void func_00130214(MagLifeWindow *self, int *theX, int *theY)
{
    *theX = (int)self->m_pos.m_x;
    *theY = (int)self->m_pos.m_y;
}

extern "C" void func_00130230(MagLifeWindow *self, int *theX, int *theY, int *theZ)
{
    *theX = (int)self->m_pos.m_x;
    *theY = (int)self->m_pos.m_y;
    *theZ = (int)self->m_pos.m_z;
}

INCLUDE_RODATA("asm/nonmatchings/mag/maglifewindow", D_002ED2F0);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifewindow", D_002ED328);

INCLUDE_RODATA("asm/nonmatchings/mag/maglifewindow", D_002ED340);

// NON_MATCHING: 12/229 differ, 10 edits
#ifdef NON_MATCHING
extern "C" void func_00130258(MagLifeWindow *self, int arg1, int arg2, const char *theStr, int arg4)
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

    const char *p = theStr;
    func_001BFF64(self->m_fntman, arg4 * 4);

    int lineOff[10];
    int ox, w, sp38;
    int center = (*p == 0x11);
    for (int i = 9; i >= 0; i--) {
        lineOff[i] = 0;
    }

    if (center) {
        unsigned char c = *p;
        if (*p != '\0') {
            int *lp = lineOff;
            for (;;) {
                int ch = c;
                p++;
                if (((unsigned int)(ch - 0x81) < 0x1FU) || ((unsigned int)(ch - 0xE0) < 0x1DU)) {
                    ch = (ch << 8) | (unsigned char)*p;
                    p++;
                }
                func_001C0078(self->m_fntman, ch, &ox, &w, &sp38);
                int step = ox + w;
                if (ch == '\n') {
                    lp++;
                } else if (ch != 0x11) {
                    *lp += step;
                }
                if (*p == '\0') {
                    break;
                }
                c = *p;
            }
        }
        for (int i = 0; i < 10; i++) {
            int off = (self->m_w - lineOff[i]) / 2;
            if (off < 0) {
                off = 0;
            }
            lineOff[i] = off;
        }
    }

    p = theStr;
    int y = arg2;
    int x = arg1 + lineOff[0];
    unsigned char c = *p;
    if (*p != '\0') {
        int *lp = lineOff;
        for (;;) {
            int ch = c;
            p++;
            if (((unsigned int)(ch - 0x81) < 0x1FU) || ((unsigned int)(ch - 0xE0) < 0x1DU)) {
                ch = (ch << 8) | (unsigned char)*p;
                p++;
            }
            func_001C0078(self->m_fntman, ch, &ox, &w, &sp38);
            int oxVal = ox;
            if (ch == '\n') {
                lp++;
                y += self->m_ch_h;
                x = arg1 + *lp;
            } else if (ch == 0x11) {
            } else if (ch >= 0x20) {
                if (self->m_buf_w < x + w + sp38) {
                    lp++;
                    x = *lp;
                    y += self->m_ch_h;
                }
#line 462
                ASSERT_S(self->m_buf_h > 0, "m_buf_h > 0");
                if (self->m_buf_h < y + self->m_ch_h) {
                    func_001BFE30(self->m_fntman, y + self->m_ch_h - self->m_buf_h);
                    y -= self->m_ch_h;
                    if (y < 0) {
                        y = 0;
                    }
                }
                func_001BF024(self->m_fntman, x - oxVal, y, ch);
                x = x + w + sp38;
            }
            if (*p == '\0') {
                break;
            }
            c = *p;
        }
    }
    self->m_unkD8 = x;
    self->m_unkDC = y;
}
#else
INCLUDE_ASM("asm/nonmatchings/mag/maglifewindow", func_00130258);
#endif

extern "C" void func_001305EC(MagLifeWindow *self, const char *theStr, int arg2)
{
#line 503
    ASSERT_S(self->m_fntman, FNTMAN);
    const char *p = theStr;
    func_001BFF64(self->m_fntman, arg2 * 4);
    int x = self->m_unkD8;
    int y = self->m_unkDC;
    while (*p != '\0') {
        int w = 0;
        char c = *p;
        int ch = c;
        p++;
        if (((unsigned int)(ch - 0x81) < 0x1FU) || ((unsigned int)(ch - 0xE0) < 0x1DU)) {
            w = self->m_ch_w;
            ch = ((ch & 0xFF) << 8) | (unsigned char)*p;
            p++;
        } else if (ch == '\n') {
            x = 0;
            y += self->m_ch_h;
        } else if (ch != '\r') {
            w = self->m_ch_w / 2;
        }
        if (self->m_buf_w < x + w) {
            x = 0;
            y += self->m_ch_h;
        }
        if (self->m_buf_h < y + self->m_ch_h) {
            int dy = self->m_buf_h - (y + self->m_ch_h);
            y += dy;
            func_001BFE30(self->m_fntman, dy);
        }
        if (ch >= 0x20) {
            func_001BF024(self->m_fntman, x, y, ch);
            x += w;
        }
    }
    self->m_unkD8 = x;
    self->m_unkDC = y;
}

void MagLifeWindow::func_00130778(MagFntMan *thefontManager)
{
#line 578
    ASSERT(thefontManager);
    m_fntman = thefontManager;
    m_ch_w = thefontManager->m_ch_w;
#line 582
    ASSERT(m_ch_w);
    m_ch_h = thefontManager->m_ch_h;
#line 585
    ASSERT(m_ch_h);
    m_buf_w = thefontManager->m_buf_w;
#line 588
    ASSERT(m_buf_w);
    m_buf_h = thefontManager->m_buf_h;
#line 591
    ASSERT(m_buf_h);
    m_unk8C = m_buf_w;
    m_unk90 = m_buf_h;
    m_unk88 = 0;
    m_unk84 = 0;
}


extern "C" void func_0013086C(MagLifeWindow *self, const char *theStr)
{
#line 608
    ASSERT(theStr);
    return func_001C047C(self->m_fntman, theStr);
}

