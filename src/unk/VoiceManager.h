// unk/VoiceManager.h: the scene's voice player (vtable _vt$12VoiceManager).
//
// One voice at a time: voicePlayAtActor (unk/VoiceManager.cpp) starts it at an
// actor, voicePlay (task/tsk_scene.cpp) with a volume and pan, and
// voiceManagerTick counts m_timer down each frame. ScenePlay keeps one at +0x548.
// The functions before __12VoiceManager in unk/VoiceManager.cpp take a SeManager
// (unk/SeManager.h), not this.
#ifndef UNK_VOICEMANAGER_H
#define UNK_VOICEMANAGER_H

#include "ror.h"

struct SeManager;

struct VoiceManager {
    int m_id;                       // +0x00: the voice playing
    int m_actorId;                  // +0x04: the actor it plays at (0 from voicePlay)
    int m_timer;                    // +0x08: frames left; voiceManagerTick calls func_001F7644 at 0
    void *m_vtable;                 // +0x0C: _vt$12VoiceManager
};
STATIC_ASSERT(sizeof(VoiceManager) == 0x10, VoiceManager_size);

extern "C" {
void __12VoiceManager(VoiceManager *self);                      // constructor
void dtor_12VoiceManager(VoiceManager *self, int theFlags) asm("_$_12VoiceManager");
void sePlayAtActor(SeManager *self, int theId, int theActor, int theTimer);
void sePlay(SeManager *self, int theId, int theVol, int thePan, int theTimer);
void voicePlayAtActor(VoiceManager *self, int theId, int theActor, int theTimer);
void voicePlay(VoiceManager *self, int theId, int theVol, int thePan, int theTimer);
void voiceManagerTick(VoiceManager *self);
void func_001F7644(VoiceManager *self);                         // the timer ran out (empty)
}

#endif
