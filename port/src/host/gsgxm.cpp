// gsgl.h for a PS Vita, with the system's own library for its graphics chip (GXM)
// and the shaders in gxm/. How and why: notes/VITA_GXM.md. (G): a guess that no
// console has confirmed.
//
// The chip draws in scenes: one target from "begin" to "end", kept open here
// while the draws go to the same one. Memory is one for the two processors, so
// nothing is sent; what costs is waiting, and each scene more.
#include "gsgl.h"
#include "gsgl_alpha.h"
#include "gsgl_chip.h"
#include "enhance.h"
#include "runtime.h"
#include "spent.h"

#include <psp2/display.h>
#include <psp2/gxm.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>

#include <math.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <deque>
#include <map>
#include <unordered_map>

#include "gxm/shaders.h"

extern "C" int ror_wide(void);

namespace ror {

namespace {

enum { SCREEN_W = 960, SCREEN_H = 544, SLOTS = 6 };

bool failed(const char *what, int code)
{
    if (code >= 0)
        return false;
    static std::map<std::string, int> told;         // each once: they come sixty times a second
    if (told[what]++ == 0)
        log("graphics chip: %s: %08X", what, (unsigned)code);
    return true;
}
void once(const char *what)
{
    static std::map<std::string, int> told;
    if (told[what]++ == 0)
        log("graphics chip: %s", what);
}

// ------------------------------------------------------------ what the chip has finished

SceGxmContext *g_context;
volatile unsigned *g_done;                  // the last scene the chip has finished
std::atomic<bool> g_stuck{false};           // it stopped answering: nobody waits again
unsigned g_scene = 0;                       // the last one ended; the open one is the next

std::atomic<unsigned> g_chip_waits{0}, g_chip_looks{0};     // waits that had to, and how often they looked
bool finished(unsigned scene) { return (int)(*g_done - scene) >= 0; }
void wait_for(unsigned scene)
{
    // sceGxmNotificationWait waits for one exact number, and a later scene may write its own first. So it looks now and then. Each
    // look wakes the thread and takes a processor from another: often only at first, for a wait of milliseconds need not end to the 50 us.
    enum { SOON = 50, SOON_LOOKS = 4, LATER = 250, MOST = 5000000 };
    unsigned slept = 0;
    for (int n = 0; !finished(scene); n++) {
        if (slept >= MOST) {                // five seconds at least: better a wrong picture than a program that hangs
            once("it does not finish what it was given");
            g_stuck = true;
        }
        if (g_stuck)
            return;
        const unsigned us = n < SOON_LOOKS ? SOON : LATER;
        sceKernelDelayThread(us);
        slept += us;
        g_chip_waits += n == 0;
        g_chip_looks++;
    }
}

// ------------------------------------------------------------ memory

// Memory the chip can reach, in blocks: its own first, then the console's. What is
// given back is used again only when the last scene that could read it is done.
struct Piece {
    char *base;
    unsigned size;
    std::map<unsigned, unsigned> room;      // from, how much
};
std::vector<Piece> g_blocks;
struct Going { void *p; unsigned scene; };
std::deque<Going> g_going;
std::unordered_map<void *, unsigned> g_sizes;
unsigned g_used;

bool new_block(unsigned type, unsigned size)
{
    const SceUID id = sceKernelAllocMemBlock("graphics", (SceKernelMemBlockType)type, size, nullptr);
    void *base = nullptr;
    if (id < 0 || sceKernelGetMemBlockBase(id, &base) < 0)
        return false;
    if (failed("mapping memory", sceGxmMapMemory(base, size, SCE_GXM_MEMORY_ATTRIB_RW))) {
        sceKernelFreeMemBlock(id);
        return false;
    }
    g_blocks.push_back(Piece{(char *)base, size, {{0, size}}});
    return true;
}
void give_back(void *p)
{
    const unsigned size = g_sizes[p];
    g_sizes.erase(p);
    g_used -= size;
    for (Piece &b : g_blocks) {
        if ((char *)p < b.base || (char *)p >= b.base + b.size)
            continue;
        unsigned at = (unsigned)((char *)p - b.base), n = size;
        auto next = b.room.lower_bound(at);
        if (next != b.room.end() && next->first == at + n) {
            n += next->second;
            next = b.room.erase(next);
        }
        if (next != b.room.begin()) {
            auto before = std::prev(next);
            if (before->first + before->second == at) {
                before->second += n;
                return;
            }
        }
        b.room[at] = n;
        return;
    }
}
void *take_now(unsigned size, unsigned align)
{
    for (Piece &b : g_blocks)
        for (auto r = b.room.begin(); r != b.room.end(); ++r) {
            const unsigned from = r->first, all = r->second, at = (from + align - 1) & ~(align - 1);
            if (at - from + size > all)
                continue;
            b.room.erase(r);
            if (at > from)
                b.room[from] = at - from;
            if (all > at - from + size)
                b.room[at + size] = all - (at - from + size);
            g_sizes[b.base + at] = size;
            g_used += size;
            return b.base + at;
        }
    return nullptr;
}
void end_scene(int why);
void collect(bool all)
{
    while (!g_going.empty() && (all || finished(g_going.front().scene))) {
        wait_for(g_going.front().scene);
        give_back(g_going.front().p);
        g_going.pop_front();
    }
}
enum { MORE = 8 << 20, MORE_BLOCKS = 4 };
void *take(unsigned size, unsigned align = SCE_GXM_TEXTURE_ALIGNMENT)
{
    size = (size + 63) & ~63u;
    collect(false);
    void *p = take_now(size, align);
    static int more;
    if (!p && more < MORE_BLOCKS && size <= MORE) {
        more++;
        if (new_block(SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, MORE)) {
            log("graphics chip: its own memory is full, 8 MB more from the console's");
            p = take_now(size, align);
        }
    }
    if (!p) {
        end_scene(GL_END_ROOM);
        collect(true);
        p = take_now(size, align);
    }
    if (!p)
        once("no memory left: something will not be drawn");
    return p;
}
void leave(void *p)
{
    if (p)
        g_going.push_back(Going{p, g_scene + 1});       // the open scene may use it
}

// ------------------------------------------------------------ images

struct Image {
    void *data = nullptr;
    int w = 0, h = 0;                       // in the GS's pixels for a target
    int stride = 0;                         // pixels in a row of memory
    int at = 0;                             // where the texels begin: behind the palette, if they are indices
    bool depth = false, target = false, swizzled = false;
    unsigned drawn = 0;                     // the last scene that drew in it
    int with = -1;                          // the depth last used with this colour
    AlphaSet alphas;                        // of a texture; a target may have any
    struct Look { int how = -1; const void *of = nullptr; SceGxmTexture is; };
    mutable Look looks[2];                  // as texture_of made it last, and before that in another way
    mutable bool look = false;              // which of the two was the last
};
std::vector<Image> g_images;
int g_scale = 1;
bool g_repeats;                             // the chip repeats a picture that it has drawn: first_try

// `opaque`: read as if its alpha were 1.
void texture_of(const Image &i, SceGxmTexture &t, bool filter, bool repeat_u, bool repeat_v, bool opaque = false)
{
    // Nearly always as the last time: seven calls of the library less.
    const int how = filter | repeat_u << 1 | repeat_v << 2 | opaque << 3;
    for (const bool k : {i.look, !i.look})
        if (i.looks[k].how == how && i.looks[k].of == i.data && !g_chip_all_again) {
            t = i.looks[i.look = k].is;
            return;
        }
    const SceGxmTextureFormat colours = opaque ? SCE_GXM_TEXTURE_FORMAT_X8U8U8U8_1BGR : SCE_GXM_TEXTURE_FORMAT_U8U8U8U8_ABGR;
    const int n = i.target ? g_scale : 1;
    if (i.at) {
        failed("a texture", (i.swizzled ? sceGxmTextureInitSwizzled : sceGxmTextureInitLinear)(&t, (char *)i.data + i.at, opaque ? SCE_GXM_TEXTURE_FORMAT_P8_1BGR : SCE_GXM_TEXTURE_FORMAT_P8_ABGR,
                                                                                            (unsigned)i.w, (unsigned)i.h, 0));
        sceGxmTextureSetPalette(&t, i.data);
    } else if (i.swizzled)
        failed("a texture", sceGxmTextureInitSwizzled(&t, i.data, colours, (unsigned)i.w, (unsigned)i.h, 0));
    else
        failed("a texture", sceGxmTextureInitLinear(&t, i.data, colours, (unsigned)(i.w * n), (unsigned)(i.h * n), 0));
    const SceGxmTextureFilter f = filter ? SCE_GXM_TEXTURE_FILTER_LINEAR : SCE_GXM_TEXTURE_FILTER_POINT;
    sceGxmTextureSetMinFilter(&t, f);
    sceGxmTextureSetMagFilter(&t, f);
    t.generic.min_filter = t.generic.mag_filter = (uint32_t)f;      // one of the two calls may not take (G)
    sceGxmTextureSetUAddrMode(&t, repeat_u ? SCE_GXM_TEXTURE_ADDR_REPEAT : SCE_GXM_TEXTURE_ADDR_CLAMP);
    sceGxmTextureSetVAddrMode(&t, repeat_v ? SCE_GXM_TEXTURE_ADDR_REPEAT : SCE_GXM_TEXTURE_ADDR_CLAMP);
    i.look = !i.look;
    i.looks[i.look] = {how, i.data, t};
}

int keep(const Image &i)
{
    for (size_t k = 0; k < g_images.size(); k++)
        if (!g_images[k].data) {
            g_images[k] = i;
            return (int)k;
        }
    g_images.push_back(i);
    return (int)g_images.size() - 1;
}

// ------------------------------------------------------------ scenes

SceGxmRenderTarget *render_target(int w, int h)
{
    static std::map<std::pair<int, int>, SceGxmRenderTarget *> made;
    SceGxmRenderTarget *&t = made[{w, h}];
    if (!t) {
        SceGxmRenderTargetParams p = {};
        p.width = (uint16_t)w;
        p.height = (uint16_t)h;
        p.scenesPerFrame = 8;               // the most it takes
        p.multisampleMode = SCE_GXM_MULTISAMPLE_NONE;
        p.driverMemBlock = -1;                    // the library finds it memory
        if (failed("a render target", sceGxmCreateRenderTarget(&p, &t)))
            t = nullptr;
    }
    return t;
}

// Three pictures' vertices, one after the other and round again.
enum { RING = 6 << 20 };
char *g_ring;
uint64_t g_ring_in, g_ring_out;             // bytes ever put in, and free again
struct Mark { unsigned scene; uint64_t to; };
std::deque<Mark> g_marks;
uint64_t g_kept_from = ~0ull;               // where the vertices of the orders that wait begin; ~0: none wait

struct {
    bool open = false;
    void *colour = nullptr;
    int depth = -1, w = 0, h = 0;           // in the target's own pixels
} g_now;
GlCounts g_counts;
// What the chip has been told in this scene. The library keeps each setting until another comes or the scene ends, the numbers of
// a program as long as it is the program: so it is told only what is new. (SDL's renderer for this console, which has run on
// many, goes by the same for the programs, the texture, the viewport, the clip and the vertices' numbers.)
struct Told {
    const void *vertex = nullptr, *fragment = nullptr;
    int func = -1, z = -1, clip = -1;
    uint16_t box[4];
    bool viewed = false, textured[2] = {}, numbered[2] = {};
    SceGxmTexture texture[2];               // the unit is the place in it
    float numbers[2][72];
} g_told;
void forget_told()
{
    Told &t = g_told;
    t.vertex = t.fragment = nullptr;
    t.func = t.z = t.clip = -1;
    t.viewed = t.textured[0] = t.textured[1] = t.numbered[0] = t.numbered[1] = false;
}
// Is it news? Then the chip is told, and it is no more.
template <class T> bool news(T &has, T is)
{
    const bool same = has == is && !g_chip_all_again;
    (same ? g_counts.known : g_counts.told)++;
    has = is;
    return !same;
}
bool news(void *has, bool &there, const void *is, size_t bytes)
{
    const bool same = there && !g_chip_all_again && !memcmp(has, is, bytes);
    (same ? g_counts.known : g_counts.told)++;
    if (!same)
        memcpy(has, is, bytes);
    there = true;
    return !same;
}

unsigned microseconds() { return (unsigned)sceKernelGetSystemTimeWide(); }
struct Took {                               // the time until the end of a block, added to one of them
    unsigned &to;
    Spent *const on = g_spent_here;         // it looks at the clock for its own sake: that is enough
    const int was;
    const unsigned from;
    explicit Took(unsigned &t, int part = SPENT_CARD) : to(t), was(on ? on->turn(part) : 0), from(on ? on->since : microseconds()) {}
    ~Took()
    {
        if (on)
            on->turn(was);
        to += (on ? on->since : microseconds()) - from;
    }
    Took(const Took &) = delete;
    Took &operator=(const Took &) = delete;
};

bool begin_scene(void *colour, int stride, int w, int h, int depth)
{
    SceGxmColorSurface surface;
    if (failed("a colour surface", sceGxmColorSurfaceInit(&surface, SCE_GXM_COLOR_FORMAT_U8U8U8U8_ABGR, SCE_GXM_COLOR_SURFACE_LINEAR,
                                                          SCE_GXM_COLOR_SURFACE_SCALE_NONE, SCE_GXM_OUTPUT_REGISTER_SIZE_32BIT,
                                                          (unsigned)w, (unsigned)h, (unsigned)stride, colour)))
        return false;
    SceGxmDepthStencilSurface z;
    if (depth >= 0) {
        const Image &d = g_images[(size_t)depth];
        if (failed("a depth surface", sceGxmDepthStencilSurfaceInit(&z, SCE_GXM_DEPTH_STENCIL_FORMAT_DF32, SCE_GXM_DEPTH_STENCIL_SURFACE_LINEAR,
                                                                    (unsigned)d.stride, d.data, nullptr)))
            return false;
        sceGxmDepthStencilSurfaceSetForceLoadMode(&z, SCE_GXM_DEPTH_STENCIL_FORCE_LOAD_ENABLED);
        sceGxmDepthStencilSurfaceSetForceStoreMode(&z, SCE_GXM_DEPTH_STENCIL_FORCE_STORE_ENABLED);
    }
    SceGxmRenderTarget *const t = render_target(w, h);
    if (!t || failed("beginning a scene", sceGxmBeginScene(g_context, 0, t, nullptr, nullptr, nullptr, &surface, depth >= 0 ? &z : nullptr)))
        return false;
    forget_told();
    g_now.open = true;
    g_now.colour = colour;
    g_now.depth = depth;
    g_now.w = w;
    g_now.h = h;
    return true;
}
void end_scene(int why)
{
    if (!g_now.open)
        return;
    g_now.open = false;
    const SceGxmNotification told = {g_done, ++g_scene};
    failed("ending a scene", sceGxmEndScene(g_context, nullptr, &told));
    g_marks.push_back(Mark{g_scene, std::min(g_kept_from, g_ring_in)});
    g_counts.scenes++;
    g_counts.ended[why]++;
}
void wait_all(int why)
{
    end_scene(why);
    const Took time(g_counts.waited, SPENT_CHIP);
    wait_for(g_scene);
}

// Room for vertices of the open scene, or for their indices, or none if it has to end first.
void *vertices(unsigned bytes)
{
    bytes = (bytes + 15) & ~15u;
    uint64_t at = g_ring_in;
    if (at % RING + bytes > RING)
        at += RING - at % RING;
    while (at + bytes > g_ring_out + RING) {
        if (g_marks.empty())
            return nullptr;
        const Took time(g_counts.waited, SPENT_CHIP);
        wait_for(g_marks.front().scene);
        g_ring_out = g_marks.front().to;
        g_marks.pop_front();
    }
    g_ring_in = at + bytes;
    return g_ring + at % RING;
}

// ------------------------------------------------------------ programs

SceGxmShaderPatcher *g_patcher;
uint16_t *g_indices;                        // 0, 1, 2 ...
enum { MOST = 65535 };                      // vertices in one call, whole triangles

// Where a program looks for its numbers: each has a place in the buffer that the library gives for them (the resource index, in
// words). So they are laid out once, when the draw is worked out, and go to the chip's lists as they lie. sceGxmSetUniformDataF
// looks the place up for each; what it writes says whether we have it right (laid_out).
struct Place {
    const SceGxmProgramParameter *is = nullptr;
    int at = -1, many = 0;                  // words
};
bool g_as_they_lie = true;
Place place_of(const SceGxmProgram *code, const char *name, int many)
{
    Place p;
    p.is = sceGxmProgramFindParameterByName(code, name);
    if (!p.is)
        return p;
    p.at = (int)sceGxmProgramParameterGetResourceIndex(p.is);
    p.many = many;
    static const float some[4] = {1, 2, 3, 4};
    static float seen[256];
    memset(seen, 0, sizeof seen);
    if (p.at < 0 || p.at + many > 72) {
        log("graphics chip: %s is at %d", name, p.at);
        p.is = nullptr;
        return p;
    }
    sceGxmSetUniformDataF(seen, p.is, 0, (unsigned)many, some);
    for (int k = 0; k < 256; k++)
        if (seen[k] != (k >= p.at && k < p.at + many ? some[k - p.at] : 0)) {
            if (g_as_they_lie)
                log("graphics chip: %s is not where it says; its numbers go one by one", name);
            g_as_they_lie = false;
            break;
        }
    return p;
}

struct Vertices {
    SceGxmVertexProgram *program = nullptr;
    Place view, depth, place, more, fogged;
    int words = 0;                          // of all of them
} g_vertex[2][2], g_vertex_show;               // [the fog][s and t divided there], see gs_v.cg

const char *const kUniforms[] = {"uSize", "uPeriod", "uLimits", "uAdd", "uColour", "uAlpha", "uKeep", "uLod",
                                 "uFog", "uTest", "uOwn", "uBlendS", "uBlendF", "uDest", "uLook", "uFrom",
                                 "uBias", "uLeast"};
enum { U_SIZE, U_PERIOD, U_LIMITS, U_ADD, U_COLOUR, U_ALPHA, U_KEEP, U_LOD, U_FOG, U_TEST, U_OWN, U_BLENDS, U_BLENDF, U_DEST, U_LOOK, U_FROM, U_BIAS, U_LEAST, UNIFORMS };
struct Numbers { float of[UNIFORMS][4]; };

struct Pixel {                              // a fragment shader
    const SceGxmProgram *code = nullptr;
    SceGxmShaderPatcherId id = nullptr;
    Place at[UNIFORMS];
    int words = 0;
    int texture = -1, picture = -1;         // which of the chip's units each is read from
    std::vector<std::pair<uint32_t, SceGxmFragmentProgram *>> with;     // each way of blending
};
const uint32_t *const kVertex[2][2] = {{k_gs_v00, k_gs_v01}, {k_gs_v10, k_gs_v11}};
Pixel g_pixels[3][2][2][5], g_fast[2][2][2], g_lean[2][2][3][5], g_show[2];

bool ready(Pixel &p, const uint32_t *words)
{
    p.code = (const SceGxmProgram *)words;
    if (failed("a shader", sceGxmProgramCheck(p.code)) || failed("a shader's place", sceGxmShaderPatcherRegisterProgram(g_patcher, p.code, &p.id)))
        return false;
    for (int k = 0; k < UNIFORMS; k++) {
        p.at[k] = place_of(p.code, kUniforms[k], 4);
        p.words = std::max(p.words, p.at[k].at + p.at[k].many);
    }
    if (const SceGxmProgramParameter *const t = sceGxmProgramFindParameterByName(p.code, "uTexture"))
        p.texture = (int)sceGxmProgramParameterGetResourceIndex(t);
    if (const SceGxmProgramParameter *const t = sceGxmProgramFindParameterByName(p.code, "uPicture"))
        p.picture = (int)sceGxmProgramParameterGetResourceIndex(t);
    return true;
}
SceGxmFragmentProgram *blended(Pixel &p, SceGxmBlendInfo how, const uint32_t *vertex)
{
    uint32_t key;
    static_assert(sizeof how == sizeof key, "SceGxmBlendInfo");
    memcpy(&key, &how, sizeof key);
    for (const auto &w : p.with)
        if (w.first == key)
            return w.second;
    const bool all = how.colorMask == SCE_GXM_COLOR_MASK_ALL && how.colorFunc == SCE_GXM_BLEND_FUNC_NONE && how.alphaFunc == SCE_GXM_BLEND_FUNC_NONE;
    SceGxmFragmentProgram *made = nullptr;
    failed("a shader with its blending", sceGxmShaderPatcherCreateFragmentProgram(g_patcher, p.id, SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4,
        SCE_GXM_MULTISAMPLE_NONE, all ? nullptr : &how, (const SceGxmProgram *)vertex, &made));
    p.with.push_back({key, made});
    return made;
}

bool vertex_program(Vertices &v, const uint32_t *words, const SceGxmVertexAttribute *attributes, const char *const *names, int count, int stride)
{
    const SceGxmProgram *const code = (const SceGxmProgram *)words;
    SceGxmShaderPatcherId id;
    if (failed("the vertex shader", sceGxmProgramCheck(code)) || failed("its place", sceGxmShaderPatcherRegisterProgram(g_patcher, code, &id)))
        return false;
    SceGxmVertexAttribute a[4];
    for (int k = 0; k < count; k++) {
        const SceGxmProgramParameter *const p = sceGxmProgramFindParameterByName(code, names[k]);
        if (!p) {
            log("graphics chip: the vertex shader has no %s", names[k]);
            return false;
        }
        a[k] = attributes[k];
        a[k].regIndex = (uint16_t)sceGxmProgramParameterGetResourceIndex(p);
    }
    const SceGxmVertexStream stream = {(uint16_t)stride, SCE_GXM_INDEX_SOURCE_INDEX_16BIT};
    v.view = place_of(code, "uView", 4);
    v.depth = place_of(code, "uDepth", 2);
    v.place = place_of(code, "uPlace", 4);
    v.more = place_of(code, "uMore", 4);
    v.fogged = place_of(code, "uFogged", 4);
    for (const Place *p : {&v.view, &v.depth, &v.place, &v.more, &v.fogged})
        v.words = std::max(v.words, p->at + p->many);
    return !failed("the vertex program", sceGxmShaderPatcherCreateVertexProgram(g_patcher, id, a, (unsigned)count, &stream, 1, &v.program));
}

void *plain_memory(unsigned size)           // the console's own, for the chip's lists
{
    const SceUID id = sceKernelAllocMemBlock("graphics lists", SCE_KERNEL_MEMBLOCK_TYPE_USER_RW_UNCACHE, (size + 0xFFF) & ~0xFFFu, nullptr);
    void *base = nullptr;
    if (failed("memory for its lists", id) || failed("that memory's place", sceKernelGetMemBlockBase(id, &base)))
        return nullptr;
    return base;
}
void *lists(unsigned size)
{
    void *const p = plain_memory(size);
    return p && !failed("mapping its lists", sceGxmMapMemory(p, (size + 0xFFF) & ~0xFFFu, SCE_GXM_MEMORY_ATTRIB_RW)) ? p : nullptr;
}

bool start_chip()
{
    SceGxmInitializeParams first = {};
    first.displayQueueMaxPendingCount = 0;              // the window shows our slots itself: gl_present
    first.parameterBufferSize = SCE_GXM_DEFAULT_PARAMETER_BUFFER_SIZE;
    if (failed("starting it", sceGxmInitialize(&first)))
        return false;
    g_done = sceGxmGetNotificationRegion();
    *g_done = 0;

    enum { USSE = SCE_GXM_DEFAULT_FRAGMENT_USSE_RING_BUFFER_SIZE, PATCH = 256 << 10 };
    static char host[8 << 10] __attribute__((aligned(16)));
    SceGxmContextParams c = {};
    c.hostMem = host;
    c.hostMemSize = sizeof host;
    c.vdmRingBufferMem = lists(c.vdmRingBufferMemSize = SCE_GXM_DEFAULT_VDM_RING_BUFFER_SIZE);
    c.vertexRingBufferMem = lists(c.vertexRingBufferMemSize = SCE_GXM_DEFAULT_VERTEX_RING_BUFFER_SIZE);
    c.fragmentRingBufferMem = lists(c.fragmentRingBufferMemSize = SCE_GXM_DEFAULT_FRAGMENT_RING_BUFFER_SIZE);
    c.fragmentUsseRingBufferMem = plain_memory(c.fragmentUsseRingBufferMemSize = USSE);
    if (!c.vdmRingBufferMem || !c.vertexRingBufferMem || !c.fragmentRingBufferMem || !c.fragmentUsseRingBufferMem
        || failed("mapping its lists of code", sceGxmMapFragmentUsseMemory(c.fragmentUsseRingBufferMem, USSE, &c.fragmentUsseRingBufferOffset))
        || failed("its context", sceGxmCreateContext(&c, &g_context)))
        return false;

    SceGxmShaderPatcherParams p = {};
    p.hostAllocCallback = [](void *, SceSize size) { return malloc(size); };
    p.hostFreeCallback = [](void *, void *mem) { free(mem); };
    p.bufferMem = lists(p.bufferMemSize = PATCH);
    p.vertexUsseMem = plain_memory(p.vertexUsseMemSize = PATCH);
    p.fragmentUsseMem = plain_memory(p.fragmentUsseMemSize = PATCH);
    if (!p.bufferMem || !p.vertexUsseMem || !p.fragmentUsseMem
        || failed("mapping code", sceGxmMapVertexUsseMemory(p.vertexUsseMem, PATCH, &p.vertexUsseOffset))
        || failed("mapping code", sceGxmMapFragmentUsseMemory(p.fragmentUsseMem, PATCH, &p.fragmentUsseOffset))
        || failed("its patcher", sceGxmShaderPatcherCreate(&p, &g_patcher)))
        return false;

    static const SceGxmVertexAttribute corners[] = {
        {0, 0, SCE_GXM_ATTRIBUTE_FORMAT_F32, 3, 0}, {0, 12, SCE_GXM_ATTRIBUTE_FORMAT_F32, 3, 0},
        {0, 24, SCE_GXM_ATTRIBUTE_FORMAT_F32, 4, 0}, {0, 40, SCE_GXM_ATTRIBUTE_FORMAT_F32, 1, 0}};
    static const char *const names[] = {"position", "stq", "color", "fog"};
    static const SceGxmVertexAttribute flat[] = {{0, 0, SCE_GXM_ATTRIBUTE_FORMAT_F32, 2, 0}, {0, 8, SCE_GXM_ATTRIBUTE_FORMAT_F32, 2, 0}};
    static const char *const flat_names[] = {"position", "place"};
    static_assert(sizeof(GlVertex) == 44, "the vertex shader's");
    for (int fog = 0; fog < 2; fog++)
        for (int ahead = 0; ahead < 2; ahead++) {
            Vertices &v = g_vertex[fog][ahead];
            if (!vertex_program(v, kVertex[fog][ahead], corners, names, 4, sizeof(GlVertex)) || !v.view.is || !v.depth.is || !v.place.is || !v.more.is || (fog && !v.fogged.is))
                return false;
        }
    if (!vertex_program(g_vertex_show, k_show_v, flat, flat_names, 2, 16) || !ready(g_show[0], k_show_f0) || !ready(g_show[1], k_show_f1))
        return false;

    g_blocks.reserve(1 + MORE_BLOCKS);      // gl_counts looks at them from another thread
    // The chip's own memory: all but a little, which others of the system's may want.
    SceKernelFreeMemorySizeInfo room = {};
    room.size = sizeof room;
    sceKernelGetFreeMemorySize(&room);
    unsigned size = (unsigned)room.size_cdram > 4u << 20 ? ((unsigned)room.size_cdram - (4u << 20)) & ~0x3FFFFu : 0;
    size = std::min(size, 96u << 20);
    while (size >= 8u << 20 && !new_block(SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, size))
        size -= 4u << 20;
    g_ring = (char *)lists(RING);
    g_indices = (uint16_t *)lists(MOST * 2);
    if (g_blocks.empty() || !g_ring || !g_indices)
        return false;
    for (unsigned k = 0; k < MOST; k++)
        g_indices[k] = (uint16_t)k;
    // The most there is, as start.cpp asks for the processor's.
    scePowerSetBusClockFrequency(222);
    scePowerSetGpuClockFrequency(222);
    scePowerSetGpuXbarClockFrequency(166);
    log("drawing with the console's graphics chip at %d MHz, %u MB of its own memory", scePowerGetGpuClockFrequency(), size >> 20);
    return true;
}

// ------------------------------------------------------------ plain copies

struct Flat { float x, y, s, t; };          // x and y from -1 to 1, up

// `from` over a rectangle of the open scene's target.
void paste(const Image &from, bool filter, const Flat &a, const Flat &b, const Numbers *look, bool repeat = false)
{
    Pixel &p = g_show[look != nullptr];
    SceGxmBlendInfo all = {};
    all.colorMask = SCE_GXM_COLOR_MASK_ALL;
    SceGxmFragmentProgram *const program = blended(p, all, k_show_v);
    Flat *const v = (Flat *)vertices(6 * sizeof(Flat));
    if (!v || !program)
        return;
    const Flat four[4] = {a, {b.x, a.y, b.s, a.t}, {a.x, b.y, a.s, b.t}, b};
    static const int order[6] = {0, 1, 2, 1, 3, 2};
    for (int k = 0; k < 6; k++)
        v[k] = four[order[k]];
    sceGxmSetVertexProgram(g_context, g_vertex_show.program);
    sceGxmSetFragmentProgram(g_context, program);
    sceGxmSetFrontDepthFunc(g_context, SCE_GXM_DEPTH_FUNC_ALWAYS);
    sceGxmSetFrontDepthWriteEnable(g_context, SCE_GXM_DEPTH_WRITE_DISABLED);
    sceGxmSetRegionClip(g_context, SCE_GXM_REGION_CLIP_NONE, 0, 0, 0, 0);
    sceGxmSetCullMode(g_context, SCE_GXM_CULL_NONE);
    const float w = (float)g_now.w / 2, h = (float)g_now.h / 2;
    sceGxmSetViewport(g_context, w, w, h, h, 0, 1);
    SceGxmTexture t;
    texture_of(from, t, filter, repeat, repeat);
    sceGxmSetFragmentTexture(g_context, (unsigned)p.picture, &t);
    if (look) {
        void *u = nullptr;
        if (failed("room for a shader's numbers", sceGxmReserveFragmentDefaultUniformBuffer(g_context, &u)))
            return;
        for (int k = 0; k < UNIFORMS; k++)
            if (p.at[k].is)
                sceGxmSetUniformDataF(u, p.at[k].is, 0, 4, look->of[k]);
    }
    sceGxmSetVertexStream(g_context, 0, v);
    failed("drawing", sceGxmDraw(g_context, SCE_GXM_PRIMITIVE_TRIANGLES, SCE_GXM_INDEX_FORMAT_U16, g_indices, 6));
    forget_told();
}

// What a draw reads of its own target: a copy, made again only when something
// was drawn since where the draw will be.
struct {
    Image image;
    int of = -1;
    float x0, y0, x1, y1;                   // drawn since, in the GS's pixels
} g_copy;

void copy_target(int target, float x0, float y0, float x1, float y1)
{
    const Image t = g_images[(size_t)target];
    auto &c = g_copy;
    if (c.of == target && (c.x0 >= x1 || c.x1 <= x0 || c.y0 >= y1 || c.y1 <= y0))
        return;
    end_scene(GL_END_COPY);
    if (c.image.w != t.w || c.image.h != t.h) {
        leave(c.image.data);
        c.image = t;
        c.image.data = take((unsigned)(t.stride * t.h * g_scale * 4));
        if (!c.image.data) {
            c.image = Image();
            return;
        }
    }
    if (!begin_scene(c.image.data, c.image.stride, t.w * g_scale, t.h * g_scale, -1))
        return;
    paste(t, false, {-1, -1, 0, 0}, {1, 1, 1, 1}, nullptr);
    end_scene(GL_END_COPY);
    g_counts.copies++;
    c.of = target;
    c.x0 = c.y0 = 1e9f;
    c.x1 = c.y1 = -1e9f;
}

// ------------------------------------------------------------ one draw

// Rows and columns outside the scissor cut off: the chip's own scissor goes by tiles of 32.
struct Box { float x0, y0, x1, y1; };

GlVertex between(const GlVertex &a, const GlVertex &b, float f)
{
    GlVertex r;
    const float *p = &a.x, *q = &b.x;
    float *o = &r.x;
    for (int k = 0; k < 11; k++)
        o[k] = p[k] + (q[k] - p[k]) * f;
    return r;
}
// The chip cuts a corner's place down to a 16th of a pixel, and goes on as if its colour, depth and texture
// were of that place. Those of the game's are on 16ths; a corner made here goes there by itself, on the
// plane of its triangle `t`, with what is right for the new place.
void on_grid(GlVertex &v, const GlVertex *t)
{
    const float grid = 16.0f * (float)g_scale, x = floorf(v.x * grid + 0.01f) / grid, y = floorf(v.y * grid + 0.01f) / grid;
    const float x1 = t[1].x - t[0].x, y1 = t[1].y - t[0].y, x2 = t[2].x - t[0].x, y2 = t[2].y - t[0].y, all = x1 * y2 - x2 * y1;
    if (all != 0) {
        const float dx = (x - v.x) / all, dy = (y - v.y) / all, b = dx * y2 - dy * x2, c = dy * x1 - dx * y1;
        float *const o = &v.x;
        const float *const p0 = &t[0].x, *const p1 = &t[1].x, *const p2 = &t[2].x;
        for (int k = 2; k < 11; k++)
            o[k] += (p1[k] - p0[k]) * b + (p2[k] - p0[k]) * c;
    }
    v.x = x;
    v.y = y;
}
void cut(const GlVertex *t, const Box &box, GlVertices &out)
{
    GlVertex a[10], b[10];
    int n = 3;
    std::copy(t, t + 3, a);
    for (int side = 0; side < 4 && n; side++) {
        const float limit = side == 0 ? box.x0 : side == 1 ? box.x1 : side == 2 ? box.y0 : box.y1, sign = side & 1 ? -1.0f : 1.0f;
        const auto in = [&](const GlVertex &v) { return ((side < 2 ? v.x : v.y) - limit) * sign; };
        int m = 0;
        for (int k = 0; k < n; k++) {
            const GlVertex &p = a[k], &q = a[(k + 1) % n];
            const float dp = in(p), dq = in(q);
            if (dp >= 0)
                b[m++] = p;
            if ((dp >= 0) != (dq >= 0)) {
                b[m] = between(p, q, dp / (dp - dq));
                (side < 2 ? b[m].x : b[m].y) = limit;
                on_grid(b[m], t);
                m++;
            }
        }
        std::copy(b, b + m, a);
        n = m;
    }
    for (int k = 2; k < n; k++) {
        out.push_back(a[0]);
        out.push_back(a[k - 1]);
        out.push_back(a[k]);
    }
}

// The GS and OpenGL's side hold each pixel's depth at the largest one; the chip leaves out all that is
// beyond it. So a triangle is cut there, and what is beyond laid flat.
void hold_depths(const GlVertex *t, float most, GlVertices &out)
{
    for (int beyond = 0; beyond < 2; beyond++) {
        GlVertex a[4];
        int n = 0;
        for (int k = 0; k < 3; k++) {
            const GlVertex &p = t[k], &q = t[(k + 1) % 3];
            if ((p.z > most) == (beyond != 0))
                a[n++] = p;
            if ((p.z > most) != (q.z > most))
                on_grid(a[n++] = between(p, q, (most - p.z) / (q.z - p.z)), t);
        }
        for (int k = 0; k < n; k++)
            a[k].z = beyond ? most : std::min(a[k].z, most);
        for (int k = 2; k < n; k++)
            for (const int c : {0, k - 1, k})
                out.push_back(a[c]);
    }
}

void set(float to[4], float a, float b, float c, float d)
{
    to[0] = a;
    to[1] = b;
    to[2] = c;
    to[3] = d;
}

struct Pass {                               // of a draw's one to four
    int out, kill;
    SceGxmBlendInfo blend;
    SceGxmDepthFunc func;
    bool z;
};

// One pass as the chip gets it, and right behind it the numbers of its two programs as they lie in their buffers.
struct Ready {
    const Vertices *corners;
    const Pixel *shader;
    const SceGxmFragmentProgram *program;
    SceGxmDepthFunc func;
    bool z, alone;                          // `alone`: for the alpha
    uint8_t counted;                        // chip_find's
    unsigned steps;
    float *numbers() { return (float *)(this + 1); }
    const float *numbers() const { return (const float *)(this + 1); }
    const Ready *next() const { return (const Ready *)(numbers() + corners->words + shader->words); }
};
// A draw with all worked out, its vertices in the ring. Orders wait until something looks at a
// picture: by then it is known whose alpha was for nothing (gsgl_alpha.h). There may be a thousand, and each line of
// them is written to memory and read from it again: so they have what the chip gets, and nothing of how it came about.
struct Order {
    int target, depth, texture;
    bool read, own;                         // of the picture, and of itself as a texture: from a copy
    bool inside;                            // the scissor cuts nothing; else it is `clip`
    bool linear, repeat_u, repeat_v, opaque;        // how a texture that is the copy is read
    uint8_t passes;                         // so many Ready, from `ready` on
    unsigned ready;
    float x0, y0, x1, y1;                   // what it draws on
    uint16_t clip[4];
    SceGxmTexture look;
    unsigned area;
    const void *vertices;
    const uint16_t *index;                  // three for each triangle
    unsigned some;                          // of them
    AlphaDraw alpha;
};
Raw<uint32_t> g_ready;                      // the passes of those that wait
// Is `b`, whose passes are the last there, `a` with other triangles? Then the two could be one draw: the triangles stay in their order. Only
// counted, to know whether that is worth anything.
bool alike(const Order &a, const Order &b)
{
    if (a.target != b.target || a.depth != b.depth || a.texture != b.texture || a.read || b.read || a.own || b.own || a.inside != b.inside || a.passes != 1 || b.passes != 1
        || !a.alpha.whole.none() || !b.alpha.whole.none() || memcmp(a.clip, b.clip, sizeof a.clip) || memcmp(&a.look, &b.look, sizeof a.look))
        return false;
    const size_t many = g_ready.size() - b.ready;
    return b.ready >= a.ready + many && !memcmp(g_ready.data() + a.ready, g_ready.data() + b.ready, 4 * many);
}
std::vector<Order> g_orders;
unsigned g_waiting;                         // bytes of vertices they have

void issue(const Order &o);
// What waits goes to the chip. Whoever reads, replaces or frees an image does this first.
void settle()
{
    if (g_orders.empty())
        return;
    gl_alpha_plan(g_orders, [](Order &o) -> AlphaDraw & { return o.alpha; });
    const Took time(g_counts.drawing);
    for (const Order &o : g_orders)
        issue(o);
    g_orders.clear();
    g_waiting = 0;
    g_kept_from = ~0ull;
}

}  // namespace

bool GlState::reads_picture() const { return gl_chip_reads(*this); }

static unsigned g_shown_waits;              // the window's thread writes this one
// A picture of nine colours drawn and read back: a chip that starts and does not draw is not used.
static bool first_try()
{
    enum { N = 64 };
    static uint32_t colours[N * N];
    for (int y = 0; y < N; y++)
        for (int x = 0; x < N; x++)
            colours[y * N + x] = 0x80402010u + (uint32_t)(x / 22) * 0x00300050u + (uint32_t)(y / 22) * 0x00004000u;
    Image to, from;
    const unsigned size = N * N * 4;
    to.data = take(size, 256);
    from.data = take(size);
    from.w = from.h = from.stride = N;
    bool right = false;
    if (to.data && from.data) {
        memset(to.data, 0, size);
        memcpy(from.data, colours, size);
        if (begin_scene(to.data, N, N, N, -1)) {
            paste(from, false, {-1, -1, 0, 0}, {1, 1, 1, 1}, nullptr);
            end_scene(GL_END_READ);
            wait_for(g_scene);
            right = !g_stuck && memcmp(to.data, colours, size) == 0;
        }
        // The same from its middle on: does it go on at the other side? A picture that was drawn lies in rows, as this one
        // does, and nobody says that the chip repeats such a one.
        if (right && begin_scene(to.data, N, N, N, -1)) {
            paste(from, false, {-1, -1, 0.5f, 0.5f}, {1, 1, 1.5f, 1.5f}, nullptr, true);
            end_scene(GL_END_READ);
            wait_for(g_scene);
            g_repeats = !g_stuck;
            for (int k = 0; k < N * N && g_repeats; k++)
                g_repeats = ((const uint32_t *)to.data)[k] == colours[((k / N + N / 2) % N) * N + (k + N / 2) % N];
            if (!g_repeats)
                log("graphics chip: it does not repeat a picture that lies in rows; the shader does");
        }
    }
    if (!right)
        log("graphics chip: a first small picture did not come out right");
    leave(to.data);
    leave(from.data);
    return right;
}

GlCounts gl_counts()
{
    GlCounts now = g_counts;
    now.shown = g_shown_waits;
    now.waits = g_chip_waits;
    now.looks = g_chip_looks;
    now.memory = g_used >> 10;
    for (const Piece &b : g_blocks)
        now.memory_most += b.size >> 10;
    return now;
}

static std::atomic<bool> g_prepared{false};
void gl_prepare() { g_prepared = true; }    // the display is everyone's; the chip belongs to the thread that draws

static bool g_started, g_works;
void gl_lost()
{
    g_started = true;
    g_works = false;
}
bool gl_start()
{
    if (g_started)
        return g_works;
    if (!g_prepared)
        return false;
    g_started = true;
    g_works = start_chip() && first_try();
    if (!g_works)
        log("graphics chip: it does not draw; the processor goes on drawing");
    return g_works;
}

static void drop(Image &i)
{
    leave(i.data);
    i = Image();
}
// A film's picture is sent twice, once for each of the game's frames: the texture of the last one.
static struct { Image image; unsigned number = 0; } g_film;
static void forget_copy()
{
    drop(g_copy.image);
    g_copy.of = -1;
    drop(g_film.image);
}

void gl_scale(int n)
{
    settle();
    end_scene(GL_END_TARGET);
    for (Image &i : g_images)
        if (i.data)
            drop(i);
    g_images.clear();
    forget_copy();
    g_scale = n;
}

int gl_target(int w, int h, bool depth)
{
    Image i;
    i.w = w;
    i.h = h;
    i.depth = depth;
    i.target = true;
    i.stride = (w * g_scale + 31) & ~31;
    const unsigned size = (unsigned)(i.stride * ((h * g_scale + 31) & ~31) * 4);
    i.data = take(size, 256);
    // Rows the game never draws are read by its last pass (row -1 is 511).
    if (i.data)
        memset(i.data, 0, size);
    return keep(i);
}

// The order of the texels in memory in which the chip finds neighbours fastest:
// the bits of y and x in turns, y first.
template<class T> void swizzle(T *to, const T *from, int w, int h)
{
    const int side = std::min(w, h);
    static uint32_t spread[1024];
    if (!spread[1])
        for (uint32_t k = 0; k < 1024; k++)
            for (int b = 0; b < 10; b++)
                spread[k] |= (k >> b & 1) << (2 * b);
    static std::vector<T> squares;          // worked out here: `to` is slow memory, best written in order
    squares.resize((size_t)w * h);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const int square = w > h ? x / side : y / side;
            squares[(size_t)(square * side * side) + (spread[y % side] | spread[x % side] << 1)] = from[(size_t)y * w + x];
        }
    memcpy(to, squares.data(), squares.size() * sizeof(T));
}

// Of colours, or of indices with a palette.
template<class T> int new_texture(int w, int h, const T *pixels, const uint32_t *palette = nullptr, const AlphaSet &alphas = {})
{
    enum { PALETTE = 1024 };
    Image i;
    i.w = w;
    i.h = h;
    i.alphas = alphas;
    i.swizzled = w >= 8 && h >= 8 && w <= 1024 && h <= 1024 && !(w & (w - 1)) && !(h & (h - 1));
    i.stride = i.swizzled ? w : (w + 7) & ~7;
    i.at = palette ? PALETTE : 0;
    i.data = take((unsigned)(i.at + i.stride * h * (int)sizeof(T)), SCE_GXM_PALETTE_ALIGNMENT);
    if (!i.data)
        return keep(i);
    if (palette)
        memcpy(i.data, palette, PALETTE);
    T *const to = (T *)(void *)((char *)i.data + i.at);
    if (i.swizzled)
        swizzle(to, pixels, w, h);
    else
        for (int y = 0; y < h; y++)
            memcpy(to + (size_t)y * i.stride, pixels + (size_t)y * w, (size_t)w * sizeof(T));
    return keep(i);
}
int gl_texture(int w, int h, const uint8_t *indices, const uint32_t *palette)
{
    const Took time(g_counts.loading);
    g_counts.textures++;
    g_counts.texels += (unsigned)(w * h);
    return new_texture(w, h, indices, palette, alphas_of(indices, palette, (size_t)w * h));
}
int gl_texture(int w, int h, const uint32_t *pixels, bool)
{
    const Took time(g_counts.loading);
    g_counts.textures++;
    g_counts.texels += (unsigned)(w * h);
    return new_texture(w, h, pixels, nullptr, alphas_of(pixels, (size_t)w * h));
}

void gl_free(int image)
{
    if (std::any_of(g_orders.begin(), g_orders.end(), [&](const Order &o) { return o.texture == image || o.target == image || o.depth == image; }))
        settle();
    drop(g_images[(size_t)image]);
}

// A texture over a part of a target. Drawn, not written: then nobody waits for what the chip still has to do with it.
static void load_from(const Image &small, int target, int x, int y)
{
    Image &to = g_images[(size_t)target];
    end_scene(GL_END_LOAD);
    if (small.data && begin_scene(to.data, to.stride, to.w * g_scale, to.h * g_scale, -1)) {
        const float across = 2 / (float)to.w, down = 2 / (float)to.h;
        paste(small, false, {(float)x * across - 1, (float)y * down - 1, 0, 0}, {(float)(x + small.w) * across - 1, (float)(y + small.h) * down - 1, 1, 1}, nullptr);
        to.drawn = g_scene + 1;
        end_scene(GL_END_LOAD);
    }
    if (g_copy.of == target)
        g_copy.of = -1;
}

void gl_load_film(int target, int across, int h, const uint32_t *columns, unsigned number, int x, int y)
{
    settle();
    const Took time(g_counts.loading);
    g_counts.loads++;
    if (!g_images[(size_t)target].data)
        return;
    Image &film = g_film.image;
    if (!film.data || g_film.number != number || film.w != across * 16 || film.h != h) {
        drop(film);                             // the chip may still read it: the next lies elsewhere
        film.w = film.stride = across * 16;
        film.h = h;
        film.data = take((unsigned)(film.stride * h * 4));
        g_film.number = number;
        if (film.data)
            film_rows((uint32_t *)film.data, (size_t)film.stride, columns, across, h);
    }
    load_from(film, target, x, y);
}

void gl_load(int target, int w, int h, const void *pixels, int x, int y)
{
    settle();
    const uint32_t *const from = (const uint32_t *)pixels;
    Image &t = g_images[(size_t)target];
    const Took time(g_counts.loading);
    g_counts.loads++;
    if (!t.data)
        return;
    if (!t.depth) {
        const int kept = new_texture(w, h, from);
        load_from(g_images[(size_t)kept], target, x, y);
        drop(g_images[(size_t)kept]);
        return;
    }
    wait_all(GL_END_LOAD);
    for (int k = 0; k < h * g_scale; k++) {         // depths are always whole
        uint32_t *const row = (uint32_t *)t.data + (size_t)k * t.stride;
        if (g_scale == 1)
            memcpy(row, from + (size_t)k * w, (size_t)w * 4);
        else
            for (int n = 0; n < w * g_scale; n++)
                row[n] = from[(size_t)(k / g_scale) * w + n / g_scale];
    }
}

void gl_store(int target, int w, int h, void *pixels)
{
    settle();
    const Image &t = g_images[(size_t)target];
    uint32_t *const to = (uint32_t *)pixels;
    const Took time(g_counts.storing);
    g_counts.stores++;
    wait_all(GL_END_STORE);
    if (!t.data)
        return;
    for (int y = 0; y < h; y++) {
        const uint32_t *const row = (const uint32_t *)t.data + (size_t)y * g_scale * t.stride;
        if (g_scale == 1)
            memcpy(to + (size_t)y * w, row, (size_t)w * 4);
        else
            for (int x = 0; x < w; x++)
                to[(size_t)y * w + x] = row[x * g_scale];
    }
}

void gl_grain(int, int, int, int, int, float, float, unsigned) {}       // never asked: ror_fine_grain
void gl_corners(int, int, int, float, float, float, float) { once("--improve corners is not done here"); }

static const uint16_t *indices(const GlTriangles &v) { return v.index.data(); }
static const uint16_t *indices(const GlVertices &) { return nullptr; }          // one after the other
template <class V> static void draw(const GlState &s, const V &all, const GlBounds &bounds, unsigned area, const GlLess &less);

void gl_draw(const GlState &state, const GlTriangles &given)
{
    if (given.empty() || !state.ztst || state.x0 > state.x1 || state.y0 > state.y1)
        return;
    const Took time(g_counts.drawing);
    GlState s = state;
    GlLess less;
    GlBounds bounds = gl_bounds(given);
    const bool any = gl_less(s, bounds, s.texture >= 0 && !g_images[(size_t)s.texture].target ? &g_images[(size_t)s.texture].alphas : nullptr, less);
    // Only for the log: so of the long draws one in eight counts for all.
    static uint32_t dice = 1;
    dice = dice * 1103515245 + 12345;
    const unsigned times = given.size() <= 12 ? 1 : dice >> 29 ? 0 : 8, area = times ? times * gl_area(given, s) : 0;
    gl_count_test(g_counts, state, s, any, less, area);
    if (!any)
        return;
    if (bounds.high[2] <= s.zmax)
        return draw(s, given, bounds, area, less);
    static GlVertices held;
    held.clear();
    for (size_t k = 0; k + 2 < given.size(); k += 3) {
        const GlVertex three[3] = {given[k], given[k + 1], given[k + 2]};
        hold_depths(three, s.zmax, held);
    }
    draw(s, held, gl_bounds(held), area, less);
}

template <class V> static void draw(const GlState &s, const V &all, const GlBounds &bounds, unsigned area, const GlLess &less)
{
    g_counts.draws++;
    g_counts.vertices += (unsigned)gl_each(all).size();
    const Image &target = g_images[(size_t)s.target];
    const Image *const depth = s.depth >= 0 ? &g_images[(size_t)s.depth] : nullptr;
    if (!target.data || (depth && !depth->data) || (s.texture >= 0 && !g_images[(size_t)s.texture].data))
        return;

    // ---- where: the scissor
    const int w = depth ? std::min(target.w, depth->w) : target.w, h = depth ? std::min(target.h, depth->h) : target.h;
    const int sx1 = std::min(s.x1, w - 1), sy1 = std::min(s.y1, h - 1);
    if (s.x0 > sx1 || s.y0 > sy1)
        return;
    // A pixel of the GS covers its corner itself, the chip's its middle. Half a pixel is exact: the chip
    // rounds a corner's place to a 16th, as the GS has it.
    const float shift = 0.5f / (float)g_scale;
    const Box box = {(float)s.x0 - shift, (float)s.y0 - shift, (float)(sx1 + 1) - shift, (float)(sy1 + 1) - shift};
    const auto on_tiles = [](int from, int to, int size) { return from % 32 == 0 && ((to + 1) % 32 == 0 || to + 1 >= size); };
    const bool tiles = on_tiles(s.x0 * g_scale, (sx1 + 1) * g_scale - 1, w * g_scale) && on_tiles(s.y0 * g_scale, (sy1 + 1) * g_scale - 1, h * g_scale);
    float bx0 = bounds.low[0], by0 = bounds.low[1], bx1 = bounds.high[0], by1 = bounds.high[1];
    const bool inside = bx0 >= box.x0 && by0 >= box.y0 && bx1 <= box.x1 && by1 <= box.y1;
    const bool cuts = !inside && !tiles;
    static GlVertices some;                 // what is left of them then
    if (cuts) {
        some.clear();
        for (size_t k = 0; k + 2 < all.size(); k += 3) {
            const GlVertex three[3] = {all[k], all[k + 1], all[k + 2]};
            cut(three, box, some);
        }
    }
    bx0 = std::max(bx0, box.x0);
    by0 = std::max(by0, box.y0);
    bx1 = std::min(bx1, box.x1);
    by1 = std::min(by1, box.y1);
    if ((cuts && some.empty()) || bx0 > bx1 || by0 > by1)
        return;

    // ---- what the texture is
    gl_kind(g_counts, s, all.size(), area, s.texture >= 0 && g_images[(size_t)s.texture].target, target.w);
    Order o;
    o.look = {};
    static Numbers n;
    memset(&n, 0, sizeof n);
    float place[4], wide = 1, high = 1;
    place[0] = place[1] = 0;
    place[2] = place[3] = 1;
    const Image *const from = s.texture >= 0 ? &g_images[(size_t)s.texture] : nullptr;  // its own copy is as large
    if (from) {
        wide = (float)(from->target ? from->w : 1 << s.tw);
        high = (float)(from->target ? from->h : 1 << s.th);
    }
    const ChipLook chip = chip_look(s, all, bounds, wide, high, !from || !from->target || g_repeats, g_enhance.card >= 2, less.over);
    const int tex = chip.tex, out = chip.out;
    const bool read = out == 2, own = s.texture == s.target;
    const int reason = gl_read_reason(s);
    if (reason >= 0 && (read || own))
        g_counts.read_by[reason]++;
    bool repeat_u = false, repeat_v = false;
    const bool opaque = s.texture >= 0 && (!s.tcc || s.alpha24 >= 0);       // the texture's alpha is not looked at
    float more[4], only[3] = {};            // `only`: for a pass for the alpha alone: more[2], uBias's last and uLeast
    set(more, 0, 0, 0, 0);
    if (from) {
        const Image &t = *from;
        const int tw = 1 << s.tw, th = 1 << s.th;
        const ChipAxis &u = chip.u, &r = chip.v;
        const bool both = chip.both, linear = chip.linear, clear = chip.clear;
        if (u.odd || r.odd)
            once("a repeated region that is not a power of two: drawn nearly");
        place[0] = s.fst ? 1.0f : (float)tw;
        place[1] = s.fst ? 1.0f : (float)th;
        set(n.of[U_SIZE], 0, 0, 1 / wide, 1 / high);
        set(n.of[U_PERIOD], u.turns, r.turns, u.period, r.period);
        set(n.of[U_LIMITS], u.lo, r.lo, u.hi, r.hi);
        set(n.of[U_ADD], u.add, r.add, 0, 0);
        if (tex == 1) {
            repeat_u = u.repeats;
            repeat_v = r.repeats;
            if (u.repeats)
                n.of[U_LIMITS][0] = -1e6f, n.of[U_LIMITS][2] = 1e6f;
            if (r.repeats)
                n.of[U_LIMITS][1] = -1e6f, n.of[U_LIMITS][3] = 1e6f;
        }
        for (int axis = 0; axis < 2; axis++)
            if (tex > 1 || !linear)
                n.of[U_SIZE][axis] = chip_on_steps(all, axis, s.fst ? 1.0f : (float)(axis ? th : tw)) ? 1.0f / 32 : 1.0f / 512;
        if (tex == 1 && !linear) {              // the chip takes the texel: the same bit more
            more[0] = n.of[U_SIZE][0];
            more[1] = n.of[U_SIZE][1];
        }
        if (s.alpha24 >= 0)
            set(n.of[U_KEEP], 0, (float)s.alpha24, clear ? 0.5f : 0, 0);
        else
            set(n.of[U_KEEP], 1, 0, 0, 0);
        set(n.of[U_LOD], s.k, s.lcm ? 0 : s.l, both ? s.min_linear : linear, both ? s.mag_linear : linear);
        const bool times = s.tfx != 1, plus = s.tfx >= 2;
        set(n.of[U_COLOUR], times, times ? 0 : 128, plus, 0);
        if (!s.tcc)
            set(n.of[U_ALPHA], 0, 0, 1, 0);
        else
            set(n.of[U_ALPHA], s.tfx == 0, s.tfx == 0 ? 0 : 128, s.tfx == 2, 0);
        if (!own)
            texture_of(t, o.look, tex == 1 && linear, repeat_u, repeat_v, chip.lean && opaque);
    }
    n.of[U_ALPHA][3] = s.fba ? 128 : 0;
    for (int k = 0; k < 3; k++)
        n.of[U_FOG][k] = (float)(s.fogcol >> 8 * k & 255);

    // ---- how it is blended
    const auto blend = [](int mask, int func, int src, int dst) {
        SceGxmBlendInfo b = {};
        b.colorMask = (uint8_t)mask;
        b.colorFunc = (uint8_t)func;
        b.colorSrc = (uint8_t)src;
        b.colorDst = (uint8_t)dst;
        b.alphaFunc = (uint8_t)(func == SCE_GXM_BLEND_FUNC_NONE ? SCE_GXM_BLEND_FUNC_NONE : SCE_GXM_BLEND_FUNC_ADD);
        b.alphaSrc = SCE_GXM_BLEND_FACTOR_ONE;
        b.alphaDst = SCE_GXM_BLEND_FACTOR_ZERO;
        return b;
    };
    int func = SCE_GXM_BLEND_FUNC_NONE, src = SCE_GXM_BLEND_FACTOR_ONE, dst = SCE_GXM_BLEND_FACTOR_ZERO;
    set(n.of[U_OWN], 0, 1, 0, 1);
    const int on = (s.a == 0) - (s.b == 0), od = (s.a == 1) - (s.b == 1);
    float part = 0;                         // of a step, lost by the blending
    if (read) {
        if (s.abe) {
            set(n.of[U_BLENDS], (float)on, s.d == 0, (float)od, s.d == 1);
            set(n.of[U_BLENDF], s.c == 0, s.c == 1, s.c == 2 ? (float)s.fix : 0, s.pabe);
        } else {
            set(n.of[U_BLENDS], 0, 1, 0, 0);
        }
        set(n.of[U_DEST], s.dest24 ? 0 : 1, s.dest24 ? 128 : 0, s.date && !s.dest24 ? (s.datm ? 1.0f : -1.0f) : 0, 0);
    } else if (chip.lifts) {
        const float f = (float)s.fix / 128;
        func = SCE_GXM_BLEND_FUNC_REVERSE_SUBTRACT;
        dst = SCE_GXM_BLEND_FACTOR_ONE;
        n.of[U_OWN][1] = f / (1 + f);
        part = (0.5f - (float)std::min(128, s.fix ? s.fix & -s.fix : 128) / 256) / (1 + f);     // as below; here it goes with what is taken away
    } else if (s.abe) {
        const float fixed = s.c == 1 ? 1.0f : (float)s.fix / 128, by_alpha = s.c == 0 ? 1.0f / 128 : 0, by_number = s.c == 0 ? 0 : fixed;
        float x = (float)on * by_alpha, y = (float)on * by_number + (s.d == 0);
        if (od || s.d == 1) {
            func = SCE_GXM_BLEND_FUNC_ADD;
            if (od) {
                dst = od > 0 ? SCE_GXM_BLEND_FACTOR_SRC_ALPHA : SCE_GXM_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
                n.of[U_OWN][2] = by_alpha;
                n.of[U_OWN][3] = by_number;
                // Two products rounded in place of one; and the GS rounds down: by half a step for a factor
                // of 15 / 128, a quarter for 64 / 128, nothing for 1. An alpha that varies: as if it were 1.
                const int factor = s.c == 2 ? s.fix : s.c == 0 && bounds.dark[3] == bounds.light[3] ? (int)all[0].c[3] : 128;
                part = 0.5f - (float)std::min(128, factor ? factor & -factor : 128) / 256;
                n.of[U_ADD][2] = 0.5f - part;
            } else {
                dst = SCE_GXM_BLEND_FACTOR_ONE;
            }
            if (on < 0 && s.d != 0) {
                func = SCE_GXM_BLEND_FUNC_REVERSE_SUBTRACT;
                x = -x;
                y = -y;
                if (!od)
                    n.of[U_ADD][2] = 0.9999f;       // the GS rounds the difference down
            }
        }
        n.of[U_OWN][0] = x;
        n.of[U_OWN][1] = y;
    }

    // ---- the alpha test
    float lo = -1, hi = 256;
    bool in = true;
    switch (s.atst) {
    case 2: hi = (float)(s.aref - 1); break;
    case 3: hi = (float)s.aref; break;
    case 4: lo = hi = (float)s.aref; break;
    case 5: lo = (float)s.aref; break;
    case 6: lo = (float)(s.aref + 1); break;
    case 7: lo = hi = (float)s.aref; in = false; break;
    }

    // ---- the short shader's numbers: the same, as parts of one
    const bool fast = chip.fast, lean = chip.lean;
    if (chip.flat) {                        // one colour: worked out here, as gs_f.cg does
        float c[4];
        for (int k = 0; k < 4; k++)
            c[k] = floorf(std::min(255.0f, std::max(0.0f, all[0].c[k] + 0.01f)));
        const float *const own = n.of[U_OWN], f = c[3] * own[0] + own[1];
        for (int k = 0; k < 3; k++)
            n.of[U_BIAS][k] = floorf(c[k] * f + n.of[U_ADD][2]) / 255;
        n.of[U_BIAS][3] = out == 1 ? c[3] * own[2] + own[3] : c[3] / 255;
        only[1] = c[3] / 255;
    }
    if (fast) {
        place[0] /= wide;
        place[1] /= high;
        more[0] /= wide;
        more[1] /= high;
    }
    if (fast || lean) {
        place[2] = place[3] = 1.0f / 255;
        for (int k = 0; k < 4; k++) {
            n.of[U_FOG][k] /= 255;
            n.of[U_LIMITS][k] = (n.of[U_LIMITS][k] + 0.5f) / (k & 1 ? high : wide);
        }
        for (const int k : {U_COLOUR, U_ALPHA}) {
            n.of[k][0] *= 255.0f / 128;
            n.of[k][1] /= 128;
        }
        n.of[U_KEEP][1] /= 255;
        n.of[U_OWN][0] *= 255;
        n.of[U_OWN][2] *= 255;
        // Half a step for each time the GS rounds down and this does not: after its
        // filter, the corners' colours (some of them), the product, the fog; and after the blending.
        // A sprite with 128 for its colour is the texture itself: no product to round.
        // Of one colour and one texel each, the product alone is: just less than half a step, and it is the GS's to the bit.
        const bool one = bounds.one_rgb();
        float lost = (float)chip.linear + (float)s.fge;
        if (s.tfx != 1 && !(one && all[0].c[0] == 128 && all[0].c[1] == 128 && all[0].c[2] == 128))
            lost += one ? lost == 0 ? 0.875f : 1.0f : 1.5f;
        const float end = !s.abe ? 0 : chip.lifts ? part : n.of[U_ADD][2] > 0.9f ? 0.5f : out == 1 ? -part : -0.5f;
        set(n.of[U_ADD], tex ? -lost / 2 / 255 : 0, end / 255, 0, 0);
    }
    bool ahead = false;                     // its s and t divided before
    more[2] = place[2];
    if (chip.flat) {
        place[2] = more[2] = only[0] = 0;
    } else if (lean) {
        ahead = cuts ? chip_ahead(some) : chip_ahead(all);
        place[2] = 1.0f / 128;
        more[2] = !s.tcc ? 1.0f / 255 : s.alpha24 >= 0 ? (float)s.alpha24 / (128 * 255) : 1.0f / 128;
        only[0] = more[2];
        only[1] = 0;
        if (out == 0)
            n.of[U_OWN][2] = 1, n.of[U_OWN][3] = 0;
        float bias = n.of[U_ADD][0], alpha = 0;
        float whole = 255;                  // the alpha that is 1 in the program
        if (chip.given && s.c == 0) {       // the chip mixes by the program's alpha, in which 1 is 128 of the GS's
            more[2] *= 255.0f / 128;
            whole = 128;
            // What the mixing loses, put in before it: known if all corners have one alpha, and the texture one or none of its own.
            if (all[0].c[3] > 0)
                bias += n.of[U_ADD][1] * 128 / std::min(128.0f, all[0].c[3]);
            // Else it is half a step for most, and nothing for an alpha of 0: so much that it is right in the middle.
            if (less.glass)
                bias -= 0.75f / 255;
            src = SCE_GXM_BLEND_FACTOR_SRC_ALPHA;
        } else if (chip.given) {            // the factor goes into the corners' colours, and the picture's into the sum
            const float f = n.of[U_OWN][1];
            place[2] *= f;
            for (int k = 0; k < 3; k++)
                n.of[U_FOG][k] *= f;
            bias = bias * f + n.of[U_ADD][1];
            if (out == 1) {
                more[2] = 0;
                alpha = n.of[U_OWN][3];
            }
        }
        set(n.of[U_BIAS], bias, bias, bias, alpha);
        n.of[U_FOG][3] = bias;
        const float edge = (float)(s.aref + (s.atst == 3 || s.atst == 6)) - 0.06f;
        set(n.of[U_LEAST], edge / whole, 0, 0, 0);
        only[2] = edge / 255;
    }

    // ---- the draws: what passes the test, then what fails it with less to write;
    // and each again for its alpha, when the first put a factor there
    const int rgb_mask = (s.write_rgb[0] ? SCE_GXM_COLOR_MASK_R : 0) | (s.write_rgb[1] ? SCE_GXM_COLOR_MASK_G : 0) | (s.write_rgb[2] ? SCE_GXM_COLOR_MASK_B : 0);
    const SceGxmDepthFunc test = !depth || s.ztst == 1 ? SCE_GXM_DEPTH_FUNC_ALWAYS : s.ztst == 2 ? SCE_GXM_DEPTH_FUNC_GREATER_EQUAL : SCE_GXM_DEPTH_FUNC_GREATER;
    Pass passes[4];
    int half[4], count = 0;
    if (chip.lifts) {
        passes[0] = {0, 0, blend(rgb_mask | (s.write_a ? SCE_GXM_COLOR_MASK_A : 0), func, src, dst), test, false};
        passes[1] = {0, 0, blend(rgb_mask, SCE_GXM_BLEND_FUNC_ADD, SCE_GXM_BLEND_FACTOR_DST_COLOR, SCE_GXM_BLEND_FACTOR_ONE), test, false};
        half[0] = half[1] = 0;
        only[1] = (float)s.fix / 128;
        count = 2;
    }
    for (int other = 0; other < 2 && !chip.lifts; other++) {
        int mask = rgb_mask;
        bool a = s.write_a, z = s.zwrite && depth;
        if (other) {
            if (s.atst == 1 || s.afail == 0)
                break;
            if (s.afail == 1) z = false;
            if (s.afail == 2) mask = 0, a = false;
            if (s.afail == 3) a = z = false;
        } else if (s.atst == 0) {
            continue;
        }
        const int kill = lean ? chip_kill(s.atst, other) : s.atst > 1 || (s.date && !s.dest24);
        const bool twice = out == 1 && a && mask;
        if (!mask && !a && !z)
            continue;
        if ((out == 1 && !mask) || (other && less.faint)) {      // only its alpha, or its depth
            passes[count] = {0, kill, blend(a ? SCE_GXM_COLOR_MASK_A : SCE_GXM_COLOR_MASK_NONE, SCE_GXM_BLEND_FUNC_NONE, 0, 0), test, z};
            half[count++] = other;
            continue;
        }
        passes[count] = {out, kill, blend(mask | (a && !twice ? SCE_GXM_COLOR_MASK_A : 0), func, src, dst), test, z};
        half[count++] = other;
        if (twice) {
            passes[count] = {0, kill, blend(SCE_GXM_COLOR_MASK_A, SCE_GXM_BLEND_FUNC_NONE, 0, 0), z ? SCE_GXM_DEPTH_FUNC_EQUAL : test, false};
            half[count++] = other;
        }
    }

    // ---- the order
    o.target = s.target;
    o.depth = s.depth;
    o.texture = s.texture;
    o.read = read;
    o.own = own;
    o.x0 = bx0;
    o.y0 = by0;
    o.x1 = bx1;
    o.y1 = by1;
    o.inside = inside;
    const int clip[4] = {s.x0 * g_scale, s.y0 * g_scale, (sx1 + 1) * g_scale - 1, (sy1 + 1) * g_scale - 1};
    std::copy(clip, clip + 4, o.clip);
    o.linear = tex == 1 && chip.linear;
    o.repeat_u = repeat_u;
    o.repeat_v = repeat_v;
    o.opaque = lean && opaque;
    // The GS compares whole steps, the chip what lies between them too. What is laid on
    // something and writes no depth (a shadow, a light) must not lose to a part of a step.
    const float step = 1.0f / (s.zmax + 1), steps[2] = {step, s.ztst == 2 && !s.zwrite ? step / 2 : 0};
    float view[4];
    set(view, 2.0f / (float)target.w, 2.0f / (float)target.h, 2 * shift / (float)target.w - 1, 2 * shift / (float)target.h - 1);
    if (g_orders.empty())                   // not in settle(): that may come before this one is among them
        g_ready.clear();
    o.ready = (unsigned)g_ready.size();
    o.passes = 0;
    for (int k = 0; k < count; k++) {
        const Pass &p = passes[k];
        const bool alone = p.out == 0 && out == 1, lifts = chip.lifts && k == 1, fog = s.fge && !lifts;     // `lifts`: the second of gl_chip_lifts: one colour, no texture
        const int mixes = !chip.given && (p.out == 1 || (s.abe && !alone)), reads = lean && !lifts ? chip_reads(chip, ahead) : 0;
        const Vertices &corners = g_vertex[lean && fog][ahead];
        Pixel &shader = lean ? g_lean[mixes][fog][p.kill][reads] : fast ? g_fast[p.out][fog][p.kill != 0] : g_pixels[p.out][fog][p.kill != 0][tex];
        if (!shader.code && !ready(shader, lean ? kLean[mixes][fog][p.kill][reads] : fast ? kFast[p.out][fog][p.kill != 0] : kPixel[p.out][fog][p.kill != 0][tex]))
            break;
        SceGxmFragmentProgram *const program = blended(shader, p.blend, kVertex[lean && fog][ahead]);
        if (!program)
            break;
        const size_t at = g_ready.size();
        g_ready.resize(at + sizeof(Ready) / 4 + (size_t)(corners.words + shader.words));
        memset(g_ready.data() + at, 0, sizeof(Ready));      // what lies between its members too: alike()
        Ready &r = *new (g_ready.data() + at) Ready;
        r.corners = &corners;
        r.shader = &shader;
        r.program = program;
        r.func = p.func;
        r.z = p.z;
        r.alone = alone;
        r.counted = (uint8_t)chip_find(g_counts, lifts ? chip_flat() : chip, lean ? mixes : p.out, fog, p.kill, reads, alone, r.steps);
        float *const v = r.numbers(), *const f = v + corners.words;
        memset(v, 0, 4 * (size_t)(corners.words + shader.words));
        memcpy(v + corners.view.at, view, 16);
        memcpy(v + corners.depth.at, steps, 8);
        if (!lifts) {
            const float instead[4] = {more[0], more[1], only[0], 0};
            memcpy(v + corners.place.at, place, 16);
            memcpy(v + corners.more.at, alone && lean ? instead : more, 16);
        }
        if (corners.fogged.is)
            memcpy(v + corners.fogged.at, n.of[U_FOG], 16);
        // Inside the range passes; or outside; or, for the test's other half, the other way round.
        const bool inner = in == !half[k];
        if (fast)                           // a little below each number, for these are not whole
            set(n.of[U_TEST], ((lo + hi + 1) / 2 - 0.06f) / 255, (hi + 1 - lo) / 2 / 255, inner ? 1.0f : -1.0f, 0);
        else if (s.atst > 1)
            set(n.of[U_TEST], lo, hi, inner ? 1.0f : -1.0f, inner ? -0.5f : 0.5f);
        else
            set(n.of[U_TEST], -1, 256, 1, -0.5f);
        for (int u = 0; u < UNIFORMS; u++)
            if (shader.at[u].is)
                memcpy(f + shader.at[u].at, n.of[u], 16);
        const auto other = [&](int u, float a, float b, float c, float d) {
            if (shader.at[u].is)
                set(*(float(*)[4])(f + shader.at[u].at), a, b, c, d);
        };
        if (alone) {
            other(U_OWN, 0, 1, 0, 1);
            other(U_ADD, fast ? 0 : n.of[U_ADD][0], fast ? 0 : n.of[U_ADD][1], 0, 0);
            other(U_BIAS, 0, 0, 0, only[1]);
            other(U_LEAST, only[2], 0, 0, 0);
        }
        if (lifts)
            other(U_BIAS, only[1], only[1], only[1], 0);
        o.passes++;
    }
    o.alpha = gl_alpha_draw(s, all, w, h, bounds);
    g_counts.alike += !g_orders.empty() && alike(g_orders.back(), o);
    const GlVertices &corners = cuts ? some : gl_each(all);
    const uint16_t *const index = cuts ? nullptr : indices(all);
    const size_t many = cuts ? some.size() : all.size();
    if (many > MOST)
        o.alpha.whole = {};
    for (size_t from = 0; from < many; from += MOST) {
        o.some = (unsigned)std::min(many - from, (size_t)MOST);
        o.area = from ? 0 : area;
        if (index && from) {                    // the corners are there
            o.index += MOST;
            g_orders.push_back(o);
            continue;
        }
        const unsigned bytes = (index ? (unsigned)corners.size() : o.some) * (unsigned)sizeof(GlVertex), more = index ? (unsigned)many * 2 : 0;
        if (g_waiting + bytes + more > RING / 2 || g_orders.size() >= 4096)     // the copies want some of the ring too
            settle();
        if (g_orders.empty())
            g_kept_from = g_ring_in;
        char *mine = (char *)vertices(bytes + more);
        if (!mine) {
            settle();
            end_scene(GL_END_ROOM);
            g_kept_from = g_ring_in;
            mine = (char *)vertices(bytes + more);
        }
        if (!mine) {
            once("no room for vertices");
            if (g_orders.empty())
                g_kept_from = ~0ull;
            return;
        }
        memcpy(mine, corners.data() + (index ? 0 : from), bytes);
        o.vertices = mine;
        o.index = g_indices;
        if (index)
            o.index = (const uint16_t *)memcpy(mine + bytes, index, more);
        g_waiting += bytes + more;
        g_orders.push_back(o);
    }
}

namespace {
void issue(const Order &o)
{
    Image &target = g_images[(size_t)o.target];
    SceGxmTexture texture = o.look, picture = {};
    if (o.own)                              // it reads anywhere
        copy_target(o.target, 0, 0, (float)target.w, (float)target.h);
    else if (o.read)
        copy_target(o.target, o.x0, o.y0, o.x1 + 1, o.y1 + 1);
    if ((o.read || o.own) && !g_copy.image.data)
        return;
    if (o.own)
        texture_of(g_copy.image, texture, o.linear, o.repeat_u, o.repeat_v, o.opaque);
    // Drawn in this very scene: the chip has it in no memory yet.
    else if (o.texture >= 0 && g_images[(size_t)o.texture].drawn == g_scene + 1)
        end_scene(GL_END_TEXTURE);
    if (o.read)
        texture_of(g_copy.image, picture, false, false, false);
    if (g_now.open && (g_now.colour != target.data || (o.depth >= 0 && g_now.depth != o.depth)))
        end_scene(g_now.colour == target.data ? GL_END_DEPTH : GL_END_TARGET);
    if (!g_now.open) {
        // The depth it had last, though this draw needs none: the next may.
        int z = o.depth;
        if (z < 0 && target.with >= 0 && (size_t)target.with < g_images.size()) {
            const Image &d = g_images[(size_t)target.with];
            if (d.data && d.depth && d.w >= target.w && d.h >= target.h)
                z = target.with;
        }
        const int zw = z >= 0 ? std::min(target.w, g_images[(size_t)z].w) : target.w, zh = z >= 0 ? std::min(target.h, g_images[(size_t)z].h) : target.h;
        if (!begin_scene(target.data, target.stride, zw * g_scale, zh * g_scale, z))
            return;
        target.with = z;
    }
    target.drawn = g_scene + 1;
    Told &told = g_told;
    sceGxmSetVertexStream(g_context, 0, o.vertices);
    if (news(told.viewed, true)) {
        sceGxmSetCullMode(g_context, SCE_GXM_CULL_NONE);
        const float vw = (float)(target.w * g_scale) / 2, vh = (float)(target.h * g_scale) / 2;
        sceGxmSetViewport(g_context, vw, vw, vh, vh, 0, 1);
    }
    if (o.inside) {
        if (news(told.clip, 0))
            sceGxmSetRegionClip(g_context, SCE_GXM_REGION_CLIP_NONE, 0, 0, 0, 0);
    } else {
        bool same = told.clip == 1;
        told.clip = 1;
        if (news(told.box, same, o.clip, sizeof o.clip))
            sceGxmSetRegionClip(g_context, SCE_GXM_REGION_CLIP_OUTSIDE, o.clip[0], o.clip[1], o.clip[2], o.clip[3]);
    }
    const Ready *r = (const Ready *)(const void *)(g_ready.data() + o.ready);
    for (int k = 0; k < o.passes; k++, r = r->next()) {
        if (r->alone && o.alpha.twice) {
            g_counts.alphas++;
            if (o.alpha.spare) {
                g_counts.spared++;
                continue;
            }
        }
        const Vertices &corners = *r->corners;
        const Pixel &shader = *r->shader;
        if (news(told.vertex, (const void *)corners.program)) {
            sceGxmSetVertexProgram(g_context, corners.program);
            told.numbered[0] = false;
        }
        if (news(told.fragment, (const void *)r->program)) {
            sceGxmSetFragmentProgram(g_context, r->program);
            told.numbered[1] = false;
        }
        const auto reads = [&](int unit, const SceGxmTexture &t) {
            if (unit >= 0 && (unit > 1 || news(&told.texture[unit], told.textured[unit], &t, sizeof t)))
                sceGxmSetFragmentTexture(g_context, (unsigned)unit, &t);
        };
        reads(shader.texture, texture);
        reads(shader.picture, picture);
        if (news(told.func, (int)r->func))
            sceGxmSetFrontDepthFunc(g_context, r->func);
        if (news(told.z, (int)r->z))
            sceGxmSetFrontDepthWriteEnable(g_context, r->z ? SCE_GXM_DEPTH_WRITE_ENABLED : SCE_GXM_DEPTH_WRITE_DISABLED);
        const float *const v = r->numbers(), *const f = v + corners.words;
        if (news(told.numbers[0], told.numbered[0], v, 4 * (size_t)corners.words)) {
            void *to = nullptr;
            if (failed("room for a shader's numbers", sceGxmReserveVertexDefaultUniformBuffer(g_context, &to)))
                return;
            if (g_as_they_lie)
                memcpy(to, v, 4 * (size_t)corners.words);
            else
                for (const Place *p : {&corners.view, &corners.depth, &corners.place, &corners.more, &corners.fogged})
                    if (p->is)
                        sceGxmSetUniformDataF(to, p->is, 0, (unsigned)p->many, v + p->at);
        }
        if (shader.words && news(told.numbers[1], told.numbered[1], f, 4 * (size_t)shader.words)) {
            void *to = nullptr;
            if (failed("room for a shader's numbers", sceGxmReserveFragmentDefaultUniformBuffer(g_context, &to)))
                return;
            if (g_as_they_lie)
                memcpy(to, f, 4 * (size_t)shader.words);
            else
                for (const Place &p : shader.at)
                    if (p.is)
                        sceGxmSetUniformDataF(to, p.is, 0, (unsigned)p.many, f + p.at);
        }
        failed("drawing", sceGxmDraw(g_context, SCE_GXM_PRIMITIVE_TRIANGLES, SCE_GXM_INDEX_FORMAT_U16, o.index, o.some));
        g_counts.passes++;
        g_counts.pixels += o.area;
        chip_add(g_counts, r->counted, r->steps, o.area);
    }
    if (g_copy.of == o.target) {
        g_copy.x0 = std::min(g_copy.x0, o.x0);
        g_copy.y0 = std::min(g_copy.y0, o.y0);
        g_copy.x1 = std::max(g_copy.x1, o.x1 + 1);
        g_copy.y1 = std::max(g_copy.y1, o.y1 + 1);
    }
}
}  // namespace

// ------------------------------------------------------------ the finished picture

static Numbers look(bool scene, float bright)
{
    Numbers n;
    memset(&n, 0, sizeof n);
    set(n.of[U_LOOK], 1 / bright, scene ? g_enhance.vignette : 0, scene ? g_enhance.colour : 0, 0);
    set(n.of[U_FROM], 1, 1, 0, 0);
    return n;
}

void gl_read(int target, int x, int y, int w, int h, uint32_t *pixels, bool scene)
{
    settle();
    Image t = g_images[(size_t)target];
    const Took time(g_counts.storing);
    g_counts.reads++;
    end_scene(GL_END_READ);
    if (!t.data)
        return;
    void *seen = nullptr;
    const float tw = (float)(t.w * g_scale), th = (float)(t.h * g_scale);
    if (scene && (seen = take((unsigned)(((w + 31) & ~31) * h * 4))) && begin_scene(seen, (w + 31) & ~31, w, h, -1)) {
        Numbers n = look(true, 1);
        set(n.of[U_FROM], tw / (float)w, th / (float)h, (float)-x / (float)w, (float)-y / (float)h);
        paste(t, false, {-1, -1, (float)x / tw, (float)y / th}, {1, 1, (float)(x + w) / tw, (float)(y + h) / th}, &n);
        end_scene(GL_END_READ);
        t.data = seen;
        t.stride = (w + 31) & ~31;
        x = y = 0;
    }
    wait_all(GL_END_READ);
    for (int k = 0; k < h; k++)
        memcpy(pixels + (size_t)k * w, (const uint32_t *)t.data + (size_t)(y + k) * t.stride + x, (size_t)w * 4);
    leave(seen);
}

// The slots are whole screens: the window puts one on the display as it is.
static struct { void *data; std::atomic<unsigned> scene; } g_slots[SLOTS];
static std::atomic<int> g_left{-1};         // the slot last taken off the display, and at which of its pictures
static std::atomic<int> g_left_at{0};

unsigned gl_show(int target, int x, int y, int w, int h, int slot, bool scene)
{
    const Spend time(SPENT_CARD);
    settle();
    const Image t = g_images[(size_t)target];
    auto &to = g_slots[slot];
    end_scene(GL_END_SHOW);
    if (!to.data && (to.data = take(SCREEN_W * SCREEN_H * 4, 256 << 10)))
        memset(to.data, 0, SCREEN_W * SCREEN_H * 4);
    if (!to.data || !t.data)
        return 0;
    if (g_left == slot && g_left_at == (int)sceDisplayGetVcount()) {
        const Spend still(SPENT_SCREEN);
        sceDisplayWaitVblankStart();        // still seen until then
    }
    if (!begin_scene(to.data, SCREEN_W, SCREEN_W, SCREEN_H, -1))
        return 0;
    static uint32_t nothing[8 * 8];
    static Image black;
    if (!black.data && (black.data = take(sizeof nothing))) {
        memcpy(black.data, nothing, sizeof nothing);
        black.w = black.h = black.stride = 8;
    }
    if (black.data)
        paste(black, false, {-1, -1, 0, 0}, {1, 1, 1, 1}, nullptr);
    const float across = ror_wide() ? 16.0f / 3.0f : 4.0f, each = std::min(SCREEN_W / across, SCREEN_H / 3.0f);
    const float rw = across * each / SCREEN_W, rh = 3 * each / SCREEN_H;
    const float tw = (float)(t.w * g_scale), th = (float)(t.h * g_scale);
    Numbers n = look(scene, g_enhance.bright);
    set(n.of[U_FROM], tw / (float)w, th / (float)h, (float)-x / (float)w, (float)-y / (float)h);
    const bool plain = g_enhance.bright == 1 && !(scene && (g_enhance.vignette != 0 || g_enhance.colour != 0));
    // Half a texel in: the filter must not reach what lies outside.
    paste(t, true, {-rw, -rh, ((float)x + 0.5f) / tw, ((float)y + 0.5f) / th},
          {rw, rh, ((float)(x + w) - 0.5f) / tw, ((float)(y + h) - 0.5f) / th}, plain ? nullptr : &n);
    end_scene(GL_END_SHOW);
    to.scene = g_scene;
    g_counts.show();
    if (g_counts.shows % 64 == 1) {    // a wait now and then, to know which of the two is behind
        const Took time(g_counts.late);
        wait_for(g_scene);
        g_counts.lates++;
    }
    return (unsigned)slot + 1;
}

void gl_wait_shown(int slot)
{
    if (!g_slots[slot].data)
        return;
    const Took time(g_shown_waits, SPENT_CHIP);
    wait_for(g_slots[slot].scene);
}

bool gl_present(int slot)
{
    static int before = -1;
    if (!g_slots[slot].data)
        return false;
    SceDisplayFrameBuf f = {};
    f.size = sizeof f;
    f.base = g_slots[slot].data;
    f.pitch = SCREEN_W;
    f.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;
    f.width = SCREEN_W;
    f.height = SCREEN_H;
    const bool done = sceDisplaySetFrameBuf(&f, SCE_DISPLAY_SETBUF_NEXTFRAME) >= 0;
    if (before != slot) {
        g_left_at = (int)sceDisplayGetVcount();
        g_left = before;
        before = slot;
    }
    return done;
}

uint32_t *gl_slot_pixels(int slot) { return (uint32_t *)g_slots[slot].data; }

}  // namespace ror
