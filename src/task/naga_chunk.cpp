#include "include_asm.h"
#include "ror.h"
#include "sdk/sifdev.h"
#include "bed/bedmemory.h"
#include "sdk/string.h"
#include "task/naga_chunk.h"
#include "sdk/stdio.h"

void heapFree(void *);

extern "C" {
int sceLseek(int fd, int offset, int whence);
int sceRead(int fd, void *buf, int nbyte);
}

extern BedMemory D_006E9800;
extern const char D_002FEFF0[];
extern const char D_002FF008[8];

extern "C" void func_001FC47C(NagaChunkWriter *arg0)
{
    arg0->m_count = 0;
    arg0->m_curOffset = 0;
    arg0->m_buf = 0;
    arg0->m_bufSize = 0;
}

extern "C" void func_001FC490(NagaChunkWriter *arg0, int arg1)
{
    void *buf = arg0->m_buf;
    if (buf != 0) {
        heapFree(buf);
    }
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

extern "C" void func_001FC4F0(NagaChunkWriter *arg0, const int *arg1, const void *arg2, int arg3)
{
    arg0->m_entries[arg0->m_count].m_id[0] = arg1[0];
    arg0->m_entries[arg0->m_count].m_id[1] = arg1[1];
    arg0->m_entries[arg0->m_count].m_offset = arg0->m_curOffset;
    arg0->m_entries[arg0->m_count].m_size = arg3;
    arg0->m_ptrs[arg0->m_count] = D_006E9800.alloc(arg3, D_002FEFF0, 0x4A, 0, 2);
    memcpy(arg0->m_ptrs[arg0->m_count], arg2, arg3);
    arg0->m_count++;
    arg0->m_curOffset += arg3;
}

extern "C" void func_001FC5E4(NagaChunkWriter *arg0, const int *arg1, const void *arg2, int arg3)
{
    func_001FC4F0(arg0, arg1, arg2, arg3);
}

static inline void setChunkTag(char *dst, const char *src)
{
    memset(dst, 0, 8);
    strncpy(dst, src, 8);
}

extern "C" void func_001FC600(NagaChunkWriter *arg0, const char *arg1, const void *arg2, int arg3)
{
    char stack[8];
    setChunkTag(stack, arg1);
    func_001FC4F0(arg0, (const int *)stack, arg2, arg3);
}

extern "C" void func_001FC678(NagaChunkWriter *arg0, const char *arg1, int arg2)
{
    int buf[4];
    int v;

    v = arg0->m_curOffset;
    buf[0] = arg2;
    v = (v + 3) & ~3;
    arg0->m_curOffset = v;
    func_001FC600(arg0, arg1, buf, 4);
}

extern "C" void func_001FC6B4(NagaChunkWriter *arg0, const char *arg1, float f0)
{
    float buf[4];
    int v;

    v = arg0->m_curOffset;
    buf[0] = f0;
    v = (v + 3) & ~3;
    arg0->m_curOffset = v;
    func_001FC600(arg0, arg1, buf, 4);
}

extern "C" void func_001FC6F0(NagaChunkWriter *arg0, const char *arg1, const char *arg2)
{
    func_001FC600(arg0, arg1, arg2, strlen(arg2) + 1);
}

extern "C" void func_001FC744(NagaChunkWriter *arg0, const char *arg1, NagaChunkWriter *arg2)
{
    arg0->m_curOffset = (arg0->m_curOffset + 3) & ~3;
    func_001FC600(arg0, arg1, arg2->m_buf, arg2->m_bufSize);
}

extern "C" void func_001FC77C(NagaChunkWriter *arg0, const int *arg1, int arg2)
{
    int buf[4];
    int v;

    v = arg0->m_curOffset;
    buf[0] = arg2;
    v = (v + 3) & ~3;
    arg0->m_curOffset = v;
    func_001FC5E4(arg0, arg1, buf, 4);
}

extern "C" void func_001FC7B8(NagaChunkWriter *arg0, const int *arg1, float f0)
{
    float buf[4];
    int v;

    v = arg0->m_curOffset;
    buf[0] = f0;
    v = (v + 3) & ~3;
    arg0->m_curOffset = v;
    func_001FC5E4(arg0, arg1, buf, 4);
}

extern "C" void func_001FC7F4(NagaChunkWriter *arg0, const int *arg1, const char *arg2)
{
    func_001FC5E4(arg0, arg1, arg2, strlen(arg2) + 1);
}

extern "C" void func_001FC848(NagaChunkWriter *arg0, const int *arg1, NagaChunkWriter *arg2)
{
    arg0->m_curOffset = (arg0->m_curOffset + 3) & ~3;
    func_001FC5E4(arg0, arg1, arg2->m_buf, arg2->m_bufSize);
}

extern "C" void func_001FC880(NagaChunkWriter *arg0, int arg1)
{
    int mask = arg1 - 1;
    arg0->m_curOffset = (arg0->m_curOffset + mask) & ~mask;
}

extern "C" void func_001FC89C(NagaChunkWriter *arg0)
{
    int hdrSize;
    int size;
    NagaChunkEntry *dst;
    int i;

    if (arg0->m_buf != 0) {
        return;
    }
    arg0->m_count++;
    size = ((arg0->m_count * 0x10) + arg0->m_curOffset + 0xF) & ~0xF;
    arg0->m_bufSize = size;
    arg0->m_buf = D_006E9800.alloc(size, D_002FEFF0, 0xAA, 0, 2);
    hdrSize = arg0->m_count * 0x10;
    dst = (NagaChunkEntry *)arg0->m_buf;
    for (i = 0; i < arg0->m_count - 1; i++) {
        dst->m_id[0] = arg0->m_entries[i].m_id[0];
        dst->m_id[1] = arg0->m_entries[i].m_id[1];
        dst->m_offset = arg0->m_entries[i].m_offset + hdrSize;
        dst->m_size = arg0->m_entries[i].m_size;
        memcpy((char *)arg0->m_buf + dst->m_offset, arg0->m_ptrs[i], dst->m_size);
        heapFree(arg0->m_ptrs[i]);
        dst++;
    }
    dst->m_size = 0;
    dst->m_offset = 0;
    dst->m_id[1] = 0;
    dst->m_id[0] = 0;
}

extern "C" int func_001FC9E8(NagaChunkWriter *arg0, const char *arg1)
{
    char buf[64];
    int fd;

    if (arg0->m_buf == 0) {
        return 0;
    }
    sprintf(buf, D_002FF008, arg1);
    fd = sceOpen(buf, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (fd < 0) {
        return 0;
    }
    sceWrite(fd, arg0->m_buf, (arg0->m_bufSize + 0xF) & ~0xF);
    sceClose(fd);
    return 1;
}

extern "C" void func_001FCA70(NagaChunkFile *arg0)
{
    arg0->m_buf = 0;
    arg0->m_no = 0;
    arg0->m_end = 0;
    arg0->m_own = 0;
}

extern "C" void func_001FCA84(NagaChunkFile *arg0, void *arg1)
{
    arg0->m_buf = (char *)arg1;
    arg0->m_no = 0;
    arg0->m_end = 0;
    arg0->m_own = 0;
    return func_001FCBF8(arg0);
}

extern "C" void func_001FCAAC(NagaChunkFile *arg0, int arg1)
{
    void *buf = arg0->m_buf;
    if (buf != 0 && arg0->m_own != 0) {
        heapFree(buf);
    }
    if (arg1 & 1) {
        return operator delete(arg0);
    }
}

extern "C" int func_001FCB14(NagaChunkFile *arg0, const char *arg1)
{
    char buf[64];
    int fd;
    int size;

    if (arg0->m_buf != 0) {
        return 0;
    }
    sprintf(buf, D_002FF008, arg1);
    fd = sceOpen(buf, 1);
    if (fd < 0) {
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    arg0->m_buf = (char *)D_006E9800.alloc(size, D_002FEFF0, 0x10A, 0, 2);
    sceLseek(fd, 0, 0);
    sceRead(fd, arg0->m_buf, size);
    sceClose(fd);
    arg0->m_own = 1;
    func_001FCBF8(arg0);
    return 1;
}

extern "C" void func_001FCBF8(NagaChunkFile *arg0)
{
    arg0->m_end = 0;
    arg0->m_no = -1;
    if (((NagaChunkEntry *)arg0->m_buf)->m_id[0] == 0) {
        arg0->m_end = 1;
    }
}

INCLUDE_RODATA("asm/nonmatchings/task/naga_chunk", D_002FEFF0);

INCLUDE_RODATA("asm/nonmatchings/task/naga_chunk", D_002FF008);
