#include "ror.h"
#include "include_asm.h"
#include "task/tsk_bg_load.h"
#include "utl/filereader.h"
#include "sdk/string.h"
#include "bed/bedpfh.h"
#include "bed/bedmemory.h"
#include "game/gamman.h"
#include "task/naga_chunk.h"
extern BedMemory g_bedMemory;       // the game heap (unk/001056E8.cpp)
extern const int D_002FB3C0;       // game/gamman.cpp
class TskBGLoadArea : public TskBGLoad {
public:
    char m_fileName[0x100];
    int m_step;
    void **m_outBuf;                    // where the caller wants the area's file
    TskBGLoadArea(const char *theName, int outBuf, int unusedFlag);
    virtual int get_task_type() { return 0x11; }
    virtual void init() {}
    virtual int exec(int, int, void *) asm("TskBGLoadArea__vfunc_04");
    virtual void term() {}
    virtual void vfunc_07(const char *theName, int outBuf, int unusedFlag) asm("TskBGLoadArea__vfunc_07");
};
class TskBGLoadMap : public TskBGLoad {
public:
    int m_step;
    int m_unk884;
    void **m_outBuf;
    TskBGLoadMap(int unusedIdx, void **outBuf);
    virtual int get_task_type() { return 0x11; }
    virtual void init() {}
    virtual int exec(int, int, void *) asm("TskBGLoadMap__vfunc_04");
    virtual void term() {}
    virtual void vfunc_07(int unusedIdx, void **outBuf) asm("TskBGLoadMap__vfunc_07");
};
extern "C" char *strncpy(char *, const char *, unsigned int);
extern "C" int chunkFindId(BgIter *self, const int *theName);

extern "C" int chunkNext(BgIter *self)
{
    if (self->m_end) {
        return 0;
    }
    self->m_no++;
    NagaChunkEntry *entry = (NagaChunkEntry *)self->m_buf + self->m_no;
    if (entry->m_id[0] != 0) {
        return 1;
    }
    self->m_end = 1;
    return 0;
}


extern "C" int chunkFindId(BgIter *self, const int *theName)
{
    if (self->m_end) {
        return 0;
    }
    self->m_no++;
    NagaChunkEntry *entry = (NagaChunkEntry *)self->m_buf + self->m_no;
    while (entry->m_id[0]) {
        if (entry->m_id[0] == theName[0] && entry->m_id[1] == theName[1]) {
            return 1;
        }
        entry++;
        self->m_no++;
    }
    self->m_end = 1;
    return 0;
}


extern "C" int chunkFind(BgIter *self, const char *theName)
{
    unsigned char zero;
    int name[2];
    zero = 0;
    memset(name, zero, 8);
    strncpy((char *)name, theName, 8);
    return chunkFindId(self, name);
}


extern "C" void chunkSetNo(BgIter *self, int theNo)
{
    self->m_no = theNo;
}


extern "C" char *chunkGetName(BgIter *self)
{
    self->m_name2 = 0;
    self->m_name1 = 0;
    self->m_name0 = 0;
    NagaChunkEntry *entry = (NagaChunkEntry *)self->m_buf + self->m_no;
    strncpy(self->m_name, (const char *)entry->m_id, 8);
    return self->m_name;
}


extern "C" char *chunkGetEntry(BgIter *self)
{
    return (char *)((NagaChunkEntry *)self->m_buf + self->m_no);
}


extern "C" char *chunkGetData(BgIter *self)
{
    NagaChunkEntry *entry = (NagaChunkEntry *)self->m_buf + self->m_no;
    return self->m_buf + entry->m_offset;
}


extern "C" int chunkGetInt(BgIter *self)
{
    NagaChunkEntry *entry = (NagaChunkEntry *)self->m_buf + self->m_no;
    return *(int *)(self->m_buf + entry->m_offset);
}


extern "C" int chunkGetSize(BgIter *self)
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
    return fileReaderRun(&m_reader, 1) == 0;
}


extern "C" int bgLoadCtor(TskBGLoad *loader, const char *fileName, void *dstBuf, int readSize, int offset, int hasName)
{
    FileReadReq *readReq;

    readReq = (FileReadReq *)&loader->m_req;
    loader->m_unk30 = 0;
    readReq->init();
    if (hasName != 0) {
        loader->m_req.m_name = fileName;
        loader->m_req.m_unk08 = 1;
    } else {
        loader->m_req.m_unk08 = 0;
    }
    loader->m_req.m_offset = offset;
    loader->m_req.m_size = readSize;
    loader->m_req.m_buf = dstBuf;
    loader->m_req.m_closeOnEnd = 1;
    loader->m_req.m_seekMode = 0;
    loader->m_reader.beginRead(readReq, 1);
    return 0;
}

TskBGLoadArea::TskBGLoadArea(const char *theName, int outBuf, int unusedFlag)
{
    vfunc_07(theName, outBuf, unusedFlag);
}

extern "C" void strCopyMax(char *, const char *, int);
void TskBGLoadArea::vfunc_07(const char *theName, int outBuf, int unusedFlag)
{
    strCopyMax(m_fileName, theName, 0x100);
    m_step = 0;
    m_outBuf = (void **)outBuf;
    bgLoadCtor(this, m_fileName, &m_buf[0x40 - ((ADDRESS_INT)m_buf % 0x40)], 0x800, 0, 1);
    m_step = 1;
}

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
        if (fileReaderBeginReq(&m_reader, (FileReadReq *)&m_req, 1) != 0) {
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
            buf = heapAlloc(&g_bedMemory, full, __FILE__, 183, 0x101);
        } else {
            buf = heapAlloc(&g_bedMemory, full, __FILE__, 187, 1);
        }
        if (buf == 0) {
            gamDropArea(&g_gamMan, 2, 1);
            if (D_002FB3C0) {
                buf = heapAlloc(&g_bedMemory, full, __FILE__, 216, 0x101);
            } else {
                buf = heapAlloc(&g_bedMemory, full, __FILE__, 220, 1);
            }
            if (buf == 0) {
                *m_outBuf = 0;
                break;
            }
            *m_outBuf = buf;
        } else {
            *m_outBuf = buf;
        }
        bgLoadCtor(this, m_fileName, buf, size, 0, 1);
        m_step = 2;
        return 0;
    }
    case 2:
        return fileReaderBeginReq(&m_reader, (FileReadReq *)&m_req, 1) == 0;
    }
    return 1;
}

const char *g_bgLoadMapUnitPath = "data/bg/mapunit.bin";     // the map file

TskBGLoadMap::TskBGLoadMap(int unusedIdx, void **outBuf)
{
    vfunc_07(unusedIdx, outBuf);
}

void TskBGLoadMap::vfunc_07(int unusedIdx, void **outBuf)
{
    m_outBuf = outBuf;
    m_step = 0;
    bgLoadCtor(this, g_bgLoadMapUnitPath, &m_buf[0x40 - ((ADDRESS_INT)m_buf % 0x40)], 0x800, 0, 1);
    m_step = 1;
}

int TskBGLoadMap::exec(int, int, void *)
{
    switch (m_step) {
    case 0:
        return 0;
    case 1: {
        if (fileReaderBeginReq(&m_reader, (FileReadReq *)&m_req, 1) != 0) {
            return 0;
        }
        BedPfh pfh(m_req.m_buf);
        int size = pfh.getSize();
        if (size <= 0) {
            return 1;
        }
        int full = (size + 0x7FF) / 0x800 * 0x800;
#line 341
        void *buf = g_bedMemory.alloc(full, __FILE__, __LINE__, 0, 1);
        if (buf == 0) {
            return 1;
        }
        *m_outBuf = buf;
        bgLoadCtor(this, g_bgLoadMapUnitPath, buf, size, 0, 1);
        m_step = 2;
        return 0;
    }
    case 2:
        return fileReaderBeginReq(&m_reader, (FileReadReq *)&m_req, 1) == 0;
    }
    return 1;
}







