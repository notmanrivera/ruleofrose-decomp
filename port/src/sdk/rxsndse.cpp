// rx/sndformat and rx/sndse: banks of sound effects (XVAB, docs/formats/xvab.md)
// and the effects themselves. What an effect's events do, and how the volumes
// and the pitch are worked out, was read from the disc's sound module; the
// curves and instrument effects no bank of the disc uses are not here.
#include "../enhance.h"
#include "../host/runtime.h"
#include "../host/stub_runtime.h"
#include "rxsnd.h"

#include <math.h>
#include <string.h>

#include <map>
#include <memory>

using namespace ror;

namespace {

struct Sample {
    std::vector<int16_t> pcm;
    int loop = -1;                  // where it goes back to at its end
};

struct Tone {                       // 36 bytes in the file
    uint8_t kind[4], low_key, high_key, root_key, root_fine;
    uint16_t zero08;
    int8_t left, right;
    uint16_t pitch, zero0E, adsr1, adsr2;
    uint32_t sample;
    uint8_t rest[12];
};
static_assert(sizeof(Tone) == 36, "tone size");

struct Bank {
    std::vector<uint8_t> data;
    std::map<uint32_t, Sample> samples;     // decoded when first played

    template <class T> const T *at(uint32_t offset, uint32_t count = 1) const
    {
        return offset <= data.size() && count <= (data.size() - offset) / sizeof(T) ? (const T *)&data[offset] : nullptr;
    }
    uint32_t word(uint32_t offset) const
    {
        const uint8_t *p = at<uint8_t>(offset, 4);
        return p ? p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24 : 0;
    }
    uint32_t body() const { return (word(8) + 15) & ~15u; }     // the samples start
    // HEAD's data starts at 0x14: TGIF's offset is at +8 of it, SEIF's at +0xC.
    const uint8_t *request(int group, int index) const;
    const Tone *tone(int group, int key) const;
    const Sample &sample(uint32_t offset);
};
std::shared_ptr<Bank> g_banks[64];

// The offset theIndex of a table: u32 count, then the offsets.
uint32_t entry(const Bank &b, uint32_t table, int index)
{
    return table && index >= 0 && (uint32_t)index < b.word(table) ? b.word(table + 4 + index * 4) : 0;
}

const uint8_t *Bank::request(int group, int index) const
{
    const uint32_t r = entry(*this, entry(*this, word(0x14 + 0xC), group), index);
    return r ? at<uint8_t>(r, 8) : nullptr;
}

const Tone *Bank::tone(int group, int key) const
{
    const uint32_t g = entry(*this, word(0x14 + 8), group);
    const uint8_t *p = g ? at<uint8_t>(g, 8) : nullptr;
    const int count = p ? p[2] | p[3] << 8 : 0;
    const Tone *t = count ? at<Tone>(word(g + 4), count) : nullptr;
    for (int i = 0; t && i < count; i++)
        if (key >= t[i].low_key && key <= t[i].high_key)
            return &t[i];
    return nullptr;
}

const Sample &Bank::sample(uint32_t offset)
{
    auto found = samples.find(offset);
    if (found != samples.end())
        return found->second;
    Sample &s = samples[offset];
    int history[2] = {0, 0}, loop = 0;
    for (uint32_t at_ = body() + offset; const uint8_t *block = at<uint8_t>(at_, 16); at_ += 16) {
        int16_t out[28];
        if (block[1] & 4)
            loop = (int)s.pcm.size();
        adpcm_block(block, history, out);
        s.pcm.insert(s.pcm.end(), out, out + 28);
        if (block[1] & 1) {
            if (block[1] & 2)
                s.loop = loop;
            break;
        }
    }
    return s;
}

struct Voice {
    const Sample *sample;
    int note;                       // the event's number for it, which stops it
    int adsr2;                      // its release rate
    double at, step;                // step: at the effect's pitch 1
    float volume[2];
    float level, fall;              // the release: fall is taken from level at each sample
};

struct Effect {
    int status;                     // 1 open, 2 playing, 4 over, 8 paused
    std::shared_ptr<Bank> bank;     // kept while it plays, though the game closes it
    const uint8_t *event;
    double wait;                    // ticks to the next event
    int tempo;                      // ticks per second
    int own[2], volume[2];          // the request's and the game's, 0x80: full
    float pitch;
    std::vector<Voice> voices;
};
Effect g_effects[64];
int g_se_master[2] = {0x80, 0x80};

Effect *get(int h)
{
    return h >= 0 && h < 64 && g_effects[h].status ? &g_effects[h] : nullptr;
}

uint32_t number(const uint8_t *&p)      // 7 bits a byte, the high bit for more
{
    uint32_t v = 0;
    do
        v = v << 7 | (*p & 0x7F);
    while (*p++ & 0x80);
    return v;
}

// The SPU2's linear release; the banks have no other.
void release(Voice &v)
{
    const int shift = v.adsr2 & 31;
    v.fall = shift <= 11 ? (8 << (11 - shift)) / 32767.0f : 8 / 32767.0f / (float)(1u << (shift - 11));
}

void start(Effect &e, int note, int group, int key, int velocity)
{
    const Tone *t = e.bank->tone(group, key);
    if (!t)
        return;
    Voice v = Voice();
    v.sample = &e.bank->sample(t->sample);
    v.note = note;
    v.adsr2 = t->adsr2;
    const double keys = key - t->root_key + t->root_fine / 128.0;     // as sceSdNote2Pitch
    v.step = t->pitch / 4096.0 * pow(2.0, keys / 12);
    // SPU volumes are out of 0x4000; the disc's velocity curve is the identity.
    v.volume[0] = t->left * velocity / 16384.0f;
    v.volume[1] = t->right * velocity / 16384.0f;
    v.level = 1;
    v.fall = 0;
    if (!v.sample->pcm.empty())
        e.voices.push_back(v);
}

// Stops a note of this effect or, with the event's bit 0x40, of any effect.
void stop_note(Effect &from, bool all, int note, bool slowly)
{
    for (Effect &e : g_effects) {
        if (!e.status || (!all && &e != &from))
            continue;
        for (size_t i = 0; i < e.voices.size();) {
            if (e.voices[i].note == note && !slowly) {
                e.voices.erase(e.voices.begin() + i);
                continue;
            }
            if (e.voices[i].note == note)
                release(e.voices[i]);
            i++;
        }
    }
}

void run_events(Effect &e)
{
    while (e.event && e.wait <= 0) {
        const int code = *e.event++;
        const bool all = code & 0x40;
        switch (code & 0x3F) {
        case 4: {
            const int note = number(e.event);
            number(e.event);                    // the track
            const int group = e.event[0], key = e.event[1], velocity = e.event[2];
            e.event += 3;
            start(e, note, group, key, velocity);
            break;
        }
        case 5:
        case 6: {
            const int note = number(e.event);
            stop_note(e, all, note, (code & 0x3F) == 5);
            break;
        }
        default:                                // 0: the end; no bank has the others
            e.event = nullptr;
            return;
        }
        e.wait += number(e.event);
    }
}

// False when the voice is over.
bool mix_voice(Voice &v, const Effect &e, const float volume[2], float *out, int n)
{
    const std::vector<int16_t> &pcm = v.sample->pcm;
    const double step = v.step * e.pitch;
    const int count = (int)pcm.size(), loop = v.sample->loop;
    for (int i = 0; i < n; i++, v.at += step) {
        if (v.at >= count) {
            if (loop < 0)
                return false;
            v.at = loop + fmod(v.at - count, count - loop);
        }
        const int k = (int)v.at;
        // Past the end: the loop's start, or silence.
        auto after = [&](int j) { return j < count ? pcm[j] : loop >= 0 ? pcm[loop + (j - count) % (count - loop)] : 0; };
        const float sample = spu_between(k ? pcm[k - 1] : 0.0f, pcm[k], after(k + 1), after(k + 2), (float)(v.at - k)) * v.level;
        out[i * 2] += sample * v.volume[0] * volume[0];
        out[i * 2 + 1] += sample * v.volume[1] * volume[1];
        if ((v.level -= v.fall) <= 0)
            return false;
    }
    return true;
}

}  // namespace

void ror::effects_mix(float *out, int n)
{
    // Every effect's events first: one may stop another's notes.
    for (Effect &e : g_effects)
        if (e.status && !(e.status & (4 | 8))) {
            run_events(e);
            e.wait -= (double)n * e.tempo / kSoundRate;
        }
    for (Effect &e : g_effects) {
        if (!e.status || (e.status & (4 | 8)))
            continue;
        float volume[2];
        for (int c = 0; c < 2; c++)
            volume[c] = (float)e.own[c] * e.volume[c] * g_se_master[c] * g_system_volume[c] / 268435456.0f * g_enhance.effects;
        for (size_t i = 0; i < e.voices.size();)
            if (mix_voice(e.voices[i], e, volume, out, n))
                i++;
            else
                e.voices.erase(e.voices.begin() + i);
        if (!e.event && e.voices.empty())
            e.status |= 4;
    }
}

extern "C" {

// A bank whole in memory. The game frees its copy as soon as OpenSync says so.
int rxSndXVabOpen(int theHandle, const void *theData, int, int)
{
    ROR_SDK("rx");
    const uint8_t *p = (const uint8_t *)theData;
    if (!p || memcmp(p, "XVAB", 4))
        return -1;
    uint32_t header, body;
    memcpy(&header, p + 8, 4);
    memcpy(&body, p + 0x14 + 4, 4);
    for (int h = theHandle < 0 ? 0 : theHandle; h < 64; h++) {
        if (!g_banks[h]) {
            g_banks[h] = std::make_shared<Bank>();
            g_banks[h]->data.assign(p, p + ((header + 15) & ~15u) + body);
            return h;
        }
        if (theHandle >= 0)
            break;
    }
    return -1;
}

int rxSndXVabOpenSync(int, int)     // 1: still loading
{
    ROR_SDK("rx");
    return 0;
}

void rxSndXVabClose(int h, int)
{
    ROR_SDK("rx");
    if (h < 0 || h >= 64 || !g_banks[h])
        return;
    for (Effect &e : g_effects)
        if (e.status && e.bank == g_banks[h]) {
            e.voices.clear();
            e.event = nullptr;
        }
    g_banks[h].reset();
}

void rxSndSeSetVolume(int h, int theLeft, int theRight);

int rxSndSePlay(int theBank, int theGroup, int theIndex, int theLeft, int theRight, int)
{
    ROR_SDK("rx");
    for (int h = 0; h < 64; h++) {
        Effect &e = g_effects[h];
        if (e.status)
            continue;
        e = Effect();
        e.status = 1 | 2;
        e.pitch = 1;
        e.tempo = 60;
        if (theBank >= 0 && theBank < 64 && g_banks[theBank])
            if (const uint8_t *r = g_banks[theBank]->request(theGroup, theIndex)) {
                const int flags = r[2] | r[3] << 8;
                e.bank = g_banks[theBank];
                if (flags & 0x3FF)
                    e.tempo = flags & 0x3FF;
                e.own[0] = flags & 0x1000 ? -r[0] : r[0];
                e.own[1] = flags & 0x2000 ? -r[1] : r[1];
                e.event = e.bank->at<uint8_t>(e.bank->word((uint32_t)(r + 4 - e.bank->data.data())));
            }
        rxSndSeSetVolume(h, theLeft, theRight);
        return h;
    }
    return -1;
}

void rxSndSeStop(int h, int theSlowly)
{
    ROR_SDK("rx");
    (void)theSlowly;                // the disc's tones fade in 0.1 s at most
    if (Effect *e = get(h))
        *e = Effect();
}

int rxSndSeGetStatus(int h)
{
    ROR_SDK("rx");
    Effect *e = get(h);
    return e ? e->status : 0;
}

void rxSndSePause(int h, int on, int)
{
    ROR_SDK("rx");
    if (Effect *e = get(h))
        e->status = on ? e->status | 8 : e->status & ~8;
}

void rxSndSeSetVolume(int h, int theLeft, int theRight)
{
    ROR_SDK("rx");
    if (Effect *e = get(h)) {
        e->volume[0] = theLeft < -0x80 ? -0x80 : theLeft > 0x80 ? 0x80 : theLeft;
        e->volume[1] = theRight < -0x80 ? -0x80 : theRight > 0x80 ? 0x80 : theRight;
    }
}

void rxSndSeSetPitch(int h, float thePitch)
{
    ROR_SDK("rx");
    if (Effect *e = get(h))
        e->pitch = thePitch;
}

void rxSndSeSetReverb(int, int)
{
    ROR_SDK("rx");
}

void rxSndSeSetMasterVolume(int theLeft, int theRight)
{
    ROR_SDK("rx");
    g_se_master[0] = theLeft < -0x80 ? -0x80 : theLeft > 0x80 ? 0x80 : theLeft;
    g_se_master[1] = theRight < -0x80 ? -0x80 : theRight > 0x80 ? 0x80 : theRight;
}

void rxSndSetMasterVolume(int theLeft, int theRight)
{
    ROR_SDK("rx");
    g_system_volume[0] = theLeft < -0x80 ? -0x80 : theLeft > 0x80 ? 0x80 : theLeft;
    g_system_volume[1] = theRight < -0x80 ? -0x80 : theRight > 0x80 ? 0x80 : theRight;
}

}  // extern "C"
