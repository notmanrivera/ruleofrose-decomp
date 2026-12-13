#ifndef UNK_DISPLAYMESSAGE_H
#define UNK_DISPLAYMESSAGE_H

#include "sdk/stddef.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamsnd.h"
#include "mag/magsystem.h"
#include "unk/TskMtnMove.h"

struct DisplayMessage {
    char *m_unk00[0x20];                // +0x00
    int m_unk80;                        // +0x80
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
int func_001C6FE0(GamMan *, int, int, int);
void func_001CA604(GamMan *, int);
int func_001CA72C(GamMan *, int, int, int, int, int, int, int);
int func_001CBE38(GamMan *, unsigned int);
void func_001CC250(GamMan *, int, int, int, int, int);
void func_001CFBE4(GamMan *, int, int);
void func_001CFE78(GamMan *, int, int);
int func_001D046C(GamMan *, unsigned int);
int func_001D05F4(GamMan *, unsigned int, float *);
void func_001D1D5C(GamMan *, int, int, void *);
ACHRstat *func_001D2B8C(GamMan *, unsigned int);
int func_001D5A0C(GamMan *, float *, unsigned int, int, int, void *);
int func_001D8ADC(ACHRstat *, float *);
void func_001DC48C(void *, unsigned short, int, void *);
void func_001E7F28(void *, int, int, int, int, int, float, float);
void func_001E8FC4(void *, int, int, int, int, unsigned int, float);

void *func_001F5E48(int, int, int, int, float, float);
void func_001F6308(int, int, int, int, unsigned int, float, const char *);
// DisplayMessage::DisplayMessage() (name: Duet 2026-12): stores the vtable
// at +0x8C itself, so it stays a function under the ctor's mangled name
// until DisplayMessage is a C++ class with virtuals.
void __14DisplayMessage(DisplayMessage *);

}

// Moves thePos (x, y, z) theDist along the ground at yaw theAngle.
void vecMoveByYaw(float *thePos, float theAngle, float theDist);

#endif
