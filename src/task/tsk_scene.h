#ifndef TASK_TSK_SCENE_H
#define TASK_TSK_SCENE_H

#include "task/cmnitask.h"
#include "unk/VoiceManager.h"
#include "unk/SeManager.h"

struct SceneEffParam {
    int m_kind;                 // +0x00
    int m_unk04;                // +0x04
    int m_delay;                // +0x08
    int m_unk0C;                // +0x0C
    void *m_animPtr;              // +0x10
    unsigned char m_pad14[0x6C];
};

// One command of a character's timeline (sceneSingleRunCmd runs it).
struct ScenePlayCmd {
    int m_frame;                // +0x00: the frame it starts at
    int m_cmd;                // +0x04: what it does (1..9); 0 ends the timeline
    union {
        int m_arg[4];           // +0x08
        struct {                // 1: place the actor
            float m_pos[3];     // +0x08
            float m_rotY;       // +0x14
        };
        struct {                // 2: play a motion
            int m_motNo;        // +0x08
            int m_unk0C;        // +0x0C
            float m_speed;      // +0x10: frames per second
            int m_interp;       // +0x14
        };
        struct {                // 3, 4: a sound effect, a voice
            int m_unk08;        // +0x08
            int m_unkArg0C;     // +0x0C
            int m_noPos;        // +0x10: play it with m_vol and m_pan
            int m_vol;          // +0x14
        };
    };
    int m_pan;                  // +0x18
    int m_timer;                // +0x1C
    unsigned char m_pad20[8];
    char m_name[0x20];          // +0x28: the sound's name
};
STATIC_ASSERT(sizeof(ScenePlayCmd) == 0x48, ScenePlayCmd_size);

struct ScenePlay;

struct ScenePlaySingle {
    ScenePlayCmd *m_cmds;      // +0x00
    int m_active;                // +0x04
    int m_actorNo;                // +0x08
    int m_frame;                // +0x0C
    int m_cmdIdx;                // +0x10
    int m_oid;                  // +0x14
    ScenePlay *m_parent;         // +0x18
    unsigned char m_pad1C[0x80];

    virtual ~ScenePlaySingle(); // vtable pointer: +0x9C
};

struct ScenePlay {
    void *m_vtable;                     // +0x00
    ScenePlaySingle *m_tracks[11];       // +0x04
    int m_trackNum;                        // +0x30
    int m_remFrames;                        // +0x34
    int m_unk38;                        // +0x38
    int m_unk3C;                        // +0x3C
    int m_camera_eff_id;                // +0x40
    void *m_camBuf;                      // +0x44
    char m_camPath[0x40];                 // +0x48
    void *m_focusBuf;                      // +0x88
    char m_focusPath[0x40];                 // +0x8C
    unsigned int m_imd_load_chr_id[16]; // +0xCC
    int m_imd_load_chr_num;             // +0x10C
    char m_unk110[0x20];                // +0x110
    unsigned char m_pad130[0x80];
    DisplayMessage m_displayMessage;      // +0x1B0
    SeManager m_seManager;                // +0x240
    VoiceManager m_voiceManager;          // +0x548
    unsigned char m_pad558[0x30];         // +0x558

    ~ScenePlay();
    void init();
    void term();
    int exec(int, int, void *);
};

// ScenePlaySingle's destructor, // written as a function: g++ 2.96 sets the vtable, then deletes with bit 0.
extern "C" void dtor_15ScenePlaySingle(ScenePlaySingle *self, int theFlags) asm("_$_15ScenePlaySingle");

#endif
