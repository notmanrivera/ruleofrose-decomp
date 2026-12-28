// The Vita's calls that host/disc_file.h uses, on Linux, for tests/disc.cpp:
// what vitasdk's psp2/io/fcntl.h says of them. A read may give less than was
// asked for, and here it does.
#ifndef ROR_TESTS_SCE_IO_H
#define ROR_TESTS_SCE_IO_H

#include <fcntl.h>
#include <stdint.h>
#include <unistd.h>

typedef int SceUID;
typedef int64_t SceOff;
typedef unsigned int SceSize;
enum { SCE_O_RDONLY = 1 };

inline SceUID sceIoOpen(const char *path, int, int)
{
    const int fd = open(path, O_RDONLY);
    return fd < 0 ? (SceUID)0x80010002 : fd;
}
inline int sceIoPread(SceUID fd, void *buf, SceSize size, SceOff at)
{
    return (int)pread64(fd, buf, size > 3000 ? 3000 : size, at);
}
inline int sceIoClose(SceUID fd) { return close(fd); }

#endif
