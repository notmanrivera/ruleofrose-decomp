// The mixer's two halves: rxsnd.cpp has the streams and the output, rxsndse.cpp
// the sound effects.
#ifndef RXSND_H
#define RXSND_H

#include <stdint.h>

namespace ror {

const int kSoundRate = 48000;

extern int g_system_volume[2];      // rxSndSetMasterVolume, 0x80: full

// One 16-byte block of the SPU's ADPCM: 28 samples. theHistory: the last two.
void adpcm_block(const uint8_t *theBlock, int theHistory[2], int16_t theOut[28]);

void effects_mix(float *theOut, int theCount);  // adds theCount stereo samples

}  // namespace ror

#endif
