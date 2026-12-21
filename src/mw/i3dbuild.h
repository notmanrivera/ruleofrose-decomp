// mw/i3dbuild.h: the GS packet builders of mw/i3d.cpp, with the types that
// file defines them with. Each writes its command at thePacket and returns
// where the next one goes.
#ifndef MW_I3DBUILD_H
#define MW_I3DBUILD_H

#include "target.h"
#include "mw/i3dpacket.h"

struct tag_I3dRenderStage_s;
typedef struct tag_I3dRenderStage_s I3dRenderStage;
struct I3dRenderNode;
struct I3dDraw;
struct I3dLightState;
struct I3dFogState;
struct I3dViewState;
typedef float I3dMatrix[4][4];
typedef float I3dVector[4];

extern "C" {
unsigned long long *func_0021B260(I3dRenderNode *theNode, unsigned int theIndex);
// A DMA tag for theCount quadwords with tag theTag, then the VIF codes that
// pass them on to the GIF. theCount is unsigned long long in mw/i3d.cpp; the
// game's callers load it with li, as an int.
unsigned long long *func_0021B4D0(unsigned long long *thePacket, int theCount, unsigned int theTag,
                                  const unsigned long long *theNextPacket);
// A DMA tag (theCount quadwords, tag theTag, address theAddress) and two VIF
// codes. mw/i3d.cpp takes theCount and theVif1 as unsigned long long; the
// game's callers load them with li, as ints.
unsigned long long *func_0021B490(unsigned long long *thePacket, int theCount, unsigned int theTag,
                                  unsigned int theAddress, unsigned int theVif0, int theVif1);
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
// GS register values: low | high << 16 (UV), low | middle << 16 | high << 32
// (XYZ). mw/i3d.cpp takes low and high as unsigned long long; the game's
// callers load them with li, as ints.
unsigned long long func_0021C928(int low, int high);
unsigned long long func_0021C940(int low, int middle, int high);
void *func_0021DB40(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                    const I3dVector *theTexCoords, const I3dVector *theColor,
                    const I3dVector *thePositions, const unsigned char *theFlags);

// A render stage: a draw's packet lists at one depth, with the light, fog
// and view state its packets use. func_00223298, func_00223378 and
// func_002233E8 open one of a stage's packet lists (mw/i3d.cpp has them
// return unsigned int; the game writes packets there); func_002232F0 and
// func_00223398 close one at thePacketEnd.
I3dRenderStage *func_0021F7E0(I3dDraw *theDraw, float theDepth);
// The render node (packet entry) for theParams' textures; func_00223228
// puts it in the stage.
I3dRenderNode *func_00223558(I3dRenderStage *theStage, const Arg223558 *theParams);
I3dRenderNode *func_00223270(I3dRenderStage *theStage);    // the stage's own render node
int func_00223228(I3dRenderStage *theStage, I3dRenderNode *theNode);
int func_002232F0(I3dRenderStage *theStage, unsigned long long *thePacketEnd);
// theLight comes from func_0021B148 (dog/doglightpool.h).
int func_00223240(I3dRenderStage *theStage, I3dLightState *theLight);
int func_00223250(I3dRenderStage *theStage, I3dFogState *theFog);
int func_00223260(I3dRenderStage *theStage, I3dViewState *theView);
I3dViewState *func_00223290(I3dRenderStage *theStage);
unsigned long long *func_00223298(I3dRenderStage *theStage, float theDepth);
unsigned long long *func_00223378(I3dRenderStage *theStage);
int func_00223398(I3dRenderStage *theStage, unsigned long long *thePacketEnd);
unsigned long long *func_002233E8(I3dRenderStage *theStage);
int func_00223408(I3dRenderStage *theStage, unsigned long long *thePacketEnd);   // closes it
I3dFogState *func_0021A158(I3dDraw *theDraw, const void *theFog);
// Where the box theBox (a matrix that maps the unit cube) lies against the
// view: the game's callers take 1 and 2 as visible.
int func_002268B0(I3dViewState *theView, float (*theBox)[4]);
I3dViewState *func_00226C58(I3dDraw *theDraw, const void *theView, float (*theViewMatrix)[4]);
}

#endif
