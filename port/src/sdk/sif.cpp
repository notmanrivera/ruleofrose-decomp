// sifdev: file I/O through the IOP (sceOpen...). Served by the port's
// virtual file system (port/src/host/vfs.cpp) from the user's disc.
#include "../host/runtime.h"
#include "../host/stub_runtime.h"

#include <stdarg.h>

using namespace ror;

extern "C" {

int sceOpen(const char *name, int flags, ...)
{
    ROR_SDK("sif");
    int fd = vfs_open(name ? name : "", flags);
    log("sceOpen(%s, 0x%X) = %d", name ? name : "(null)", flags, fd);
    return fd;
}

int sceClose(int fd)
{
    ROR_SDK("sif");
    return vfs_close(fd);
}

int sceRead(int fd, void *buf, int size)
{
    ROR_SDK("sif");
    return vfs_read(fd, buf, size);
}

int sceWrite(int fd, const void *buf, int size)
{
    ROR_SDK("sif");
    // fd 1 and 2 are the IOP's console.
    if (fd == 1 || fd == 2) {
        log("%.*s", size, (const char *)buf);
        return size;
    }
    return vfs_write(fd, buf, size);
}

int sceLseek(int fd, int offset, int whence)
{
    ROR_SDK("sif");
    return vfs_seek(fd, offset, whence);
}

}  // extern "C"
