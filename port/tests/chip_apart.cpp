// The PS Vita's graphics library (GXM) as far as host/gsgxm.cpp calls it, for tests/batch.cpp.
// On a Vita its functions for a draw go through here (ld's --wrap), and with `g_chip_apart` they do nothing: what is left of the
// time is our own code's, and the rest the system's.
// On a PC, or for ARM under qemu, there is no such library. This stands in for it, with vitasdk's headers and nothing else of it:
// it draws nothing, but it keeps what each draw is given, says when something is not set in that scene, and adds all up to one
// number. Two versions of gsgxm.cpp that give the same number have given the chip the same orders, to the bit: the same
// programs, blending, textures, numbers, corners and triangles in the same order. How many calls of the library that took, and
// into how many draws triangles of one state were cut, does not count.
#include "chip_apart.h"

#include <psp2/gxm.h>

#include <stddef.h>
#include <stdint.h>
#include <string.h>

bool g_chip_apart;

#ifdef __vita__

// name, what it gives back, its arguments, and they again
#define CHIP_CALLS(X) \
    X(sceGxmSetVertexProgram, void, (SceGxmContext * c, const SceGxmVertexProgram *p), (c, p), ) \
    X(sceGxmSetFragmentProgram, void, (SceGxmContext * c, const SceGxmFragmentProgram *p), (c, p), ) \
    X(sceGxmSetVertexStream, int, (SceGxmContext * c, unsigned n, const void *p), (c, n, p), 0) \
    X(sceGxmSetFragmentTexture, int, (SceGxmContext * c, unsigned n, const SceGxmTexture *t), (c, n, t), 0) \
    X(sceGxmSetFrontDepthFunc, void, (SceGxmContext * c, SceGxmDepthFunc f), (c, f), ) \
    X(sceGxmSetFrontDepthWriteEnable, void, (SceGxmContext * c, SceGxmDepthWriteMode m), (c, m), ) \
    X(sceGxmSetCullMode, void, (SceGxmContext * c, SceGxmCullMode m), (c, m), ) \
    X(sceGxmSetViewport, void, (SceGxmContext * c, float a, float b, float d, float e, float f, float g), (c, a, b, d, e, f, g), ) \
    X(sceGxmSetRegionClip, void, (SceGxmContext * c, SceGxmRegionClipMode m, unsigned a, unsigned b, unsigned d, unsigned e), (c, m, a, b, d, e), ) \
    X(sceGxmSetVertexDefaultUniformBuffer, int, (SceGxmContext * c, const void *p), (c, p), 0) \
    X(sceGxmSetFragmentDefaultUniformBuffer, int, (SceGxmContext * c, const void *p), (c, p), 0) \
    X(sceGxmSetUniformDataF, int, (void *u, const SceGxmProgramParameter *p, unsigned from, unsigned n, const float *v), (u, p, from, n, v), 0) \
    X(sceGxmDraw, int, (SceGxmContext * c, SceGxmPrimitiveType p, SceGxmIndexFormat f, const void *i, unsigned n), (c, p, f, i, n), 0) \
    X(sceGxmTextureInitSwizzled, int, (SceGxmTexture * t, const void *d, SceGxmTextureFormat f, unsigned w, unsigned h, unsigned m), (t, d, f, w, h, m), 0) \
    X(sceGxmTextureInitLinear, int, (SceGxmTexture * t, const void *d, SceGxmTextureFormat f, unsigned w, unsigned h, unsigned m), (t, d, f, w, h, m), 0) \
    X(sceGxmTextureSetPalette, int, (SceGxmTexture * t, const void *p), (t, p), 0) \
    X(sceGxmTextureSetMinFilter, int, (SceGxmTexture * t, SceGxmTextureFilter f), (t, f), 0) \
    X(sceGxmTextureSetMagFilter, int, (SceGxmTexture * t, SceGxmTextureFilter f), (t, f), 0) \
    X(sceGxmTextureSetUAddrMode, int, (SceGxmTexture * t, SceGxmTextureAddrMode m), (t, m), 0) \
    X(sceGxmTextureSetVAddrMode, int, (SceGxmTexture * t, SceGxmTextureAddrMode m), (t, m), 0)
extern "C" {
#define X(name, gives, takes, with, nothing) \
    gives __real_##name takes; \
    gives __wrap_##name takes \
    { \
        if (g_chip_apart) \
            return nothing; \
        return __real_##name with; \
    }
CHIP_CALLS(X)
#undef X
static uint32_t g_numbers[256];
int __real_sceGxmReserveVertexDefaultUniformBuffer(SceGxmContext *c, void **p);
int __wrap_sceGxmReserveVertexDefaultUniformBuffer(SceGxmContext *c, void **p)
{
    *p = g_numbers;
    return g_chip_apart ? 0 : __real_sceGxmReserveVertexDefaultUniformBuffer(c, p);
}
int __real_sceGxmReserveFragmentDefaultUniformBuffer(SceGxmContext *c, void **p);
int __wrap_sceGxmReserveFragmentDefaultUniformBuffer(SceGxmContext *c, void **p)
{
    *p = g_numbers;
    return g_chip_apart ? 0 : __real_sceGxmReserveFragmentDefaultUniformBuffer(c, p);
}
}
ChipSeen chip_seen() { return ChipSeen(); }

#else

#include <psp2/display.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
#include <sys/mman.h>

#include <algorithm>
#include <chrono>
#include <deque>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "host/gsgl.h"
#include "host/runtime.h"

// ------------------------------------------------------------ what a compiled shader says of itself

// The head of a GXP and one of its parameters, as far as they are needed.
struct SceGxmProgramParameter {
    int32_t name;                       // from here
    uint16_t kind;                      // category, type, how many, which buffer: four bits each
    uint8_t semantic, semantic_index;
    uint32_t array;
    int32_t at;                         // in words, or which unit
    const char *called() const { return (const char *)this + name; }
    int category() const { return kind & 15; }
    int many() const { return kind >> 8 & 15; }
};
static const SceGxmProgramParameter *parameters(const SceGxmProgram *p, unsigned &many)
{
    uint32_t head[2];
    memcpy(head, (const char *)p + 0x24, 8);
    many = head[0];
    return (const SceGxmProgramParameter *)((const char *)p + 0x28 + head[1]);
}

struct SceGxmShaderPatcherId_ { const SceGxmProgram *code; };
struct SceGxmVertexProgram { const SceGxmProgram *code; unsigned stride; };
struct SceGxmFragmentProgram { const SceGxmProgram *code; uint32_t blend; };
struct SceGxmRenderTarget { int w, h; };

namespace {

uint64_t mixed(uint64_t h, const void *data, size_t bytes)
{
    const uint8_t *p = (const uint8_t *)data;
    for (; bytes >= 4; bytes -= 4, p += 4) {
        uint32_t w;
        memcpy(&w, p, 4);
        h = (h ^ w) * 0x100000001B3ull;
        h ^= h >> 29;
    }
    return h;
}
template <class T> uint64_t mixed(uint64_t h, const T &v) { return mixed(h, &v, sizeof v); }

struct Block { char *base; unsigned size; };
std::vector<Block> g_blocks;
// Where in which block: the same in each run, wherever the system puts them.
uint32_t placed(const void *p)
{
    for (size_t k = 0; k < g_blocks.size(); k++)
        if ((const char *)p >= g_blocks[k].base && (const char *)p < g_blocks[k].base + g_blocks[k].size)
            return (uint32_t)((k + 1) << 28) + (uint32_t)((const char *)p - g_blocks[k].base);
    return p ? 1 : 0;
}

ChipSeen g_seen;
FILE *g_list;
volatile unsigned g_notifications[512];
// With chip_slow each scene takes its time, one after the other, by a clock that only waiting moves.
struct Slow {
    struct Scene { volatile unsigned *address; unsigned value; uint64_t ends; };
    unsigned each = 0, looks = 0, late = 0;
    uint64_t now = 0, ends = 0;
    std::deque<Scene> scenes;
} g_slow;

// What the context has now. A scene begins with nothing set; another program forgets its numbers.
struct Context {
    bool open = false;
    void *colour = nullptr, *depth = nullptr;
    int w = 0, h = 0, stride = 0;
    const SceGxmVertexProgram *vertex = nullptr;
    const SceGxmFragmentProgram *fragment = nullptr;
    const void *stream = nullptr;
    SceGxmTexture texture[16];
    bool has_texture[16] = {};
    int func = -1, write = -1, cull = -1, clip = -1;
    unsigned box[4] = {};
    float view[6] = {};
    bool viewed = false;
    const float *vertex_numbers = nullptr, *fragment_numbers = nullptr;
} g_now;
uint64_t g_state, g_triangles;                  // of the draw before
unsigned g_many;
std::vector<std::vector<uint32_t>> g_given;     // the numbers' buffers of this scene

void missing(const char *what)
{
    static std::set<std::string> told;
    g_seen.missing++;
    if (told.insert(what).second)
        ror::log("chip: a draw without %s set in its scene", what);
}
void fold()                                     // all triangles of one state are there
{
    if (!g_many)
        return;
    g_seen.sum = mixed(mixed(g_seen.sum, g_state), g_triangles);
    g_seen.states++;
    if (g_list)
        fprintf(g_list, "%016llx %016llx %u\n", (unsigned long long)g_state, (unsigned long long)g_triangles, g_many / 3);
    g_many = 0;
}
uint64_t numbers(uint64_t h, const SceGxmProgram *code, const float *from, const char *which)
{
    unsigned many;
    const SceGxmProgramParameter *const p = parameters(code, many);
    for (unsigned k = 0; k < many; k++) {
        if (p[k].category() != SCE_GXM_PARAMETER_CATEGORY_UNIFORM)
            continue;
        if (!from) {
            missing(which);
            return h;
        }
        for (int n = 0; n < p[k].many(); n++) {
            uint32_t v;
            memcpy(&v, from + p[k].at + n, 4);
            if (v == 0x7FC0DEAD)
                missing(p[k].called());
            h = mixed(h, v);
        }
    }
    return h;
}
void *numbers_for(const SceGxmProgram *code)
{
    (void)code;
    g_given.push_back(std::vector<uint32_t>(128, 0x7FC0DEAD));
    return g_given.back().data();
}

// A rectangle of a picture over a part of the target, as gsgxm.cpp's paste() draws it, for what is read back: the nearest texel.
void paste(const float *v)
{
    const SceGxmTexture &t = g_now.texture[0];
    const uint32_t *const from = (const uint32_t *)(uintptr_t)(t.data_addr << 2);
    const bool swizzled = t.generic2.type != SCE_GXM_TEXTURE_LINEAR >> 29, repeat = t.generic.uaddr_mode == SCE_GXM_TEXTURE_ADDR_REPEAT;
    const int w = swizzled ? 1 << t.swizzled_cube.width_pot : (int)t.generic2.width + 1, h = swizzled ? 1 << t.swizzled_cube.height_pot : (int)t.generic2.height + 1;
    const int stride = swizzled ? w : (w + 7) & ~7;
    const float *const a = v, *const b = v + 4 * 4;                    // its first corner and the one across
    const float x0 = (a[0] + 1) / 2 * (float)g_now.w, x1 = (b[0] + 1) / 2 * (float)g_now.w, y0 = (a[1] + 1) / 2 * (float)g_now.h, y1 = (b[1] + 1) / 2 * (float)g_now.h;
    uint32_t *const to = (uint32_t *)g_now.colour;
    for (int y = std::max(0, (int)ceilf(y0 - 0.5f)); y < std::min((float)g_now.h, y1 - 0.5f); y++)
        for (int x = std::max(0, (int)ceilf(x0 - 0.5f)); x < std::min((float)g_now.w, x1 - 0.5f); x++) {
            const float s = a[2] + (b[2] - a[2]) * ((float)x + 0.5f - x0) / (x1 - x0), r = a[3] + (b[3] - a[3]) * ((float)y + 0.5f - y0) / (y1 - y0);
            int u = (int)floorf(s * (float)w), n = (int)floorf(r * (float)h);
            u = repeat ? ((u % w) + w) % w : std::min(w - 1, std::max(0, u));
            n = repeat ? ((n % h) + h) % h : std::min(h - 1, std::max(0, n));
            size_t at = (size_t)n * stride + u;
            if (swizzled) {
                const int side = std::min(w, h);
                at = (size_t)((w > h ? u / side : n / side) * side * side);
                for (int k = 0; k < 10; k++)
                    at += (size_t)((n % side) >> k & 1) << 2 * k | (size_t)((u % side) >> k & 1) << (2 * k + 1);
            }
            to[(size_t)y * g_now.stride + x] = from[at];
        }
}

}  // namespace

void chip_slow(unsigned each) { g_slow = Slow(); g_slow.each = each; }
ChipWaited chip_waited() { return {(unsigned)g_slow.now, g_slow.looks, g_slow.late}; }
ChipSeen chip_seen()
{
    fold();
    return g_seen;
}
void chip_list(FILE *to)
{
    fold();
    g_list = to;
}

// Each call is counted by its name.
#define CALL() (g_seen.calls++, g_seen.by[__func__]++)

extern "C" {
int sceGxmInitialize(const SceGxmInitializeParams *) { return 0; }
volatile unsigned *sceGxmGetNotificationRegion() { return g_notifications; }
int sceGxmMapMemory(void *, SceSize, SceGxmMemoryAttribFlags) { return 0; }
int sceGxmMapVertexUsseMemory(void *, SceSize, unsigned *offset) { return *offset = 0; }
int sceGxmMapFragmentUsseMemory(void *, SceSize, unsigned *offset) { return *offset = 0; }
int sceGxmCreateContext(const SceGxmContextParams *, SceGxmContext **c) { return *c = (SceGxmContext *)&g_now, 0; }
int sceGxmShaderPatcherCreate(const SceGxmShaderPatcherParams *, SceGxmShaderPatcher **p) { return *p = (SceGxmShaderPatcher *)&g_now, 0; }
int sceGxmProgramCheck(const SceGxmProgram *p) { return memcmp(p, "GXP", 4) ? -1 : 0; }
int sceGxmShaderPatcherRegisterProgram(SceGxmShaderPatcher *, const SceGxmProgram *p, SceGxmShaderPatcherId *id) { return *id = (SceGxmShaderPatcherId)(uintptr_t)p, 0; }
int sceGxmShaderPatcherCreateVertexProgram(SceGxmShaderPatcher *, SceGxmShaderPatcherId id, const SceGxmVertexAttribute *, unsigned, const SceGxmVertexStream *s, unsigned, SceGxmVertexProgram **p)
{
    *p = new SceGxmVertexProgram{(const SceGxmProgram *)id, s->stride};
    return 0;
}
int sceGxmShaderPatcherCreateFragmentProgram(SceGxmShaderPatcher *, SceGxmShaderPatcherId id, SceGxmOutputRegisterFormat, SceGxmMultisampleMode, const SceGxmBlendInfo *how, const SceGxmProgram *,
                                             SceGxmFragmentProgram **p)
{
    uint32_t blend = 0;
    if (how)
        memcpy(&blend, how, 4);
    *p = new SceGxmFragmentProgram{(const SceGxmProgram *)id, blend};
    return 0;
}
const SceGxmProgramParameter *sceGxmProgramFindParameterByName(const SceGxmProgram *p, const char *name)
{
    unsigned many;
    const SceGxmProgramParameter *const all = parameters(p, many);
    for (unsigned k = 0; k < many; k++)
        if (!strcmp(all[k].called(), name))
            return &all[k];
    return nullptr;
}
unsigned sceGxmProgramParameterGetResourceIndex(const SceGxmProgramParameter *p) { return (unsigned)p->at; }
SceSize sceGxmProgramGetDefaultUniformBufferSize(const SceGxmProgram *p)
{
    CALL();
    unsigned many, all = 0;
    const SceGxmProgramParameter *const of = parameters(p, many);
    for (unsigned k = 0; k < many; k++)
        if (of[k].category() == SCE_GXM_PARAMETER_CATEGORY_UNIFORM)
            all = std::max(all, 4u * (unsigned)(of[k].at + of[k].many()));
    return all;
}
int sceGxmCreateRenderTarget(const SceGxmRenderTargetParams *p, SceGxmRenderTarget **t) { return *t = new SceGxmRenderTarget{p->width, p->height}, 0; }
int sceGxmColorSurfaceInit(SceGxmColorSurface *s, SceGxmColorFormat, SceGxmColorSurfaceType, SceGxmColorSurfaceScaleMode, SceGxmOutputRegisterSize, unsigned w, unsigned h, unsigned stride, void *data)
{
    s->pbeEmitWords[0] = w;
    s->pbeEmitWords[1] = h;
    s->pbeEmitWords[2] = stride;
    s->pbeEmitWords[3] = (unsigned)(uintptr_t)data;
    return 0;
}
int sceGxmDepthStencilSurfaceInit(SceGxmDepthStencilSurface *s, SceGxmDepthStencilFormat, SceGxmDepthStencilSurfaceType, unsigned, void *depth, void *) { return s->depthData = depth, 0; }
void sceGxmDepthStencilSurfaceSetForceLoadMode(SceGxmDepthStencilSurface *, SceGxmDepthStencilForceLoadMode) {}
void sceGxmDepthStencilSurfaceSetForceStoreMode(SceGxmDepthStencilSurface *, SceGxmDepthStencilForceStoreMode) {}
int sceGxmBeginScene(SceGxmContext *, unsigned, const SceGxmRenderTarget *t, const SceGxmValidRegion *, SceGxmSyncObject *, SceGxmSyncObject *, const SceGxmColorSurface *c, const SceGxmDepthStencilSurface *z)
{
    CALL();
    fold();
    if (g_now.open || t->w != (int)c->pbeEmitWords[0] || t->h != (int)c->pbeEmitWords[1])
        missing("the scene before ended, or a target of its size,");
    g_now = Context();
    g_now.open = true;
    g_now.w = t->w;
    g_now.h = t->h;
    g_now.stride = (int)c->pbeEmitWords[2];
    g_now.colour = (void *)(uintptr_t)c->pbeEmitWords[3];
    g_now.depth = z ? z->depthData : nullptr;
    const uint32_t scene[] = {(uint32_t)g_now.w, (uint32_t)g_now.h, (uint32_t)g_now.stride, placed(g_now.colour), placed(g_now.depth)};
    g_seen.sum = mixed(g_seen.sum, scene);
    g_seen.scenes++;
    if (g_list)
        fprintf(g_list, "scene %d x %d, %08X %08X\n", g_now.w, g_now.h, scene[3], scene[4]);
    return 0;
}
int sceGxmEndScene(SceGxmContext *, const SceGxmNotification *, const SceGxmNotification *done)
{
    CALL();
    fold();
    if (!g_now.open)
        missing("a scene");
    g_now.open = false;
    g_given.clear();
    if (done && !g_slow.each) {
        *done->address = done->value;
    } else if (done) {
        g_slow.ends = std::max(g_slow.ends, g_slow.now) + g_slow.each;
        g_slow.scenes.push_back({done->address, done->value, g_slow.ends});
    }
    return 0;
}
void sceGxmSetVertexProgram(SceGxmContext *, const SceGxmVertexProgram *p)
{
    CALL();
    if (p != g_now.vertex)
        g_now.vertex_numbers = nullptr;
    g_now.vertex = p;
}
void sceGxmSetFragmentProgram(SceGxmContext *, const SceGxmFragmentProgram *p)
{
    CALL();
    if (p != g_now.fragment)
        g_now.fragment_numbers = nullptr;
    g_now.fragment = p;
}
int sceGxmReserveVertexDefaultUniformBuffer(SceGxmContext *, void **p) { return CALL(), g_now.vertex_numbers = (const float *)(*p = numbers_for(g_now.vertex->code)), 0; }
int sceGxmReserveFragmentDefaultUniformBuffer(SceGxmContext *, void **p) { return CALL(), g_now.fragment_numbers = (const float *)(*p = numbers_for(g_now.fragment->code)), 0; }
int sceGxmSetVertexDefaultUniformBuffer(SceGxmContext *, const void *p) { return CALL(), g_now.vertex_numbers = (const float *)p, 0; }
int sceGxmSetFragmentDefaultUniformBuffer(SceGxmContext *, const void *p) { return CALL(), g_now.fragment_numbers = (const float *)p, 0; }
int sceGxmSetUniformDataF(void *to, const SceGxmProgramParameter *p, unsigned from, unsigned many, const float *data)
{
    CALL();
    memcpy((float *)to + p->at + from, data, 4 * many);
    return 0;
}
int sceGxmSetVertexStream(SceGxmContext *, unsigned, const void *p) { return CALL(), g_now.stream = p, 0; }
int sceGxmSetFragmentTexture(SceGxmContext *, unsigned n, const SceGxmTexture *t)
{
    CALL();
    g_now.texture[n] = *t;
    g_now.has_texture[n] = true;
    return 0;
}
void sceGxmSetFrontDepthFunc(SceGxmContext *, SceGxmDepthFunc f) { CALL(), g_now.func = (int)((unsigned)f >> 22); }
void sceGxmSetFrontDepthWriteEnable(SceGxmContext *, SceGxmDepthWriteMode m) { CALL(), g_now.write = m != SCE_GXM_DEPTH_WRITE_ENABLED; }
void sceGxmSetCullMode(SceGxmContext *, SceGxmCullMode m) { CALL(), g_now.cull = (int)m; }
void sceGxmSetViewport(SceGxmContext *, float a, float b, float c, float d, float e, float f)
{
    CALL();
    const float v[6] = {a, b, c, d, e, f};
    memcpy(g_now.view, v, sizeof v);
    g_now.viewed = true;
}
void sceGxmSetRegionClip(SceGxmContext *, SceGxmRegionClipMode m, unsigned a, unsigned b, unsigned c, unsigned d)
{
    CALL();
    g_now.clip = (int)((unsigned)m >> 30);
    const unsigned box[4] = {a, b, c, d};
    memcpy(g_now.box, box, sizeof box);
    if (m == SCE_GXM_REGION_CLIP_NONE)
        memset(g_now.box, 0, sizeof box);
}
int sceGxmDraw(SceGxmContext *, SceGxmPrimitiveType kind, SceGxmIndexFormat, const void *indices, unsigned many)
{
    CALL();
    g_seen.draws++;
    Context &c = g_now;
    if (!c.open || !c.vertex || !c.fragment || !c.stream || !c.viewed || c.func < 0 || c.write < 0 || c.cull < 0 || c.clip < 0) {
        missing(!c.open ? "a scene" : !c.vertex || !c.fragment ? "a program" : !c.stream ? "corners" : !c.viewed ? "a viewport" : c.clip < 0 ? "a clip" : "its depth or its sides");
        return 0;
    }
    uint64_t h = mixed(0xCBF29CE484222325ull, (uint32_t)kind);
    unsigned all;
    const SceGxmProgramParameter *const p = parameters(c.fragment->code, all);
    h = mixed(h, c.vertex->code, 0x40);
    h = mixed(h, c.fragment->code, 0x40);
    h = mixed(h, c.fragment->blend);
    for (unsigned k = 0; k < all; k++)
        if (p[k].category() == SCE_GXM_PARAMETER_CATEGORY_SAMPLER) {
            if (!c.has_texture[p[k].at]) {
                missing("a texture");
                continue;
            }
            SceGxmTexture t = c.texture[p[k].at];
            const uint32_t where[2] = {placed((const void *)(uintptr_t)(t.data_addr << 2)), placed((const void *)(uintptr_t)(t.palette_addr << 6))};
            t.data_addr = 0;
            t.palette_addr = 0;
            h = mixed(mixed(h, t), where);
        }
    const int state[4] = {c.func, c.write, c.cull, c.clip};
    h = mixed(mixed(mixed(h, state), c.box), c.view);
    h = numbers(h, c.vertex->code, c.vertex_numbers, "the vertex program's numbers");
    h = numbers(h, c.fragment->code, c.fragment_numbers, "the program's numbers");
    if (h != g_state || !g_many) {
        fold();
        g_state = h;
        g_triangles = 0;
    }
    const uint16_t *const index = (const uint16_t *)indices;
    const unsigned stride = c.vertex->stride;
    g_many += many;
    static const void *last;                    // a draw's second pass has the first one's
    for (unsigned k = 0; k < many && !g_chip_apart; k++) {
        const char *const corner = (const char *)c.stream + index[k] * stride;
        g_triangles = mixed(g_triangles, corner, stride);
        if (stride == sizeof(ror::GlVertex) && indices != last)
            g_seen.triangles = chip_corner(g_seen.triangles, corner);
    }
    last = indices;
    if (stride == 16 && many == 6 && !g_chip_apart)
        paste((const float *)c.stream);
    return 0;
}
static int texture_begun(SceGxmTexture *t, const void *data, SceGxmTextureFormat f, uint32_t kind)
{
    CALL();
    memset(t, 0, sizeof *t);
    t->data_addr = (uint32_t)(uintptr_t)data >> 2;
    t->generic2.type = kind >> 29;
    t->generic2.base_format = (uint32_t)f >> 24 & 31;
    t->swizzle_format = (uint32_t)f >> 12 & 7;
    t->generic.format0 = (uint32_t)f >> 31;
    return 0;
}
int sceGxmTextureInitLinear(SceGxmTexture *t, const void *data, SceGxmTextureFormat f, unsigned w, unsigned h, unsigned)
{
    texture_begun(t, data, f, SCE_GXM_TEXTURE_LINEAR);
    t->generic2.width = w - 1;
    t->generic2.height = h - 1;
    return 0;
}
int sceGxmTextureInitSwizzled(SceGxmTexture *t, const void *data, SceGxmTextureFormat f, unsigned w, unsigned h, unsigned)
{
    texture_begun(t, data, f, SCE_GXM_TEXTURE_SWIZZLED);
    t->swizzled_cube.width_pot = (uint32_t)__builtin_ctz(w);
    t->swizzled_cube.height_pot = (uint32_t)__builtin_ctz(h);
    return 0;
}
int sceGxmTextureSetPalette(SceGxmTexture *t, const void *p) { return CALL(), t->palette_addr = (uint32_t)(uintptr_t)p >> 6, 0; }
int sceGxmTextureSetMinFilter(SceGxmTexture *t, SceGxmTextureFilter f) { return CALL(), t->generic.min_filter = (uint32_t)f, 0; }
int sceGxmTextureSetMagFilter(SceGxmTexture *t, SceGxmTextureFilter f) { return CALL(), t->generic.mag_filter = (uint32_t)f, 0; }
int sceGxmTextureSetUAddrMode(SceGxmTexture *t, SceGxmTextureAddrMode m) { return CALL(), t->generic.uaddr_mode = (uint32_t)m, 0; }
int sceGxmTextureSetVAddrMode(SceGxmTexture *t, SceGxmTextureAddrMode m) { return CALL(), t->generic.vaddr_mode = (uint32_t)m, 0; }

SceUID sceKernelAllocMemBlock(const char *, SceKernelMemBlockType, SceSize size, SceKernelAllocMemBlockOpt *)
{
    // Below 0x80000000 and at a multiple of 256 KB, as the system gives the chip's own.
    void *const p = mmap(nullptr, size + (256 << 10), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED)
        return -1;
    g_blocks.push_back(Block{(char *)(((uintptr_t)p + (256 << 10) - 1) & ~(uintptr_t)((256 << 10) - 1)), size});
    return (SceUID)g_blocks.size();
}
int sceKernelGetMemBlockBase(SceUID id, void **p) { return *p = g_blocks[(size_t)id - 1].base, 0; }
int sceKernelFreeMemBlock(SceUID) { return 0; }
int sceKernelGetFreeMemorySize(SceKernelFreeMemorySizeInfo *i) { return i->size_cdram = 100 << 20, 0; }
int sceKernelDelayThread(SceUInt us)
{
    g_slow.now += us;
    g_slow.looks++;
    while (!g_slow.scenes.empty() && g_slow.scenes.front().ends <= g_slow.now) {
        const auto &s = g_slow.scenes.front();
        *s.address = s.value;
        g_slow.late = std::max(g_slow.late, (unsigned)(g_slow.now - s.ends));
        g_slow.scenes.pop_front();
    }
    return 0;
}
SceInt64 sceKernelGetSystemTimeWide(void) { return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
int scePowerSetBusClockFrequency(int) { return 0; }
int scePowerSetGpuClockFrequency(int) { return 0; }
int scePowerSetGpuXbarClockFrequency(int) { return 0; }
int scePowerGetGpuClockFrequency(void) { return 0; }
int sceDisplayGetVcount(void) { return 0; }
int sceDisplayWaitVblankStart(void) { return 0; }
int sceDisplaySetFrameBuf(const SceDisplayFrameBuf *, SceDisplaySetBufSync) { return 0; }
}
namespace ror {
unsigned gl_shown(int, unsigned card) { return card; }
void gl_then(void (*what)(void *), void *arg) { what(arg); }
void gl_settle() {}
}

#endif
