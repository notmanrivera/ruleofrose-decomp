// snd/sndman.h: low-level sound driver state (name inferred from the module).
// sndCtor initializes the master volumes at +0x1B04/+0x1B08.
// D_007B2580 occupies 0x1B40 bytes before D_007B40C0.
#ifndef SND_SNDMAN_H
#define SND_SNDMAN_H
#include "ror.h"
#include "snd/rxmpeg.h"

// Offsets are within the cue; it sits at SndSlot +0x18 (m_adpcm).
struct SndAdpcmCue {
    int m_fileHandle;    // +0x00 (SndSlot +0x18)
    int m_unk1C;         // +0x04 (SndSlot +0x1C)
    int m_bytesRead;         // +0x08 (SndSlot +0x20)
    int m_adpcmHandle;   // +0x0C (SndSlot +0x24)
    int m_stereoMode;         // +0x10 (SndSlot +0x28)
    int m_leftVolume;    // +0x14 (SndSlot +0x2C)
    int m_rightVolume;   // +0x18 (SndSlot +0x30)
    int m_reverb;        // +0x1C (SndSlot +0x34)
    int m_fileSize;      // +0x20 (SndSlot +0x38)
    float m_pitch;       // +0x24 (SndSlot +0x3C)
    void *m_buf;         // +0x28 (SndSlot +0x40)
    char m_name[0x40];   // +0x2C (SndSlot +0x44)
};
STATIC_ASSERT(sizeof(SndAdpcmCue) == 0x6C, SndAdpcmCue_size);

struct SndSlot {
    int m_kind;
    int m_id;
    int m_unk08;
    int m_loop;
    int m_state;
    int m_voiceHandle;
    union {
        unsigned char m_unk18[0x6C];
        SndMpegCue m_mpeg;
        SndAdpcmCue m_adpcm;
    };
};
STATIC_ASSERT(sizeof(SndSlot) == 0x84, SndSlot_size);

struct SndMan {
    int m_started;
    unsigned char m_unk04[0x20];
    unsigned int m_slotBits[2];
    int m_vabHandles[0x41];
    int m_bankBufs[0x41];
    SndSlot m_slots[0x30];
    int m_openBank, m_fadeState;
    int m_fadeCount, m_fadeLen;
    int m_masterLeft, m_masterRight;
    int m_fadeVolLeft, m_fadeVolRight;
    int m_streamTaskId;
    unsigned char m_unk1B18[0x28];
};
STATIC_ASSERT(sizeof(SndMan) == 0x1B40, SndMan_size);

extern "C" SndSlot *sndFindSlot(SndMan *, int);
extern "C" int sndPlaySe(SndMan *theMan, int theId);
extern "C" int sndFindFreeNo(SndMan *, int);
extern "C" void sndUseNo(SndMan *, int);
extern "C" SndSlot *sndFindEmptySlot(SndMan *);
// Turns a playing slot's flag at +0x0C on (theOn != 0) or off; -1 when the
// handle is not a playing slot.
extern "C" int sndSeSetLoop(SndMan *theMan, int theHandle, int theOn);

extern SndMan D_007B2580;

// SndMan's sound and stream calls (snd/sndman.cpp).
// Marks the manager started (m_unk00 = 1) and starts the sound driver.
extern "C" void sndInit(SndMan *theMan);
// SndMan's per-frame update: MagSystem calls it every frame, and loaders
// (unk/001BE2CC.cpp, spr/sprtexture.cpp) while they wait.
extern "C" void sndStep(SndMan *theMan);
extern "C" void sndStopKinds(SndMan *theMan, int theId);
extern "C" int sndOpenStreamIn(SndMan *theMan, const char *theName, int theA, int theB, int theC);
// Sets an ADPCM slot's left and right volume, pitch and reverb; -0x400 (and
// -1024.0f) leave one as it is. The pitch comes first: gamsnd's calls order it so.
extern "C" int sndSetStream(SndMan *theMan, int theHandle, int theLeft, int theRight, float thePitch, int theReverb);
extern "C" int sndSetStreamLoop(SndMan *theMan, int theA, int theB);
extern "C" int sndStopStream(SndMan *theMan, int theHandle);

#endif
