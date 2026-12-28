#ifndef UNK_DISPLAYMESSAGE_H
#define UNK_DISPLAYMESSAGE_H

#include "sdk/stddef.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamsnd.h"
#include "mag/magsystem.h"
#include "unk/TskMtnMove.h"
#include "unk/001D1BEC.h"

struct DisplayMessage {
    char *m_lines[0x20];                // +0x00
    int m_lineNum;                      // +0x80
    int m_curLineIdx;                        // +0x84
    int m_timer;                        // +0x88
    void *m_vtable;                     // +0x8C

    ~DisplayMessage();
    // Names: Duet 2026-12 (unk/SeManager.cpp).
    void reset();
    void addLine(char *theStr);
    void clearLines();
}; // size 0x90

typedef char DisplayMessage_size_check[sizeof(DisplayMessage) == 0x90 ? 1 : -1];

extern MagScene D_006FBD80;
extern DogActor D_006FE6A0[];
extern GamTaskMan g_gamTaskMan;
extern int g_pushedOidCount;
extern int g_pushedOids[32];
extern int _vt$14DisplayMessage;

extern "C" {

int rand(void);
float vecToYaw(float, float);

void sceneChangeMotion(MagScene *, int, int, int, int, int, float);
void gamMakeObject(GamMan *, int, int, int, int, int);
int gamFindHit(GamMan *, float *, unsigned int, int, int, void *);
void mtnMoveInit(void *, int, int, int, int, int, float, float);
void mtnMove2Init(void *, int, int, int, int, unsigned int, float);

// Motion starters for the actor theOid (object id; not an actor, the
// scene's model instead): motion number theMtn, or the motion named
// theName when it is not null. theSpeed is the frame step; theYaw sets the
// actor's yaw first, 32769.0f keeps the current one.
void *objPlayMotionTurned(int theOid, int theMtn, int theA, int theB, const char *theName, float theSpeed, float theYaw);
// As objPlayMotionTurned with the move task; theYaw is not read.
void *objPlayMotion(int theOid, int theMtn, int theA, int theB, const char *theName, float theSpeed, float theYaw);
int objPlayMotionByName(int theOid, const char *theName, int theA, int theB, float theSpeed, float theYaw);
void *objPlayMotionMove(int theOid, int theMtn, int theA, int theB, float theSpeed, float theYaw);
void chrPlayMotion(int, int, int, int, unsigned int, float, const char *);
// DisplayMessage::DisplayMessage() (name: Duet 2026-12): stores the vtable
// at +0x8C itself, so it stays a function under the ctor's mangled name
// until DisplayMessage is a C++ class with virtuals.
void __14DisplayMessage(DisplayMessage *);

}

// Moves thePos (x, y, z) theDist along the ground at yaw theAngle.
void vecMoveByYaw(float *thePos, float theAngle, float theDist);

// Puts the object theUid names in the world at thePos facing theRot (either may be null) and returns its object id.
extern "C" unsigned int gamMakeByUid(unsigned short theUid, float *thePos, float *theRot);

#endif
