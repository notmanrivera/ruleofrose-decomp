// task/naga_chunk.h: chunked binary writer/reader (NagaChunkWriter, NagaChunkFile).
//
// No RTTI/vtable symbols exist in task/naga_chunk.cpp (all free functions);
// struct and field names are ours, deduced from the offsets and sizes used in
// task/naga_chunk.cpp (0x001FC47C..0x001FCC20).
#ifndef TASK_NAGA_CHUNK_H
#define TASK_NAGA_CHUNK_H

#include "ror.h"

struct NagaChunkEntry {
    int m_id[2];                    // +0x00 (8-byte chunk tag)
    int m_offset;                   // +0x08
    int m_size;                     // +0x0C
};
STATIC_ASSERT(sizeof(NagaChunkEntry) == 0x10, NagaChunkEntry_size);

struct NagaChunkWriter {
    NagaChunkEntry m_entries[64];   // +0x000
    int m_count;                    // +0x400
    void *m_ptrs[64];               // +0x404
    void *m_buf;                    // +0x504
    int m_bufSize;                  // +0x508
    int m_curOffset;                // +0x50C
};
STATIC_ASSERT(sizeof(NagaChunkWriter) == 0x510, NagaChunkWriter_size);

struct NagaChunkFile {
    char *m_buf;                    // +0x00: the entry table, then the data
    int m_own;                      // +0x04: 1 if m_buf is ours to free
    int m_end;                      // +0x08: 1 once past the last entry
    int m_no;                       // +0x0C: current entry (-1 before the first)
};
STATIC_ASSERT(sizeof(NagaChunkFile) == 0x10, NagaChunkFile_size);

// A NagaChunkFile with the tag of the entry being looked for
// (chunkNext..chunkGetInt in task/tsk_bg_load.cpp).
struct BgIter : public NagaChunkFile {
    union {
        char m_name[0xC];           // +0x10
        struct {
            int m_name0;
            int m_name1;
            int m_name2;
        };
    };
};
STATIC_ASSERT(sizeof(BgIter) == 0x1C, BgIter_size);

extern "C" {
int chunkFind(BgIter *self, const char *theName);
void chunkWriterInit(NagaChunkWriter *arg0);
void chunkWriterDtor(NagaChunkWriter *arg0, int arg1);
void chunkWriterAdd(NagaChunkWriter *arg0, const int *arg1, const void *arg2, int arg3);
void chunkWriterAddId(NagaChunkWriter *arg0, const int *arg1, const void *arg2, int arg3);
void chunkWriterAddName(NagaChunkWriter *arg0, const char *arg1, const void *arg2, int arg3);
void chunkWriterAddInt(NagaChunkWriter *arg0, const char *arg1, int arg2);
void chunkWriterAddFloat(NagaChunkWriter *arg0, const char *arg1, float f0);
void chunkWriterAddString(NagaChunkWriter *arg0, const char *arg1, const char *arg2);
void chunkWriterAddFile(NagaChunkWriter *arg0, const char *arg1, NagaChunkWriter *arg2);
void chunkWriterAddIntId(NagaChunkWriter *arg0, const int *arg1, int arg2);
void chunkWriterAddFloatId(NagaChunkWriter *arg0, const int *arg1, float f0);
void chunkWriterAddStringId(NagaChunkWriter *arg0, const int *arg1, const char *arg2);
void chunkWriterAddFileId(NagaChunkWriter *arg0, const int *arg1, NagaChunkWriter *arg2);
void chunkWriterAlign(NagaChunkWriter *arg0, int arg1);
void chunkWriterClose(NagaChunkWriter *arg0);
int chunkWriterSave(NagaChunkWriter *arg0, const char *arg1);
void chunkInit(NagaChunkFile *arg0);
void chunkOpen(NagaChunkFile *arg0, void *arg1);
void chunkDtor(NagaChunkFile *arg0, int arg1);
int chunkLoad(NagaChunkFile *arg0, const char *arg1);
void chunkRewind(NagaChunkFile *arg0);
}

#endif // TASK_NAGA_CHUNK_H
