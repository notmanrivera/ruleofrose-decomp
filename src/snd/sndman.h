// snd/sndman.h: low-level sound driver state (name inferred from the module).
// func_0017F0D0 initializes the master volumes at +0x1B04/+0x1B08.
// D_007B2580 occupies 0x1B40 bytes before D_007B40C0.
#ifndef SND_SNDMAN_H
#define SND_SNDMAN_H
#include "ror.h"
#include "snd/rxmpeg.h"

// Offsets are within the cue; it sits at SndSlot +0x18 (m_adpcm).
struct SndAdpcmCue {
    int m_fileHandle;    // +0x00 (SndSlot +0x18)
    int m_unk1C;         // +0x04 (SndSlot +0x1C)
    int m_unk20;         // +0x08 (SndSlot +0x20)
    int m_adpcmHandle;   // +0x0C (SndSlot +0x24)
    int m_unk28;         // +0x10 (SndSlot +0x28)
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
    int m_unk00;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
    union {
        unsigned char m_unk18[0x6C];
        SndMpegCue m_mpeg;
        SndAdpcmCue m_adpcm;
    };
};
STATIC_ASSERT(sizeof(SndSlot) == 0x84, SndSlot_size);

struct SndMan {
    int m_unk00;
    unsigned char m_unk04[0x20];
    unsigned int m_unk24[2];
    int m_vabHandles[0x41];
    int m_unk130[0x41];
    SndSlot m_slots[0x30];
    int m_unk1AF4, m_fadeState;
    int m_fadeCount, m_fadeLen;
    int m_masterLeft, m_masterRight;
    int m_fadeVolLeft, m_fadeVolRight;
    int m_unk1B14;
    unsigned char m_unk1B18[0x28];
};
STATIC_ASSERT(sizeof(SndMan) == 0x1B40, SndMan_size);

extern "C" SndSlot *func_0017F584(SndMan *, int);
extern "C" int func_0017F8FC(SndMan *theMan, int theId);
extern "C" int func_0017F9AC(SndMan *, int);
extern "C" void func_0017FA90(SndMan *, int);
extern "C" SndSlot *func_0017FB5C(SndMan *);
// Turns a playing slot's flag at +0x0C on (theOn != 0) or off; -1 when the
// handle is not a playing slot.
extern "C" int func_00180EEC(SndMan *theMan, int theHandle, int theOn);

extern SndMan D_007B2580;

// SndMan's sound and stream calls (snd/sndman.cpp).
// Marks the manager started (m_unk00 = 1) and starts the sound driver.
extern "C" void func_0017F164(SndMan *theMan);
// SndMan's per-frame update: MagSystem calls it every frame, and loaders
// (unk/001BE2CC.cpp, spr/sprtexture.cpp) while they wait.
extern "C" void func_0017F200(SndMan *theMan);
extern "C" void func_0017F5E8(SndMan *theMan, int theId);
extern "C" int func_0017FD58(SndMan *theMan, const char *theName, int theA, int theB, int theC);
// Sets an ADPCM slot's left and right volume, pitch and reverb; -0x400 (and
// -1024.0f) leave one as it is. The pitch comes first: gamsnd's calls order it so.
extern "C" int func_0017FF58(SndMan *theMan, int theHandle, int theLeft, int theRight, float thePitch, int theReverb);
extern "C" int func_00180078(SndMan *theMan, int theA, int theB);
extern "C" int func_001801C8(SndMan *theMan, int theHandle);

#endif
