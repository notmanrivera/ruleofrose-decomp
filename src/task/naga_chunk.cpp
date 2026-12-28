#include "include_asm.h"
#include "ror.h"
#include "sdk/sifdev.h"
#include "bed/bedmemory.h"
#include "sdk/string.h"
#include "task/naga_chunk.h"
#include "sdk/stdio.h"


extern "C" {
int sceLseek(int fileDesc, int offset, int whence);
int sceRead(int fileDesc, void *buf, int nbyte);
}

extern BedMemory g_bedMemory;
extern const char D_002FEFF0[];
extern const char D_002FF008[8];

extern "C" void chunkWriterInit(NagaChunkWriter *writer)
{
    writer->m_count = 0;
    writer->m_curOffset = 0;
    writer->m_buf = 0;
    writer->m_bufSize = 0;
}

extern "C" void chunkWriterDtor(NagaChunkWriter *writer, int delFlag)
{
    void *buf = writer->m_buf;
    if (buf != 0) {
        heapFree(buf);
    }
    if (delFlag & 1) {
        return operator delete(writer);
    }
}

extern "C" void chunkWriterAdd(NagaChunkWriter *writer, const int *chunkId, const void *srcData, int chunkSize)
{
    writer->m_entries[writer->m_count].m_id[0] = chunkId[0];
    writer->m_entries[writer->m_count].m_id[1] = chunkId[1];
    writer->m_entries[writer->m_count].m_offset = writer->m_curOffset;
    writer->m_entries[writer->m_count].m_size = chunkSize;
    writer->m_ptrs[writer->m_count] = g_bedMemory.alloc(chunkSize, D_002FEFF0, 0x4A, 0, 2);
    memcpy(writer->m_ptrs[writer->m_count], srcData, chunkSize);
    writer->m_count++;
    writer->m_curOffset += chunkSize;
}

extern "C" void chunkWriterAddId(NagaChunkWriter *writer, const int *chunkId, const void *srcData, int chunkSize)
{
    chunkWriterAdd(writer, chunkId, srcData, chunkSize);
}

static inline void setChunkTag(char *dst, const char *src)
{
    memset(dst, 0, 8);
    strncpy(dst, src, 8);
}

extern "C" void chunkWriterAddName(NagaChunkWriter *writer, const char *chunkName, const void *srcData, int chunkSize)
{
    char stack[8];
    setChunkTag(stack, chunkName);
    chunkWriterAdd(writer, (const int *)stack, srcData, chunkSize);
}

extern "C" void chunkWriterAddInt(NagaChunkWriter *writer, const char *chunkName, int intNum)
{
    int buf[4];
    int curOffset;

    curOffset = writer->m_curOffset;
    buf[0] = intNum;
    curOffset = (curOffset + 3) & ~3;
    writer->m_curOffset = curOffset;
    chunkWriterAddName(writer, chunkName, buf, 4);
}

extern "C" void chunkWriterAddFloat(NagaChunkWriter *writer, const char *chunkName, float floatNum)
{
    float buf[4];
    int curOffset;

    curOffset = writer->m_curOffset;
    buf[0] = floatNum;
    curOffset = (curOffset + 3) & ~3;
    writer->m_curOffset = curOffset;
    chunkWriterAddName(writer, chunkName, buf, 4);
}

extern "C" void chunkWriterAddString(NagaChunkWriter *writer, const char *chunkName, const char *strPtr)
{
    chunkWriterAddName(writer, chunkName, strPtr, strlen(strPtr) + 1);
}

extern "C" void chunkWriterAddFile(NagaChunkWriter *writer, const char *chunkName, NagaChunkWriter *srcWriter)
{
    writer->m_curOffset = (writer->m_curOffset + 3) & ~3;
    chunkWriterAddName(writer, chunkName, srcWriter->m_buf, srcWriter->m_bufSize);
}

extern "C" void chunkWriterAddIntId(NagaChunkWriter *writer, const int *chunkId, int intNum)
{
    int buf[4];
    int curOffset;

    curOffset = writer->m_curOffset;
    buf[0] = intNum;
    curOffset = (curOffset + 3) & ~3;
    writer->m_curOffset = curOffset;
    chunkWriterAddId(writer, chunkId, buf, 4);
}

extern "C" void chunkWriterAddFloatId(NagaChunkWriter *writer, const int *chunkId, float floatNum)
{
    float buf[4];
    int curOffset;

    curOffset = writer->m_curOffset;
    buf[0] = floatNum;
    curOffset = (curOffset + 3) & ~3;
    writer->m_curOffset = curOffset;
    chunkWriterAddId(writer, chunkId, buf, 4);
}

extern "C" void chunkWriterAddStringId(NagaChunkWriter *writer, const int *chunkId, const char *strPtr)
{
    chunkWriterAddId(writer, chunkId, strPtr, strlen(strPtr) + 1);
}

extern "C" void chunkWriterAddFileId(NagaChunkWriter *writer, const int *chunkId, NagaChunkWriter *srcWriter)
{
    writer->m_curOffset = (writer->m_curOffset + 3) & ~3;
    chunkWriterAddId(writer, chunkId, srcWriter->m_buf, srcWriter->m_bufSize);
}

extern "C" void chunkWriterAlign(NagaChunkWriter *writer, int alignSize)
{
    int mask = alignSize - 1;
    writer->m_curOffset = (writer->m_curOffset + mask) & ~mask;
}

extern "C" void chunkWriterClose(NagaChunkWriter *writer)
{
    int hdrSize;
    int size;
    NagaChunkEntry *dst;
    int i;

    if (writer->m_buf != 0) {
        return;
    }
    writer->m_count++;
    size = ((writer->m_count * 0x10) + writer->m_curOffset + 0xF) & ~0xF;
    writer->m_bufSize = size;
    writer->m_buf = g_bedMemory.alloc(size, D_002FEFF0, 0xAA, 0, 2);
    hdrSize = writer->m_count * 0x10;
    dst = (NagaChunkEntry *)writer->m_buf;
    for (i = 0; i < writer->m_count - 1; i++) {
        dst->m_id[0] = writer->m_entries[i].m_id[0];
        dst->m_id[1] = writer->m_entries[i].m_id[1];
        dst->m_offset = writer->m_entries[i].m_offset + hdrSize;
        dst->m_size = writer->m_entries[i].m_size;
        memcpy((char *)writer->m_buf + dst->m_offset, writer->m_ptrs[i], dst->m_size);
        heapFree(writer->m_ptrs[i]);
        dst++;
    }
    dst->m_size = 0;
    dst->m_offset = 0;
    dst->m_id[1] = 0;
    dst->m_id[0] = 0;
}

extern "C" int chunkWriterSave(NagaChunkWriter *writer, const char *fileName)
{
    char buf[64];
    int fileDesc;

    if (writer->m_buf == 0) {
        return 0;
    }
    sprintf(buf, D_002FF008, fileName);
    fileDesc = sceOpen(buf, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (fileDesc < 0) {
        return 0;
    }
    sceWrite(fileDesc, writer->m_buf, (writer->m_bufSize + 0xF) & ~0xF);
    sceClose(fileDesc);
    return 1;
}

extern "C" void chunkInit(NagaChunkFile *chunkFile)
{
    chunkFile->m_buf = 0;
    chunkFile->m_no = 0;
    chunkFile->m_end = 0;
    chunkFile->m_own = 0;
}

extern "C" void chunkOpen(NagaChunkFile *chunkFile, void *chunkBuf)
{
    chunkFile->m_buf = (char *)chunkBuf;
    chunkFile->m_no = 0;
    chunkFile->m_end = 0;
    chunkFile->m_own = 0;
    return chunkRewind(chunkFile);
}

extern "C" void chunkDtor(NagaChunkFile *chunkFile, int delFlag)
{
    void *buf = chunkFile->m_buf;
    if (buf != 0 && chunkFile->m_own != 0) {
        heapFree(buf);
    }
    if (delFlag & 1) {
        return operator delete(chunkFile);
    }
}

extern "C" int chunkLoad(NagaChunkFile *chunkFile, const char *fileName)
{
    char buf[64];
    int fileDesc;
    int size;

    if (chunkFile->m_buf != 0) {
        return 0;
    }
    sprintf(buf, D_002FF008, fileName);
    fileDesc = sceOpen(buf, 1);
    if (fileDesc < 0) {
        return 0;
    }
    size = sceLseek(fileDesc, 0, 2);
    chunkFile->m_buf = (char *)g_bedMemory.alloc(size, D_002FEFF0, 0x10A, 0, 2);
    sceLseek(fileDesc, 0, 0);
    sceRead(fileDesc, chunkFile->m_buf, size);
    sceClose(fileDesc);
    chunkFile->m_own = 1;
    chunkRewind(chunkFile);
    return 1;
}

extern "C" void chunkRewind(NagaChunkFile *chunkFile)
{
    chunkFile->m_end = 0;
    chunkFile->m_no = -1;
    if (((NagaChunkEntry *)chunkFile->m_buf)->m_id[0] == 0) {
        chunkFile->m_end = 1;
    }
}

INCLUDE_RODATA("asm/nonmatchings/task/naga_chunk", D_002FEFF0);

INCLUDE_RODATA("asm/nonmatchings/task/naga_chunk", D_002FF008);
