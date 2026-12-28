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

// What the SPU makes of four samples in a row at thePart (0 to 1) of the way
// from the second to the third: its Gaussian filter, which softens the high
// notes even at pitch 1.
extern const int16_t g_spu_filter[512];
inline float spu_between(float a, float b, float c, float d, float thePart)
{
    const int i = (int)(thePart * 256) & 0xFF;
    return (a * g_spu_filter[0xFF - i] + b * g_spu_filter[0x1FF - i] + c * g_spu_filter[0x100 + i] + d * g_spu_filter[i]) / 32768;
}

void effects_mix(float *theOut, int theCount);  // adds theCount stereo samples

}  // namespace ror

#endif
