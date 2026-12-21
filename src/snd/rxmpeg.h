#ifndef SND_RXMPEG_H
#define SND_RXMPEG_H

#include "ror.h"

struct RxMpegPlayer {
    int m_unk00;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
    int m_unk18;
    int m_unk1C;
    int m_volume;
    int m_unk24;
    int m_unk28;
    int m_width;
    int m_height;
    int m_unk34;
    int m_unk38;
    int m_unk3C;
    int m_unk40;
    unsigned char m_unk44[0x80];
    int m_unkC4;
};

struct MsgQueue;

struct RxMpegAudioStream {
    int m_unk00;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    int m_unk10;
    MsgQueue *m_unk14;
    int m_unk18[8];
    unsigned char m_unk38[8];
};
STATIC_ASSERT(sizeof(RxMpegAudioStream) == 0x40, RxMpegAudioStream_size);

struct RxMpegPacket {
    int m_unk00;
    int m_unk04;
    const char *m_data;
    int m_size;
};

struct SndMpegCue {
    int m_unk18;
    int m_unk1C;
    int m_unk20;
    int m_leftVolume;
    int m_rightVolume;
    int m_reverb;
    float m_pitch;
};

struct SndMan;
struct SndSlot;
extern "C" int func_00180BE4(SndMan *, int, int, int);
extern "C" int func_00180F44(SndMan *, SndSlot *);

// Closes sound bank theNo (snd/rxmpeg.cpp); -1 if it isn't open.
extern "C" int func_00180B30(SndMan *theMan, int theNo);

// The same for an MPEG slot (snd/rxmpeg.cpp).
extern "C" int func_00180CE0(SndMan *theMan, int theHandle, int theLeft, int theRight, float thePitch, int theReverb);

// Puts the MPEG slot theHandle in state 7; -1 when it is not an MPEG slot
// (snd/rxmpeg.cpp).
extern "C" int func_00180EA8(SndMan *theMan, int theHandle);

// The movie player the menus and the scene use.
extern RxMpegPlayer D_007B40C0;

// Plays the movie theName at theW x theH (snd/rxmpeg.cpp).
extern "C" int func_0018154C(RxMpegPlayer *self, const char *theName, int theW, int theH);
// The player's state (func_00182BFC); the RxMpegPlayer is not read.
extern "C" int func_0018176C(RxMpegPlayer *self);
// Whether the movie has ended (TskMovie); snd/rxmpeg.cpp.
extern "C" int func_00181780(RxMpegPlayer *self);

// Called by MagSystem every frame with the field (m_frame & 1).
extern "C" void func_00181204(RxMpegPlayer *self, int theField);
// SndMan::func_0017F200 calls these two each frame around rxSndProc; the
// second is empty.
extern "C" void func_0018120C(RxMpegPlayer *self);
extern "C" void func_00181494(RxMpegPlayer *self);

#endif
