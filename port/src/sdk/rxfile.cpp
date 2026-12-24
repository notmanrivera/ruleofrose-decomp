// rx/rxfile: the engine's asynchronous file calls, over the port's virtual
// file system. Everything finishes before the call returns, so rxFileSync
// always answers 0 (nothing pending). The streaming calls (rxFileOpenStr...)
// are still generated stubs.
#include "../host/runtime.h"
#include "../host/stub_runtime.h"

using namespace ror;

extern "C" {

// rxFileOpen, 0x00243788. The low bits of theFlags are sceOpen's; 0x8000
// asks for a call that does not wait.
int func_00243788(const char *theName, int theFlags)
{
    ROR_SDK("rx");
    int fd = vfs_open(theName ? theName : "", theFlags & 0x7FFF);
    log("rxFileOpen(%s) = %d", theName ? theName : "(null)", fd);
    return fd;
}

int rxFileClose(int theFd)
{
    ROR_SDK("rx");
    return vfs_close(theFd);
}

int rxFileRead(int theFd, void *theBuf, int theSize)
{
    ROR_SDK("rx");
    return vfs_read(theFd, theBuf, theSize);
}

int rxFileSeek(int theFd, int theOffset, int theWhence)
{
    ROR_SDK("rx");
    return vfs_seek(theFd, theOffset, theWhence);
}

int rxFileSync(int, int)
{
    ROR_SDK("rx");
    return 0;
}

int rxFileGetSize(const char *theName)
{
    ROR_SDK("rx");
    int fd = vfs_open(theName ? theName : "", 1);
    if (fd < 0)
        return -1;
    int size = vfs_seek(fd, 0, 2);
    vfs_close(fd);
    return size;
}

}  // extern "C"
