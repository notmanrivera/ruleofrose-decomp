#ifndef SND_RXMPEG_H
#define SND_RXMPEG_H

#include "ror.h"

struct RxMpegPlayer {
    int m_open;
    int m_playing;
    int m_unk08;
    int m_unk0C;
    int m_paused;
    int m_stepFrame;
    int m_unk18;
    int m_unk1C;
    int m_volume;
    int m_unk24;
    int m_unk28;
    int m_width;
    int m_height;
    int m_isEnding;
    int m_frameNum;
    int m_field;
    int m_picture;
    unsigned char m_movieName[0x80];
    int m_savedSetting;
};

struct MsgQueue;

struct RxMpegAudioStream {
    int m_unk00;
    int m_kind;
    int m_handle;
    int m_volLeft;
    int m_volRight;
    MsgQueue *m_queue;
    int m_header[8];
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
    int m_bankNo;
    int m_progNo;
    int m_toneNo;
    int m_leftVolume;
    int m_rightVolume;
    int m_reverb;
    float m_pitch;
};

struct SndMan;
struct SndSlot;
extern "C" int sndSePlay(SndMan *, int, int, int);
extern "C" int sndSeStep(SndMan *, SndSlot *);

// Closes sound bank theNo (snd/rxmpeg.cpp); -1 if it isn't open.
extern "C" int sndCloseBank(SndMan *theMan, int theNo);

// The same for an MPEG slot (snd/rxmpeg.cpp).
extern "C" int sndSeSet(SndMan *theMan, int theHandle, int theLeft, int theRight, float thePitch, int theReverb);

// Puts the MPEG slot theHandle in state 7; -1 when it is not an MPEG slot
// (snd/rxmpeg.cpp).
extern "C" int sndSeStop(SndMan *theMan, int theHandle);

// The movie player the menus and the scene use.
extern RxMpegPlayer g_rxMpegPlayer;

// Plays the movie theName at theW x theH (snd/rxmpeg.cpp).
extern "C" int movieOpen(RxMpegPlayer *self, const char *theName, int theW, int theH);
// The player's state (movieHasBuffered); the RxMpegPlayer is not read.
extern "C" int movieIsReady(RxMpegPlayer *self);
// Whether the movie has ended (TskMovie); snd/rxmpeg.cpp.
extern "C" int movieIsEnding(RxMpegPlayer *self);

// Called by MagSystem every frame with the field (m_frame & 1).
extern "C" void movieSetField(RxMpegPlayer *self, int theField);
// SndMan::sndStep calls these two each frame around rxSndProc; the
// second is empty.
extern "C" void movieUpdate(RxMpegPlayer *self);
extern "C" void func_00181494(RxMpegPlayer *self);

#endif
