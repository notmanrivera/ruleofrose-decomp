// mag/maglifefader.h: MagLifeFader, the scene's fade (vtable
// _vt$12MagLifeFader, constructor __12MagLifeFader in
// mag/maglifefadekey.cpp), and MagLifeFadeKeyHole, the keyhole fade built
// on it. The class names come from their vtables; field names are ours.
// MagScene holds one of each: m_color_fader and m_tex_fader.
#ifndef MAG_MAGLIFEFADER_H
#define MAG_MAGLIFEFADER_H

#include "mag/maglife.h"

class MagLifeFader : public MagLife {
public:
    int m_time;                     // +0x30: frames since the fade started
    int m_count;                    // +0x34: its length in frames
    int m_unk38;                    // +0x38: 0 or 0xFF when MagScene starts a colour fade
    int m_unk3C;                    // +0x3C

    MagLifeFader();
    virtual void live();
    virtual void render(tag_I3dRenderStage_s *theStage);
};
STATIC_ASSERT(sizeof(MagLifeFader) == 0x40, MagLifeFader_size);

// Keyhole fade overlay (vtable _vt$18MagLifeFadeKeyHole).
class MagLifeFadeKeyHole : public MagLifeFader {
public:
    int m_tex;                      // +0x40
    float m_ratio0;                 // +0x44
    float m_ratio1;                 // +0x48
    float m_ratio2;                 // +0x4C
    float m_unk50;                  // +0x50
    float m_unk54;                  // +0x54

    MagLifeFadeKeyHole();
    virtual void live();
    virtual const char *getName();
    virtual void render(tag_I3dRenderStage_s *theStage);
};
STATIC_ASSERT(sizeof(MagLifeFadeKeyHole) == 0x58, MagLifeFadeKeyHole_size);

#endif
