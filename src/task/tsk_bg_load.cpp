#include "ror.h"
#include "include_asm.h"
#include "task/tsk_bg_load.h"
#include "utl/filereader.h"
#include "sdk/string.h"
#include "task/naga_chunk.h"
extern "C" void __11FileReadReq(FileReadReq *);
extern const char *D_002D8FF4;     // the map file name
class TskBGLoadMap : public TskBGLoad {
public:
    int m_step;
    int m_unk884;
    void **m_outBuf;
    TskBGLoadMap(int arg1, void **arg2) asm("func_001FD200");
    virtual int get_task_type() { return 0x11; }
    virtual void init() {}
    virtual int exec(int, int, void *) asm("TskBGLoadMap__vfunc_04");
    virtual void term() {}
    virtual void vfunc_07(int arg1, void **arg2) asm("TskBGLoadMap__vfunc_07");
};
class TskBGLoadArea : public TskBGLoad {
public:
    char m_fileName[0x100];
    int m_step;
    int m_unk984;
    TskBGLoadArea(const char *theName, int arg2, int arg3) asm("func_001FCEF8");
    virtual int get_task_type() { return 0x11; }
    virtual void init() {}
    virtual int exec(int, int, void *) asm("TskBGLoadArea__vfunc_04");
    virtual void term() {}
    virtual void vfunc_07(const char *theName, int arg2, int arg3) asm("TskBGLoadArea__vfunc_07");
};
extern "C" char *strncpy(char *, const char *, unsigned int);
extern "C" int func_001FCC68(BgIter *self, const int *theName);

// NON_MATCHING: close, not identical yet.
#ifdef NON_MATCHING
extern "C" int func_001FCC20(BgIter *self)
{
    int r = 0;
    if (!self->m_end) {
        self->m_no++;
        r = 1;
        if (((NagaChunkEntry *)self->m_buf)[self->m_no].m_id[0] == 0) {
            r = 0;
            self->m_end = 1;
        }
    }
    return r;
}
#else
INCLUDE_ASM("asm/nonmatchings/task/tsk_bg_load", func_001FCC20);
#endif


extern "C" int func_001FCC68(BgIter *self, const int *theName)
{
    if (self->m_end) {
        return 0;
    }
    self->m_no++;
    NagaChunkEntry *p = (NagaChunkEntry *)self->m_buf + self->m_no;
    while (p->m_id[0]) {
        if (p->m_id[0] == theName[0] && p->m_id[1] == theName[1]) {
            return 1;
        }
        p++;
        self->m_no++;
    }
    self->m_end = 1;
    return 0;
}


extern "C" void func_001FCCF4(BgIter *self, const char *theName)
{
    unsigned char zero;
    int name[2];
    zero = 0;
    memset(name, zero, 8);
    strncpy((char *)name, theName, 8);
    func_001FCC68(self, name);
}


extern "C" void func_001FCD4C(BgIter *self, int theNo)
{
    self->m_no = theNo;
}


extern "C" char *func_001FCD54(BgIter *self)
{
    self->m_name2 = 0;
    self->m_name1 = 0;
    self->m_name0 = 0;
    NagaChunkEntry *entry = (NagaChunkEntry *)self->m_buf + self->m_no;
    strncpy(self->m_name, (const char *)entry->m_id, 8);
    return self->m_name;
}


extern "C" char *func_001FCDA4(BgIter *self)
{
    return (char *)((NagaChunkEntry *)self->m_buf + self->m_no);
}


extern "C" char *func_001FCDB8(BgIter *self)
{
    NagaChunkEntry *entry = (NagaChunkEntry *)self->m_buf + self->m_no;
    return self->m_buf + entry->m_offset;
}


extern "C" int func_001FCDD4(BgIter *self)
{
    NagaChunkEntry *entry = (NagaChunkEntry *)self->m_buf + self->m_no;
    return *(int *)(self->m_buf + entry->m_offset);
}


extern "C" int func_001FCDF4(BgIter *self)
{
    NagaChunkEntry *entry = (NagaChunkEntry *)self->m_buf + self->m_no;
    return entry->m_size;
}


void TskBGLoad::init()
{
}

void TskBGLoad::term()
{
}

int TskBGLoad::exec(int, int, void *)
{
    return func_001BE564(&m_reader, 1) == 0;
}


extern "C" int func_001FCE40(TskBGLoad *arg0, const char *arg1, void *arg2, int arg3, int arg4, int arg5)
{
    FileReadReq *temp_s0;

    temp_s0 = (FileReadReq *)&arg0->m_req;
    arg0->m_unk30 = 0;
    __11FileReadReq(temp_s0);
    if (arg5 != 0) {
        arg0->m_req.m_name = arg1;
        arg0->m_req.m_unk08 = 1;
    } else {
        arg0->m_req.m_unk08 = 0;
    }
    arg0->m_req.m_offset = arg4;
    arg0->m_req.m_size = arg3;
    arg0->m_req.m_buf = arg2;
    arg0->m_req.m_unk20 = 1;
    arg0->m_req.m_unk14 = 0;
    arg0->m_reader.func_001BE524(temp_s0, 1);
    return 0;
}

TskBGLoadArea::TskBGLoadArea(const char *theName, int arg2, int arg3)
{
    vfunc_07(theName, arg2, arg3);
}

extern "C" void func_0021838C(char *, const char *, int);
void TskBGLoadArea::vfunc_07(const char *theName, int arg2, int arg3)
{
    func_0021838C(m_fileName, theName, 0x100);
    m_step = 0;
    m_unk984 = arg2;
    func_001FCE40(this, m_fileName, &m_buf[0x40 - ((int)m_buf % 0x40)], 0x800, 0, 1);
    m_step = 1;
}

INCLUDE_ASM("asm/nonmatchings/task/tsk_bg_load", TskBGLoadArea__vfunc_04);

TskBGLoadMap::TskBGLoadMap(int arg1, void **arg2)
{
    vfunc_07(arg1, arg2);
}

void TskBGLoadMap::vfunc_07(int arg1, void **arg2)
{
    m_outBuf = arg2;
    m_step = 0;
    func_001FCE40(this, D_002D8FF4, &m_buf[0x40 - ((int)m_buf % 0x40)], 0x800, 0, 1);
    m_step = 1;
}

INCLUDE_ASM("asm/nonmatchings/task/tsk_bg_load", TskBGLoadMap__vfunc_04);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF010);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF020);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF028);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF040);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF058);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF068);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF078);
