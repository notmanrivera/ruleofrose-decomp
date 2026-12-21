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
    int m_unk84;                        // +0x84
    int m_unk88;                        // +0x88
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
extern GamTaskMan D_007A3D80;
extern int D_002D8F68;
extern int D_002D8F70[32];
extern int _vt$14DisplayMessage;

extern "C" {

int rand(void);
void sceVu0AddVector(float *, float *, const float *);
float func_00217F10(float, float);

void func_001331F4(MagScene *, int, int, int, int, int, float);
void func_001CC250(GamMan *, int, int, int, int, int);
int func_001D5A0C(GamMan *, float *, unsigned int, int, int, void *);
void func_001E7F28(void *, int, int, int, int, int, float, float);
void func_001E8FC4(void *, int, int, int, int, unsigned int, float);

// Motion starters for the actor theOid (object id; not an actor, the
// scene's model instead): motion number theMtn, or the motion named
// theName when it is not null. theSpeed is the frame step; theYaw sets the
// actor's yaw first, 32769.0f keeps the current one.
void *func_001F59B4(int theOid, int theMtn, int theA, int theB, const char *theName, float theSpeed, float theYaw);
// As func_001F59B4 with the move task; theYaw is not read.
void *func_001F5BDC(int theOid, int theMtn, int theA, int theB, const char *theName, float theSpeed, float theYaw);
int func_001F5D90(int theOid, const char *theName, int theA, int theB, float theSpeed, float theYaw);
void *func_001F5E48(int theOid, int theMtn, int theA, int theB, float theSpeed, float theYaw);
void func_001F6308(int, int, int, int, unsigned int, float, const char *);
// DisplayMessage::DisplayMessage() (name: Duet 2026-12): stores the vtable
// at +0x8C itself, so it stays a function under the ctor's mangled name
// until DisplayMessage is a C++ class with virtuals.
void __14DisplayMessage(DisplayMessage *);

}

// Moves thePos (x, y, z) theDist along the ground at yaw theAngle.
void vecMoveByYaw(float *thePos, float theAngle, float theDist);

// Puts the object theUid names in the world at thePos facing theRot (either may be null) and returns its object id.
extern "C" unsigned int func_001F6578(unsigned short theUid, float *thePos, float *theRot);

#endif
