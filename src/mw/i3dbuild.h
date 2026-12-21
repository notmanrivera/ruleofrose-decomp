// mw/i3dbuild.h: the GS packet builders of mw/i3d.cpp, with the types that
// file defines them with. Each writes its command at thePacket and returns
// where the next one goes.
#ifndef MW_I3DBUILD_H
#define MW_I3DBUILD_H

#include "target.h"

struct tag_I3dRenderStage_s;
typedef struct tag_I3dRenderStage_s I3dRenderStage;
struct I3dRenderNode;
typedef float I3dMatrix[4][4];
typedef float I3dVector[4];

extern "C" {
unsigned long long *func_0021B260(I3dRenderNode *theNode, unsigned int theIndex);
unsigned long long *func_0021B4F8(unsigned long long *thePacket, const unsigned long long *theNextPacket);
// theRegister is a GS register number. mw/i3d.cpp defines it unsigned long
// long, but the game's callers load it with li, not dli: their declaration
// had it as an int.
unsigned long long *func_0021B550(unsigned long long *thePacket, int theRegister, unsigned long long theValue);
// The same function, as some effect files (EffWater1, EffFire1) call it: their
// matched code loads the value with li, as a 32-bit int, where the rest load it
// as 64 bits.
unsigned long long *func_0021B550_i32(unsigned long long *thePacket, int theRegister, int theValue)
    asm("func_0021B550");
unsigned long long *func_0021B5A0(unsigned long long *thePacket, const I3dRenderStage *theStage);
unsigned long long *func_0021B5D0(unsigned long long *thePacket, const I3dRenderStage *theStage);
unsigned long long *func_0021E428(unsigned long long *thePacket, const I3dMatrix theMatrix);
unsigned long long *func_0021E488(unsigned long long *thePacket, const I3dVector theVector);
unsigned long long *func_0021E5A0(unsigned long long *thePacket, I3dRenderStage *theStage, int theMode);
unsigned long long *func_0021E688(unsigned long long *thePacket);
unsigned long long *func_0021E690(unsigned long long *thePacket, const u_long128 *theFirst, const u_long128 *theSecond);
unsigned long long *func_0021C140(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theColor);
unsigned long long *func_0021C1A0(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theUv0,
                                  unsigned long long theUv1, unsigned long long theColor);
unsigned long long func_0021C8C8(int theRed, int theGreen, int theBlue, int theAlpha, float theQ);
unsigned long long func_0021C928(unsigned long long low, int high);
unsigned long long func_0021C940(unsigned long long low, int middle, unsigned long long high);
void *func_0021DB40(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                    const I3dVector *theTexCoords, const I3dVector *theColor,
                    const I3dVector *thePositions, const unsigned char *theFlags);
}

#endif
