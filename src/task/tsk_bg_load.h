#ifndef TASK_TSK_BG_LOAD_H
#define TASK_TSK_BG_LOAD_H

#include "task/cmnitask.h"
#include "utl/filereader.h"

struct BgReadReq {
    int m_fd;
    int m_state;
    int m_unk08;
    const char *m_name;
    int m_offset;
    int m_seekMode;
    void *m_buf;
    int m_size;
    int m_closeOnEnd;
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
    virtual ~TskBGLoad() {}
};

#endif
