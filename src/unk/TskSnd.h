#ifndef UNK_TSKSND_H
#define UNK_TSKSND_H

#include "target.h"
#include "task/cmnitask.h"

#ifdef TARGET_PS2
#pragma interface
#endif

struct GamSndMessage;

class TskSnd : public CmnITask {
public:
    char m_name04[0x20];                // +0x04..+0x23
    int (TskSnd::*m_func)();            // +0x24 (8 bytes)
    int (TskSnd::*m_func2C)(int, int);  // +0x2C (8 bytes)
    int m_mode;                         // +0x34
    int m_maxCnt;                       // +0x38
    int m_cnt;                          // +0x3C
    int m_unk40;                        // +0x40
    unsigned char m_pad44[0x3C];        // +0x44..+0x7F
    int m_unk80;                        // +0x80
    int m_val84;                        // +0x84
    int m_val88;                        // +0x88
    int m_unk8C;                        // +0x8C
    int m_unk90;                        // +0x90
    int m_unk94;                        // +0x94
    float m_unk98;                      // +0x98
    int m_unk9C;                        // +0x9C
    int m_unkA0;                        // +0xA0
    int m_unkA4;                        // +0xA4
    int m_unkA8;                        // +0xA8
    int m_unkAC;                        // +0xAC
    int m_unkB0;                        // +0xB0
    int m_unkB4;                        // +0xB4
    int m_unkB8;                        // +0xB8
    int m_unkBC;                        // +0xBC

    TskSnd(unsigned int mode, GamSndMessage *msg) asm("func_001F8FC0");

    virtual int get_task_type() { return 0; }
    virtual void init() {}
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskSnd() {}
};

// Queues a TskGenFrameFunc (mode 1) for theOid at the task manager's
// priority + thePrio (utl/utlgame.cpp, unk/001FD424.cpp).
extern "C" void taskAddFrameFunc(int theOid, int thePrio);

#endif
