// The window and the pad, with SDL3. Milestone 1 only opens the window and
// an OpenGL context and clears it each vsync: the game's drawing goes to
// the GS through DMA, which the stubs drop (docs: port/README.md).
#include "runtime.h"

#include <SDL3/SDL.h>

#include <string.h>

namespace ror {

volatile long g_vsyncs;

static SDL_Window *g_window;
static SDL_GLContext g_gl;
static Uint64 g_next_frame_ns;
typedef void (*GlClearColor)(float, float, float, float);
typedef void (*GlClear)(unsigned int);
static GlClearColor p_glClearColor;
static GlClear p_glClear;

bool video_init(std::string &err)
{
    if (g_opt.headless)
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_EVENTS)) {
        err = std::string("SDL_Init: ") + SDL_GetError();
        return false;
    }
    log("SDL %d.%d.%d, video driver %s", SDL_MAJOR_VERSION, SDL_MINOR_VERSION, SDL_MICRO_VERSION,
        SDL_GetCurrentVideoDriver());
    bool want_gl = !g_opt.no_gl && !g_opt.headless;
    // 640x448: the game's display (640x224 fields, interlaced).
    g_window = SDL_CreateWindow("Rule of Rose (decomp PC port, milestone 1)", 640, 448,
                                want_gl ? SDL_WINDOW_OPENGL : 0);
    if (!g_window && want_gl) {
        log("window with OpenGL failed (%s): trying without", SDL_GetError());
        want_gl = false;
        g_window = SDL_CreateWindow("Rule of Rose (decomp PC port, milestone 1)", 640, 448, 0);
    }
    if (!g_window) {
        err = std::string("SDL_CreateWindow: ") + SDL_GetError();
        return false;
    }
    if (want_gl) {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        g_gl = SDL_GL_CreateContext(g_window);
        if (!g_gl) {
            log("OpenGL 3.3 core context failed (%s): trying the default", SDL_GetError());
            SDL_GL_ResetAttributes();
            g_gl = SDL_GL_CreateContext(g_window);
        }
        if (g_gl) {
            typedef const unsigned char *(*GlGetString)(unsigned int);
            GlGetString getString = (GlGetString)SDL_GL_GetProcAddress("glGetString");
            p_glClearColor = (GlClearColor)SDL_GL_GetProcAddress("glClearColor");
            p_glClear = (GlClear)SDL_GL_GetProcAddress("glClear");
            const char *ver = getString ? (const char *)getString(0x1F02) : "?";  // GL_VERSION
            const char *ren = getString ? (const char *)getString(0x1F01) : "?";  // GL_RENDERER
            log("OpenGL context: %s (%s)", ver ? ver : "?", ren ? ren : "?");
            SDL_GL_SetSwapInterval(0);  // paced below, at the PS2's 60 Hz
        } else {
            log("no OpenGL context (%s): the window stays as it is", SDL_GetError());
        }
    } else {
        log("no OpenGL context (%s)", g_opt.headless ? "--headless" : "--no-gl");
    }
    SDL_ShowWindow(g_window);
    g_next_frame_ns = SDL_GetTicksNS();
    return true;
}

static uint16_t g_buttons;
static uint8_t g_sticks[4] = {0x80, 0x80, 0x80, 0x80};
static SDL_Gamepad *g_pad;

// Keyboard: arrows, Z/X/A/S (cross, circle, square, triangle), Enter
// (start), Backspace (select), Q/W (L1/R1), 1/2 (L2/R2).
static uint16_t key_bit(SDL_Keycode k)
{
    switch (k) {
    case SDLK_BACKSPACE: return 0x0001;  // select
    case SDLK_RETURN: return 0x0008;     // start
    case SDLK_UP: return 0x0010;
    case SDLK_RIGHT: return 0x0020;
    case SDLK_DOWN: return 0x0040;
    case SDLK_LEFT: return 0x0080;
    case SDLK_1: return 0x0100;          // L2
    case SDLK_2: return 0x0200;          // R2
    case SDLK_Q: return 0x0400;          // L1
    case SDLK_W: return 0x0800;          // R1
    case SDLK_S: return 0x1000;          // triangle
    case SDLK_X: return 0x2000;          // circle
    case SDLK_Z: return 0x4000;          // cross
    case SDLK_A: return 0x8000;          // square
    default: return 0;
    }
}

static uint16_t gamepad_bits()
{
    if (!g_pad)
        return 0;
    static const struct { SDL_GamepadButton b; uint16_t bit; } map[] = {
        {SDL_GAMEPAD_BUTTON_BACK, 0x0001}, {SDL_GAMEPAD_BUTTON_LEFT_STICK, 0x0002},
        {SDL_GAMEPAD_BUTTON_RIGHT_STICK, 0x0004}, {SDL_GAMEPAD_BUTTON_START, 0x0008},
        {SDL_GAMEPAD_BUTTON_DPAD_UP, 0x0010}, {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, 0x0020},
        {SDL_GAMEPAD_BUTTON_DPAD_DOWN, 0x0040}, {SDL_GAMEPAD_BUTTON_DPAD_LEFT, 0x0080},
        {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 0x0400}, {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 0x0800},
        {SDL_GAMEPAD_BUTTON_NORTH, 0x1000}, {SDL_GAMEPAD_BUTTON_EAST, 0x2000},
        {SDL_GAMEPAD_BUTTON_SOUTH, 0x4000}, {SDL_GAMEPAD_BUTTON_WEST, 0x8000},
    };
    uint16_t bits = 0;
    for (const auto &m : map)
        if (SDL_GetGamepadButton(g_pad, m.b))
            bits |= m.bit;
    if (SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 16000) bits |= 0x0100;
    if (SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 16000) bits |= 0x0200;
    return bits;
}

static uint8_t axis(SDL_GamepadAxis a)
{
    return (uint8_t)((SDL_GetGamepadAxis(g_pad, a) + 32768) >> 8);
}

void video_frame(const char *who)
{
    g_vsyncs = g_vsyncs + 1;
    if (g_vsyncs == 1)
        log("first vsync (from %s)", who);
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_EVENT_QUIT:
            finish(EXIT_FRAMES, "window closed");
        case SDL_EVENT_KEY_DOWN:
            g_buttons |= key_bit(e.key.key);
            break;
        case SDL_EVENT_KEY_UP:
            g_buttons &= ~key_bit(e.key.key);
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            if (!g_pad)
                g_pad = SDL_OpenGamepad(e.gdevice.which);
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            if (g_pad && SDL_GetGamepadID(g_pad) == e.gdevice.which) {
                SDL_CloseGamepad(g_pad);
                g_pad = nullptr;
            }
            break;
        default:
            break;
        }
    }
    if (g_pad) {
        g_sticks[0] = axis(SDL_GAMEPAD_AXIS_RIGHTX);
        g_sticks[1] = axis(SDL_GAMEPAD_AXIS_RIGHTY);
        g_sticks[2] = axis(SDL_GAMEPAD_AXIS_LEFTX);
        g_sticks[3] = axis(SDL_GAMEPAD_AXIS_LEFTY);
    }
    if (g_gl && p_glClear) {
        // Dark rose, so a working window is told from a black one.
        p_glClearColor(0.20f, 0.05f, 0.08f, 1.0f);
        p_glClear(0x4000);  // GL_COLOR_BUFFER_BIT
        SDL_GL_SwapWindow(g_window);
    }
    // NTSC: 59.94 vsyncs a second.
    const Uint64 frame_ns = 16683350;
    g_next_frame_ns += frame_ns;
    Uint64 now = SDL_GetTicksNS();
    if (g_next_frame_ns > now)
        SDL_DelayNS(g_next_frame_ns - now);
    else if (now - g_next_frame_ns > 4 * frame_ns)
        g_next_frame_ns = now;   // far behind (a breakpoint, a slow stub): do not run fast
    if (g_opt.frames >= 0 && g_vsyncs >= g_opt.frames)
        finish(EXIT_FRAMES, "--frames reached");
}

uint16_t pad_buttons() { return g_buttons | gamepad_bits(); }

void pad_sticks(uint8_t out[4]) { memcpy(out, g_sticks, 4); }

void video_shutdown()
{
    if (g_gl)
        SDL_GL_DestroyContext(g_gl);
    if (g_window)
        SDL_DestroyWindow(g_window);
    SDL_Quit();
}

}  // namespace ror
