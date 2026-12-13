#ifndef TASK_TSK_BG_LOAD_H
#define TASK_TSK_BG_LOAD_H

#include "target.h"
#include "task/cmnitask.h"
#include "utl/filereader.h"

#ifdef TARGET_PS2
#pragma interface
#endif

struct BgReadReq {
    int m_unk00;
    int m_unk04;
    int m_unk08;
    const char *m_name;
    int m_offset;
    int m_unk14;
    void *m_buf;
    int m_size;
    int m_unk20;
};
class TskBGLoad : public CmnITask {
public:
    FileReader m_reader;
    BgReadReq m_req;
    int m_unk30;
    int m_pad34[3];
    char m_buf[0x840];
    TskBGLoad() {}
    virtual int get_task_type() { return 0x11; }
    virtual void init();
    virtual int exec(int, int, void *);
    virtual void term();
    virtual ~TskBGLoad();
};

#endif
