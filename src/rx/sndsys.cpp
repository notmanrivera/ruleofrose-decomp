#include "include_asm.h"
#include "rx/rxsnd.h"
#include "rx/sndlocal.h"

typedef struct SndSysInfo {
    unsigned char m_debugMode;      // +0x00
    unsigned char m_unk1;           // +0x01
    unsigned char m_tick;           // +0x02
    unsigned char m_unk3;
    short m_volumeL;                // +0x04
    short m_volumeR;                // +0x06
    char m_unk8[0x34];
} SndSysInfo;

typedef struct SndModeParam {       // RX_SND_RPC_SET_MODE
    int m_item;                     // 0: debug, 1: tick, 2: output, 3-5: S/PDIF
    int m_value;
} SndModeParam;

typedef struct SndVoiceParam {      // RX_SND_RPC_VOICE_AUTO_ALLOC
    int m_voice;
    int m_enable;
} SndVoiceParam;

static int gThreadID = 0;

// 2^(n/12) for each semitone from -4 octaves to +4
static float gaNoteToPitch[98] = {
    0.062500, 0.066216, 0.070154, 0.074325, 0.078745, 0.083427, 0.088388, 0.093644,
    0.099213, 0.105112, 0.111362, 0.117984, 0.125000, 0.132433, 0.140308, 0.148651,
    0.157490, 0.166855, 0.176777, 0.187288, 0.198425, 0.210224, 0.222725, 0.235969,
    0.250000, 0.264866, 0.280616, 0.297302, 0.314980, 0.333710, 0.353553, 0.374577,
    0.396850, 0.420448, 0.445449, 0.471937, 0.500000, 0.529732, 0.561231, 0.594604,
    0.629961, 0.667420, 0.707107, 0.749154, 0.793701, 0.840896, 0.890899, 0.943874,
    1.000000, 1.059463, 1.122462, 1.189207, 1.259921, 1.334840, 1.414214, 1.498307,
    1.587401, 1.681793, 1.781797, 1.887749, 2.000000, 2.118926, 2.244924, 2.378414,
    2.519842, 2.669680, 2.828427, 2.996614, 3.174802, 3.363586, 3.563595, 3.775497,
    4.000000, 4.237852, 4.489848, 4.756828, 5.039684, 5.339359, 5.656854, 5.993228,
    6.349604, 6.727171, 7.127190, 7.550995, 8.000000, 8.4757045, 8.9796955, 9.513657,
    10.079368f, 10.678719f, 11.3137075, 11.986457f, 12.6992075, 13.454343f, 14.2543785, 15.101989f,
    16.000000f, 0.000000,
};

// 2^(n/1200) for each cent
static float gaCentToPitch[100] = {
    1.000000, 1.000578, 1.001156, 1.001734, 1.002313, 1.002892, 1.003472, 1.004052,
    1.004632, 1.005212, 1.005793, 1.006374, 1.006956, 1.007537, 1.008120, 1.008702,
    1.009285, 1.009868, 1.010451, 1.011035, 1.011619, 1.012204, 1.012789, 1.013374,
    1.013959, 1.014545, 1.015132, 1.015718, 1.016305, 1.016892, 1.017480, 1.018068,
    1.018656, 1.019244, 1.019833, 1.020423, 1.021012, 1.021602, 1.022192, 1.022783,
    1.023374, 1.023965, 1.024557, 1.025149, 1.025741, 1.026334, 1.026927, 1.027520,
    1.028114, 1.028708, 1.029302, 1.029897, 1.030492, 1.031087, 1.031683, 1.032279,
    1.032876, 1.033472, 1.034070, 1.034667, 1.035265, 1.035863, 1.036462, 1.037060,
    1.037660, 1.038259, 1.038859, 1.039459, 1.040060, 1.040661, 1.041262, 1.041864,
    1.042466, 1.043068, 1.043671, 1.044274, 1.044877, 1.045481, 1.046085, 1.046689,
    1.047294, 1.047899, 1.048505, 1.049111, 1.049717, 1.050323, 1.050930, 1.051537,
    1.052145, 1.052753, 1.053361, 1.053970, 1.054579, 1.055188, 1.055798, 1.056408,
    1.057018, 1.057629, 1.058240, 1.058851,
};

static void (*D_002DB958)(const char *theName) = 0;

static SndSysInfo gInfo;
static char gZeroBuffer[0x1000] __attribute__((aligned(64)));

void rxSndSysInit(void)
{
    _SndRpcInit();
    _SndSysInit();
    _SndIopInit();
    _SndSpuInit();
    _SndReverbInit();
    _SndFormatInit();
    _SndBgmInit();
    _SndSeInit();
    _SndPcmInit();
    _SndAdpcmInit();
}

void rxSndSysTerm(void)
{
    while (_SndRpcCall(RX_SND_RPC_TERM, 0, 0, 0, 0) != 0) {
    }
    _SndAdpcmTerm();
    _SndPcmTerm();
    _SndSeTerm();
    _SndBgmTerm();
    _SndFormatTerm();
    _SndReverbTerm();
    _SndSpuTerm();
    _SndIopTerm();
    _SndSysTerm();
    _SndRpcTerm();
}

void rxSndProc(void)
{
    void *bgm;
    void *se;
    void *pcm;
    void *adpcm;

    _SndRpcPacketFlush();
    _SndRpcPacketOpen(RX_SND_RPC_BGM_STATUS, 0x104, 0);
    bgm = _SndRpcPacketGetReceive();
    _SndRpcPacketClose();
    _SndRpcPacketOpen(RX_SND_RPC_SE_STATUS, 0x104, 0);
    se = _SndRpcPacketGetReceive();
    _SndRpcPacketClose();
    _SndRpcPacketOpen(RX_SND_RPC_PCM_STATUS, 0x184, 0);
    pcm = _SndRpcPacketGetReceive();
    _SndRpcPacketClose();
    _SndRpcPacketOpen(RX_SND_RPC_ADPCM_STATUS, 0x304, 0);
    adpcm = _SndRpcPacketGetReceive();
    _SndRpcPacketClose();
    _SndRpcPacketFlush();
    _SndBgmProc((SndBgmStatus *)bgm);
    _SndSeProc((SndSeStatus *)se);
    _SndPcmProc((SndPcmStatus *)pcm);
    _SndAdpcmProc((SndAdpcmStatus *)adpcm);
}

void rxSndSetOutputMode(int theStereo)
{
    SndModeParam param;

    param.m_item = 2;
    if (theStereo == 0) {
        param.m_value = 0;
    } else {
        param.m_value = 1;
    }
    _SndRpcCall(RX_SND_RPC_SET_MODE, 0, 0, &param, sizeof(param));
}

int rxSndSetDebugMode(int theMode)
{
    SndModeParam param;
    int old;

    old = gInfo.m_debugMode;
    gInfo.m_debugMode = theMode;
    param.m_item = 0;
    param.m_value = theMode;
    _SndRpcCall(RX_SND_RPC_SET_MODE, 0, 0, &param, sizeof(param));
    return old;
}

int rxSndGetDebugMode(void)
{
    return gInfo.m_debugMode;
}

void rxSndSetTickMode(int theHz)
{
    SndModeParam param;

    param.m_item = 1;
    if (theHz != 50) {
        param.m_value = 60;
    } else {
        param.m_value = 50;
    }
    _SndRpcCall(RX_SND_RPC_SET_MODE, 0, 0, &param, sizeof(param));
}

void rxSndSetSpdifMode(int theItem, int theValue)
{
    SndModeParam param;

    switch (theItem) {
    case 0:
        param.m_item = 3;
        param.m_value = theValue;
        break;
    case 1:
        param.m_item = 4;
        param.m_value = theValue;
        break;
    case 2:
        param.m_item = 5;
        param.m_value = theValue;
        break;
    default:
        return;
    }
    _SndRpcCall(RX_SND_RPC_SET_MODE, 0, 0, &param, sizeof(param));
}

void func_00238120(int theCore, int theRegister, int theValue)
{
    SndSpuSetParam *param;

    _SndRpcPacketOpen(RX_SND_RPC_SPU_SET, 0, sizeof(SndSpuSetParam));
    param = (SndSpuSetParam *)_SndRpcPacketGetSend();
    param->m_core = theCore;
    param->m_item = 1;
    param->m_u.m_pair[0] = theRegister;
    param->m_u.m_pair[1] = theValue;
    _SndRpcPacketClose();
}

void rxSndSetMasterVolume(int theLeft, int theRight)
{
    theLeft = theLeft < -0x80 ? -0x80 : theLeft > 0x7F ? 0x7F : theLeft;
    theRight = theRight < -0x80 ? -0x80 : theRight > 0x7F ? 0x7F : theRight;
    gInfo.m_volumeL = theLeft;
    gInfo.m_volumeR = theRight;
    rxSndBgmSetMasterVolume(_SndBgmGetMasterVolumeL(), _SndBgmGetMasterVolumeR());
    rxSndSeSetMasterVolume(_SndSeGetMasterVolumeL(), _SndSeGetMasterVolumeR());
    rxSndPcmSetMasterVolume(_SndPcmGetMasterVolumeL(), _SndPcmGetMasterVolumeR());
    rxSndAdpcmSetMasterVolume(_SndAdpcmGetMasterVolumeL(), _SndAdpcmGetMasterVolumeR());
}

int rxSndChangeThread(int theThread)
{
    int old = gThreadID;

    theThread = theThread < 0 ? 0 : theThread > 1 ? 1 : theThread;
    gThreadID = theThread;
    return old;
}

void rxSndVoiceGetAllEnvelope(int *theOut)
{
    int envelope[RX_SND_VOICE_MAX];
    int i;

    _SndRpcCall(RX_SND_RPC_VOICE_ENVELOPE, envelope, sizeof(envelope), 0, 0);
    for (i = 0; i < RX_SND_VOICE_MAX; i++) {
        theOut[i] = envelope[i];
    }
}

void rxSndVoiceGetAllInfo(int theItem, int *theOut)
{
    int info[RX_SND_VOICE_MAX];
    int item;
    int i;

    item = theItem;
    _SndRpcCall(RX_SND_RPC_VOICE_INFO, info, sizeof(info), &item, sizeof(item));
    for (i = 0; i < RX_SND_VOICE_MAX; i++) {
        theOut[i] = info[i];
    }
}

void rxSndVoiceEnableAutoAlloc(unsigned int theVoice, int theEnable)
{
    SndVoiceParam param;

    if (theVoice < RX_SND_VOICE_MAX) {
        param.m_voice = theVoice;
        param.m_enable = theEnable;
        _SndRpcCall(RX_SND_RPC_VOICE_AUTO_ALLOC, 0, 0, &param, sizeof(param));
    }
}

void rxSndVoiceGetAllStatus(int *theOut)
{
    int status[RX_SND_VOICE_MAX];
    int i;

    _SndRpcCall(RX_SND_RPC_VOICE_STATUS, status, sizeof(status), 0, 0);
    for (i = 0; i < RX_SND_VOICE_MAX; i++) {
        theOut[i] = status[i];
    }
}

float rxSndCentToPitch(int theCent)
{
    theCent = theCent < -4800 ? -4800 : theCent > 4800 ? 4800 : theCent;
    return gaNoteToPitch[(theCent + 4800) / 100] * gaCentToPitch[(theCent + 4800) % 100];
}

void _SndSysInit(void)
{
    gInfo.m_debugMode = 7;
    gInfo.m_unk1 = 1;
    gInfo.m_tick = 60;
    gInfo.m_volumeL = 0x80;
    gInfo.m_volumeR = 0x80;
}

void _SndSysTerm(void)
{
}

void _SndSysProc(void)
{
}

int _SndSysGetCurrentThread(void)
{
    return gThreadID;
}

int _SndSysGetMasterVolumeL(void)
{
    return gInfo.m_volumeL;
}

int _SndSysGetMasterVolumeR(void)
{
    return gInfo.m_volumeR;
}

void *_SndGetZeroBuffer(void)
{
    return gZeroBuffer;
}

void _SndDummy(void)
{
}

void func_00238500(void (*theFunc)(const char *theName))
{
    D_002DB958 = theFunc;
}

void func_00238510(const char *theName)
{
    if (D_002DB958 != 0) {
        D_002DB958(theName);
    }
}
