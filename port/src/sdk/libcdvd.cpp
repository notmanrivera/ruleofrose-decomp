// libcdvd. No C file of the game calls it today: the engine's rx layer
// (rxFile*, still asm, stubbed by gen_link) reads the disc. These are the
// calls rx makes, ready for when its file layer is ported: they read the
// user's disc image through the virtual file system, by file name.
#include "../host/runtime.h"
#include "../host/stub_runtime.h"

#include <string.h>

using namespace ror;

extern "C" {

struct sceCdlFILE {
    unsigned int lsn, size;
    char name[16];
    unsigned char date[8];
};

int sceCdInit(int)
{
    ROR_SDK("libcdvd");
    return 1;
}

int sceCdMmode(int)
{
    ROR_SDK("libcdvd");
    return 1;
}

int sceCdDiskReady(int)
{
    ROR_SDK("libcdvd");
    return 2;  // SCECdComplete
}

int sceCdGetDiskType(void)
{
    ROR_SDK("libcdvd");
    return 0x14;  // SCECdPS2DVD
}

// Finds a file by name: its size, and a handle in place of the sector.
int sceCdSearchFile(sceCdlFILE *fp, const char *name)
{
    ROR_SDK("libcdvd");
    if (!fp || !name)
        return 0;
    int fd = vfs_open(name, 1);
    if (fd < 0)
        return 0;
    fp->size = (unsigned int)vfs_seek(fd, 0, 2);
    vfs_close(fd);
    fp->lsn = 0;
    strncpy(fp->name, name, sizeof fp->name - 1);
    fp->name[sizeof fp->name - 1] = 0;
    return 1;
}

// Sector reads need the image's sector layout, which the port does not
// expose yet: logged, and reported as failed.
int sceCdRead(unsigned int lsn, unsigned int sectors, void *, void *)
{
    ROR_SDK("libcdvd");
    log("sceCdRead(%u, %u): sector reads are not implemented", lsn, sectors);
    return 0;
}

int sceCdSync(int)
{
    ROR_SDK("libcdvd");
    return 0;
}

int sceCdGetError(void)
{
    ROR_SDK("libcdvd");
    return 0;
}

}  // extern "C"
