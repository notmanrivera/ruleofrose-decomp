// spr/sprtexture.h: texture-table loading and RTCM decompression.
// Names without symbol evidence are ours. Offsets come from 0x18F6DC..0x190A77.
#ifndef SPR_SPRTEXTURE_H
#define SPR_SPRTEXTURE_H

#include "ror.h"
#include "mnu/mnucommon.h"
#include "spr/sprloader.h"
#include "bed/bedpfh.h"
#include "mag/maglife.h"

struct tag_I3dTexInfo_s;
class BedPfh;
class DogTexInfo;
class FileReader;

struct RtcmHeader {
    unsigned char m_magic[8];          // +0x00
    int m_outputSize;                  // +0x08
    unsigned int m_fileSize;           // +0x0C
    short m_unitSize;                  // +0x10
    unsigned char m_unk12[0x0E];       // +0x12
};

STATIC_ASSERT(sizeof(RtcmHeader) == 0x20, RtcmHeader_size);

// These scene objects use MagLife's slots 1..8. The overriding symbols and
// getName names are recorded in symbols/ghidra_symbols.tsv.
class MagSystem;
struct S2dCineSco : public MagLife {
    int m_active;                      // +0x030
    int m_open;                        // +0x034
    unsigned int m_state;              // +0x038
    MnuRpk m_rpk;                      // +0x03C
    MagSystem *m_system;               // +0x928

    S2dCineSco();
    virtual ~S2dCineSco();
    virtual void live();
    virtual const char *getName() { return 0; }
    virtual void render(tag_I3dRenderStage_s *);
};

struct S2dBg : public MagLife {
    int m_active;                      // +0x030
    int m_open;                        // +0x034
    unsigned int m_state;              // +0x038
    int m_pauseIdle;                       // +0x03C
    int m_idleState;                       // +0x040
    int m_unk44;                       // +0x044
    MnuRpk m_rpk;                      // +0x048
    MagSystem *m_system;               // +0x934
    DogTexInfo *m_texInfo;              // +0x938
    unsigned int m_loadState;          // +0x93C

    S2dBg();
    virtual ~S2dBg();
    virtual void live();
    virtual const char *getName() { return 0; }
    virtual void render(tag_I3dRenderStage_s *);
};

struct S2dMes : public MagLife {
    int m_active;                      // +0x030
    int m_open;                        // +0x034
    unsigned int m_state;              // +0x038
    int m_roomMode;                       // +0x03C
    int m_subState;                       // +0x040
    int m_unk44;                       // +0x044
    MnuRpk m_rpk;                      // +0x048
    MagSystem *m_system;               // +0x934
    int m_unk938;                      // +0x938
    int m_roomNo;                      // +0x93C
    int m_fadeTimer;                      // +0x940
    int m_showReq;                      // +0x944
    int m_winId;                      // +0x948
    int m_fadeFrames;                      // +0x94C

    S2dMes();
    virtual ~S2dMes();
    virtual void live();
    virtual void render(tag_I3dRenderStage_s *);
    void setMessageSpriteDispOn_(int a, int b, bool c = true);
    void setMessageSpriteStdPoint(int a, int b, int c, int d);
    void setMessageSpriteOffPoint(int a, int b, int c);
    void setMessageSpriteFadeIn_(int a, int b);
    void setMessageSpriteFadeOut(int a, int b);

};

STATIC_ASSERT(sizeof(S2dCineSco) == 0x92C, S2dCineSco_size);
STATIC_ASSERT(sizeof(S2dBg) == 0x940, S2dBg_size);
STATIC_ASSERT(sizeof(S2dMes) == 0x950, S2dMes_size);

extern "C" {
int sprTexGetIndex(SprTexture *, int);
int sprTexGetTexNo(SprTexture *, int);
tag_I3dTexInfo_s *sprTexGetTexInfo(SprTexture *, int);
void sprTexStartLoad(SprTexture *, MnuRpkEntry *, const char *);
void sprTexStartLoadMode(SprTexture *, MnuRpkEntry *, const char *, int);
void sprTexRelease(SprTexture *);
int sprTexFreeEntryData(SprTexture *, int);
int sprTexLoadTexture(SprTexture *, int);
int sprTexStepRead(SprTexture *);
int sprTexUnloadTexture(SprTexture *, int);
int sprTexFindFile(SprTexture *, const char *);
int sprTexStep(SprTexture *);
void sprTexSetState(SprTexture *, int);
void sprTexSetReadState(SprTexture *, int);
int sprTexRequestRead(SprTexture *, const char *, void *, unsigned int, int);
int sprTexCompareName(SprTexture *, const unsigned char *, const unsigned char *);
int sprTexIsRtcm(SprTexture *, const RtcmHeader *);
void *sprTexUnpackRtcm(SprTexture *, const RtcmHeader *);
}

extern "C" int s2dBgOpen(S2dBg *self, DogTexInfo *theTex);

extern "C" int cineScoOpen(S2dCineSco *self, DogTexInfo *theTex);

#endif
