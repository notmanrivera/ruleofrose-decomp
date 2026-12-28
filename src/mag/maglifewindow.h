// mag/maglifewindow.h: MagLifePos (a life with a position) and MagLifeWindow
// (a 2D window). The virtual order comes from their vtables. Only what the
// decompiled code uses is declared, and most field names are ours.
#ifndef MAG_MAGLIFEWINDOW_H
#define MAG_MAGLIFEWINDOW_H

#include "mag/maglife.h"
#include "mag/maglifefader.h"
#include "dog/dogentity.h"
#include "mag/magfadereq.h"
#include "utl/fntcanvas.h"

class BedPad;

class MagLifePos : public MagLife {
public:
    DogVector m_pos;                // +0x30
    DogVector m_unk40;              // +0x40
    DogVector m_unk50;              // +0x50
    DogVector m_unk60;              // +0x60
    DogVector m_unk70;              // +0x70

    MagLifePos()
    {
        m_pos.clear();
        m_unk40.clear();
        m_unk50.clear();
        m_unk60.clear();
        m_unk70.clear();
    }
    virtual void updatePos();
    virtual void updateSpeed();
    virtual void move();
};

class MagLifeWindow : public MagLifePos {
public:
    int m_lifeTimer;                    // +0x80
    int m_tex_u0;                   // +0x84: the part of the text page drawn
    int m_tex_v0;                   // +0x88
    int m_tex_u1;                   // +0x8C
    int m_tex_v1;                   // +0x90
    int m_w;                        // +0x94
    int m_h;                        // +0x98
    int m_red;                      // +0x9C: the colour it is drawn with
    int m_green;                    // +0xA0
    int m_blue;                     // +0xA4
    int m_alpha;                    // +0xA8
    int m_fade_time;                // +0xAC: frames of fade left, -1 when none
    float m_fade_step;              // +0xB0: alpha change per frame
    float m_fade_max;               // +0xB4
    float m_fade_min;               // +0xB8
    float m_fade_alpha;             // +0xBC: the alpha while fading
    int m_font_tex;                 // +0xC0
    FntCanvas *m_fntman;            // +0xC4
    int m_ch_w;                     // +0xC8
    int m_ch_h;                     // +0xCC
    int m_buf_w;                    // +0xD0
    int m_buf_h;                    // +0xD4
    int m_cursorX;                    // +0xD8
    int m_cursorY;                    // +0xDC

    MagLifeWindow();

    virtual int processPad(const BedPad &thePad0, const BedPad &thePad1);
    void setSize(int theW, int theH) { m_h = theH; m_w = theW; }
    void initSize(int theW, int theH) asm("initSize");
    void setFontManager(FntCanvas *thefontManager) asm("setFontManager");
};

class MagLifeWindowDebug : public MagLifeWindow {
public:
    MagLifeWindowDebug();
};

extern "C" void windowGetPosXY(MagLifeWindow *self, int *theX, int *theY);

extern "C" void windowGetPosXYZ(MagLifeWindow *self, int *theX, int *theY, int *theZ);

extern "C" void windowGetCharMetrics(MagLifeWindow *self, int theCode, int *theA, int *theB, int *theC);

extern "C" void keyHoleZoom(MagLifeFadeKeyHole *self, float theMagnify, int theCount);

extern "C" void keyHoleSet(MagLifeFadeKeyHole *self, int theMode, int theCount);

extern "C" void windowAddText(MagLifeWindow *self, const char *theStr, int theA);

extern "C" void keyHoleSetReq(MagLifeFadeKeyHole *self, MagFadeReq *theReq);

#endif
