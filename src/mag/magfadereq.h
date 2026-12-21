// mag/magfadereq.h: the fade request that func_0012F060 (MagFader) and
// func_0012F824 (MagLifeFadeKeyHole) read. Field names are ours.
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
extern "C" void func_0012F060(MagFader *self, MagFadeReq *theReq);
extern "C" void func_0012F080(MagFader *self);
extern "C" int func_0012F2F0(MagFader *self, DogTexInfo *theTexInfo, int theN);
extern "C" int func_0012F518(MagFader *self, DogTexInfo *theTexInfo, const char *theName);
extern "C" void func_0012F790(MagFader *self, DogTexInfo *theTexInfo);

#endif
