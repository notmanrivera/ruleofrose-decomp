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

// An argument that mw/i3d.cpp takes as unsigned long long and the game's
// callers load as an int (li, not dli). On the PS2 both are one register; on
// a 32-bit PC they are not the same size, so there the callers must agree
// with the definition (port/tools/call_check.py).
#ifdef TARGET_PS2
typedef int I3dArg64;
#else
typedef unsigned long long I3dArg64;
#endif

extern "C" {
unsigned long long *i3dRenderNodeGetPacketSlot(I3dRenderNode *theNode, unsigned int theIndex);
// A DMA tag for theCount quadwords with tag theTag, then the VIF codes that
// pass them on to the GIF.
unsigned long long *i3dPackDmaDirectGif(unsigned long long *thePacket, unsigned short theCount, unsigned char theTag,
                                  const unsigned long long *theNextPacket);
// A DMA tag (theCount quadwords, tag theTag, address theAddress) and two VIF
// codes.
unsigned long long *i3dPackDmaVifTag(unsigned long long *thePacket, unsigned short theCount, unsigned int theTag,
                                  unsigned int theAddress, unsigned int theVif0, unsigned int theVif1);
unsigned long long *i3dPackDmaRefGif(unsigned long long *thePacket, const unsigned long long *theNextPacket);
// theRegister is a GS register number.
unsigned long long *i3dPackGsRegWrite(unsigned long long *thePacket, I3dArg64 theRegister, unsigned long long theValue);
// The same function, as some effect files (EffWater1, EffFire1) call it: their
// matched code loads the value with li, as a 32-bit int, where the rest load it
// as 64 bits.
unsigned long long *func_0021B550_i32(unsigned long long *thePacket, I3dArg64 theRegister, I3dArg64 theValue)
    asm("i3dPackGsRegWrite");
unsigned long long *i3dPackViewDmaCall(unsigned long long *thePacket, const I3dRenderStage *theStage);
unsigned long long *i3dPackFogDmaCall(unsigned long long *thePacket, const I3dRenderStage *theStage);
unsigned long long *i3dWriteVuMatrixUnpack(unsigned long long *thePacket, const I3dMatrix theMatrix);
unsigned long long *i3dWriteVuVectorUnpack(unsigned long long *thePacket, const I3dVector theVector);
unsigned long long *i3dEmitStageStateUnpack(unsigned long long *thePacket, I3dRenderStage *theStage, int theMode);
unsigned long long *i3dKeepPacketCursor(unsigned long long *thePacket);
unsigned long long *i3dWriteVuTwoVectors(unsigned long long *thePacket, const u_long128 *theFirst, const u_long128 *theSecond);
unsigned long long *i3dPackSpriteFlatRaw(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theColor);
unsigned long long *i3dPackSpriteUvRaw(unsigned long long *thePacket, unsigned long long theVertex0,
                                  unsigned long long theVertex1, unsigned long long theUv0,
                                  unsigned long long theUv1, unsigned long long theColor);
unsigned long long i3dPackRgbaqWord(int theRed, int theGreen, int theBlue, int theAlpha, float theQ);
// GS register values: low | high << 16 (UV), x | y << 16 | z << 32
// (XYZ).
unsigned long long i3dPackUvWord(I3dArg64 low, int high);
unsigned long long i3dPackXyzWord(int theX, int theY, int theZ);
void *i3dBuildGouraudStripPacket(void *thePacket, const I3dMatrix *theMatrix, int theCount,
                    const I3dVector *theTexCoords, const I3dVector *theColor,
                    const I3dVector *thePositions, const unsigned char *theFlags);

// A render stage: a draw's packet lists at one depth, with the light, fog
// and view state its packets use. i3dRenderStageOpenSortedColorPacket, i3dRenderStageOpenStagePacket and
// i3dRenderStageOpenFrontPacket open one of a stage's packet lists (mw/i3d.cpp has them
// return unsigned int; the game writes packets there); i3dRenderStageCloseColorPacket and
// i3dRenderStageCloseStagePacket close one at thePacketEnd.
I3dRenderStage *i3dDrawCreateStage(I3dDraw *theDraw, float theDepth);
// The render node (packet entry) for theParams' textures; i3dRenderStageSetRenderNode
// puts it in the stage.
I3dRenderNode *i3dRenderStageReserveRenderNode(I3dRenderStage *theStage, const Arg223558 *theParams);
I3dRenderNode *i3dRenderStageGetOwnRenderNode(I3dRenderStage *theStage);    // the stage's own render node
int i3dRenderStageSetRenderNode(I3dRenderStage *theStage, I3dRenderNode *theNode);
int i3dRenderStageCloseColorPacket(I3dRenderStage *theStage, unsigned long long *thePacketEnd);
// theLight comes from i3dDrawCreateLightState (dog/doglightpool.h).
int i3dRenderStageSetLightState(I3dRenderStage *theStage, I3dLightState *theLight);
int i3dRenderStageSetFogState(I3dRenderStage *theStage, I3dFogState *theFog);
int i3dRenderStageSetViewState(I3dRenderStage *theStage, I3dViewState *theView);
I3dViewState *i3dRenderStageGetViewState(I3dRenderStage *theStage);
unsigned long long *i3dRenderStageOpenSortedColorPacket(I3dRenderStage *theStage, float theDepth);
unsigned long long *i3dRenderStageOpenStagePacket(I3dRenderStage *theStage);
int i3dRenderStageCloseStagePacket(I3dRenderStage *theStage, unsigned long long *thePacketEnd);
unsigned long long *i3dRenderStageOpenFrontPacket(I3dRenderStage *theStage);
int i3dRenderStageCloseFrontPacket(I3dRenderStage *theStage, unsigned long long *thePacketEnd);   // closes it
I3dFogState *i3dBuildFogState(I3dDraw *theDraw, const void *theFog);
// Where the box theBox (a matrix that maps the unit cube) lies against the
// view: the game's callers take 1 and 2 as visible.
int i3dViewStateClassifyBox(I3dViewState *theView, float (*theBox)[4]);
I3dViewState *i3dDrawBuildPerspectiveView(I3dDraw *theDraw, const void *theView, float (*theViewMatrix)[4]);
}

#endif
