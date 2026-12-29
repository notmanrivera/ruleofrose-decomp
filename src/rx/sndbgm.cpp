#include "include_asm.h"
#include "sdk/stdio.h"
#include "rx/rxsnd.h"
#include "rx/sndlocal.h"

typedef struct SndBgmVoice {
    struct SndBgmVoice *m_next;     // +0x00
    int m_id;                       // +0x04
    int m_status;                   // +0x08: RX_SND_STATUS_*
    int m_hold;                     // +0x0C: 0: rxSndBgmStop at its end
    int m_position;                 // +0x10: the driver's
    short m_left;                   // +0x14
    short m_right;                  // +0x16
} SndBgmVoice;

typedef struct SndBgmInfo {
    SndBgmVoice m_voices[RX_SND_BGM_MAX];   // +0x000
    SndBgmVoice *m_used;                    // +0x300
    SndBgmVoice *m_stopped;                 // +0x304: here until the driver forgets them
    SndBgmVoice *m_free;                    // +0x308
    short m_masterLeft;                     // +0x30C
    short m_masterRight;                    // +0x30E
} SndBgmInfo;

typedef struct SndBgmPlayParam {    // RX_SND_RPC_BGM_PLAY
    int m_id;
    int m_bgm;
} SndBgmPlayParam;

typedef struct SndBgmTrackParam {   // RX_SND_RPC_BGM_SET_CHANNEL and _TRACK
    unsigned char m_id;
    char m_track;
    int m_item;
    short m_volume[2];
} SndBgmTrackParam;

static SndBgmInfo gInfo;

void rxSndBgmSetMasterVolume(int theLeft, int theRight)
{
    SndBgmVoice *voice;

    theLeft = RX_SND_CLAMP(theLeft, -0x80, 0x80);
    theRight = RX_SND_CLAMP(theRight, -0x80, 0x80);
    gInfo.m_masterLeft = theLeft;
    gInfo.m_masterRight = theRight;
    for (voice = gInfo.m_used; voice != 0; voice = voice->m_next) {
        rxSndBgmSetVolume(voice->m_id, voice->m_left, voice->m_right);
    }
}

int rxSndBgmPlay(int theBgm, int theLeft, int theRight, int theHold)
{
    SndBgmVoice *voice = gInfo.m_free;
    SndBgmPlayParam *param;

    if (voice == 0) {
        if (rxSndGetDebugMode() & 4) {
            printf("rxsnd : can't allocate BGM slot ( BGM ID '%d' )\n", theBgm);
        }
        return -1;
    }
    voice->m_status = RX_SND_STATUS_USED | RX_SND_STATUS_PLAY;
    voice->m_hold = theHold;
    voice->m_left = theLeft;
    voice->m_right = theRight;
    gInfo.m_free = voice->m_next;
    voice->m_next = gInfo.m_used;
    gInfo.m_used = voice;
    _SndRpcPacketOpen(RX_SND_RPC_BGM_PLAY, 0, sizeof(SndBgmPlayParam));
    param = (SndBgmPlayParam *)_SndRpcPacketGetSend();
    param->m_id = voice->m_id;
    param->m_bgm = theBgm;
    _SndRpcPacketClose();
    rxSndBgmSetVolume(voice->m_id, theLeft, theRight);
    return voice->m_id;
}

void rxSndBgmStop(int theVoice, int theFade)
{
    SndBgmVoice **link;
    SndBgmVoice *voice;

    func_00238510("rxSndBgmStop");
    for (link = &gInfo.m_used; (voice = *link) != 0; link = &voice->m_next) {
        if (voice->m_id == theVoice) {
            SndVoiceSetParam *param;

            _SndRpcPacketOpen(RX_SND_RPC_BGM_SET, 0, sizeof(SndVoiceSetParam));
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

void rxSndBgmStopAll(int theFade)
{
    int i;

    for (i = 0; i < RX_SND_BGM_MAX; i++) {
        rxSndBgmStop(i, theFade);
    }
}

void rxSndBgmPause(int theVoice, int thePause, int theFade)
{
    if (theVoice >= 0 && theVoice < RX_SND_BGM_MAX) {
        SndBgmVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;

            _SndRpcPacketOpen(RX_SND_RPC_BGM_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_PAUSE;
            if (thePause) {
                if (theFade) {
                    param->m_u.m_value = 1;
                } else {
                    param->m_u.m_value = 2;
                }
            } else {
                param->m_u.m_value = 0;
            }
            _SndRpcPacketClose();
        }
    }
}

int rxSndBgmGetStatus(int theVoice)
{
    if (theVoice < 0 || theVoice >= RX_SND_BGM_MAX || !(gInfo.m_voices[theVoice].m_status & RX_SND_STATUS_USED)) {
        return 0;
    }
    return gInfo.m_voices[theVoice].m_status;
}

int func_0023B5E8(int theVoice)
{
    SndBgmVoice *voice;

    if (theVoice < 0 || theVoice >= RX_SND_BGM_MAX
        || !((voice = &gInfo.m_voices[theVoice])->m_status & RX_SND_STATUS_USED)) {
        return 0;
    }
    return voice->m_position;
}

void rxSndBgmSetChannelVolume(int theVoice, int theChannel, int theLeft, int theRight)
{
    SndBgmVoice *voice = &gInfo.m_voices[theVoice];

    if (theVoice >= 0 && theVoice < RX_SND_BGM_MAX && (voice->m_status & RX_SND_STATUS_USED)) {
        SndBgmTrackParam *param;

        _SndRpcPacketOpen(RX_SND_RPC_BGM_SET_CHANNEL, 0, sizeof(SndBgmTrackParam));
        param = (SndBgmTrackParam *)_SndRpcPacketGetSend();
        param->m_id = voice->m_id;
        param->m_track = theChannel;
        param->m_item = RX_SND_SET_VOLUME;
        param->m_volume[0] = theLeft;
        param->m_volume[1] = theRight;
        _SndRpcPacketClose();
    }
}

void rxSndBgmSetTrackVolume(int theVoice, int theTrack, int theLeft, int theRight)
{
    SndBgmVoice *voice = &gInfo.m_voices[theVoice];

    if (theVoice >= 0 && theVoice < RX_SND_BGM_MAX && (voice->m_status & RX_SND_STATUS_USED)) {
        SndBgmTrackParam *param;

        _SndRpcPacketOpen(RX_SND_RPC_BGM_SET_TRACK, 0, sizeof(SndBgmTrackParam));
        param = (SndBgmTrackParam *)_SndRpcPacketGetSend();
        param->m_id = voice->m_id;
        param->m_track = theTrack;
        param->m_item = RX_SND_SET_VOLUME;
        param->m_volume[0] = theLeft;
        param->m_volume[1] = theRight;
        _SndRpcPacketClose();
    }
}

void rxSndBgmSetReverb(int theVoice, int theReverb)
{
    if (theVoice >= 0 && theVoice < RX_SND_BGM_MAX) {
        SndBgmVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;

            _SndRpcPacketOpen(RX_SND_RPC_BGM_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_REVERB;
            param->m_u.m_value = theReverb;
            _SndRpcPacketClose();
        }
    }
}

void rxSndBgmSetVolume(int theVoice, int theLeft, int theRight)
{
    if (theVoice >= 0 && theVoice < RX_SND_BGM_MAX) {
        SndBgmVoice *voice = &gInfo.m_voices[theVoice];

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
            _SndRpcPacketOpen(RX_SND_RPC_BGM_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_VOLUME;
            param->m_u.m_volume[0] = left;
            param->m_u.m_volume[1] = right;
            _SndRpcPacketClose();
        }
    }
}

void rxSndBgmSetPitch(int theVoice, float thePitch)
{
    if (theVoice >= 0 && theVoice < RX_SND_BGM_MAX) {
        SndBgmVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;
            int value = thePitch * 4096.0f;

            _SndRpcPacketOpen(RX_SND_RPC_BGM_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_PITCH;
            param->m_u.m_value = value;
            _SndRpcPacketClose();
        }
    }
}

void rxSndBgmSetSpeed(int theVoice, float theSpeed)
{
    if (theVoice >= 0 && theVoice < RX_SND_BGM_MAX) {
        SndBgmVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;
            int value = theSpeed * 4096.0f;

            _SndRpcPacketOpen(RX_SND_RPC_BGM_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = RX_SND_SET_SPEED;
            param->m_u.m_value = value;
            _SndRpcPacketClose();
        }
    }
}

void func_0023BAE0(int theVoice, int theValue)
{
    if (theVoice >= 0 && theVoice < RX_SND_BGM_MAX) {
        SndBgmVoice *voice = &gInfo.m_voices[theVoice];

        if (voice->m_status & RX_SND_STATUS_USED) {
            SndVoiceSetParam *param;

            _SndRpcPacketOpen(RX_SND_RPC_BGM_SET, 0, sizeof(SndVoiceSetParam));
            param = (SndVoiceSetParam *)_SndRpcPacketGetSend();
            param->m_id = voice->m_id;
            param->m_item = 6;
            param->m_u.m_value = theValue;
            _SndRpcPacketClose();
        }
    }
}

void _SndBgmInit(void)
{
    int i;

    gInfo.m_used = 0;
    gInfo.m_stopped = 0;
    gInfo.m_free = 0;
    gInfo.m_masterLeft = 0x80;
    gInfo.m_masterRight = 0x80;
    for (i = 0; i < RX_SND_BGM_MAX; i++) {
        gInfo.m_voices[i].m_id = i;
        gInfo.m_voices[i].m_next = gInfo.m_free;
        gInfo.m_free = &gInfo.m_voices[i];
    }
}

void _SndBgmTerm(void)
{
}

void _SndBgmProc(SndBgmStatus *theStatus)
{
    SndBgmVoice *voice;
    SndBgmVoice *next;
    SndBgmVoice **link;
    SndBgmVoice *stopped;
    int i;
    int j;

    next = gInfo.m_used;
    while ((voice = next) != 0) {
        next = next->m_next;
        for (i = 0; i < theStatus->m_count; i++) {
            int id = theStatus->m_voices[i].m_id;

            if (id == voice->m_id) {
                int status = theStatus->m_voices[i].m_status;

                voice->m_status = (voice->m_status & ~RX_SND_STATUS_PLAY) | (status & RX_SND_STATUS_PLAY);
                voice->m_status = (voice->m_status & ~RX_SND_STATUS_PAUSE) | (status & RX_SND_STATUS_PAUSE);
                voice->m_status = (voice->m_status & ~RX_SND_STATUS_END) | (status & RX_SND_STATUS_END);
                voice->m_position = theStatus->m_positions[i];
                if ((status & RX_SND_STATUS_END) && voice->m_hold == 0) {
                    rxSndBgmStop(id, 0);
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

int _SndBgmGetMasterVolumeL(void)
{
    return gInfo.m_masterLeft;
}

int _SndBgmGetMasterVolumeR(void)
{
    return gInfo.m_masterRight;
}
