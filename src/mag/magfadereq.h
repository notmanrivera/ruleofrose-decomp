// mag/magfadereq.h: the fade request that faderSetReq (MagFader) and
// keyHoleSetReq (MagLifeFadeKeyHole) read. Field names are ours.
#ifndef MAG_MAGFADEREQ_H
#define MAG_MAGFADEREQ_H

struct MagFadeReq {
    int m_unk00;                    // +0x00
    int m_mode;                     // +0x04
    int m_count;                    // +0x08
};

// The scene's colour and texture faders (MagScene m_color_fader /
// m_tex_fader) are MagFaders (mag/maglifefadekey.cpp); these are their calls
// that mag/magscene.cpp makes.
struct MagFader;
class DogTexInfo;
extern "C" void faderSetReq(MagFader *self, MagFadeReq *theReq);
extern "C" void faderReset(MagFader *self);
extern "C" int faderLoadTexNo(MagFader *self, DogTexInfo *theTexInfo, int theN);
extern "C" int faderLoadTexName(MagFader *self, DogTexInfo *theTexInfo, const char *theName);
extern "C" void faderReleaseTex(MagFader *self, DogTexInfo *theTexInfo);

#endif
