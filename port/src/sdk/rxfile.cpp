// rx/rxfile: the engine's asynchronous file calls, over the port's virtual
// file system. Everything finishes before the call returns, so rxFileSync
// always answers 0 (nothing pending). The streaming calls (movies and music)
// keep the ring buffer of the caller full.
#include "../host/runtime.h"
#include "../host/stub_runtime.h"

#include <map>

using namespace ror;

namespace {

// A stream: a ring buffer that belongs to the game, filled from the file.
struct Stream {
    unsigned char *buf;
    int size;       // of the ring
    int pos;        // where the reader is in it
    int left;       // bytes that the reader has not consumed
    bool paused;    // streams open paused
    bool loop;      // at the end of the file, go on from its start
};
std::map<int, Stream> g_streams;

void fill(int theFd, Stream &s)
{
    bool rewound = false;
    while (!s.paused && s.left < s.size) {
        int at = (s.pos + s.left) % s.size;
        int n = s.size - s.left < s.size - at ? s.size - s.left : s.size - at;
        n = vfs_read(theFd, s.buf + at, n);
        if (n > 0) {
            s.left += n;
            rewound = false;
        } else if (n == 0 && s.loop && !rewound) {
            vfs_seek(theFd, 0, 0);
            rewound = true;  // an empty file must not loop here for ever
        } else {
            break;
        }
    }
}

Stream *stream(int theFd)
{
    std::map<int, Stream>::iterator it = g_streams.find(theFd);
    return it == g_streams.end() ? 0 : &it->second;
}

}  // namespace

extern "C" {

// rxFileOpen, 0x00243788. The low bits of theFlags are sceOpen's; 0x8000
// asks for a call that does not wait.
int rxFileOpen(const char *theName, int theFlags)
{
    ROR_SDK("rx");
    int fd = vfs_open(theName ? theName : "", theFlags & 0x7FFF);
    if (theName && fd >= 0)
        gallery_opened(theName);
    log("rxFileOpen(%s) = %d", theName ? theName : "(null)", fd);
    return fd;
}

int rxFileClose(int theFd)
{
    ROR_SDK("rx");
    g_streams.erase(theFd);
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

// theBuf holds theSize bytes; the last argument is the size of each of the
// console's reads, which does not matter here.
int rxFileOpenStr(const char *theName, void *theBuf, int theSize, int)
{
    ROR_SDK("rx");
    int fd = vfs_open(theName ? theName : "", 1);
    if (theName && fd >= 0)
        gallery_opened(theName);
    log("rxFileOpenStr(%s) = %d", theName ? theName : "(null)", fd);
    if (fd >= 0 && theBuf && theSize > 0) {
        Stream s = {static_cast<unsigned char *>(theBuf), theSize, 0, 0, true, false};
        g_streams[fd] = s;
    }
    return fd;
}

int rxFilePauseStr(int theFd, int thePause)
{
    ROR_SDK("rx");
    Stream *s = stream(theFd);
    if (!s)
        return -1;
    s->paused = thePause != 0;
    fill(theFd, *s);
    return 0;
}

int rxFileGetStrBufferSize(int theFd)
{
    ROR_SDK("rx");
    Stream *s = stream(theFd);
    return s ? s->size : 0;
}

int rxFileGetStrLeft(int theFd)
{
    ROR_SDK("rx");
    Stream *s = stream(theFd);
    return s ? s->left : 0;
}

int rxFileGetStrPtrOffset(int theFd)
{
    ROR_SDK("rx");
    Stream *s = stream(theFd);
    return s ? s->pos : 0;
}

void *rxFileGetStrPtr(int theFd)
{
    ROR_SDK("rx");
    Stream *s = stream(theFd);
    return s ? s->buf + s->pos : 0;
}

// 0x00244028: the reader is done with theSize bytes.
void rxFileIncStrPtr(int theFd, int theSize)
{
    ROR_SDK("rx");
    Stream *s = stream(theFd);
    if (!s || theSize <= 0)
        return;
    if (theSize > s->left)
        theSize = s->left;
    s->pos = (s->pos + theSize) % s->size;
    s->left -= theSize;
    fill(theFd, *s);
}

// 0x00243DA8: the parts of the file to play, in a list. The game passes one,
// the whole file, to loop it.
int rxFileSetBranch(int theFd, const void *, int, int)
{
    ROR_SDK("rx");
    Stream *s = stream(theFd);
    if (!s)
        return 0;
    s->loop = true;
    return 1;
}

}  // extern "C"
