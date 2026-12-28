#ifndef UNK_TSKCAMERA_H
#define UNK_TSKCAMERA_H

#include "target.h"
#include "task/cmnitask.h"

#ifdef TARGET_PS2
#pragma interface
#endif

class TskCamera : public CmnITask {
public:
    int (TskCamera::*m_func)();         // +0x04 (8 bytes)
    int m_unk0C;                        // +0x0C
    float m_lookSpeed;                  // +0x10
    int m_mode;                         // +0x14
    int m_pad18[2];                     // +0x18..+0x1F
    TskVec4 m_vec20;                    // +0x20
    TskVec4 m_vec30;                    // +0x30
    TskVec4 m_vec40;                    // +0x40
    float m_lookPitch;                      // +0x50
    float m_lookAngles[7];                   // +0x54..+0x6F
    TskVec4 m_vec70;                    // +0x70
    TskVec4 m_vec80;                    // +0x80

    virtual int get_task_type() { return 0xF; }
    virtual void init();
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskCamera() {}
};

#endif
