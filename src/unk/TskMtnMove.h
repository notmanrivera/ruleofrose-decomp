#ifndef UNK_TSKMTNMOVE_H
#define UNK_TSKMTNMOVE_H

#include "target.h"
#include "task/cmnitask.h"

#ifdef TARGET_PS2
#pragma interface
#endif

struct TskMtnMoveActor;

class TskMtnMove : public CmnITask {
public:
    int m_flags;                        // +0x04
    int m_oid;                          // +0x08
    int m_chrID;                        // +0x0C
    int m_unk10;                        // +0x10
    unsigned char m_pad14[0x4C];        // +0x14..+0x5F
    void *m_obj;                        // +0x60
    TskMtnMoveActor *m_actor;           // +0x64
    int m_unk68;                        // +0x68
    float m_unk6C;                      // +0x6C
    unsigned char m_pad70[0x10];        // +0x70..+0x7F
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
    int m_unk10;                        // +0x10
    unsigned char m_pad14[0x3C];        // +0x14..+0x4F
    void *m_obj;                        // +0x50
    TskMtnMoveActor *m_actor;           // +0x54
    int m_unk58;                        // +0x58
    float m_unk5C;                      // +0x5C
    unsigned char m_pad60[0x6C];        // +0x60..+0xCB
    int (TskMtnMove2::*m_func)();       // +0xCC (8 bytes)

    virtual int get_task_type() { return 0; }
    virtual void pause(bool);
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskMtnMove2() {}
};

#endif
