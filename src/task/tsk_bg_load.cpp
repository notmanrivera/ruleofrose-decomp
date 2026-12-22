#include "ror.h"
#include "include_asm.h"
#include "task/tsk_bg_load.h"
#include "utl/filereader.h"
#include "sdk/string.h"
#include "bed/bedpfh.h"
#include "bed/bedmemory.h"
#include "game/gamman.h"
#include "task/naga_chunk.h"
extern BedMemory D_006E9800;       // the game heap (unk/001056E8.cpp)
extern const int D_002FB3C0;       // game/gamman.cpp
extern "C" void __11FileReadReq(FileReadReq *);
extern const char *D_002D8FF4;     // the map file name
class TskBGLoadMap : public TskBGLoad {
public:
    int m_step;
    int m_unk884;
    void **m_outBuf;
    TskBGLoadMap(int arg1, void **arg2);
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
    void **m_outBuf;                    // where the caller wants the area's file
    TskBGLoadArea(const char *theName, int arg2, int arg3);
    virtual int get_task_type() { return 0x11; }
    virtual void init() {}
    virtual int exec(int, int, void *) asm("TskBGLoadArea__vfunc_04");
    virtual void term() {}
    virtual void vfunc_07(const char *theName, int arg2, int arg3) asm("TskBGLoadArea__vfunc_07");
};
extern "C" char *strncpy(char *, const char *, unsigned int);
extern "C" int func_001FCC68(BgIter *self, const int *theName);

extern "C" int func_001FCC20(BgIter *self)
{
    if (self->m_end) {
        return 0;
    }
    self->m_no++;
    NagaChunkEntry *e = (NagaChunkEntry *)self->m_buf + self->m_no;
    if (e->m_id[0] != 0) {
        return 1;
    }
    self->m_end = 1;
    return 0;
}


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
    m_outBuf = (void **)arg2;
    func_001FCE40(this, m_fileName, &m_buf[0x40 - ((int)m_buf % 0x40)], 0x800, 0, 1);
    m_step = 1;
}

#ifdef NON_MATCHING
static inline void *heapAlloc(BedMemory *theHeap, int theSize, const char *theFile, int theLine, int theAttr)
{
    return theHeap->alloc(theSize, theFile, theLine, 0, theAttr);
}

int TskBGLoadArea::exec(int, int, void *)
{
    switch (m_step) {
    case 0:
        return 0;
    case 1: {
        if (func_001BE548(&m_reader, (FileReadReq *)&m_req, 1) != 0) {
            return 0;
        }
        BedPfh pfh(m_req.m_buf);
        int size = pfh.getSize();
        if (size <= 0) {
            return 1;
        }
        int full = (size + 0x7FF) / 0x800 * 0x800;
        void *buf;
        if (D_002FB3C0) {
            buf = heapAlloc(&D_006E9800, full, __FILE__, 183, 0x101);
        } else {
            buf = heapAlloc(&D_006E9800, full, __FILE__, 187, 1);
        }
        if (buf == 0) {
            func_001CDF5C(&D_007812C0, 2, 1);
            if (D_002FB3C0) {
                buf = heapAlloc(&D_006E9800, full, __FILE__, 216, 0x101);
            } else {
                buf = heapAlloc(&D_006E9800, full, __FILE__, 220, 1);
            }
            if (buf == 0) {
                *m_outBuf = 0;
                break;
            }
        }
        *m_outBuf = buf;
        func_001FCE40(this, m_fileName, buf, size, 0, 1);
        m_step = 2;
        return 0;
    }
    case 2:
        return func_001BE548(&m_reader, (FileReadReq *)&m_req, 1) == 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/task/tsk_bg_load", TskBGLoadArea__vfunc_04);
#endif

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

#ifdef NON_MATCHING
int TskBGLoadMap::exec(int, int, void *)
{
    switch (m_step) {
    case 0:
        return 0;
    case 1: {
        if (func_001BE548(&m_reader, (FileReadReq *)&m_req, 1) != 0) {
            return 0;
        }
        BedPfh pfh(m_req.m_buf);
        int size = pfh.getSize();
        if (size <= 0) {
            return 1;
        }
        int full = (size + 0x7FF) / 0x800 * 0x800;
#line 341
        void *buf = D_006E9800.alloc(full, __FILE__, __LINE__, 0, 1);
        if (buf == 0) {
            return 1;
        }
        *m_outBuf = buf;
        func_001FCE40(this, D_002D8FF4, buf, size, 0, 1);
        m_step = 2;
        return 0;
    }
    case 2:
        return func_001BE548(&m_reader, (FileReadReq *)&m_req, 1) == 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/task/tsk_bg_load", TskBGLoadMap__vfunc_04);
#endif

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF010);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF020);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF028);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF040);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF058);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF068);

INCLUDE_RODATA("asm/nonmatchings/task/tsk_bg_load", D_002FF078);
