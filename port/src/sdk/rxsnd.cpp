// rx/sndadpcm and rx/sndpcm: the streams of music and movie sound. The game
// hands over the SPU's ADPCM; each vsync mixes the samples that belong to it
// and queues them for SDL (and for the --wav file). So a stream lasts the same
// number of vsyncs with or without a sound card. PCM streams (no movie of the
// disc has one) only spend their data. The sound effects are in rxsndse.cpp.
#include "../enhance.h"
#include "../host/runtime.h"
#include "../host/stub_runtime.h"
#include "rxsnd.h"

#include <SDL3/SDL.h>
#include <math.h>
#include <string.h>

using namespace ror;

namespace {

const int kRate = kSoundRate, kStreams = 48;
const double kPerVsync = kRate / 59.94;

struct Stream {
    bool open, paused, ending;
    float *loud;            // which of the options applies, if any
    int mode;               // 0 mono, 1 stereo in two buffers, 2 stereo in turns of 16 bytes
    int size;               // of the console's buffer, bytes
    double step;            // samples played per sample mixed, before the pitch
    float pitch;
    int left_volume, right_volume;  // 0x80: full
    double at;              // the next sample to play, in pcm
    int history[2][2];      // of the ADPCM filter
    std::vector<int16_t> pcm[2];

    int channels() const { return mode ? 2 : 1; }
    double samples_left() const { return pcm[0].size() - at; }
};
Stream g_adpcm[kStreams], g_pcm[kStreams];
int g_master[2] = {0x80, 0x80};
bool g_stereo = true;
double g_owed;              // samples to mix, the fraction kept between vsyncs
SDL_AudioStream *g_out;
FILE *g_wav;
uint32_t g_wav_bytes;

Stream *get(Stream *list, int h)
{
    return h >= 0 && h < kStreams && list[h].open ? &list[h] : nullptr;
}

int open_stream(Stream *list, int mode, int size, int rate)
{
    for (int h = 0; h < kStreams; h++)
        if (!list[h].open) {
            Stream &s = list[h];
            s = Stream();
            s.open = true;
            s.mode = mode;
            s.size = size;
            s.step = (double)rate / kRate;
            s.pitch = 1;
            s.left_volume = s.right_volume = 0x80;
            return h;
        }
    return -1;
}

int close_stream(Stream *list, int h)
{
    Stream *s = get(list, h);
    if (s)
        *s = Stream();
    return s ? 0 : -1;
}

void decode(Stream &s, int channel, const uint8_t *block)
{
    int16_t out[28];
    adpcm_block(block, s.history[channel], out);
    s.pcm[channel].insert(s.pcm[channel].end(), out, out + 28);
}

void mix_stream(Stream &s, float *out, int n, bool heard = true)
{
    if (!s.open || s.paused)
        return;
    const double step = s.step * s.pitch;
    const float loud = !heard ? 0.0f : s.loud ? *s.loud : 1.0f;
    const float volume[2] = {s.left_volume * g_master[0] * g_system_volume[0] / 2097152.0f * loud,
                             s.right_volume * g_master[1] * g_system_volume[1] / 2097152.0f * loud};
    const int count = (int)s.pcm[0].size();
    for (int i = 0; i < n && s.at < count; i++, s.at += step) {
        const int k = (int)s.at;
        const float part = (float)(s.at - k);
        for (int c = 0; c < 2; c++) {
            const std::vector<int16_t> &pcm = s.pcm[s.mode ? c : 0];
            const float b = pcm[k], a = k ? pcm[k - 1] : 0.0f, next = k + 1 < count ? pcm[k + 1] : b;
            out[i * 2 + c] += spu_between(a, b, next, k + 2 < count ? pcm[k + 2] : next, part) * volume[c];
        }
    }
    const int done = (s.at < count ? (int)s.at : count) - 1;    // the filter wants the one before too
    if (done > 4096 || (done > 0 && done == count - 1)) {
        for (std::vector<int16_t> &pcm : s.pcm)
            if (!pcm.empty())
                pcm.erase(pcm.begin(), pcm.begin() + done);
        s.at -= done;
    }
}

// The record chosen in the options screen, read from the disc as it is played
// and from the start again at its end: 48 kHz, blocks for left and right.
void record_work(float *mix, int n)
{
    static Stream s;
    static int fd = -1, playing = -1;
    if (g_record != playing) {
        if (fd >= 0)
            vfs_close(fd);
        s = Stream();
        fd = -1;
        playing = g_record;
        if (playing >= 0) {
            char path[40];
            snprintf(path, sizeof path, "data/snd/xws/s%06d.str", 100000 + playing);
            fd = vfs_open(path, 1);
        }
        s.open = fd >= 0;
        s.mode = 2;
        s.step = 48000.0 / kRate;
        s.pitch = 1;
        s.left_volume = s.right_volume = 0x60;
        s.loud = &g_enhance.music;
    }
    if (!s.open)
        return;
    if (s.samples_left() < 4096) {
        uint8_t block[0x2000];
        const int got = vfs_read(fd, block, sizeof block);
        for (int i = 0; i + 32 <= got; i += 32) {
            decode(s, 0, block + i);
            decode(s, 1, block + i + 16);
        }
        if (got < (int)sizeof block)
            vfs_seek(fd, 0, 0);
    }
    mix_stream(s, mix, n);
}

void wav_header()
{
    struct {
        char riff[4]; uint32_t size; char wave[8]; uint32_t fmt_size; uint16_t format, channels;
        uint32_t rate, bytes; uint16_t align, bits; char data[4]; uint32_t data_size;
    } h = {{'R', 'I', 'F', 'F'}, 36 + g_wav_bytes, {'W', 'A', 'V', 'E', 'f', 'm', 't', ' '}, 16, 1, 2,
           kRate, kRate * 4, 4, 16, {'d', 'a', 't', 'a'}, g_wav_bytes};
    fseek(g_wav, 0, SEEK_SET);
    fwrite(&h, 1, sizeof(h), g_wav);
    fseek(g_wav, 0, SEEK_END);
}

}  // namespace

// The chip's table, as the psx-spx documentation lists it.
const int16_t ror::g_spu_filter[512] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3,
    3, 4, 4, 5, 5, 6, 7, 7, 8, 9, 9, 10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 21, 22, 24, 25, 27, 28, 30, 32, 33, 35, 37,
    39, 41, 44, 46, 48, 51, 53, 56, 58, 61, 64, 67, 70, 73, 77, 80,
    84, 87, 91, 95, 99, 103, 107, 111, 116, 120, 125, 130, 135, 140, 145, 150,
    156, 161, 167, 173, 179, 186, 192, 199, 205, 212, 219, 227, 234, 242, 250, 257,
    266, 274, 283, 291, 300, 309, 319, 328, 338, 348, 358, 369, 379, 390, 401, 412,
    424, 436, 448, 460, 473, 485, 498, 512, 525, 539, 553, 567, 582, 597, 612, 627,
    643, 659, 675, 692, 708, 726, 743, 761, 779, 797, 816, 835, 854, 874, 894, 914,
    935, 956, 977, 999, 1020, 1043, 1066, 1089, 1112, 1136, 1160, 1184, 1209, 1234, 1260, 1286,
    1312, 1339, 1366, 1394, 1422, 1450, 1479, 1508, 1537, 1567, 1598, 1628, 1660, 1691, 1723, 1756,
    1789, 1822, 1856, 1890, 1924, 1959, 1995, 2031, 2067, 2104, 2141, 2179, 2217, 2256, 2295, 2334,
    2374, 2415, 2456, 2497, 2539, 2582, 2624, 2668, 2712, 2756, 2801, 2846, 2892, 2938, 2985, 3032,
    3079, 3128, 3176, 3225, 3275, 3325, 3376, 3427, 3479, 3531, 3584, 3637, 3691, 3745, 3799, 3855,
    3910, 3967, 4023, 4081, 4138, 4197, 4255, 4315, 4374, 4435, 4495, 4557, 4619, 4681, 4744, 4807,
    4871, 4935, 5000, 5065, 5131, 5197, 5264, 5332, 5399, 5468, 5536, 5606, 5676, 5746, 5817, 5888,
    5959, 6032, 6104, 6177, 6251, 6325, 6400, 6475, 6550, 6626, 6702, 6779, 6856, 6934, 7012, 7091,
    7170, 7249, 7329, 7409, 7490, 7571, 7653, 7735, 7817, 7900, 7983, 8066, 8150, 8234, 8319, 8404,
    8489, 8575, 8661, 8748, 8834, 8922, 9009, 9097, 9185, 9273, 9362, 9451, 9541, 9630, 9720, 9811,
    9901, 9992, 10083, 10174, 10266, 10358, 10450, 10542, 10635, 10727, 10820, 10913, 11007, 11100, 11194, 11288,
    11382, 11476, 11571, 11665, 11760, 11855, 11950, 12045, 12140, 12236, 12331, 12427, 12522, 12618, 12714, 12809,
    12905, 13001, 13097, 13193, 13289, 13385, 13481, 13577, 13673, 13769, 13865, 13961, 14056, 14152, 14248, 14343,
    14439, 14534, 14630, 14725, 14820, 14915, 15010, 15104, 15199, 15293, 15387, 15481, 15575, 15669, 15762, 15855,
    15948, 16041, 16133, 16226, 16317, 16409, 16500, 16592, 16682, 16773, 16863, 16953, 17042, 17131, 17220, 17308,
    17396, 17484, 17571, 17658, 17744, 17830, 17916, 18001, 18086, 18170, 18254, 18337, 18420, 18502, 18584, 18665,
    18746, 18826, 18905, 18985, 19063, 19141, 19219, 19295, 19372, 19447, 19522, 19597, 19671, 19744, 19816, 19888,
    19959, 20030, 20100, 20169, 20238, 20306, 20373, 20439, 20505, 20570, 20634, 20698, 20760, 20822, 20884, 20944,
    21004, 21063, 21121, 21178, 21235, 21290, 21345, 21399, 21452, 21505, 21556, 21607, 21657, 21706, 21754, 21801,
    21848, 21893, 21938, 21982, 22025, 22066, 22107, 22148, 22187, 22225, 22262, 22299, 22334, 22369, 22402, 22435,
    22467, 22498, 22527, 22556, 22584, 22611, 22637, 22662, 22686, 22709, 22731, 22752, 22772, 22791, 22809, 22826,
    22842, 22857, 22872, 22885, 22897, 22908, 22918, 22927, 22935, 22942, 22948, 22953, 22957, 22960, 22962, 22963,
};
int ror::g_system_volume[2] = {0x80, 0x80};
int ror::g_record = -1;
static int g_gaps;          // times the sound card had nothing to play

void ror::adpcm_block(const uint8_t *block, int old[2], int16_t out[28])
{
    static const int kFilter[5][2] = {{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}};
    const int shift = block[0] & 15, *f = kFilter[(block[0] >> 4) % 5];
    for (int i = 0; i < 28; i++) {
        const int nibble = block[2 + i / 2] >> (i & 1 ? 4 : 0) & 15;
        int v = (int16_t)(nibble << 12) >> (shift > 12 ? 9 : shift);
        v += (old[0] * f[0] + old[1] * f[1] + 32) >> 6;
        v = v < -32768 ? -32768 : v > 32767 ? 32767 : v;
        old[1] = old[0];
        old[0] = v;
        out[i] = (int16_t)v;
    }
}

void ror::sound_init()
{
    if (!g_opt.wav.empty() && !(g_wav = fopen(g_opt.wav.c_str(), "wb")))
        log("--wav: cannot write %s", g_opt.wav.c_str());
    if (g_wav)
        wav_header();
    if (g_opt.headless || g_opt.fast)
        return;
    const SDL_AudioSpec spec = {SDL_AUDIO_S16, 2, kRate};
    if (SDL_InitSubSystem(SDL_INIT_AUDIO))
        g_out = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
    if (g_out)
        SDL_ResumeAudioStreamDevice(g_out);
    else
        log("no sound: %s", SDL_GetError());
}

void ror::sound_report()
{
    if (g_out)
        log("sound: the card waited for the game %d times", g_gaps);
}

void ror::sound_work()
{
    static float mix[2 * 1024];
    static int16_t out[2 * 1024];
    g_owed += kPerVsync;
    const int n = (int)g_owed;
    g_owed -= n;
    memset(mix, 0, sizeof(mix));
    const bool film = film_running(), still = film || input_photo();       // the game's sounds wait where they are
    for (Stream &s : g_adpcm)
        if (!still || (film && !s.loud))
            mix_stream(s, mix, n, g_record < 0 || s.loud != &g_enhance.music);
    if (!film)
        record_work(mix, n);
    if (!still)
        effects_mix(mix, n);
    // Fold the full mix before clipping, for both SDL and --wav.
    if (!g_stereo) {
        for (int i = 0; i < n * 2; i += 2) {
            const float mono = (mix[i] + mix[i + 1]) * 0.5f;
            mix[i] = mix[i + 1] = mono;
        }
    }
    for (int i = 0; i < n * 2; i++)
        out[i] = (int16_t)(mix[i] < -32768 ? -32768 : mix[i] > 32767 ? 32767 : mix[i]);
    // A game that ran ahead of the sound card drops samples, not latency. One
    // that fell behind gets 50 ms of silence first: without them every late
    // picture is heard as a click.
    if (g_out && !g_hurry) {
        const int queued = SDL_GetAudioStreamQueued(g_out);
        if (queued == 0) {
            static const int16_t silence[2 * kRate / 20] = {};
            SDL_PutAudioStreamData(g_out, silence, sizeof silence);
            g_gaps++;
        }
        if (queued < kRate * 4 / 8)
            SDL_PutAudioStreamData(g_out, out, n * 4);
    }
    if (g_wav) {
        fwrite(out, 4, n, g_wav);
        g_wav_bytes += n * 4;
        if (g_vsyncs % 60 == 0)
            wav_header();
    }
    for (Stream &s : g_pcm)
        if (s.open && !s.paused && !still)
            s.at = fmin(s.at + n * s.step, (double)s.pcm[0].size());
}

extern "C" {

void rxSndSetOutputMode(int theStereo)
{
    ROR_SDK("rx");
    g_stereo = theStereo != 0;
}

// The buffer sizes are in KB per channel.
int rxSndAdpcmOpen(int theMode, int theRate, int, int theKb, int, int)
{
    ROR_SDK("rx");
    if (theMode < 0 || theMode > 2)
        return -1;
    const int h = open_stream(g_adpcm, theMode, theKb * 1024 * (theMode ? 2 : 1), theRate);
    // the game's streams have 4 KB: music in stereo, voices in mono; the films' have more
    if (h >= 0 && theKb == 4)
        g_adpcm[h].loud = theMode ? &g_enhance.music : &g_enhance.voices;
    log("stream %d: mode %d, %d Hz, %d KB", h, theMode, theRate, theKb);
    return h;
}

int rxSndAdpcmClose(int h)
{
    ROR_SDK("rx");
    return close_stream(g_adpcm, h);
}

void rxSndAdpcmPause(int h, int on)
{
    ROR_SDK("rx");
    if (Stream *s = get(g_adpcm, h))
        s->paused = on != 0;
}

void rxSndAdpcmSetVolume(int h, int theLeft, int theRight)
{
    ROR_SDK("rx");
    if (Stream *s = get(g_adpcm, h)) {
        s->left_volume = theLeft < -0x80 ? -0x80 : theLeft > 0x80 ? 0x80 : theLeft;
        s->right_volume = theRight < -0x80 ? -0x80 : theRight > 0x80 ? 0x80 : theRight;
    }
}

void rxSndAdpcmSetMasterVolume(int theLeft, int theRight)
{
    ROR_SDK("rx");
    g_master[0] = theLeft;
    g_master[1] = theRight;
}

void rxSndAdpcmSetReverb(int, int)
{
    ROR_SDK("rx");
}

void rxSndAdpcmSetPitch(int h, float thePitch)
{
    ROR_SDK("rx");
    if (Stream *s = get(g_adpcm, h))
        s->pitch = thePitch;
}

void rxSndAdpcmWriteTerm(int h)
{
    ROR_SDK("rx");
    if (Stream *s = get(g_adpcm, h))
        s->ending = true;
}

// 0x0023E158, the state: 4 it played everything, 8 it is paused.
int rxSndAdpcmGetStatus(int h)
{
    ROR_SDK("rx");
    Stream *s = get(g_adpcm, h);
    return !s ? 0 : (s->ending && s->samples_left() <= 0 ? 4 : 0) | (s->paused ? 8 : 0);
}

// 0x0023E240: the room left, in bytes for all channels.
int rxSndAdpcmGetFreeSize(int h)
{
    ROR_SDK("rx");
    Stream *s = get(g_adpcm, h);
    if (!s)
        return 0;
    const int room = s->size - (int)ceil(s->samples_left() / 28) * 16 * s->channels();
    return room > 0 ? room & ~0x7FF : 0;        // whole disc sectors
}

// 0x0023EB10: writes theSize bytes, half of them per channel in stereo.
void rxSndAdpcmWrite(int h, const uint8_t *theLeft, const uint8_t *theRight, int theSize)
{
    ROR_SDK("rx");
    Stream *s = get(g_adpcm, h);
    if (!s || !theLeft)
        return;
    switch (s->mode) {
    case 0:
        for (int i = 0; i + 16 <= theSize; i += 16)
            decode(*s, 0, theLeft + i);
        break;
    case 1:
        for (int i = 0; theRight && i + 16 <= theSize / 2; i += 16) {
            decode(*s, 0, theLeft + i);
            decode(*s, 1, theRight + i);
        }
        break;
    case 2:
        for (int i = 0; i + 32 <= theSize; i += 32) {
            decode(*s, 0, theLeft + i);
            decode(*s, 1, theLeft + i + 16);
        }
        break;
    }
}

int rxSndPcmOpen(int, void *, int)
{
    ROR_SDK("rx");
    return open_stream(g_pcm, 2, 0x8000, kRate);
}

int rxSndPcmClose(int h)
{
    ROR_SDK("rx");
    return close_stream(g_pcm, h);
}

void rxSndPcmPause(int h, int on)
{
    ROR_SDK("rx");
    if (Stream *s = get(g_pcm, h))
        s->paused = on != 0;
}

void rxSndPcmSetVolume(int, int, int)
{
    ROR_SDK("rx");
}

int rxSndPcmGetFreeSize(int h)
{
    ROR_SDK("rx");
    Stream *s = get(g_pcm, h);
    return s ? (s->size - (int)s->samples_left() * 4) & ~0x7FF : 0;
}

void rxSndPcmWrite(int h, void *, int, int theSize)
{
    ROR_SDK("rx");
    if (Stream *s = get(g_pcm, h)) {
        s->pcm[0].erase(s->pcm[0].begin(), s->pcm[0].begin() + (int)s->at);
        s->at -= (int)s->at;
        s->pcm[0].resize(s->pcm[0].size() + theSize / 4);
    }
}

}  // extern "C"
