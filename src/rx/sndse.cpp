#include "include_asm.h"
#include "sdk/stdio.h"
#include "rx/rxsnd.h"
#include "rx/sndlocal.h"

// More items of a SndVoiceSetParam
enum {
    SE_SET_VELOCITY = 6,
    SE_SET_PAN = 7,
    SE_SET_PITCH_BEND = 8,
    SE_SET_LFO_DEPTH = 9,
    SE_SET_LFO_SPEED = 10,
    SE_SET_ALLOC_GROUP = 11,
    SE_SET_VOICE_GROUP = 12
};

typedef struct SndSeVoice {
    struct SndSeVoice *m_next;      // +0x00
    int m_id;                       // +0x04
    int m_status;                   // +0x08: RX_SND_STATUS_*
    int m_hold;                     // +0x0C: 0: rxSndSeStop at its end
    short m_left;                   // +0x10
    short m_right;                  // +0x12
} SndSeVoice;

typedef struct SndSeInfo {
    SndSeVoice m_voices[RX_SND_SE_MAX];     // +0x000
    SndSeVoice *m_used;                     // +0x500
    SndSeVoice *m_stopped;                  // +0x504: here until the driver forgets them
    SndSeVoice *m_free;                     // +0x508
    short m_masterLeft;                     // +0x50C
    short m_masterRight;                    // +0x50E
    int m_defAllocGroup;                    // +0x510
    int m_defVoiceGroup;                    // +0x514
} SndSeInfo;

typedef struct SndSePlayParam {     // RX_SND_RPC_SE_PLAY and _NOTE
    unsigned char m_id;
    char m_vab;
    char m_program;
    char m_tone;                    // or the note
} SndSePlayParam;

static SndSeInfo gInfo;

void rxSndSeSetMasterVolume(int theLeft, int theRight)
{
    SndSeVoice *voice;

    theLeft = RX_SND_CLAMP(theLeft, -0x80, 0x80);
    theRight = RX_SND_CLAMP(theRight, -0x80, 0x80);
    gInfo.m_masterLeft = theLeft;
    gInfo.m_masterRight = theRight;
    for (voice = gInfo.m_used; voice != 0; voice = voice->m_next) {
        rxSndSeSetVolume(voice->m_id, voice->m_left, voice->m_right);
    }
}

void rxSndSeSetDefAllocGroup(int theGroup)
{
    theGroup = RX_SND_CLAMP(theGroup, -1, 2);
    gInfo.m_defAllocGroup = theGroup;
}

void rxSndSeSetDefVoiceGroup(int theGroup)
{
    theGroup = RX_SND_CLAMP(theGroup, -1, 126);
    gInfo.m_defVoiceGroup = theGroup;
}

int rxSndSePlay(int theVab, int theProgram, int theTone, int theLeft, int theRight, int theHold)
{
    SndSeVoice *voice = gInfo.m_free;
    SndSePlayParam *param;

    if (voice == 0) {
        if (rxSndGetDebugMode() & 4) {
            printf("rxsnd : can't allocate SE slot ( SE '%d, %d, %d' )\n", theVab, theProgram, theTone);
        }
        return -1;
    }
    _SndRpcPacketOpen(RX_SND_RPC_SE_PLAY, 0, sizeof(SndSePlayParam));
    param = (SndSePlayParam *)_SndRpcPacketGetSend();
    param->m_id = voice->m_id;
    param->m_vab = theVab;
    param->m_program = theProgram;
    param->m_tone = theTone;
    _SndRpcPacketClose();
    voice->m_status = RX_SND_STATUS_USED | RX_SND_STATUS_PLAY;
    voice->m_hold = theHold;
    voice->m_left = theLeft;
    voice->m_right = theRight;
    gInfo.m_free = voice->m_next;
    voice->m_next = gInfo.m_used;
    gInfo.m_used = voice;
    rxSndSeSetVolume(voice->m_id, theLeft, theRight);
    if (gInfo.m_defAllocGroup > 0) {
        rxSndSeSetAllocGroup(voice->m_id, gInfo.m_defAllocGroup);
    }
    if (gInfo.m_defVoiceGroup > 0) {
        rxSndSeSetVoiceGroup(voice->m_id, gInfo.m_defVoiceGroup);
    }
    return voice->m_id;
}

int rxSndSePlayNote(int theVab, int theProgram, int theNote, int theLeft, int theRight, int theHold)
{
    SndSeVoice *voice = gInfo.m_free;
    SndSePlayParam *param;

    if (voice == 0) {
        if (rxSndGetDebugMode() & 4) {
            printf("rxsnd : can't allocate SE slot ( SE '%d, %d, %d' )\n", theVab, theProgram, theNote);
        }
        return -1;
    }
    _SndRpcPacketOpen(RX_SND_RPC_SE_PLAY_NOTE, 0, sizeof(SndSePlayParam));
    param = (SndSePlayParam *)_SndRpcPacketGetSend();
    param->m_id = voice->m_id;
    param->m_vab = theVab;
    param->m_program = theProgram;
    param->m_tone = theNote;
    _SndRpcPacketClose();
    voice->m_status = RX_SND_STATUS_USED | RX_SND_STATUS_PLAY;
    voice->m_hold = theHold;
    voice->m_left = theLeft;
    voice->m_right = theRight;
    gInfo.m_free = voice->m_next;
    voice->m_next = gInfo.m_used;
    gInfo.m_used = voice;
    rxSndSeSetVolume(voice->m_id, theLeft, theRight);
    if (gInfo.m_defAllocGroup > 0) {
        rxSndSeSetAllocGroup(voice->m_id, gInfo.m_defAllocGroup);
    }
    if (gInfo.m_defVoiceGroup > 0) {
        rxSndSeSetVoiceGroup(voice->m_id, gInfo.m_defVoiceGroup);
    }
    return voice->m_id;
}

void rxSndSeStop(int theVoice, int theFade)
{
    SndSeVoice **link;
    SndSeVoice *voice;

    func_00238510("rxSndSeStop");
    for (link = &gInfo.m_used; (voice = *link) != 0; link = &voice->m_next) {
        if (voice->m_id == theVoice) {
            SndVoiceSetParam *param;

            _SndRpcPacketOpen(RX_SND_RPC_SE_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_STOP;
            if (theFade) {
                param->m_u.m_value = 1;
            } else {
                param->m_u.m_value = 2;
            }
            _SndRpcPacketClose();
            voice->m_status = 0;
            *link = voice->m_next;
            voice->m_next = gInfo.m_stopped;
            gInfo.m_stopped = voice;
            break;
        }
    }
}

void rxSndSeStopAll(int theFade)
{
    int i;

    for (i = 0; i < RX_SND_SE_MAX; i++) {
        rxSndSeStop(i, theFade);
    }
}

int rxSndSeGetStatus(int theVoice)
{
    if (theVoice < 0 || theVoice >= RX_SND_SE_MAX || !(gInfo.m_voices[theVoice].m_status & RX_SND_STATUS_USED)) {
        return 0;
    }
    return gInfo.m_voices[theVoice].m_status;
}

void rxSndSePause(int theVoice, int thePause, int theFade)
{
    if (theVoice >= 0 && theVoice < RX_SND_SE_MAX) {
        SndSeVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;

            _SndRpcPacketOpen(RX_SND_RPC_SE_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_PAUSE;
            if (thePause) {
                param->m_u.m_value = theFade ? 1 : 2;
            } else {
                param->m_u.m_value = 0;
            }
            _SndRpcPacketClose();
        }
    }
}

void rxSndSeSetReverb(int theVoice, int theReverb)
{
    if (theVoice >= 0 && theVoice < RX_SND_SE_MAX) {
        SndSeVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;

            _SndRpcPacketOpen(RX_SND_RPC_SE_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_REVERB;
            param->m_u.m_value = theReverb;
            _SndRpcPacketClose();
        }
    }
}

void rxSndSeSetVolume(int theVoice, int theLeft, int theRight)
{
    if (theVoice >= 0 && theVoice < RX_SND_SE_MAX) {
        SndSeVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;
            int left;
            int right;

            theLeft = RX_SND_CLAMP(theLeft, -0x80, 0x80);
            theRight = RX_SND_CLAMP(theRight, -0x80, 0x80);
            voice->m_left = theLeft;
            voice->m_right = theRight;
            left = _SndSysGetMasterVolumeL() * gInfo.m_masterLeft * theLeft >> 14;
            right = _SndSysGetMasterVolumeR() * gInfo.m_masterRight * theRight >> 14;
            _SndRpcPacketOpen(RX_SND_RPC_SE_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_VOLUME;
            param->m_u.m_volume[0] = left;
            param->m_u.m_volume[1] = right;
            _SndRpcPacketClose();
        }
    }
}

void rxSndSeSetPitch(int theVoice, float thePitch)
{
    if (theVoice >= 0 && theVoice < RX_SND_SE_MAX) {
        SndSeVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;
            int value = thePitch * 4096.0f;

            _SndRpcPacketOpen(RX_SND_RPC_SE_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_PITCH;
            param->m_u.m_value = value;
            _SndRpcPacketClose();
        }
    }
}

void rxSndSeSetSpeed(int theVoice, float theSpeed)
{
    if (theVoice >= 0 && theVoice < RX_SND_SE_MAX) {
        SndSeVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;
            int value = theSpeed * 4096.0f;

            _SndRpcPacketOpen(RX_SND_RPC_SE_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_SPEED;
            param->m_u.m_value = value;
            _SndRpcPacketClose();
        }
    }
}

void SeSendAttrParam(int theVoice, int theItem, int theValue)
{
    if (theVoice >= 0 && theVoice < RX_SND_SE_MAX) {
        SndSeVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;

            _SndRpcPacketOpen(RX_SND_RPC_SE_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = theItem;
            param->m_u.m_value = theValue;
            _SndRpcPacketClose();
        }
    }
}

void rxSndSeSetMidiVelocity(int theVoice, int theValue)
{
    SeSendAttrParam(theVoice, SE_SET_VELOCITY, RX_SND_CLAMP(theValue, 0, 0x80));
}

void rxSndSeSetMidiPan(int theVoice, int theValue)
{
    SeSendAttrParam(theVoice, SE_SET_PAN, RX_SND_CLAMP(theValue, 0, 0x80));
}

void rxSndSeSetMidiPitchBend(int theVoice, int theValue)
{
    SeSendAttrParam(theVoice, SE_SET_PITCH_BEND, RX_SND_CLAMP(theValue, 0, 0x80));
}

void rxSndSeSetMidiLfoDepth(int theVoice, int theValue)
{
    SeSendAttrParam(theVoice, SE_SET_LFO_DEPTH, RX_SND_CLAMP(theValue, 0, 0x80));
}

void rxSndSeSetMidiLfoSpeed(int theVoice, float theSpeed)
{
    int value = (theSpeed + 1.0f) * 128.0f;

    SeSendAttrParam(theVoice, SE_SET_LFO_SPEED, RX_SND_CLAMP(value, 0, 0xFF));
}

void rxSndSeSetAllocGroup(int theVoice, int theGroup)
{
    if (theGroup >= 0) {
        SeSendAttrParam(theVoice, SE_SET_ALLOC_GROUP, RX_SND_CLAMP(theGroup, -1, 2));
    }
}

void rxSndSeSetVoiceGroup(int theVoice, int theGroup)
{
    if (theGroup >= 0) {
        SeSendAttrParam(theVoice, SE_SET_VOICE_GROUP, RX_SND_CLAMP(theGroup, -1, 126));
    }
}

void _SndSeInit(void)
{
    int i;

    gInfo.m_used = 0;
    gInfo.m_stopped = 0;
    gInfo.m_free = 0;
    gInfo.m_masterLeft = 0x80;
    gInfo.m_masterRight = 0x80;
    gInfo.m_defAllocGroup = -1;
    gInfo.m_defVoiceGroup = -1;
    for (i = 0; i < RX_SND_SE_MAX; i++) {
        gInfo.m_voices[i].m_id = i;
        gInfo.m_voices[i].m_next = gInfo.m_free;
        gInfo.m_free = &gInfo.m_voices[i];
    }
}

void _SndSeTerm(void)
{
}

void _SndSeProc(SndSeStatus *theStatus)
{
    SndSeVoice *voice;
    SndSeVoice *next;
    SndSeVoice **link;
    SndSeVoice *stopped;
    int i;
    int j;

    next = gInfo.m_used;
    while ((voice = next) != 0) {
        next = next->m_next;
        for (i = 0; i < theStatus->m_count; i++) {
            if (theStatus->m_voices[i].m_id == voice->m_id) {
                int status = theStatus->m_voices[i].m_status;

                voice->m_status = (voice->m_status & ~RX_SND_STATUS_PLAY) | (status & RX_SND_STATUS_PLAY);
                voice->m_status = (voice->m_status & ~RX_SND_STATUS_PAUSE) | (status & RX_SND_STATUS_PAUSE);
                if (!(voice->m_status & RX_SND_STATUS_PLAY)) {
                    voice->m_status |= RX_SND_STATUS_END;
                }
                if (!(status & RX_SND_STATUS_PLAY) && voice->m_hold == 0) {
                    rxSndSeStop(voice->m_id, 0);
                }
                break;
            }
        }
    }
    link = &gInfo.m_stopped;
    while ((stopped = *link) != 0) {
        int found = 0;

        for (j = 0; j < theStatus->m_count; j++) {
            if (theStatus->m_voices[j].m_id == stopped->m_id) {
                found = 1;
                break;
            }
        }
        if (!found) {
            *link = stopped->m_next;
            stopped->m_next = gInfo.m_free;
            gInfo.m_free = stopped;
        } else {
            link = &stopped->m_next;
        }
    }
}

int _SndSeGetMasterVolumeL(void)
{
    return gInfo.m_masterLeft;
}

int _SndSeGetMasterVolumeR(void)
{
    return gInfo.m_masterRight;
}
