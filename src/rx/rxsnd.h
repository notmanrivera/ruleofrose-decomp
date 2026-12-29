// The RX library's sound functions (rxsnd.c, snd*.c). Function names are the
// original ones (notes/RX.md); prototypes are ours, from the code and from how
// the game calls them.
#ifndef RX_RXSND_H
#define RX_RXSND_H

#include "target.h"

#ifdef __cplusplus
extern "C" {
#endif

// rxsnd.c
void rxSndInit(void);
void rxSndTerm(void);

// sndsys.c
void rxSndSysInit(void);
void rxSndSysTerm(void);
void rxSndProc(void);                       // once a frame
void rxSndSetOutputMode(int theStereo);     // 0: mono
int rxSndSetDebugMode(int theMode);         // returns the former one
int rxSndGetDebugMode(void);
void rxSndSetTickMode(int theHz);           // 50, or else 60
void rxSndSetSpdifMode(int theItem, int theValue);
void func_00238120(int theHandle, int theItem, int theValue);
void rxSndSetMasterVolume(int theLeft, int theRight);   // -0x80 to 0x7F
int rxSndChangeThread(int theThread);       // returns the former one
void rxSndVoiceGetAllEnvelope(int *theOut); // 48 voices
void rxSndVoiceGetAllInfo(int theItem, int *theOut);
void rxSndVoiceEnableAutoAlloc(unsigned int theVoice, int theEnable);
void rxSndVoiceGetAllStatus(int *theOut);
float rxSndCentToPitch(int theCent);        // -4800 to 4800; 1.0: 0

// sndiop.c: the IOP's memory. An address there is an int.
typedef int (*RXSndIopMallocFunc)(int theSize);
typedef void (*RXSndIopFreeFunc)(int theAddress);
int rxSndIopMallocDirect(int theSize);      // 0: no memory
int rxSndIopMallocRDirect(int theSize);     // from the end of the heap
void rxSndIopFreeDirect(int theAddress);
void rxSndIopSetMallocFunc(RXSndIopMallocFunc theFunc);     // 0: rxSndIopMallocDirect
void rxSndIopSetMallocRFunc(RXSndIopMallocFunc theFunc);
void rxSndIopSetFreeFunc(RXSndIopFreeFunc theFunc);
int rxSndIopMalloc(int theSize);
int rxSndIopMallocR(int theSize);
void rxSndIopFree(int theAddress);
int func_002387B8(int theAddress, const void *theData, int theSize);
int func_002389C8(void *theOut, int theAddress, int theSize);
int rxSndIopClear(int theAddress, int theSize);
int rxSndIopWriteMalloc(void *theData, int theSize);
int rxSndIopGetFreeSize(void);
int rxSndIopGetRunFreeSize(void);
void rxSndIopMemCopy(int theOut, int theIn, int theSize);   // both in the IOP

// sndreverb.c. theCore: the SPU2's 0 or 1.
void rxSndReverbSetTypeCore(int theCore, int theType);      // 0 to 9
void rxSndReverbSetDepthCore(int theCore, int theLeft, int theRight);
void rxSndReverbSetFeedbackCore(int theCore, int theValue);
void rxSndReverbSetDelayTimeCore(int theCore, int theValue);
void rxSndReverbSetType(int theType);
void rxSndReverbSetDepth(int theLeft, int theRight);
void rxSndReverbSetFeedback(int theValue);
void rxSndReverbSetDelayTime(int theValue);

// sndspu.c: the SPU2's memory. A block is a part of it with its own limits.
typedef int (*RXSndSpuMallocFunc)(int theSize);
typedef void (*RXSndSpuFreeFunc)(int theAddress);
int rxSndSpuBlockRegist(int theBlock, unsigned int theAddress, unsigned int theSize);     // below 0: a free one
void rxSndSpuBlockRelease(int theBlock);
int rxSndSpuSetBlock(int theBlock);         // this thread's; -1: all; returns the former one
int rxSndSpuGetBlock(void);
int rxSndSpuMallocDirect(int theSize);
int rxSndSpuMallocRDirect(int theSize);     // from the end
void rxSndSpuFreeDirect(int theAddress);
void rxSndSpuSetMallocFunc(RXSndSpuMallocFunc theFunc);     // 0: rxSndSpuMallocDirect
void rxSndSpuSetMallocRFunc(RXSndSpuMallocFunc theFunc);
void rxSndSpuSetFreeFunc(RXSndSpuFreeFunc theFunc);
int rxSndSpuMalloc(int theSize);
int rxSndSpuMallocR(int theSize);
void rxSndSpuFree(int theAddress);
int rxSndSpuWrite(int theAddress, void *theData, int theSize);      // all these return a transfer's number
int rxSndSpuRead(int theAddress, void *theOut, int theSize);
int rxSndSpuIopWrite(int theAddress, int theIopData, int theSize);
int rxSndSpuIopRead(int theAddress, int theIopOut, int theSize);
int rxSndSpuClear(int theAddress, int theSize);
int rxSndSpuSync(int theTransfer, int theWait);     // 0: done
int rxSndSpuGetFreeSize(void);
int rxSndSpuGetRunFreeSize(void);

// sndformat.c: an XVAB (a bank of instruments: a header for the IOP and a body
// for the SPU2) and an XSEQ (a sequence for one).
int rxSndXVabOpen(int theVab, void *theData, int theIopAddress, int theSpuAddress);     // addresses 0: allocates
int rxSndXVabClose(int theVab, int theWait);        // 1: still in use
int rxSndXVabOpenSync(int theVab, int theWait);     // 0: the body has arrived
int rxSndXVabGetIopHeaderAddr(int theVab);
int rxSndXVabGetSpuBodyAddr(int theVab);
void *rxSndXVabGetHeaderPtr(void *theData);
int rxSndXVabGetHeaderSize(void *theData);
void *rxSndXVabGetBodyPtr(void *theData);
int rxSndXVabGetBodySize(void *theData);
int rxSndXSeqOpen(int theSeq, void *theData, int theIopAddress);
int rxSndXSeqClose(int theSeq, int theWait);
void rxSndXSeqSetBank(int theSeq, int theBank, int theVab);
int rxSndXSeqGetIopDataAddr(int theSeq);
int rxSndXSeqGetSize(void *theData);

// sndbgm.c: the sequences; sndse.c: the notes. Volumes go from -0x80 to 0x80;
// a status has bit 0 in use, 1 playing, 2 ended and 3 paused. theHold 0: the
// voice frees itself at its end.
void rxSndBgmSetMasterVolume(int theLeft, int theRight);
int rxSndBgmPlay(int theBgm, int theLeft, int theRight, int theHold);   // the voice; -1: none
void rxSndBgmStop(int theVoice, int theFade);
void rxSndBgmStopAll(int theFade);
void rxSndBgmPause(int theVoice, int thePause, int theFade);
int rxSndBgmGetStatus(int theVoice);
int func_0023B5E8(int theVoice);            // the driver's position
void rxSndBgmSetChannelVolume(int theVoice, int theChannel, int theLeft, int theRight);
void rxSndBgmSetTrackVolume(int theVoice, int theTrack, int theLeft, int theRight);
void rxSndBgmSetReverb(int theVoice, int theReverb);
void rxSndBgmSetVolume(int theVoice, int theLeft, int theRight);
void rxSndBgmSetPitch(int theVoice, float thePitch);
void rxSndBgmSetSpeed(int theVoice, float theSpeed);
void func_0023BAE0(int theVoice, int theValue);     // sets the driver's item 6

void rxSndSeSetMasterVolume(int theLeft, int theRight);
void rxSndSeSetDefAllocGroup(int theGroup);     // -1: none, to 2
void rxSndSeSetDefVoiceGroup(int theGroup);     // -1: none, to 126
int rxSndSePlay(int theVab, int theProgram, int theTone, int theLeft, int theRight, int theHold);
int rxSndSePlayNote(int theVab, int theProgram, int theNote, int theLeft, int theRight, int theHold);
void rxSndSeStop(int theVoice, int theFade);
void rxSndSeStopAll(int theFade);
int rxSndSeGetStatus(int theVoice);
void rxSndSePause(int theVoice, int thePause, int theFade);
void rxSndSeSetReverb(int theVoice, int theReverb);
void rxSndSeSetVolume(int theVoice, int theLeft, int theRight);
void rxSndSeSetPitch(int theVoice, float thePitch);
void rxSndSeSetSpeed(int theVoice, float theSpeed);
void rxSndSeSetMidiVelocity(int theVoice, int theValue);        // 0 to 128, like the next three
void rxSndSeSetMidiPan(int theVoice, int theValue);
void rxSndSeSetMidiPitchBend(int theVoice, int theValue);
void rxSndSeSetMidiLfoDepth(int theVoice, int theValue);
void rxSndSeSetMidiLfoSpeed(int theVoice, float theSpeed);      // -1 to 1
void rxSndSeSetAllocGroup(int theVoice, int theGroup);
void rxSndSeSetVoiceGroup(int theVoice, int theGroup);

enum RX_SND_PCM_MODE {
    RX_SND_PCM_MONO = 0,
    RX_SND_PCM_STEREO = 1,          // the two sides apart
    RX_SND_PCM_INTERLEAVED = 2,
    RX_SND_PCM_PROTECTED = 3        // interleaved; silence is the protect code
};

typedef void (*RXSndPcmCallback)(int thePcm, void *theData);

void rxSndPcmSetMasterVolume(int theLeft, int theRight);
void rxSndPcmSetMasterReverb(int theEnable);
void func_0023CBF8(int theEnable);
void func_0023CC68(int theValue);
int rxSndPcmOpen(int theMode, int theBuffer, int theBlocks);    // theBuffer: IOP memory, 0: get it
void rxSndPcmClose(int thePcm);
void rxSndPcmCloseAll(void);
int rxSndPcmGetStatus(int thePcm);
int rxSndPcmGetFreeSize(int thePcm);
int rxSndPcmWrite(int thePcm, const void *theLeft, const void *theRight, int theSize);
void rxSndPcmWriteTerm(int thePcm);
// theFunc is called when theOffset bytes more than those written have played.
int rxSndPcmRegistCallback(int thePcm, int theOffset, RXSndPcmCallback theFunc, void *theData);
void *rxSndPcmSetData(int thePcm, void *theData);
void *rxSndPcmGetData(int thePcm);
void rxSndPcmSetProtectCode(int thePcm, int theCode);
void rxSndPcmPause(int thePcm, int thePause);
void rxSndPcmSetVolume(int thePcm, int theLeft, int theRight);

enum RX_SND_ADPCM_MODE {
    RX_SND_ADPCM_MONO = 0,
    RX_SND_ADPCM_STEREO = 1,            // the two sides apart
    RX_SND_ADPCM_INTERLEAVED = 2,       // 16 bytes of each side in turn
    RX_SND_ADPCM_MULTI = 0x01000000     // or the number of channels, in turn too
};

typedef void (*RXSndAdpcmCallback)(int theAdpcm, void *theData);

void rxSndAdpcmSetMasterVolume(int theLeft, int theRight);
void rxSndAdpcmSetDefAllocGroup(int theGroup);      // 0 to 2
void rxSndAdpcmSetDefVoiceGroup(int theGroup);      // 0 to 127
// The buffers' addresses 0: gets them. Their sizes are in KB, for one channel.
int rxSndAdpcmOpen(int theMode, int theRate, int theIopBuffer, int theIopSize, int theSpuBuffer, int theSpuSize);
int rxSndAdpcmOpenPriority(int theMode, int theRate, int theIopBuffer, int theIopSize, int theSpuBuffer, int theSpuSize,
                           int thePriority);
void rxSndAdpcmClose(int theAdpcm);
void rxSndAdpcmCloseAll(void);
int rxSndAdpcmGetStatus(int theAdpcm);
int rxSndAdpcmGetFreeSize(int theAdpcm);
int rxSndAdpcmWrite(int theAdpcm, const void *theLeft, const void *theRight, int theSize);
void rxSndAdpcmWriteTerm(int theAdpcm);
// theFunc is called when theOffset bytes more than those written have played.
int rxSndAdpcmRegistCallback(int theAdpcm, int theOffset, RXSndAdpcmCallback theFunc, void *theData);
void *rxSndAdpcmSetData(int theAdpcm, void *theData);
void *rxSndAdpcmGetData(int theAdpcm);
void rxSndAdpcmPause(int theAdpcm, int thePause);
void rxSndAdpcmSetReverb(int theAdpcm, int theReverb);
void rxSndAdpcmSetVolume(int theAdpcm, int theLeft, int theRight);
void func_0023F1D8(int theAdpcm, int theChannel, int theLeft, int theRight);    // one channel's volume
void rxSndAdpcmSetPitch(int theAdpcm, float thePitch);
void rxSndAdpcmSetVoice(int theAdpcm, int theChannel, int theVoice);
void func_0023F470(int theAdpcm, int theGroup);     // sets the alloc group
void func_0023F538(int theAdpcm, int theGroup);     // sets the voice group
u_long64 func_0023F600(int theAdpcm);          // bytes played

#ifdef __cplusplus
}
#endif

#endif
