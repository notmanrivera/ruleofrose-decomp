// What the RX library's sound layer (rxsnd.c, snd*.c, rpcclient.c) shares
// between its own files. Function names are the original ones (notes/RX.md);
// prototypes are ours, from the code.
#ifndef RX_SNDLOCAL_H
#define RX_SNDLOCAL_H

#ifdef __cplusplus
extern "C" {
#endif

// The streams and the sequencer run through the IOP driver RXSNDDRV.IRX; these
// are its RPC commands (rule-of-rose-recomp and the code that sends them).
enum {
    RX_SND_RPC_TERM = 0x11,
    RX_SND_RPC_IOP_MALLOC = 0x20,           // a SndIopMallocParam
    RX_SND_RPC_IOP_FREE = 0x21,             // an address
    RX_SND_RPC_IOP_FREE_SIZE = 0x22,        // 1: all of it, 2: the longest run
    RX_SND_RPC_IOP_COPY = 0x23,             // a SndIopCopyParam
    RX_SND_RPC_SET_MODE = 0x30,             // a SndModeParam
    RX_SND_RPC_SPU_SET = 0x31,              // a SndSpuSetParam
    RX_SND_RPC_REVERB = 0x32,               // a SndReverbParam
    RX_SND_RPC_PACKETS = 0x200,             // several commands in one
    RX_SND_RPC_SPU_TRANSFER = 0x40,         // a SndSpuParam
    RX_SND_RPC_SPU_SYNC = 0x41,             // a transfer's number
    RX_SND_RPC_XVAB_OPEN = 0x50,
    RX_SND_RPC_XVAB_CLOSE = 0x51,           // its number; 1: still in use
    RX_SND_RPC_XSEQ_OPEN = 0x60,
    RX_SND_RPC_XSEQ_CLOSE = 0x61,
    RX_SND_RPC_XSEQ_SET_BANK = 0x63,        // a SndXSeqBankParam
    RX_SND_RPC_BGM_PLAY = 0x70,             // a SndBgmPlayParam
    RX_SND_RPC_BGM_SET = 0x71,              // a SndVoiceSetParam
    RX_SND_RPC_BGM_STATUS = 0x72,           // returns a SndBgmStatus
    RX_SND_RPC_BGM_SET_CHANNEL = 0x73,      // a SndBgmTrackParam
    RX_SND_RPC_BGM_SET_TRACK = 0x74,
    RX_SND_RPC_SE_PLAY = 0x80,              // a SndSePlayParam
    RX_SND_RPC_SE_PLAY_NOTE = 0x81,
    RX_SND_RPC_SE_SET = 0x82,               // a SndVoiceSetParam
    RX_SND_RPC_SE_STATUS = 0x83,            // returns a SndSeStatus
    RX_SND_RPC_VOICE_ENVELOPE = 0x90,
    RX_SND_RPC_VOICE_AUTO_ALLOC = 0x91,
    RX_SND_RPC_VOICE_STATUS = 0x92,
    RX_SND_RPC_VOICE_INFO = 0x93,
    RX_SND_RPC_ADPCM_OPEN = 0xA0,           // a SndAdpcmOpenParam
    RX_SND_RPC_ADPCM_WRITE = 0xA1,          // a SndAdpcmWriteParam
    RX_SND_RPC_ADPCM_SET = 0xA2,            // a SndAdpcmSetParam
    RX_SND_RPC_ADPCM_STATUS = 0xA3,         // returns a SndAdpcmStatus
    RX_SND_RPC_ADPCM_SET_CHANNEL = 0xA4,    // a SndAdpcmChannelParam
    RX_SND_RPC_PCM_OPEN = 0xB0,             // a SndPcmOpenParam
    RX_SND_RPC_PCM_WRITE = 0xB1,            // a SndPcmWriteParam
    RX_SND_RPC_PCM_SET = 0xB2,              // a SndPcmSetParam
    RX_SND_RPC_PCM_STATUS = 0xB3,           // returns a SndPcmStatus
    RX_SND_RPC_PCM_UNKB4 = 0xB4
};

#define RX_SND_VOICE_MAX 48

#define RX_SND_BGM_MAX 32
#define RX_SND_SE_MAX 64

#define RX_SND_CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : (v) > (hi) ? (hi) : (v))

// The bits of a voice's status
enum {
    RX_SND_STATUS_USED = 1,
    RX_SND_STATUS_PLAY = 2,
    RX_SND_STATUS_END = 4,
    RX_SND_STATUS_PAUSE = 8
};

// What a SndVoiceSetParam sets
enum {
    RX_SND_SET_STOP = 0,                    // 1: fade out, 2: at once
    RX_SND_SET_PAUSE = 1,                   // 0: go on, or as RX_SND_SET_STOP
    RX_SND_SET_REVERB = 2,
    RX_SND_SET_VOLUME = 3,
    RX_SND_SET_PITCH = 4,                   // 0x1000 is 1.0
    RX_SND_SET_SPEED = 5
};

typedef struct SndVoiceSetParam {
    int m_id;                       // +0x00
    int m_item;                     // +0x04
    union {
        int m_value;
        short m_volume[2];
    } m_u;                          // +0x08
} SndVoiceSetParam;

typedef struct SndSpuSetParam {     // RX_SND_RPC_SPU_SET
    int m_core;                     // +0x00
    int m_item;                     // +0x04: 0: the mixer (SPU2's MMIX), 1: a register, 2: two volumes
    union {
        int m_value;
        short m_pair[2];
    } m_u;                          // +0x08
} SndSpuSetParam;

typedef struct SndVoiceStatus {     // one voice in the driver's answers
    unsigned char m_id;             // +0x00
    unsigned char m_status;         // +0x01
    char m_unk2[2];                 // +0x02
} SndVoiceStatus;

typedef struct SndBgmStatus {       // RX_SND_RPC_BGM_STATUS's answer
    SndVoiceStatus m_voices[RX_SND_BGM_MAX];    // +0x000
    int m_positions[RX_SND_BGM_MAX];            // +0x080
    int m_count;                                // +0x100
} SndBgmStatus;

typedef struct SndSeStatus {        // RX_SND_RPC_SE_STATUS's
    SndVoiceStatus m_voices[RX_SND_SE_MAX];     // +0x000
    int m_count;                                // +0x100
} SndSeStatus;

#define RX_SND_PCM_MAX 32

typedef struct SndPcmStreamStatus {     // one stream in the driver's answer
    unsigned char m_id;             // +0x00
    unsigned char m_status;         // +0x01
    short m_blocks;                 // +0x02: waiting to be played
    int m_block;                    // +0x04: where it plays
    int m_offset;                   // +0x08
} SndPcmStreamStatus;

typedef struct SndPcmStatus {       // RX_SND_RPC_PCM_STATUS's answer
    SndPcmStreamStatus m_streams[RX_SND_PCM_MAX];   // +0x000
    int m_count;                                    // +0x180
} SndPcmStatus;

#define RX_SND_ADPCM_MAX 48

typedef struct SndCount {           // of bytes, 64 bits
    unsigned int m_high;            // +0x00
    unsigned int m_low;             // +0x04
} SndCount;

typedef struct SndAdpcmStreamStatus {   // one stream in the driver's answer
    unsigned char m_id;             // +0x00
    unsigned char m_status;         // +0x01
    int m_free;                     // +0x04: room in the IOP buffer
    SndCount m_played;              // +0x08
} SndAdpcmStreamStatus;

typedef struct SndAdpcmStatus {     // RX_SND_RPC_ADPCM_STATUS's answer
    SndAdpcmStreamStatus m_streams[RX_SND_ADPCM_MAX];   // +0x000
    int m_count;                                        // +0x300
} SndAdpcmStatus;

// sndsys.c
void _SndSysInit(void);
void _SndSysTerm(void);
void _SndSysProc(void);
int _SndSysGetCurrentThread(void);
int _SndSysGetMasterVolumeL(void);
int _SndSysGetMasterVolumeR(void);
void *_SndGetZeroBuffer(void);
void _SndDummy(void);
void func_00238500(void (*theFunc)(const char *theName));   // sets what func_00238510 calls
void func_00238510(const char *theName);

// rpcclient.c
void _SndRpcInit(void);
void _SndRpcTerm(void);
// Calls the driver: theSend (theSendSize bytes) goes, theReceive
// (theReceiveSize bytes) comes back.
int _SndRpcCall(int theCommand, void *theReceive, int theReceiveSize, const void *theSend, int theSendSize);
void _SndRpcPacketOpen(int theCommand, int theReceiveSize, int theSendSize);
void *_SndRpcPacketGetReceive(void);
void *_SndRpcPacketGetSend(void);
void _SndRpcPacketClose(void);
void _SndRpcPacketFlush(void);

// sndiop.c, sndspu.c, sndreverb.c, sndformat.c
void _SndIopInit(void);
void _SndIopTerm(void);
void _SndSpuInit(void);
void _SndSpuTerm(void);
void _SndReverbInit(void);
void _SndReverbTerm(void);
void _SndFormatInit(void);
void _SndFormatTerm(void);

// sndbgm.c, sndse.c, sndpcm.c, sndadpcm.c. The *Proc functions read the state
// that the driver sent back.
void _SndBgmInit(void);
void _SndBgmTerm(void);
void _SndBgmProc(SndBgmStatus *theStatus);
int _SndBgmGetMasterVolumeL(void);
int _SndBgmGetMasterVolumeR(void);
void _SndSeInit(void);
void _SndSeTerm(void);
void _SndSeProc(SndSeStatus *theStatus);
int _SndSeGetMasterVolumeL(void);
int _SndSeGetMasterVolumeR(void);
void _SndPcmInit(void);
void _SndPcmTerm(void);
void _SndPcmProc(SndPcmStatus *theStatus);
int _SndPcmGetMasterVolumeL(void);
int _SndPcmGetMasterVolumeR(void);
void _SndAdpcmInit(void);
void _SndAdpcmTerm(void);
void _SndAdpcmProc(SndAdpcmStatus *theStatus);
int _SndAdpcmGetMasterVolumeL(void);
int _SndAdpcmGetMasterVolumeR(void);

#ifdef __cplusplus
}
#endif

#endif
