// Sony libscf (SDK 3.0): the console's settings. Reconstructed from the game's
// machine code; function names come from tools/sce_symbols.py, the types are ours.
#ifndef SDK_LIBSCF_H
#define SDK_LIBSCF_H

#include "sdk/libcdvd.h"

// The settings a development machine takes instead of the console's.
typedef struct {
    short m_timeZone;               // +0x00: minutes
    unsigned char m_aspect;         // +0x02
    unsigned char m_dateNotation;   // +0x03
    unsigned char m_language;       // +0x04
    unsigned char m_spdif;          // +0x05
    unsigned char m_summerTime;     // +0x06
    unsigned char m_timeNotation;   // +0x07
} sceScfT10kConfig;                 // 0x08

#ifdef __cplusplus
extern "C" {
#endif

int sceScfGetLanguage(void);
void sceScfSetT10kConfig(sceScfT10kConfig *config);
int sceScfGetAspect(void);
int sceScfGetSpdif(void);
int sceScfGetTimeZone(void);
int sceScfGetDateNotation(void);
int sceScfGetSummerTime(void);
int sceScfGetTimeNotation(void);
void sceScfGetGMTfromRTC(sceCdCLOCK *clock);
void sceScfGetLocalTimefromRTC(sceCdCLOCK *clock);

#ifdef __cplusplus
}
#endif

#endif
