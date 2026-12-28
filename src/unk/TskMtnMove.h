#ifndef UNK_TSKMTNMOVE_H
#define UNK_TSKMTNMOVE_H

#include "target.h"
#include "task/cmnitask.h"
#include "dog/dogentity.h"

#ifdef TARGET_PS2
#pragma interface
#endif

class DogActor;

class TskMtnMove : public CmnITask {
public:
    int m_flags;                        // +0x04
    int m_oid;                          // +0x08
    int m_chrID;                        // +0x0C
    int m_mtnNo;                        // +0x10
    unsigned char m_pad14[0xC];         // +0x14..+0x1F
    TskVec4 m_vec20;                    // +0x20..+0x2F
    TskVec4 m_vec30;                    // +0x30..+0x3F
    TskVec4 m_vec40;                    // +0x40..+0x4F
    TskVec4 m_vec50;                    // +0x50..+0x5F
    void *m_obj;                        // +0x60
    DogActor *m_actor;                  // +0x64
    float m_unk68;                      // +0x68
    float m_yaw;                      // +0x6C
    float m_unk70;                      // +0x70
    float m_length;                      // +0x74
    float m_unk78;                      // +0x78
    float m_speedScale;                      // +0x7C
    int (TskMtnMove::*m_func)();        // +0x80 (8 bytes)

    int isMotionDone();
    virtual int get_task_type() { return 0; }
    virtual void pause(bool);
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMtnMove() {}
};

class TskMtnMove2 : public CmnITask {
public:
    int m_flags;                        // +0x04
    int m_oid;                          // +0x08
    int m_chrID;                        // +0x0C
    int m_mtnNo;                        // +0x10
    unsigned char m_pad14[0xC];         // +0x14..+0x1F
    TskVec4 m_vec20;                    // +0x20..+0x2F
    DogVector m_absRot;                  // +0x30..+0x3F
    DogVector m_auxMove;                  // +0x40..+0x4F
    void *m_obj;                        // +0x50
    DogActor *m_actor;                  // +0x54
    float m_unk58;                      // +0x58
    float m_unk5C;                      // +0x5C
    float m_unk60;                      // +0x60
    float m_length;                      // +0x64
    float m_unk68;                      // +0x68
    float m_speedScale;                      // +0x6C
    TskVec4 m_vec70;                    // +0x70..+0x7F
    unsigned char m_pad80[0x44];        // +0x80..+0xC3
    int m_unkC4;                        // +0xC4
    float m_radius;                      // +0xC8
    int (TskMtnMove2::*m_func)();       // +0xCC (8 bytes)

    virtual int get_task_type() { return 0; }
    virtual void pause(bool);
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMtnMove2() {}
};

#endif
