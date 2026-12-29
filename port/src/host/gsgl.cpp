// See gsgl.h. The fragment shader takes the steps of gs.cpp's pixel() with
// the same whole numbers, so that at the original size the two agree.
// All that talks to OpenGL runs in a thread of its own (gsgl_queue.cpp).
#include "gsgl_queue.h"
#include "gsgl_alpha.h"
#include "gsgl_chip.h"
#include "enhance.h"
#include "runtime.h"
#include "spent.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include <SDL3/SDL_opengl_glext.h>

#include <atomic>
#include <string>

namespace ror {

namespace {

#define GL_OLD(X) \
    X(GetError) X(GetString) X(Enable) X(Disable) X(Viewport) X(Scissor) X(ColorMask) X(DepthMask) X(DepthFunc) \
    X(GenTextures) X(DeleteTextures) X(BindTexture) X(TexImage2D) X(TexSubImage2D) X(TexParameteri) X(ReadPixels) \
    X(DrawArrays) X(PixelStorei) X(DrawBuffer) X(ReadBuffer) X(Clear) X(ClearColor) X(CopyTexSubImage2D) X(Flush)
#define GL_NEW(X) \
    X(CREATESHADER, CreateShader) X(SHADERSOURCE, ShaderSource) X(COMPILESHADER, CompileShader) \
    X(GETSHADERIV, GetShaderiv) X(GETSHADERINFOLOG, GetShaderInfoLog) X(CREATEPROGRAM, CreateProgram) \
    X(ATTACHSHADER, AttachShader) X(LINKPROGRAM, LinkProgram) X(GETPROGRAMIV, GetProgramiv) \
    X(GETPROGRAMINFOLOG, GetProgramInfoLog) X(USEPROGRAM, UseProgram) X(GETUNIFORMLOCATION, GetUniformLocation) \
    X(UNIFORM1I, Uniform1i) X(UNIFORM1F, Uniform1f) X(UNIFORM2F, Uniform2f) X(UNIFORM4I, Uniform4i) \
    X(ACTIVETEXTURE, ActiveTexture) X(GENBUFFERS, GenBuffers) X(BINDBUFFER, BindBuffer) X(BUFFERDATA, BufferData) \
    X(GENVERTEXARRAYS, GenVertexArrays) X(BINDVERTEXARRAY, BindVertexArray) \
    X(ENABLEVERTEXATTRIBARRAY, EnableVertexAttribArray) X(VERTEXATTRIBPOINTER, VertexAttribPointer) \
    X(BINDATTRIBLOCATION, BindAttribLocation) X(BINDFRAGDATALOCATIONINDEXED, BindFragDataLocationIndexed) \
    X(GENFRAMEBUFFERS, GenFramebuffers) X(DELETEFRAMEBUFFERS, DeleteFramebuffers) X(BINDFRAMEBUFFER, BindFramebuffer) \
    X(FRAMEBUFFERTEXTURE2D, FramebufferTexture2D) X(BLITFRAMEBUFFER, BlitFramebuffer) \
    X(FENCESYNC, FenceSync) X(WAITSYNC, WaitSync) X(DELETESYNC, DeleteSync) \
    X(BLENDFUNCSEPARATE, BlendFuncSeparate) X(BLENDEQUATIONSEPARATE, BlendEquationSeparate) X(UNIFORM4F, Uniform4f)

struct {
#define X(name) decltype(&::gl##name) name;
    GL_OLD(X)
#undef X
#define X(upper, name) PFNGL##upper##PROC name;
    GL_NEW(X)
#undef X
} gl;

SDL_Window *g_window;
SDL_GLContext g_context;

struct Image {
    GLuint texture = 0, frame = 0;      // frame: a target's own framebuffer
    int w = 0, h = 0;                   // in GS pixels for a target
    bool depth = false, target = false;
    int wms = -1, wmt = -1;             // what a restored one was last told
    AlphaSet alphas;                    // of a texture; a target may have any
};
std::vector<Image> g_images;
int g_scale = 1;
GLuint g_program, g_array, g_buffer;
GLuint g_copy;                                  // of the target, for what reads it
int g_copy_w, g_copy_h;

// Colours and depths that were drawn on together, by their textures: put together once, and
// not for each draw, for the driver looks through all of it again.
struct Pair { GLuint colour, depth, frame; };
std::vector<Pair> g_pairs;

// What gl_draw set last: to set the same again costs the driver as much as something else.
// Whoever else changes any of it forgets all. The uniforms are the program's own, and only
// gl_draw writes them.
struct Set {
    GLuint frame = ~0u, texture = ~0u;
    int view[2] = {-1, -1}, scissor[4] = {-1, -1, -1, -1}, depth = -1, blend = -1, mask = -1, zmask = -1;
    bool on = false;                    // the program, the corners' layout, the scissor test, texture unit 0
} g_set;
struct Uniforms {
    GLint tex[4], size[4], region[4], filter[4], alpha[4], fog[4], test[4], blend[4], mode[4], times;
    float lod[2], nudge[2], zmax, view[4];
} g_uniforms;
bool g_uniforms_known;
void forget() { g_set = Set(); }

const char kVertex[] = R"(#version 330 core
in vec3 position; in vec3 stq; in vec4 color; in float fog;
uniform vec4 uView;             // target size in GS pixels, scale
out vec3 vStq; noperspective out vec4 vColor; noperspective out float vFog, vZ;
void main()
{
    // GS pixel x covers the point x itself: N pixels from there on. Of ours each covers
    // its middle, so half of one puts the corners where the GS has them.
    vec2 at = (position.xy * uView.z + 0.5) / (uView.xy * uView.z);
    gl_Position = vec4(at * 2.0 - 1.0, 0.0, 1.0);
    vStq = stq; vColor = color; vFog = fog; vZ = position.z;
}
)";

const char kFragment[] = R"(#version 330 core
in vec3 vStq; noperspective in vec4 vColor; noperspective in float vFog, vZ;
out vec4 oColor;
out vec4 oFactor;
uniform sampler2D uTexture, uPicture;
uniform ivec4 uTex;             // on, function, uses its alpha, st are texels
uniform ivec4 uSize;            // size, wrap modes
uniform ivec4 uRegion;
uniform ivec4 uFilter;          // mag, min, lod fixed, scale of the texture
uniform vec2 uLod;
uniform vec2 uNudge;            // a whole number may come out a little less: see gl_draw
uniform ivec4 uAlpha;           // alpha of a texture with none (-1: has it), aem, FBA, picture has no alpha
uniform ivec4 uFog;             // colour, on
uniform ivec4 uTest;            // test, reference, the other pass
uniform ivec4 uBlend;           // a b c d
uniform ivec4 uMode;            // 0 none 1 the card's 2 read; fix; pabe; date (-1: off)
uniform float uZMax;
uniform int uTimes;             // not 0: a restored texture, so many times larger
uniform int uMark;              // write the depth as the colour

int wrap(int v, int mode, int size, int lo, int hi, int n)
{
    if (mode == 1) return clamp(v, 0, size * n - 1);
    if (mode == 2) return clamp(v, lo * n, hi * n + n - 1);
    int texel = v >= 0 ? v / n : -((n - 1 - v) / n), part = v - texel * n;
    texel = mode == 0 ? texel & (size - 1) : (texel & lo) | hi;
    return texel * n + part;
}
ivec4 fetch(int u, int v)
{
    int n = uFilter.w;
    ivec2 at = ivec2(wrap(u, uSize.z, uSize.x, uRegion.x, uRegion.y, n), wrap(v, uSize.w, uSize.y, uRegion.z, uRegion.w, n));
    ivec4 c = ivec4(texelFetch(uTexture, at, 0) * 255.0 + 0.5);
    if (uAlpha.x >= 0)
        c.a = uAlpha.y != 0 && c.rgb == ivec3(0) ? 0 : uAlpha.x;
    return c;
}
ivec4 restored(vec2 uv)
{
    vec2 size = vec2(uSize.xy), dx = dFdx(uv / size), dy = dFdy(uv / size);
    if (uSize.z > 1) uv.x = uSize.z == 2 ? clamp(uv.x, float(uRegion.x) + 0.5, float(uRegion.y) + 0.5)
        : float((int(floor(uv.x)) & uRegion.x) | uRegion.y) + fract(uv.x);
    if (uSize.w > 1) uv.y = uSize.w == 2 ? clamp(uv.y, float(uRegion.z) + 0.5, float(uRegion.w) + 0.5)
        : float((int(floor(uv.y)) & uRegion.z) | uRegion.w) + fract(uv.y);
    if (uSize.z == 1) uv.x = clamp(uv.x, 0.5 / float(uTimes), size.x - 0.5 / float(uTimes));
    if (uSize.w == 1) uv.y = clamp(uv.y, 0.5 / float(uTimes), size.y - 0.5 / float(uTimes));
    return ivec4(textureGrad(uTexture, uv / size, dx, dy) * 255.0 + 0.5);
}
ivec4 texel(vec2 uv, float q)
{
    if (uTimes != 0) return restored(uv);
    bool linear = uFilter.x != 0;
    if (uFilter.x != uFilter.y) {
        float lod = uLod.x + (uFilter.z != 0 ? 0.0 : log2(1.0 / max(abs(q), 1e-20)) * uLod.y);
        if (lod > 0.0) linear = uFilter.y != 0;
    }
    uv = clamp(uv, -65536.0, 65536.0) + uNudge;
    float n = float(uFilter.w);
    if (!linear) {
        ivec2 at = ivec2(floor(n == 1.0 ? uv : (uv - 0.5) * n + 0.5));
        return fetch(at.x, at.y);
    }
    uv = (uv - 0.5) * n;
    ivec2 at = ivec2(floor(uv)), f = ivec2((uv - floor(uv)) * 16.0);
    ivec4 top = fetch(at.x, at.y) * (16 - f.x) + fetch(at.x + 1, at.y) * f.x;
    ivec4 low = fetch(at.x, at.y + 1) * (16 - f.x) + fetch(at.x + 1, at.y + 1) * f.x;
    return (top * (16 - f.y) + low * f.y) >> 8;
}
ivec3 pick(int which, ivec3 s, ivec3 d) { return which == 0 ? s : which == 1 ? d : ivec3(0); }

void main()
{
    ivec4 c = clamp(ivec4(vColor + 0.01), 0, 255);
    if (uTex.x != 0) {
        vec2 uv = vStq.xy;
        if (uTex.w == 0)
            uv = vStq.z != 0.0 ? uv / vStq.z * vec2(uSize.xy) : vec2(0.0);
        ivec4 t = texel(uv, uTex.w != 0 ? 1.0 : vStq.z);
        int a = c.a;
        if (uTex.y == 0) { c.rgb = min(ivec3(255), (t.rgb * c.rgb) >> 7); if (uTex.z != 0) c.a = min(255, (t.a * a) >> 7); }
        else if (uTex.y == 1) { c.rgb = t.rgb; if (uTex.z != 0) c.a = t.a; }
        else {
            c.rgb = min(ivec3(255), ((t.rgb * c.rgb) >> 7) + a);
            if (uTex.z != 0) c.a = uTex.y == 2 ? min(255, t.a + a) : t.a;
        }
    }
    if (uFog.w != 0) {
        int f = clamp(int(vFog + 0.01), 0, 255);
        c.rgb = (f * c.rgb + (255 - f) * uFog.rgb) >> 8;
    }
    bool pass = uTest.x == 0 ? false : uTest.x == 1 ? true : uTest.x == 2 ? c.a < uTest.y : uTest.x == 3 ? c.a <= uTest.y
        : uTest.x == 4 ? c.a == uTest.y : uTest.x == 5 ? c.a >= uTest.y : uTest.x == 6 ? c.a > uTest.y : c.a != uTest.y;
    if (pass == (uTest.z != 0)) discard;
    gl_FragDepth = clamp(floor(vZ + 0.01), 0.0, uZMax) / (uZMax + 1.0);
    oFactor = vec4(0.0);
    vec3 rgb = vec3(c.rgb);
    if (uMode.x == 1) {         // out = colour * own + picture * oFactor
        int f = uBlend.z == 0 ? c.a : uMode.y, own = int(uBlend.x == 0) - int(uBlend.y == 0), old = int(uBlend.x == 1) - int(uBlend.y == 1);
        oFactor = vec4(clamp(float(old * f) / 128.0 + float(uBlend.w == 1), 0.0, 1.0));
        if (old == 0) {         // the picture as it is or not at all: ours can be a whole number
            c.rgb = ((own * c.rgb * f) >> 7) + (uBlend.w == 0 ? c.rgb : ivec3(0));
            rgb = vec3(own < 0 && uBlend.w == 1 ? -c.rgb : c.rgb);          // takes_away
        } else {                // the card rounds the sum to the nearest, the GS down: the sum goes by steps of f's last bit
            int last = f == 0 ? 128 : min(f & -f, 128);
            rgb = rgb * (float(own * f) / 128.0 + float(uBlend.w == 0)) - float(128 - last) / 256.0;
        }
    } else if (uMode.x == 2) {
        ivec4 d = ivec4(texelFetch(uPicture, ivec2(gl_FragCoord.xy), 0) * 255.0 + 0.5);
        if (uAlpha.w != 0) d.a = 128;
        else if (uMode.w >= 0 && (d.a >> 7) != uMode.w) discard;
        if (uBlend.x >= 0 && !(uMode.z != 0 && c.a < 128)) {
            int f = uBlend.z == 0 ? c.a : uBlend.z == 1 ? d.a : uMode.y;
            c.rgb = (((pick(uBlend.x, c.rgb, d.rgb) - pick(uBlend.y, c.rgb, d.rgb)) * f) >> 7) + pick(uBlend.w, c.rgb, d.rgb);
        }
        rgb = vec3(clamp(c.rgb, 0, 255));
    }
    if (uAlpha.z != 0) c.a |= 128;
    oColor = uMark != 0 ? vec4(gl_FragDepth) : vec4(rgb, float(c.a)) / 255.0;
}
)";

// The picture for the window: a triangle over all of it.
const char kShowVertex[] = R"(#version 330 core
void main() { gl_Position = vec4(gl_VertexID == 1 ? 3.0 : -1.0, gl_VertexID == 2 ? 3.0 : -1.0, 0.0, 1.0); }
)";
const char kShowFragment[] = R"(#version 330 core
uniform sampler2D uPicture;
uniform ivec4 uFrom;
uniform float uBright;
uniform vec2 uLook;             // dark edges, colours
out vec4 oColor;
void main()
{
    vec3 c = texelFetch(uPicture, ivec2(gl_FragCoord.xy) + uFrom.xy, 0).rgb;
    if (uLook.y > 0.0) {
        // Each step leaves black black and white white.
        float light = dot(c, vec3(0.299, 0.587, 0.114));
        vec3 film = mix(vec3(light), c, 0.88);
        film += 1.3 * film * (1.0 - film) * (film - 0.05);      // the game is dark: the lights go up, not the shadows down
        film *= mix(vec3(0.90, 1.01, 1.08), vec3(1.07, 1.01, 0.90), smoothstep(0.05, 0.55, light));
        c = mix(c, clamp(film, 0.0, 1.0), uLook.y);
    }
    if (uLook.x > 0.0) {
        vec2 at = gl_FragCoord.xy / vec2(uFrom.zw) * 2.0 - 1.0;
        c *= 1.0 - uLook.x * smoothstep(0.35, 1.9, dot(at, at));
    }
    oColor = vec4(pow(c, vec3(1.0 / uBright)), 1.0);
}
)";

// Shade where things meet. A flat face is a straight line in 1 / distance
// across the picture, so the mean of two opposite points minus the one between
// them is 0 on it and above 0 in a corner: no normals needed.
// Cut-out things are left out: around each blade of grass the game writes the
// depth of pixels nobody sees, and the shade behind drew that as an outline.
const char kCorners[] = R"(#version 330 core
uniform sampler2D uDepth, uCut;  // uCut: the depth of the last cut-out thing there
uniform vec4 uLine;             // zero, slope, a pixel's width by its height, scale
uniform vec4 uArea;             // width, height, radius (the game's units), its pixels at distance 1
out vec4 oColor;
float nearness(vec2 at) { return (texelFetch(uDepth, ivec2(at), 0).r * 65536.0 - uLine.x) / uLine.y; }
bool cut(vec2 at) { return texelFetch(uCut, ivec2(at), 0).r == texelFetch(uDepth, ivec2(at), 0).r; }
void main()
{
    oColor = vec4(1.0);
    float mine = nearness(gl_FragCoord.xy);
    if (texelFetch(uDepth, ivec2(gl_FragCoord.xy), 0).r <= 0.0 || mine <= 0.0)
        return;
    if (cut(gl_FragCoord.xy))
        return;
    float away = 1.0 / mine, radius = clamp(uArea.z * uArea.w * mine, 2.0, 48.0) * uLine.w;
    float unit = radius / (uLine.w * uArea.w * mine);       // the radius used, in the game's units
    float step16 = 2.0 * away * away / uLine.y;             // the depths are whole numbers
    ivec2 cell = ivec2(gl_FragCoord.xy) & 3;
    float turn = float((cell.x * 5 + cell.y * 7 + cell.x * cell.y * 3) & 15) / 16.0, sum = 0.0;
    for (int k = 0; k < 8; k++) {
        float angle = (float(k) + turn) * 0.39269908, far = (float(k & 3) + 0.5 + 0.5 * turn) / 4.0;
        vec2 by = vec2(cos(angle) / uLine.z, sin(angle)) * radius * far;
        vec2 a = gl_FragCoord.xy + by, b = gl_FragCoord.xy - by;
        if (min(a, b) != max(min(a, b), vec2(0.0)) || max(a, b).x >= uArea.x || max(a, b).y >= uArea.y)
            continue;
        if (cut(a) || cut(b))
            continue;
        float hollow = (0.5 * (nearness(a) + nearness(b)) - mine) * away * away;
        sum += clamp((hollow - step16) / (unit * far) * 1.6 - 0.12, 0.0, 1.0) * (1.0 - smoothstep(0.8, 1.8, hollow / unit));
    }
    oColor = vec4(vec3(1.0 - sum / 8.0), 1.0);
}
)";
const char kCornersBlur[] = R"(#version 330 core
uniform sampler2D uDepth, uShade;
uniform vec4 uLine;
uniform float uStrength;
out vec4 oColor;
void main()
{
    ivec2 at = ivec2(gl_FragCoord.xy), end = textureSize(uShade, 0) - 1;
    float mine = texelFetch(uDepth, at, 0).r * 65536.0 - uLine.x, sum = 0.0, all = 0.0;
    for (int y = -2; y < 2; y++)
        for (int x = -2; x < 2; x++) {
            ivec2 p = clamp(at + ivec2(x, y), ivec2(0), end);
            float near = abs(texelFetch(uDepth, p, 0).r * 65536.0 - uLine.x - mine) < 0.06 * mine + 2.0 ? 1.0 : 0.001;
            sum += near * texelFetch(uShade, p, 0).r;
            all += near;
        }
    oColor = vec4(vec3(1.0 - min(1.0, (1.0 - sum / all) * 1.8) * uStrength), 1.0);
}
)";
// Film grain: soft specks at places a little out of line, some 1.8 dots of a
// screen of 1080 lines, whatever the picture's size. Film shows it most in
// the middle tones, little in the lights and none in black.
const char kGrain[] = R"(#version 330 core
uniform sampler2D uPicture;
uniform vec4 uCell;             // a dot, in specks: across, down; a turn: cosine, sine
uniform float uStrength;
uniform int uNumber;
out vec4 oColor;
uint mixed(uvec3 v)
{
    v = v * 1664525u + 1013904223u;
    v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y;
    v ^= v >> 16u;
    v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y;
    return v.x ^ v.z;
}
void main()
{
    vec4 c = texelFetch(uPicture, ivec2(gl_FragCoord.xy), 0);
    vec2 p = gl_FragCoord.xy * uCell.xy;
    p = mat2(uCell.z, uCell.w, -uCell.w, uCell.z) * p + 4096.0;
    ivec2 cell = ivec2(floor(p));
    float sum = 0.0, all = 0.0;
    for (int y = -1; y <= 1; y++)
        for (int x = -1; x <= 1; x++) {
            uint r = mixed(uvec3(cell + ivec2(x, y), uNumber));
            vec2 to = vec2(cell + ivec2(x, y)) + 0.2 + 0.6 * vec2(r & 255u, r >> 8u & 255u) / 255.0 - p;
            float w = exp(-2.5 * dot(to, to));
            // two numbers added: near the bell curve of real grain
            sum += w * (float(r >> 16u & 255u) + float(r >> 24u) - 255.0) / 104.0;
            all += w * w;
        }
    float light = dot(c.rgb, vec3(0.299, 0.587, 0.114));
    float much = 2.6 * sqrt(light) * (1.0 - light);
    oColor = vec4(clamp(c.rgb + sum / sqrt(all) * much * uStrength, 0.0, 1.0), c.a);
}
)";
GLuint g_show, g_empty;
GLint g_from, g_bright, g_look;
GLuint g_corners, g_corners_blur, g_grain;
Image g_cut;                    // see uCut
GLint g_mark;
bool g_shared;
Image g_shown[6];
GLsync g_drawn_there[6];                         // the card has finished it

GlCounts g_counts;
struct { int target = -1, depth = -1; } g_scene;         // what a PS Vita's chip would have open
void scene_ends(int why)
{
    if (g_scene.target < 0)
        return;
    g_scene.target = g_scene.depth = -1;
    g_counts.scenes++;
    g_counts.ended[why]++;
}

GLint g_times, g_view, g_tex, g_size, g_region, g_filter, g_lod, g_alpha, g_fog, g_test, g_blend, g_mode, g_zmax, g_nudge;

GLuint shader(GLenum type, const char *text)
{
    const GLuint s = gl.CreateShader(type);
    gl.ShaderSource(s, 1, &text, nullptr);
    gl.CompileShader(s);
    GLint ok = 0;
    gl.GetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char why[1024] = "";
        gl.GetShaderInfoLog(s, sizeof why, nullptr, why);
        log("OpenGL: a shader does not compile: %s", why);
        return 0;
    }
    return s;
}

GLuint link(GLuint program)
{
    gl.LinkProgram(program);
    GLint ok = 0;
    gl.GetProgramiv(program, GL_LINK_STATUS, &ok);
    if (ok)
        return program;
    char why[1024] = "";
    gl.GetProgramInfoLog(program, sizeof why, nullptr, why);
    log("OpenGL: the shaders do not link: %s", why);
    return 0;
}

bool make_program()
{
    const GLuint v = shader(GL_VERTEX_SHADER, kVertex), f = shader(GL_FRAGMENT_SHADER, kFragment);
    if (!v || !f)
        return false;
    g_program = gl.CreateProgram();
    gl.AttachShader(g_program, v);
    gl.AttachShader(g_program, f);
    const char *const inputs[] = {"position", "stq", "color", "fog"};
    for (int k = 0; k < 4; k++)
        gl.BindAttribLocation(g_program, (GLuint)k, inputs[k]);
    gl.BindFragDataLocationIndexed(g_program, 0, 0, "oColor");
    gl.BindFragDataLocationIndexed(g_program, 0, 1, "oFactor");
    const GLuint sv = shader(GL_VERTEX_SHADER, kShowVertex), sf = shader(GL_FRAGMENT_SHADER, kShowFragment);
    g_show = gl.CreateProgram();
    gl.AttachShader(g_show, sv);
    gl.AttachShader(g_show, sf);
    const GLuint sc = shader(GL_FRAGMENT_SHADER, kCorners), sb = shader(GL_FRAGMENT_SHADER, kCornersBlur);
    g_corners = gl.CreateProgram();
    gl.AttachShader(g_corners, sv);
    gl.AttachShader(g_corners, sc);
    g_corners_blur = gl.CreateProgram();
    gl.AttachShader(g_corners_blur, sv);
    gl.AttachShader(g_corners_blur, sb);
    const GLuint sg = shader(GL_FRAGMENT_SHADER, kGrain);
    g_grain = gl.CreateProgram();
    gl.AttachShader(g_grain, sv);
    gl.AttachShader(g_grain, sg);
    if (!sg || !link(g_grain))
        return false;
    gl.UseProgram(g_grain);
    gl.Uniform1i(gl.GetUniformLocation(g_grain, "uPicture"), 1);
    if (!sv || !sf || !sc || !sb || !link(g_program) || !link(g_show) || !link(g_corners) || !link(g_corners_blur))
        return false;
    for (const GLuint p : {g_corners, g_corners_blur}) {
        gl.UseProgram(p);
        gl.Uniform1i(gl.GetUniformLocation(p, "uDepth"), 0);
        gl.Uniform1i(gl.GetUniformLocation(p, "uShade"), 1);
        gl.Uniform1i(gl.GetUniformLocation(p, "uCut"), 2);
    }
    gl.GenVertexArrays(1, &g_empty);
    gl.UseProgram(g_show);
    gl.Uniform1i(gl.GetUniformLocation(g_show, "uPicture"), 0);
    g_from = gl.GetUniformLocation(g_show, "uFrom");
    g_bright = gl.GetUniformLocation(g_show, "uBright");
    g_look = gl.GetUniformLocation(g_show, "uLook");
    gl.UseProgram(g_program);
    const struct { GLint *at; const char *name; } uniforms[] = {
        {&g_times, "uTimes"}, {&g_mark, "uMark"}, {&g_view, "uView"}, {&g_tex, "uTex"}, {&g_size, "uSize"}, {&g_region, "uRegion"}, {&g_filter, "uFilter"},
        {&g_lod, "uLod"}, {&g_alpha, "uAlpha"}, {&g_fog, "uFog"}, {&g_test, "uTest"}, {&g_blend, "uBlend"},
        {&g_mode, "uMode"}, {&g_zmax, "uZMax"}, {&g_nudge, "uNudge"}};
    for (const auto &u : uniforms)
        *u.at = gl.GetUniformLocation(g_program, u.name);
    gl.Uniform1i(gl.GetUniformLocation(g_program, "uTexture"), 0);
    gl.Uniform1i(gl.GetUniformLocation(g_program, "uPicture"), 1);
    gl.GenVertexArrays(1, &g_array);
    gl.BindVertexArray(g_array);
    gl.GenBuffers(1, &g_buffer);
    gl.BindBuffer(GL_ARRAY_BUFFER, g_buffer);
    const int counts[] = {3, 3, 4, 1};
    size_t at = 0;
    for (int k = 0; k < 4; k++) {
        gl.EnableVertexAttribArray((GLuint)k);
        gl.VertexAttribPointer((GLuint)k, counts[k], GL_FLOAT, GL_FALSE, sizeof(GlVertex), (const void *)at);
        at += (size_t)counts[k] * sizeof(float);
    }
    return true;
}

GLuint new_texture(int w, int h, bool depth, const void *pixels)
{
    forget();
    GLuint t = 0;
    gl.GenTextures(1, &t);
    gl.ActiveTexture(GL_TEXTURE0);
    gl.BindTexture(GL_TEXTURE_2D, t);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    gl.TexImage2D(GL_TEXTURE_2D, 0, depth ? GL_DEPTH_COMPONENT32F : GL_RGBA8, w, h, 0,
                  depth ? GL_DEPTH_COMPONENT : GL_RGBA, depth ? GL_FLOAT : GL_UNSIGNED_BYTE, pixels);
    return t;
}
GLuint new_frame(GLuint texture, bool depth)
{
    forget();
    GLuint f = 0;
    gl.GenFramebuffers(1, &f);
    gl.BindFramebuffer(GL_FRAMEBUFFER, f);
    gl.FramebufferTexture2D(GL_FRAMEBUFFER, depth ? GL_DEPTH_ATTACHMENT : GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
    gl.DrawBuffer(depth ? GL_NONE : GL_COLOR_ATTACHMENT0);
    gl.ReadBuffer(depth ? GL_NONE : GL_COLOR_ATTACHMENT0);
    return f;
}
void keep(int name, const Image &i)
{
    if ((size_t)name >= g_images.size())
        g_images.resize((size_t)name + 1);
    g_images[(size_t)name] = i;
}
GLuint pair_of(GLuint colour, GLuint depth)
{
    for (const Pair &p : g_pairs)
        if (p.colour == colour && p.depth == depth)
            return p.frame;
    const GLuint f = new_frame(colour, false);
    gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depth, 0);
    g_pairs.push_back(Pair{colour, depth, f});
    return f;
}
// With the pairs that it is in: another texture may get its name.
void drop_texture(GLuint t)
{
    forget();
    for (size_t k = 0; k < g_pairs.size();)
        if (g_pairs[k].colour == t || g_pairs[k].depth == t) {
            gl.DeleteFramebuffers(1, &g_pairs[k].frame);
            g_pairs[k] = g_pairs.back();
            g_pairs.pop_back();
        } else {
            k++;
        }
    gl.DeleteTextures(1, &t);
}
void drop(Image &i)
{
    if (i.texture)
        drop_texture(i.texture);
    if (i.frame)
        gl.DeleteFramebuffers(1, &i.frame);
    i = Image();
}
void clear_cut()
{
    forget();
    gl.BindFramebuffer(GL_FRAMEBUFFER, g_cut.frame);
    gl.Disable(GL_SCISSOR_TEST);
    gl.ColorMask(1, 1, 1, 1);
    gl.ClearColor(0, 0, 0, 0);
    gl.Clear(GL_COLOR_BUFFER_BIT);
}
void cut_image(int w, int h)
{
    if (g_cut.w >= w && g_cut.h >= h)
        return;
    w = SDL_max(w, g_cut.w);
    h = SDL_max(h, g_cut.h);
    drop(g_cut);
    g_cut.w = w;
    g_cut.h = h;
    g_cut.texture = new_texture(w, h, false, nullptr);
    gl.TexImage2D(GL_TEXTURE_2D, 0, GL_R32F, w, h, 0, GL_RED, GL_FLOAT, nullptr);
    g_cut.frame = new_frame(g_cut.texture, false);
    clear_cut();
}

}  // namespace

// `Cd - Cs * F`: the card subtracts that way round, as a PS Vita's chip does.
static bool takes_away(const GlState &s) { return s.a == 2 && s.b == 0 && s.d == 1; }
bool GlState::reads_picture() const
{
    if (date)
        return true;
    if (!abe)
        return false;
    if (pabe || c == 1)
        return true;
    // The card adds two products; neither factor may leave 0 to 1.
    const int own = (a == 0) - (b == 0), old = (a == 1) - (b == 1);
    if (takes_away(*this))
        return false;
    return (own < 0) || (old > 0 && d == 1) || (old < 0 && d != 1) || (old < 0 && c == 2 && fix > 128)
        || (old > 0 && c == 2 && fix > 128);
}

void gl_prepare()
{
    static bool tried;
    if (tried)
        return;
    tried = true;
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    // The window's renderer, when it is an OpenGL one: this thread's now.
    SDL_Window *const window = SDL_GL_GetCurrentWindow();
    const SDL_GLContext before = SDL_GL_GetCurrentContext();
    SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, before != nullptr);
    g_window = SDL_CreateWindow("Rule of Rose: drawing", 16, 16, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (g_window)
        g_context = SDL_GL_CreateContext(g_window);
    g_shared = g_context && before;
    if (g_window && !g_context && before) {
        SDL_GL_MakeCurrent(window, before);
        SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 0);
        g_context = SDL_GL_CreateContext(g_window);
    }
    if (!g_context)
        log("no OpenGL 3.3 (%s): the original resolution stays", SDL_GetError());
    else
        SDL_GL_MakeCurrent(g_window, nullptr);
    if (before)
        SDL_GL_MakeCurrent(window, before);
    SDL_GL_ResetAttributes();
    g_gl_prepared = true;
}

namespace opengl {

bool gl_start(bool &shares)
{
    shares = g_shared;
    if (!g_context || !SDL_GL_MakeCurrent(g_window, g_context))
        return false;
    bool all = true;
#define X(name) all &= (gl.name = (decltype(gl.name))SDL_GL_GetProcAddress("gl" #name)) != nullptr;
    GL_OLD(X)
#undef X
#define X(upper, name) all &= (gl.name = (decltype(gl.name))SDL_GL_GetProcAddress("gl" #name)) != nullptr;
    GL_NEW(X)
#undef X
    if (!all || !make_program()) {
        log("OpenGL lacks something: the original resolution stays");
        return false;
    }
    gl.PixelStorei(GL_PACK_ALIGNMENT, 1);
    gl.PixelStorei(GL_UNPACK_ALIGNMENT, 1);
    log("drawing with OpenGL: %s%s", (const char *)gl.GetString(GL_RENDERER), g_shared ? ", shared with the window" : "");
    return true;
}

// As the chip's side puts its orders off (gsgxm.cpp), to count what it could leave out.
struct Seen { AlphaDraw alpha; int texture, depth; };
static std::vector<Seen> g_seen;
static void settle()
{
    gl_alpha_plan(g_seen, [](Seen &d) -> AlphaDraw & { return d.alpha; });
    for (const Seen &d : g_seen) {
        g_counts.alphas += (unsigned)d.alpha.twice;
        g_counts.spared += d.alpha.spare ? (unsigned)d.alpha.twice : 0;
    }
    g_seen.clear();
}

void gl_scale(int n)
{
    settle();
    for (Image &i : g_images)
        drop(i);
    g_images.clear();
    if (g_copy)
        drop_texture(g_copy);
    g_copy = 0;
    g_copy_w = g_copy_h = 0;
    g_scale = n;
    g_scene = {};
}

}  // namespace opengl

GlCounts gl_counts() { return g_counts; }

namespace opengl {

void gl_target(int name, int w, int h, bool depth)
{
    Image i;
    i.w = w;
    i.h = h;
    i.depth = depth;
    i.target = true;
    i.texture = new_texture(w * g_scale, h * g_scale, depth, nullptr);
    i.frame = new_frame(i.texture, depth);
    // Rows the game never draws are read by its last pass (row -1 is 511).
    gl.Disable(GL_SCISSOR_TEST);
    gl.ColorMask(1, 1, 1, 1);
    gl.DepthMask(1);
    gl.ClearColor(0, 0, 0, 0);
    gl.Clear(depth ? GL_DEPTH_BUFFER_BIT : GL_COLOR_BUFFER_BIT);
    keep(name, i);
}

void gl_texture(int name, int w, int h, const uint32_t *pixels, bool restored)
{
    const Spend time(SPENT_CARD);
    Image i;
    i.w = w;
    i.h = h;
    i.texture = new_texture(w, h, false, pixels);
    i.alphas = alphas_of(pixels, (size_t)w * h);
    g_counts.textures++;
    g_counts.texels += (unsigned)(w * h);
    if (restored) {
        static const PFNGLGENERATEMIPMAPPROC smaller = (PFNGLGENERATEMIPMAPPROC)SDL_GL_GetProcAddress("glGenerateMipmap");
        gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 1000);
        gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        gl.TexParameteri(GL_TEXTURE_2D, 0x84FE /* the most anisotropy */, 8);
        gl.GetError();                              // a card without it
        smaller(GL_TEXTURE_2D);
    }
    keep(name, i);
}

void gl_free(int image)
{
    if (std::any_of(g_seen.begin(), g_seen.end(), [&](const Seen &d) { return d.texture == image || d.alpha.target == image || d.depth == image; }))
        settle();
    drop(g_images[(size_t)image]);
}

void gl_load(int target, int w, int h, const void *pixels, int x, int y)
{
    const Spend time(SPENT_CARD);
    settle();
    g_counts.loads++;
    scene_ends(GL_END_LOAD);
    const Image &t = g_images[(size_t)target];
    Image small;
    small.texture = new_texture(w, h, t.depth, pixels);
    small.frame = new_frame(small.texture, t.depth);
    gl.Disable(GL_SCISSOR_TEST);
    gl.ColorMask(1, 1, 1, 1);
    gl.DepthMask(1);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, small.frame);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, t.frame);
    gl.BlitFramebuffer(0, 0, w, h, x * g_scale, y * g_scale, (x + w) * g_scale, (y + h) * g_scale, t.depth ? GL_DEPTH_BUFFER_BIT : GL_COLOR_BUFFER_BIT,
                       t.depth || g_scale == 1 ? GL_NEAREST : GL_LINEAR);
    drop(small);
}

void gl_store(int target, int w, int h, void *pixels)
{
    const Spend time(SPENT_CARD);
    settle();
    g_counts.stores++;
    scene_ends(GL_END_STORE);
    const Image &t = g_images[(size_t)target];
    Image small;
    small.texture = new_texture(w, h, t.depth, nullptr);
    small.frame = new_frame(small.texture, t.depth);
    gl.Disable(GL_SCISSOR_TEST);
    gl.ColorMask(1, 1, 1, 1);
    gl.DepthMask(1);
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, t.frame);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, small.frame);
    gl.BlitFramebuffer(0, 0, w * g_scale, h * g_scale, 0, 0, w, h, t.depth ? GL_DEPTH_BUFFER_BIT : GL_COLOR_BUFFER_BIT,
                       t.depth || g_scale == 1 ? GL_NEAREST : GL_LINEAR);
    gl.BindFramebuffer(GL_FRAMEBUFFER, small.frame);
    gl.ReadPixels(0, 0, w, h, t.depth ? GL_DEPTH_COMPONENT : GL_RGBA, t.depth ? GL_FLOAT : GL_UNSIGNED_BYTE, pixels);
    drop(small);
}

// `to` made `w` by `h`, and ready to be drawn all over.
static void whole_image(Image &to, int w, int h)
{
    if (to.w != w || to.h != h) {
        drop(to);
        to.w = w;
        to.h = h;
        to.texture = new_texture(w, h, false, nullptr);
        to.frame = new_frame(to.texture, false);
    }
    forget();
    gl.BindFramebuffer(GL_FRAMEBUFFER, to.frame);
    gl.Disable(GL_SCISSOR_TEST);
    gl.Disable(GL_BLEND);
    gl.Disable(GL_DEPTH_TEST);
    gl.ColorMask(1, 1, 1, 1);
    gl.Viewport(0, 0, w, h);
    gl.BindVertexArray(g_empty);
}

static void show(int target, int x, int y, int w, int h, Image &to, float bright, bool scene)
{
    whole_image(to, w, h);
    gl.ActiveTexture(GL_TEXTURE0);
    gl.BindTexture(GL_TEXTURE_2D, g_images[(size_t)target].texture);
    gl.UseProgram(g_show);
    gl.Uniform4i(g_from, x, y, w, h);
    gl.Uniform1f(g_bright, bright);
    gl.Uniform2f(g_look, scene ? g_enhance.vignette : 0, scene ? g_enhance.colour : 0);
    gl.DrawArrays(GL_TRIANGLES, 0, 3);
}

void gl_read(int target, int x, int y, int w, int h, uint32_t *pixels, bool scene)
{
    static Image seen;
    const Spend time(SPENT_CARD);
    settle();
    g_counts.reads++;
    scene_ends(GL_END_READ);
    if (scene)
        show(target, x, y, w, h, seen, 1, true);
    forget();
    gl.BindFramebuffer(GL_FRAMEBUFFER, scene ? seen.frame : g_images[(size_t)target].frame);
    gl.ReadPixels(scene ? 0 : x, scene ? 0 : y, w, h, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
}

// The picture so far, for a shader to read while it is drawn on: texture 1.
static void copy_of(const Image &target)
{
    const int w = target.w * g_scale, h = target.h * g_scale;
    if (w > g_copy_w || h > g_copy_h) {
        if (g_copy)
            drop_texture(g_copy);
        g_copy_w = SDL_max(w, g_copy_w);
        g_copy_h = SDL_max(h, g_copy_h);
        g_copy = new_texture(g_copy_w, g_copy_h, false, nullptr);
    }
    forget();
    gl.BindFramebuffer(GL_FRAMEBUFFER, target.frame);
    gl.ActiveTexture(GL_TEXTURE1);
    gl.BindTexture(GL_TEXTURE_2D, g_copy);
    gl.CopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, w, h);
}

void gl_grain(int target, int x, int y, int w, int h, float across, float level, unsigned number)
{
    const Image &t = g_images[(size_t)target];
    copy_of(t);
    gl.BindFramebuffer(GL_FRAMEBUFFER, t.frame);
    gl.Viewport(0, 0, t.w * g_scale, t.h * g_scale);
    gl.Enable(GL_SCISSOR_TEST);
    gl.Scissor(x * g_scale, y * g_scale, w * g_scale, h * g_scale);
    gl.Disable(GL_BLEND);
    gl.Disable(GL_DEPTH_TEST);
    gl.ColorMask(1, 1, 1, 0);
    gl.BindVertexArray(g_empty);
    gl.UseProgram(g_grain);
    const float down = 1080.0f / (448 * g_scale), speck = SDL_max(1.8f, down * across);
    const float turn = 0.6f + 2.4f * (float)(number % 64);
    gl.Uniform4f(gl.GetUniformLocation(g_grain, "uCell"), down * across / speck, down / speck, SDL_cosf(turn), SDL_sinf(turn));
    gl.Uniform1f(gl.GetUniformLocation(g_grain, "uStrength"), level * 0.0002f);
    gl.Uniform1i(gl.GetUniformLocation(g_grain, "uNumber"), (GLint)number);
    gl.DrawArrays(GL_TRIANGLES, 0, 3);
}

void gl_corners(int target, int depth, int rows, float zero, float slope, float across, float strength)
{
    static Image shade;
    const Image &t = g_images[(size_t)target], &z = g_images[(size_t)depth];
    const int w = SDL_min(t.w, z.w) * g_scale, h = SDL_min(rows, SDL_min(t.h, z.h)) * g_scale;
    cut_image(w, h);
    whole_image(shade, w, h);
    gl.ActiveTexture(GL_TEXTURE2);
    gl.BindTexture(GL_TEXTURE_2D, g_cut.texture);
    gl.ActiveTexture(GL_TEXTURE0);
    gl.BindTexture(GL_TEXTURE_2D, z.texture);
    for (const GLuint p : {g_corners, g_corners_blur}) {
        gl.UseProgram(p);
        gl.Uniform4f(gl.GetUniformLocation(p, "uLine"), zero, slope, across, (float)g_scale);
    }
    gl.UseProgram(g_corners);
    // 40 of the game's units (a person is some 160); 500 lines at distance 1: the camera's usual angle.
    gl.Uniform4f(gl.GetUniformLocation(g_corners, "uArea"), (float)w, (float)h, 40, 500);
    gl.DrawArrays(GL_TRIANGLES, 0, 3);
    gl.BindFramebuffer(GL_FRAMEBUFFER, t.frame);
    gl.ActiveTexture(GL_TEXTURE1);
    gl.BindTexture(GL_TEXTURE_2D, shade.texture);
    gl.UseProgram(g_corners_blur);
    gl.Uniform1f(gl.GetUniformLocation(g_corners_blur, "uStrength"), strength);
    gl.ColorMask(1, 1, 1, 0);
    gl.Enable(GL_BLEND);
    gl.BlendEquationSeparate(GL_FUNC_ADD, GL_FUNC_ADD);
    gl.BlendFuncSeparate(GL_ZERO, GL_SRC_COLOR, GL_ZERO, GL_ONE);
    gl.DrawArrays(GL_TRIANGLES, 0, 3);
    clear_cut();
}

void gl_show(int target, int x, int y, int w, int h, int slot, bool scene)
{
    const Spend time(SPENT_CARD);
    settle();
    g_counts.show();
    scene_ends(GL_END_SHOW);
    Image &to = g_shown[slot];
    show(target, x, y, w, h, to, g_enhance.bright, scene);
    if (g_drawn_there[slot])
        gl.DeleteSync(g_drawn_there[slot]);
    g_drawn_there[slot] = gl.FenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    gl.Flush();
}

}  // namespace opengl

unsigned gl_shown(int slot, unsigned) { return g_shown[slot].texture; }

void gl_wait_shown(int slot)
{
    if (g_drawn_there[slot])
        gl.WaitSync(g_drawn_there[slot], 0, GL_TIMEOUT_IGNORED);
}

namespace opengl {

// Is `now` something else than what `was` holds? It holds `now` from here on.
template <class T, size_t N> static bool other(T (&was)[N], const T (&now)[N])
{
    if (!memcmp(was, now, sizeof was))
        return false;
    memcpy(was, now, sizeof was);
    return true;
}
template <class T> static bool other(T &was, T now)
{
    if (was == now)
        return false;
    was = now;
    return true;
}
static void uniform(GLint at, GLint (&was)[4], const GLint (&now)[4])
{
    if (other(was, now) || !g_uniforms_known)
        gl.Uniform4i(at, now[0], now[1], now[2], now[3]);
}
static void use_frame(GLuint frame)
{
    if (other(g_set.frame, frame))
        gl.BindFramebuffer(GL_FRAMEBUFFER, frame);
}
static void use_depth(int test)         // 0: none
{
    if (!other(g_set.depth, test))
        return;
    if (!test) {
        gl.Disable(GL_DEPTH_TEST);
        return;
    }
    gl.Enable(GL_DEPTH_TEST);
    gl.DepthFunc((GLenum)test);
}
static void use_blend(int how)          // 0: none
{
    if (!other(g_set.blend, how))
        return;
    if (!how) {
        gl.Disable(GL_BLEND);
        return;
    }
    gl.Enable(GL_BLEND);
    gl.BlendEquationSeparate((GLenum)how, GL_FUNC_ADD);
    gl.BlendFuncSeparate(GL_ONE, GL_SRC1_COLOR, GL_ONE, GL_ZERO);
}
static void use_masks(int colours, bool depth)
{
    if (other(g_set.mask, colours))
        gl.ColorMask(colours & 1, colours >> 1 & 1, colours >> 2 & 1, colours >> 3 & 1);
    if (other(g_set.zmask, (int)depth))
        gl.DepthMask(depth);
}

static const GlVertices *g_corners_here;
void gl_vertices(const GlVertices &all)
{
    // A new buffer under the same name: the card keeps the old one until it has drawn it.
    gl.BindBuffer(GL_ARRAY_BUFFER, g_buffer);
    gl.BufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(all.size() * sizeof(GlVertex)), all.data(), GL_STREAM_DRAW);
    g_corners_here = &all;
}

void gl_draw(const GlState &given, size_t first, size_t many)
{
    GlState s = given;
    GlLess less;
    const GlBounds bounds = gl_bounds(g_corners_here->data() + first, many);
    const bool any = gl_less(s, bounds, s.texture >= 0 && !g_images[(size_t)s.texture].target ? &g_images[(size_t)s.texture].alphas : nullptr, less);
    static GlVertices v;
    unsigned area = 0;
    if (g_gl_looked_at) {
        v.assign(g_corners_here->begin() + (ptrdiff_t)first, g_corners_here->begin() + (ptrdiff_t)(first + many));
        area = gl_area(v, s);
        gl_count_test(g_counts, given, s, any, less, area);
    }
    if (!any)
        return;
    const bool mark = given.cut_out && given.zwrite && s.depth >= 0 && given.atst > 1;
    if (mark)
        cut_image(g_images[(size_t)s.target].w * g_scale, g_images[(size_t)s.target].h * g_scale);
    const Image &target = g_images[(size_t)s.target];
    const bool read = s.reads_picture(), own = s.texture == s.target;
    const Image *const with = s.texture >= 0 ? &g_images[(size_t)s.texture] : nullptr;
    ChipLook chip;                          // what a Vita's would take
    if (g_gl_looked_at)
        chip = chip_look(s, v, bounds, (float)(with && with->target ? with->w : 1 << s.tw), (float)(with && with->target ? with->h : 1 << s.th), true, false, less.over);
    g_counts.draws++;
    g_counts.vertices += (unsigned)many;
    if (g_scene.target >= 0 && g_scene.target == s.texture)
        scene_ends(own ? GL_END_COPY : GL_END_TEXTURE);
    if (chip.out == 2)
        scene_ends(GL_END_COPY);
    g_counts.copies += read || own;
    if (g_gl_looked_at) {
        const int reason = gl_read_reason(s);
        if (reason >= 0 && !chip.lifts)
            g_counts.read_by[reason]++;
        if (g_seen.size() >= 4096)          // the chip's side runs out of room for vertices sooner
            settle();
        g_seen.push_back(Seen{gl_alpha_draw(s, v, target.w, target.h, bounds), s.texture, s.depth});
        gl_kind(g_counts, s, v.size(), area, s.texture >= 0 && g_images[(size_t)s.texture].target, target.w);
        // What a Vita's chip would take, but for the passes for the alpha alone.
        const int out = chip.lean ? s.abe && !chip.given : chip.out, reads = chip.lean ? chip_reads(chip, chip_ahead(v)) : 0;
        const bool test = s.atst > 1 || (s.date && !s.dest24);
        if (s.atst != 0)
            chip_count(g_counts, chip, out, s.fge, chip.lean ? chip_kill(s.atst, false) : test, reads, false, area);
        if (chip.lifts)
            chip_count(g_counts, chip_flat(), 0, false, 0, 0, false, area);
        if (s.atst != 1 && s.afail && !less.faint)
            chip_count(g_counts, chip, out, s.fge, chip.lean ? chip_kill(s.atst, true) : test, reads, false, area);
    }
    if (g_scene.target != s.target)
        scene_ends(GL_END_TARGET);
    else if (s.depth >= 0 && g_scene.depth != s.depth)
        scene_ends(GL_END_DEPTH);
    g_scene.target = s.target;
    if (s.depth >= 0)
        g_scene.depth = s.depth;
    if (read || own)
        copy_of(target);
    // Only what is not so already goes to the driver.
    const GLuint depth = s.depth < 0 ? 0 : g_images[(size_t)s.depth].texture;
    if (!g_set.on) {
        gl.UseProgram(g_program);
        gl.BindVertexArray(g_array);
        gl.Enable(GL_SCISSOR_TEST);
        gl.ActiveTexture(GL_TEXTURE0);
        g_set.on = true;
    }
    use_frame(pair_of(target.texture, depth));
    if (s.texture >= 0) {
        Image &from = g_images[(size_t)s.texture];
        if (other(g_set.texture, own ? g_copy : from.texture))
            gl.BindTexture(GL_TEXTURE_2D, g_set.texture);
        if (s.times && !own) {
            if (other(from.wms, s.wms))
                gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, s.wms == 0 ? GL_REPEAT : GL_CLAMP_TO_EDGE);
            if (other(from.wmt, s.wmt))
                gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, s.wmt == 0 ? GL_REPEAT : GL_CLAMP_TO_EDGE);
        }
    }
    if (other(g_set.view, {target.w * g_scale, target.h * g_scale}))
        gl.Viewport(0, 0, g_set.view[0], g_set.view[1]);
    if (other(g_set.scissor, {s.x0 * g_scale, s.y0 * g_scale, (s.x1 - s.x0 + 1) * g_scale, (s.y1 - s.y0 + 1) * g_scale}))
        gl.Scissor(g_set.scissor[0], g_set.scissor[1], g_set.scissor[2], g_set.scissor[3]);
    use_depth(s.depth < 0 ? 0 : s.ztst == 1 ? GL_ALWAYS : s.ztst == 2 ? GL_GEQUAL : GL_GREATER);
    const int mode = read ? 2 : s.abe ? 1 : 0;
    use_blend(mode != 1 ? 0 : takes_away(s) ? GL_FUNC_REVERSE_SUBTRACT : GL_FUNC_ADD);
    const auto c8 = [&](int at) { return (GLint)(s.fogcol >> at & 255); };
    Uniforms &u = g_uniforms;
    uniform(g_tex, u.tex, {s.texture >= 0, s.tfx, s.tcc, s.fst});
    uniform(g_size, u.size, {1 << s.tw, 1 << s.th, s.wms, s.wmt});
    uniform(g_region, u.region, {s.minu, s.maxu, s.minv, s.maxv});
    uniform(g_filter, u.filter, {s.mag_linear, s.min_linear, s.lcm, s.texture_scaled ? g_scale : 1});
    uniform(g_alpha, u.alpha, {s.alpha24, s.aem, s.fba, s.dest24});
    uniform(g_fog, u.fog, {c8(0), c8(8), c8(16), s.fge});
    uniform(g_blend, u.blend, {s.abe ? s.a : -1, s.b, s.c, s.d});
    uniform(g_mode, u.mode, {mode, s.fix, s.pabe, s.date ? s.datm : -1});
    if (other(u.lod, {s.k, s.l}) || !g_uniforms_known)
        gl.Uniform2f(g_lod, s.k, s.l);
    // Where a picture is laid on whole 16ths of a texel, half a step more changes nothing that is
    // right. Elsewhere hardly anything falls on a whole number, and more than this would show.
    float nudge[2] = {1.0f / 16384, 1.0f / 16384};
    for (int k = 0; k < 2 && s.texture >= 0; k++)
        if (chip_on_steps(g_corners_here->data() + first, many, k, s.fst ? 1.0f : (float)(1 << (k ? s.th : s.tw))))
            nudge[k] = 1.0f / (float)(32 * g_scale);
    if (other(u.nudge, nudge) || !g_uniforms_known)
        gl.Uniform2f(g_nudge, nudge[0], nudge[1]);
    if (other(u.zmax, s.zmax) || !g_uniforms_known)
        gl.Uniform1f(g_zmax, s.zmax);
    if (other(u.times, s.times) || !g_uniforms_known)
        gl.Uniform1i(g_times, s.times);
    if (other(u.view, {(float)target.w, (float)target.h, (float)g_scale, 0.0f}) || !g_uniforms_known)
        gl.Uniform4f(g_view, u.view[0], u.view[1], u.view[2], u.view[3]);
    // What passes the alpha test; then what fails it, with less to write.
    for (int fails = 0; fails < 2; fails++) {
        bool rgb = true, a = s.write_a, z = s.zwrite;
        if (fails) {
            if (s.atst == 1 || s.afail == 0)
                break;
            if (s.afail == 1) z = false;
            if (s.afail == 2) rgb = a = false;
            if (s.afail == 3) a = z = false;
        } else if (s.atst == 0) {
            continue;
        }
        uniform(g_test, u.test, {s.atst, s.aref, fails, 0});
        use_masks((rgb && s.write_rgb[0]) | (rgb && s.write_rgb[1]) << 1 | (rgb && s.write_rgb[2]) << 2 | a << 3, z);
        gl.DrawArrays(GL_TRIANGLES, (GLint)first, (GLsizei)many);
        g_counts.passes++;
        g_counts.pixels += area;
    }
    if (mark) {
        use_frame(pair_of(g_cut.texture, depth));
        use_blend(0);
        use_depth(GL_EQUAL);
        use_masks(15, false);
        uniform(g_test, u.test, {given.atst, given.aref, 0, 0});
        gl.Uniform1i(g_mark, 1);
        gl.DrawArrays(GL_TRIANGLES, (GLint)first, (GLsizei)many);
        gl.Uniform1i(g_mark, 0);
    }
    g_uniforms_known = true;
}

}  // namespace opengl

}  // namespace ror
