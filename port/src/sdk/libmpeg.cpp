// libmpeg over the port's own decoder (host/mpeg2.cpp). The game's callbacks
// stay in charge of the data, as on the PS2: the demuxer hands them the
// packets, and when the decoder runs dry the "no data" callback starts an IPU
// transfer (movieOnNoData), whose address and size are read back here.
//
// On the PS2 the pictures are decoded by a background thread, movieDecodeThread.
// Here background_work() runs its body, movieDecodeOnce, once per vsync.
#include "../host/mpeg2.h"
#include "../enhance.h"
#include "../host/runtime.h"
#include "../host/spent.h"
#include "../host/stub_runtime.h"

#include <string.h>

using namespace ror;

extern "C" {
void movieDecodeThread();
void movieDecodeOnce();
}

namespace {

struct SceMpeg {
    int width, height;
    int frame_count;
};
struct Packet {             // what a stream callback receives
    int unk00, unk04;
    const uint8_t *data;
    int size;
};
typedef int (*StreamCallback)(void *, const Packet *, void *);
typedef int (*Callback)(void *, void *, void *);

enum { STREAM_VIDEO = 0, STREAM_PCM = 2, STREAM_ADPCM = 3, STREAMS = 5 };
enum { CALLBACK_NO_DATA = 1, CALLBACKS = 8 };

struct { StreamCallback fn; void *arg; } g_stream[STREAMS];
struct { Callback fn; void *arg; } g_callback[CALLBACKS];
Mpeg2 g_decoder;
std::vector<uint8_t> g_pack;            // read from the file, not yet handed on
void (*g_background)();

volatile uint32_t &ipu_dma(uint32_t reg) { return *reinterpret_cast<volatile uint32_t *>(hardware_at(0x1000B400u + reg)); }

// Hands on the first packet of g_pack. Returns its size, 0 if it is not
// whole yet, -1 if its stream has no room.
int demux_one(void *mp)
{
    const uint8_t *p = g_pack.data();
    const size_t n = g_pack.size();
    if (n < 4)
        return 0;
    if (p[0] || p[1] || p[2] != 1)
        return 1;                       // padding: look for the next start code
    if (p[3] == 0xB9)
        return 4;                       // the end of the program
    if (p[3] == 0xBA)
        return n < 14 || n < 14u + (p[13] & 7) ? 0 : 14 + (p[13] & 7);
    if (p[3] < 0xBB)
        return 1;
    if (n < 9)
        return 0;
    const int whole = 6 + (p[4] << 8 | p[5]);
    if (n < (size_t)whole)
        return 0;
    const int head = 9 + p[8];
    int type = -1;
    if (p[3] == 0xE0)
        type = STREAM_VIDEO;
    else if (p[3] == 0xBD && head + 4 <= whole && p[head] == 0xFF)
        type = p[head + 1] == 0xA0 ? STREAM_PCM : p[head + 1] == 0xA1 ? STREAM_ADPCM : -1;
    if (type >= 0 && g_stream[type].fn) {
        Packet packet = {0, 0, p + head, whole - head};
        if (!g_stream[type].fn(mp, &packet, g_stream[type].arg))
            return -1;
    }
    return whole;
}

// The picture as the IPU leaves it: 32-bit pixels, in columns of 16x16 blocks.
void write_rgb(const Mpeg2::Frame &f, uint32_t *out)
{
    const Spend time(SPENT_RGB);
    const int w = (g_decoder.width() + 15) & ~15, h = (g_decoder.height() + 15) & ~15, stride = g_decoder.strideY();
    for (int left = 0; left < w; left += 16)
        for (int y = 0; y < h; y++) {
            const uint8_t *py = f.plane[0].data() + y * stride + left;
            const uint8_t *pb = f.plane[1].data() + (y / 2) * (stride / 2) + left / 2;
            const uint8_t *pr = f.plane[2].data() + (y / 2) * (stride / 2) + left / 2;
            for (int x = 0; x < 16; x++) {
                const int l = 298 * (py[x] - 16) + 128, b = pb[x / 2] - 128, r = pr[x / 2] - 128;
                auto c = [](int v) { return (uint32_t)(v < 0 ? 0 : v > 0xFFFF ? 255 : v >> 8); };
                *out++ = c(l + 409 * r) | c(l - 100 * b - 208 * r) << 8 | c(l + 516 * b) << 16 | 0x80000000u;
            }
        }
}

}  // namespace

void ror::background_work()
{
    if (g_background) {
        GameFloat game;
        g_background();
    }
}

extern "C" {

int sceMpegInit()
{
    ROR_SDK("libmpeg");
    return 0;
}

int sceMpegCreate(SceMpeg *mp, void *, int)
{
    ROR_SDK("libmpeg");
    memset(g_stream, 0, sizeof(g_stream));
    memset(g_callback, 0, sizeof(g_callback));
    mp->width = mp->height = mp->frame_count = 0;
    g_decoder.reset();
    g_pack.clear();
    return 0;
}

int sceMpegReset(SceMpeg *mp)
{
    ROR_SDK("libmpeg");
    mp->width = mp->height = mp->frame_count = 0;
    g_decoder.reset();
    g_pack.clear();
    return 0;
}

int sceMpegDelete(SceMpeg *)
{
    ROR_SDK("libmpeg");
    return 0;
}

int sceMpegSetBuffType(SceMpeg *, int)
{
    ROR_SDK("libmpeg");
    return 0;
}

int sceMpegAddStrCallback(SceMpeg *, int theType, int, StreamCallback theFn, void *theArg)
{
    ROR_SDK("libmpeg");
    if (theType >= 0 && theType < STREAMS)
        g_stream[theType] = {theFn, theArg};
    return 0;
}

int sceMpegAddCallback(SceMpeg *, int theType, Callback theFn, void *theArg)
{
    ROR_SDK("libmpeg");
    if (theType >= 0 && theType < CALLBACKS)
        g_callback[theType] = {theFn, theArg};
    return 0;
}

// Returns how much of theData it took: nothing while a stream is full.
int sceMpegDemuxPss(SceMpeg *mp, const uint8_t *theData, int theSize)
{
    ROR_SDK("libmpeg");
    const Spend time(SPENT_FILM);
    bool taken = false;
    for (;;) {
        const int n = demux_one(mp);
        if (n > 0) {
            g_pack.erase(g_pack.begin(), g_pack.begin() + n);
        } else if (n == 0 && !taken && theSize > 0) {
            g_pack.insert(g_pack.end(), theData, theData + theSize);
            taken = true;
        } else {
            return taken ? theSize : 0;
        }
    }
}

// Below 0: there is not a whole picture yet.
int sceMpegGetPicture(SceMpeg *mp, void *theOut, int theMaxBlocks)
{
    ROR_SDK("libmpeg");
    for (;;) {
        if (const Mpeg2::Frame *f = g_decoder.next()) {
            const int blocks = ((g_decoder.width() + 15) / 16) * ((g_decoder.height() + 15) / 16);
            if (blocks > theMaxBlocks)
                return -1;
            write_rgb(*f, static_cast<uint32_t *>(theOut));
            mp->width = g_decoder.width();
            mp->height = g_decoder.height();
            mp->frame_count++;
            ror_scene_running();
            return 0;
        }
        if (g_decoder.error()) {
            static bool said;
            if (!said)
                log("movie: the decoder does not do this: %s", g_decoder.error());
            said = true;
            return -1;
        }
        ipu_dma(0x00) = 0;
        ipu_dma(0x20) = 0;
        if (!g_callback[CALLBACK_NO_DATA].fn ||
            !g_callback[CALLBACK_NO_DATA].fn(mp, nullptr, g_callback[CALLBACK_NO_DATA].arg) || !ipu_dma(0x20))
            return -1;
        const uint32_t size = ipu_dma(0x20) * 16;
        g_decoder.feed(reinterpret_cast<const uint8_t *>(guest_whole(ipu_dma(0x10))), size);
        ipu_dma(0x00) = 0;
        ipu_dma(0x20) = 0;
        if (size == 16) {       // the end codes: the last picture comes out, or nothing
            const Mpeg2::Frame *f = g_decoder.next();
            if (!f)
                return -1;
            write_rgb(*f, static_cast<uint32_t *>(theOut));
            return 0;
        }
    }
}

// rx/rxthsys's background functions. The movie decoder is the only user.
int rxThAddBgFunc(void (*theFn)(), int, int, int)
{
    ROR_SDK("rx");
    g_background = theFn == movieDecodeThread ? movieDecodeOnce : theFn;
    return 0;
}

int func_00249DE0()             // how many are running
{
    ROR_SDK("rx");
    return g_background != nullptr;
}

void rxThSleep()            // lets the others run: ours sees its stop flag and ends
{
    ROR_SDK("rx");
    g_background = nullptr;
}

}  // extern "C"
