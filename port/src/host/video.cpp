// The window, the pad and the screenshots, with SDL3. Each vsync shows what
// the PS2's display circuit would read from the GS's memory (gs.cpp).
#include "gs.h"
#include "enhance.h"
#include "gsgl.h"
#include "runtime.h"
#include "stick.h"
#include "spent.h"

#include <SDL3/SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>

namespace ror {

volatile long g_vsyncs;

static SDL_Window *g_window;
static SDL_Renderer *g_renderer;
static SDL_Texture *g_texture;
enum { kPictures = 4 };
static GsPicture g_pictures[kPictures];  // a ring: the one on the screen, then those being drawn
static int g_showing, g_waiting;
static Uint64 g_next_frame_ns;

#ifdef __vita__
// SDL's window is always the whole screen there, but says it is as large as asked for.
enum { WINDOW_W = 960, WINDOW_H = 544 };
// By the system's graphics library, with SDL's own shaders; else (--no-gl too) SDL's software
// renderer draws here, for SDL has no window of its own for it on a Vita, and
// start.cpp shows it. SDL's OpenGL for a Vita is not built in. When the graphics chip draws
// the game (gsgxm.cpp) it is that one too, for what goes over the picture: the chip can
// be started once in a program, and SDL would start it.
static const char kFirstRenderer[] = "VITA gxm";
static SDL_Surface *g_plain;
#else
enum { WINDOW_W = 640, WINDOW_H = 480 };
// OpenGL first: it can show what gsgl.cpp draws without a copy.
static const char kFirstRenderer[] = "opengl";
#endif

bool video_init(std::string &err)
{
    if (g_opt.headless)
#ifdef _WIN32
        if (!gs_wants_card())          // else the real one, all hidden: it has OpenGL
#endif
            SDL_SetHint(SDL_HINT_VIDEO_DRIVER, gs_wants_card() ? "offscreen" : "dummy");
    if (g_opt.touch_buttons)
        SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");      // else a finger is the mouse's left button too
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_EVENTS)) {
        err = std::string("SDL_Init: ") + SDL_GetError();
        return false;
    }
    log("SDL %d.%d.%d, video driver %s", SDL_MAJOR_VERSION, SDL_MINOR_VERSION, SDL_MICRO_VERSION,
        SDL_GetCurrentVideoDriver());
    g_window = SDL_CreateWindow("Rule of Rose", g_enhance.wide != 0.0f && WINDOW_W == 640 ? 854 : WINDOW_W, WINDOW_H,
                                SDL_WINDOW_RESIZABLE | (g_opt.headless ? SDL_WINDOW_HIDDEN : 0));
    if (!g_window) {
        err = std::string("SDL_CreateWindow: ") + SDL_GetError();
        return false;
    }
    if (!g_opt.headless || getenv("ROR_GS_PICTURES")) {        // the variable: tests, all hidden
#ifdef __vita__
        const bool plain = g_opt.no_gl || gs_wants_card();
        g_renderer = plain ? nullptr : SDL_CreateRenderer(g_window, kFirstRenderer);
#else
        const bool plain = g_opt.no_gl;
        g_renderer = SDL_CreateRenderer(g_window, g_opt.no_gl ? "software" : kFirstRenderer);
#endif
        if (!g_renderer && !plain)
            log("no %s renderer: %s", kFirstRenderer, SDL_GetError());
#ifdef __vita__
        if (!g_renderer && (g_plain = SDL_CreateSurface(WINDOW_W, WINDOW_H, SDL_PIXELFORMAT_ABGR8888)))
            g_renderer = SDL_CreateSoftwareRenderer(g_plain);
#else
        if (!g_renderer && !g_opt.no_gl)
            g_renderer = SDL_CreateRenderer(g_window, nullptr);
        if (!g_renderer)
            g_renderer = SDL_CreateRenderer(g_window, "software");
#endif
        if (g_renderer)
            log("window drawn by SDL's %s renderer", SDL_GetRendererName(g_renderer));
        else
            log("no renderer (%s): the window stays black", SDL_GetError());
    }
    if (!g_opt.shots.empty() && !SDL_CreateDirectory(g_opt.shots.c_str())) {
        err = "--screenshots " + g_opt.shots + ": " + SDL_GetError();
        return false;
    }
    if (!g_opt.headless) {
        SDL_SetWindowFullscreen(g_window, g_opt.fullscreen);
        SDL_ShowWindow(g_window);
    }
    g_next_frame_ns = SDL_GetTicksNS();
    return true;
}

static uint16_t g_buttons;
static uint8_t g_sticks[4] = {0x80, 0x80, 0x80, 0x80};
static SDL_Gamepad *g_pad;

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

}
extern "C" void ror_rumble(int small, int big)
{
    static Uint16 motor[2];     // SDL's: the big one, then the small
    if (big >= 0)
        motor[0] = (Uint16)(big * 0x101);
    if (small >= 0)
        motor[1] = small ? 0xFFFF : 0;
    if (ror::g_pad)
        SDL_RumbleGamepad(ror::g_pad, motor[0], motor[1], 2000);     // the game stops it long before
}
namespace ror {

// The picture brighter: the dark parts most, white stays white.
static const uint32_t *brightened(const std::vector<uint32_t> &from)
{
    static std::vector<uint32_t> pixels;
    static uint8_t curve[256];
    static float made;
    if (g_enhance.bright == 1.0f)
        return from.data();
    pixels = from;
    if (made != g_enhance.bright) {
        made = g_enhance.bright;
        for (int i = 0; i < 256; i++)
            curve[i] = (uint8_t)(255 * SDL_powf(i / 255.0f, 1 / made) + 0.5f);
    }
    for (uint32_t &p : pixels)
        p = (p & 0xFF000000u) | (uint32_t)curve[p >> 16 & 255] << 16 | (uint32_t)curve[p >> 8 & 255] << 8 | curve[p & 255];
    return pixels.data();
}

static uint8_t axis(SDL_GamepadAxis a)
{
    return (uint8_t)((SDL_GetGamepadAxis(g_pad, a) + 32768) >> 8);
}

// What the screen shows now: the GS's privileged registers (sceGsPutDispEnv).
// False when no circuit is on.
static bool shown(GsPicture &p)
{
    auto reg = [](uint32_t offset) { return *(const volatile uint64_t *)hardware_at(PS2_GS_REGISTERS + offset); };
    const uint64_t pmode = reg(0x00);
    p.dispfb = reg(pmode & 2 ? 0x90 : 0x70);
    p.display = reg(pmode & 2 ? 0xA0 : 0x80);
    p.smode2 = reg(0x20);
    p.width = p.height = 0;
    p.ready = true;
    p.wide = ror_wide() != 0;
    p.sheet = p.wide && input_on_map();
    return pmode & 3;
}

// The renderer's name for an image of gsgl.cpp's.
static SDL_Texture *card_texture(const GsPicture &p)
{
    static struct { unsigned card; SDL_Texture *texture; } made[kPictures + 2];
    auto &m = made[p.slot];
    if (m.card != p.card || !m.texture || m.texture->w != p.width || m.texture->h != p.height) {
        if (m.texture)
            SDL_DestroyTexture(m.texture);
        const SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_FORMAT_NUMBER, SDL_PIXELFORMAT_ABGR8888);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_ACCESS_NUMBER, SDL_TEXTUREACCESS_STATIC);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_WIDTH_NUMBER, p.width);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_HEIGHT_NUMBER, p.height);
        SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_OPENGL_TEXTURE_NUMBER, p.card);
        m.texture = SDL_CreateTextureWithProperties(g_renderer, props);
        SDL_DestroyProperties(props);
        m.card = p.card;
        if (m.texture)
            SDL_SetTextureBlendMode(m.texture, SDL_BLENDMODE_NONE);
        else
            log("the window cannot use the card's picture: %s", SDL_GetError());
    }
    return m.texture;
}

#ifdef __vita__
// The chip's picture on the display, with what g_plain has over it: clear where nothing is, and
// its colours are already times its alpha.
static int g_on_display = -1;                           // the slot there
static bool show_card(int slot, bool options, bool bare)
{
    static bool stopped;
    static std::vector<uint32_t> behind, mixed;         // under the options, while the game stands still
    const auto over = [](uint32_t top, uint32_t under) {
        const uint32_t left = 255 - (top >> 24);
        uint32_t c = 0xFF000000;
        for (int at = 0; at < 24; at += 8)
            c |= std::min(255u, (top >> at & 255) + (under >> at & 255) * left / 255) << at;
        return c;
    };
    const uint32_t *const drawn = (const uint32_t *)g_plain->pixels;
    const size_t all = WINDOW_W * WINDOW_H;
    gl_wait_shown(slot);
    uint32_t *const picture = gl_slot_pixels(slot);
    if (!picture)
        return false;
    if (options) {
        if (!stopped)
            behind.assign(picture, picture + all);
        stopped = true;
        mixed.resize(all);
        for (size_t k = 0; k < all; k++)
            mixed[k] = drawn[k] >> 24 ? over(drawn[k], behind[k]) : behind[k];
        return screen_show(mixed.data());
    }
    stopped = false;
    // Shown again: it has them already. The memory is slow to read: only where something is.
    if (slot != g_on_display && !bare)
        for (size_t k = 0; k < all; k += 2) {
            if (!*(const uint64_t *)(const void *)(drawn + k))
                continue;
            for (size_t n = k; n < k + 2; n++)
                if (drawn[n])
                    picture[n] = drawn[n] >> 24 == 255 ? drawn[n] : over(drawn[n], picture[n]);
        }
    g_on_display = slot;
    return gl_present(slot);
}
#endif

static int g_shown_steps;           // of start.cpp's trail
static void present(const GsPicture &p, bool options = false)
{
    if (!g_renderer)
        return;
    const Spend time(options ? SPENT_PAUSED : SPENT_SHOW);
    const int w = p.width, h = p.height;
#ifdef __vita__
    const bool chip = p.card && g_plain;        // the picture is not drawn here
    if (chip && !options && !p.sheet && !input_photo() && g_shown_steps == 2 && !anything_over(input_sign(), input_hurry_sign())) {
        show_card(p.slot, false, true);         // nor anything over it: the window's 2 MB are neither cleared nor looked through
        return;
    }
#else
    const bool chip = false;
#endif
    SDL_SetRenderDrawColor(g_renderer, 0, 0, 0, chip ? 0 : 255);
    SDL_RenderClear(g_renderer);
    if (w > 0 && h > 0) {
        SDL_Texture *texture = p.card && !chip ? card_texture(p) : nullptr;
        if (texture) {
            SDL_FlushRenderer(g_renderer);          // makes its context the current one
            gl_wait_shown(p.slot);
        }
        if (!p.card && (!g_texture || g_texture->w != w || g_texture->h != h)) {
            if (g_texture)
                SDL_DestroyTexture(g_texture);
            g_texture = SDL_CreateTexture(g_renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, w, h);
            if (g_texture)
                SDL_SetTextureBlendMode(g_texture, SDL_BLENDMODE_NONE);
        }
        if (!p.card && g_texture) {
            SDL_UpdateTexture(g_texture, nullptr, brightened(p.pixels), w * 4);
            texture = g_texture;
        }
        if (texture || chip) {
            int ow = 0, oh = 0;
            SDL_GetCurrentRenderOutputSize(g_renderer, &ow, &oh);
            const float across = p.wide ? 16.0f / 3.0f : 4.0f;              // else a 4:3 television
            const float s = SDL_min((float)ow / across, (float)oh / 3.0f);
            const SDL_FRect r = {((float)ow - across * s) / 2.0f, ((float)oh - 3.0f * s) / 2.0f, across * s, 3.0f * s};
            if (texture)
                SDL_RenderTexture(g_renderer, texture, nullptr, &r);
            SDL_SetRenderDrawColor(g_renderer, 0, 0, 0, 255);
            const SDL_FRect sides[2] = {{r.x, r.y, (r.w - 4.0f * s) / 2, r.h}, {r.x + (r.w + 4.0f * s) / 2, r.y, (r.w - 4.0f * s) / 2, r.h}};
            if (p.sheet)
                SDL_RenderFillRects(g_renderer, sides, 2);
        }
    }
    if (options) {
        int ow = 0, oh = 0;
        SDL_GetCurrentRenderOutputSize(g_renderer, &ow, &oh);
        options_draw(g_renderer, ow, oh);
    } else {
        int ow = 0, oh = 0;
        SDL_GetCurrentRenderOutputSize(g_renderer, &ow, &oh);
        if (input_photo())
            photo_draw(g_renderer, ow, oh);
        else {
            prints_draw(g_renderer, ow, oh);
            marks_draw(g_renderer, ow, oh);
            sign_draw(g_renderer, ow, oh, input_sign());
            hurry_draw(g_renderer, ow, oh, input_hurry_sign());
            captions_draw(g_renderer, ow, oh);
        }
        notice_draw(g_renderer, ow, oh);
    }
    // For tests: VSYNC:FILE.bmp, the window with all that is drawn over it; -1: whenever the options are open.
    static const char *const keep = getenv("ROR_WINDOW_PICTURE");
    if (keep && (g_vsyncs == atol(keep) || (options && atol(keep) == -1)) && strchr(keep, ':'))
        if (SDL_Surface *s = SDL_RenderReadPixels(g_renderer, nullptr)) {
            SDL_SaveBMP(s, strchr(keep, ':') + 1);
            SDL_DestroySurface(s);
        }
    bool done = SDL_RenderPresent(g_renderer);
#ifdef __vita__
    if (chip) {
        done = show_card(p.slot, options, false);
    } else if (g_plain) {
        done = screen_show(g_plain->pixels);
        g_on_display = -1;
    }
#endif
    int &steps = g_shown_steps;
    if (g_opt.folder && steps < 2 && w > 0 && h > 0) {
        if (!done)
            log("the picture could not be shown: %s", SDL_GetError());
        if (steps == 0) {
            start_step(STEP_FIRST_PICTURE, "%d x %d, at vsync %ld", w, h, (long)g_vsyncs);
            steps = 1;
        }
        if (p.card || std::any_of(p.pixels.begin(), p.pixels.end(), [&p](uint32_t c) { return c != p.pixels[0]; })) {
            start_step(STEP_FIRST_DRAWN, "at vsync %ld", (long)g_vsyncs);
            steps = 2;
        }
    }
}

// A PNG without compression (stored blocks): no library needed.
static bool write_png(const GsPicture &p, const std::string &path)
{
    const int w = p.width, h = p.height;
    if (w <= 0 || h <= 0)
        return false;
    std::string raw;
    raw.reserve((size_t)h * (1 + 3 * w));
    for (int y = 0; y < h; y++) {
        raw += '\0';
        for (int x = 0; x < w; x++) {
            const uint32_t c = p.pixels[(size_t)y * w + x];
            raw += (char)c;
            raw += (char)(c >> 8);
            raw += (char)(c >> 16);
        }
    }
    auto be = [](std::string &s, uint32_t v) {
        for (int k = 24; k >= 0; k -= 8)
            s += (char)(v >> k);
    };
    std::string z = "\x78\x01";
    uint32_t a = 1, b = 0;
    for (unsigned char c : raw) {
        a = (a + c) % 65521;
        b = (b + a) % 65521;
    }
    for (size_t at = 0; at < raw.size(); at += 65535) {
        const size_t n = SDL_min(raw.size() - at, (size_t)65535);
        z += (char)(at + n == raw.size());
        z += (char)n;
        z += (char)(n >> 8);
        z += (char)~n;
        z += (char)(~n >> 8);
        z.append(raw, at, n);
    }
    be(z, b << 16 | a);
    std::string head;
    be(head, (uint32_t)w);
    be(head, (uint32_t)h);
    head.append("\x08\x02\0\0\0", 5);
    std::string out("\x89PNG\r\n\x1a\n", 8);
    auto chunk = [&](const char *name, const std::string &data) {
        be(out, (uint32_t)data.size());
        const std::string body = name + data;
        out += body;
        be(out, SDL_crc32(0, body.data(), body.size()));
    };
    chunk("IHDR", head);
    chunk("IDAT", z);
    chunk("IEND", "");
    SDL_IOStream *f = SDL_IOFromFile(path.c_str(), "wb");
    if (!f)
        return false;
    const bool whole = SDL_WriteIO(f, out.data(), out.size()) == out.size();
    return SDL_CloseIO(f) && whole;
}

static void screenshot(const GsPicture &p)
{
    char path[32];
    snprintf(path, sizeof path, "/%06ld.png", (long)g_vsyncs);
    write_png(p, g_opt.shots + path);
}

// The photo mode's: the picture as the game draws it, nothing over it.
static bool g_photo;
void video_photo() { g_photo = true; }

static void photo(const GsPicture &p)
{
    std::string dir = g_opt.photos;
    if (dir.empty()) {
        const char *pictures = SDL_GetUserFolder(SDL_FOLDER_PICTURES);
        dir = pictures ? std::string(pictures) + "Rule of Rose" : "photos";
    }
    SDL_CreateDirectory(dir.c_str());
    SDL_Time now = 0;
    SDL_DateTime t = {};
    SDL_GetCurrentTime(&now);
    SDL_TimeToDateTime(now, &t, true);
    char name[64];
    snprintf(name, sizeof name, "/%04d-%02d-%02d %02d.%02d.%02d.%02d.png", t.year, t.month, t.day, t.hour, t.minute, t.second, t.nanosecond / 10000000);
    const bool kept = write_png(p, dir + name);
    ror_notice(kept ? "Photo kept" : "The photo could not be kept");
    if (kept)
        feat_photo();
    log("photo: %s%s%s", dir.c_str(), name, kept ? "" : ": not written");
}

volatile bool g_paused;

static bool item_now(unsigned bit)
{
    for (const auto &p : g_opt.presses)
        if (p.bit == bit && p.from == g_vsyncs)
            return true;
    return false;
}

// Whether vsync n ends with a screenshot. With --draw-last, an N:more that
// already has an answer does not.
static bool shot_at(long n)
{
    if (g_opt.shots.empty())
        return false;
    static const char *const from = getenv("ROR_SHOTS_FROM");   // for tests, with --every 1
    if (from && n < atol(from))
        return false;
    if (n % g_opt.shot_every == 0)
        return true;
    for (const auto &p : g_opt.presses)
        if (p.bit & (PRESS_MORE | PRESS_KEEP) && p.from == n)
            return !g_opt.draw_last || &p == &g_opt.presses.back();
    return false;
}

// --draw-last: whether a screenshot is near enough to draw for it.
static bool draws_now()
{
    for (long n = g_vsyncs + 1; n <= g_vsyncs + g_opt.draw_last; n++)
        if (shot_at(n))
            return true;
    return false;
}

// At an N:more of the --press file: someone looks at the picture and writes
// what to press next.
static void wait_for_more()
{
    if (item_now(PRESS_KEEP))
        keep_here();
    // Not at one already answered, in a list played again.
    for (const auto &p : g_opt.presses)
        if (p.bit & (PRESS_MORE | PRESS_KEEP) && p.from >= g_vsyncs)
            g_paused = p.from == g_vsyncs;
    while (g_paused) {
        const Spend time(SPENT_PAUSED);
        SDL_Delay(100);
        if (read_press_file())
            g_paused = item_now(PRESS_BACK) && !keep_back();
    }
    if (item_now(PRESS_BACK))
        keep_back();
}

// The options screen's keys, whatever the game's are.
static int options_key(const SDL_Event &e)
{
    switch (input_finger(e)) {
    case 0x0010: return OPT_UP;
    case 0x0040: return OPT_DOWN;
    case 0x0080: return OPT_LEFT;
    case 0x0020: return OPT_RIGHT;
    case 0x4000: return OPT_CONFIRM;
    case 0x2000: case FINGER_MENU: return OPT_CANCEL;
    }
    if (e.type == SDL_EVENT_KEY_DOWN) {
        switch (e.key.scancode) {
        case SDL_SCANCODE_UP: case SDL_SCANCODE_W: return OPT_UP;
        case SDL_SCANCODE_DOWN: case SDL_SCANCODE_S: return OPT_DOWN;
        case SDL_SCANCODE_LEFT: case SDL_SCANCODE_A: return OPT_LEFT;
        case SDL_SCANCODE_RIGHT: case SDL_SCANCODE_D: return OPT_RIGHT;
        case SDL_SCANCODE_RETURN: case SDL_SCANCODE_E: case SDL_SCANCODE_SPACE: return e.key.repeat ? OPT_NONE : OPT_CONFIRM;
        case SDL_SCANCODE_ESCAPE: case SDL_SCANCODE_F1: return e.key.repeat ? OPT_NONE : OPT_CANCEL;
        default: return OPT_NONE;
        }
    }
    if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        switch (e.gbutton.button) {
        case SDL_GAMEPAD_BUTTON_DPAD_UP: return OPT_UP;
        case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return OPT_DOWN;
        case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return OPT_LEFT;
        case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return OPT_RIGHT;
        case SDL_GAMEPAD_BUTTON_SOUTH: return OPT_CONFIRM;
        case SDL_GAMEPAD_BUTTON_EAST: case SDL_GAMEPAD_BUTTON_START: return OPT_CANCEL;
        default: return OPT_NONE;
        }
    }
    return OPT_NONE;
}

// F11, or Alt and Enter.
static bool turns_full(const SDL_Event &e)
{
    if (e.type != SDL_EVENT_KEY_DOWN || e.key.repeat
        || (e.key.scancode != SDL_SCANCODE_F11 && !(e.key.scancode == SDL_SCANCODE_RETURN && e.key.mod & SDL_KMOD_ALT)))
        return false;
    g_opt.fullscreen = !g_opt.fullscreen;
    SDL_SetWindowFullscreen(g_window, g_opt.fullscreen);
    return true;
}

static bool opens_options(const SDL_Event &e)
{
    if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat)
        return e.key.scancode == SDL_SCANCODE_F1 || (e.key.scancode == SDL_SCANCODE_ESCAPE && input_playing());
    if (e.type != SDL_EVENT_GAMEPAD_BUTTON_DOWN || !g_pad)
        return false;
    return (e.gbutton.button == SDL_GAMEPAD_BUTTON_LEFT_STICK || e.gbutton.button == SDL_GAMEPAD_BUTTON_RIGHT_STICK)
        && SDL_GetGamepadButton(g_pad, SDL_GAMEPAD_BUTTON_LEFT_STICK)
        && SDL_GetGamepadButton(g_pad, SDL_GAMEPAD_BUTTON_RIGHT_STICK);
}

// The game stands still meanwhile, inside this vsync.
static void run_options()
{
    const Spend time(SPENT_PAUSED);
    SDL_Event e;
    e.type = SDL_EVENT_WINDOW_FOCUS_LOST;       // lets go of every key: the game will not see it happen
    input_event(e);
    options_show();
    g_paused = true;
    const GsPicture &p = g_pictures[g_showing];
    while (options_open()) {
        while (options_open() && SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                finish(EXIT_FRAMES, "window closed");
            if (turns_full(e))
                continue;
            if (const int key = options_key(e))
                options_press(key);
        }
        present(p, true);
        SDL_Delay(16);
    }
    g_paused = false;
}

// Nothing runs, is drawn or heard until the window is back.
static void rest()
{
    const Spend time(SPENT_PAUSED);
    SDL_Event e;
    e.type = SDL_EVENT_WINDOW_FOCUS_LOST;
    input_event(e);
    g_paused = true;
    while (SDL_WaitEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT)
            finish(EXIT_FRAMES, "window closed");
        if (e.type == SDL_EVENT_WINDOW_RESTORED || e.type == SDL_EVENT_WINDOW_MAXIMIZED || e.type == SDL_EVENT_DID_ENTER_FOREGROUND)
            break;
    }
    g_paused = false;
}

bool g_hurry;
enum { HURRY_SHOWS = 24 };      // of so many vsyncs one is shown

void video_frame(const char *who)
{
    g_vsyncs = g_vsyncs + 1;
    static FILE *trace;
    if (trace) {
        gs_trace(nullptr);
        fclose(trace);
        trace = nullptr;
    }
    const size_t colon = g_opt.gs_trace.find(':');
    if (colon != std::string::npos && g_vsyncs + 2 == atol(g_opt.gs_trace.c_str())) {
        // Two vsyncs: the game draws a picture in that time.
        trace = fopen(g_opt.gs_trace.c_str() + colon + 1, "w");
        gs_trace(trace);
    }
    if (g_opt.folder && g_vsyncs % 30 == 0)
        room_look();
    if (g_vsyncs == 1)
        log("first vsync (from %s)", who), start_step(STEP_FIRST_VSYNC);
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_EVENT_QUIT:
            finish(EXIT_FRAMES, "window closed");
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
        case SDL_EVENT_WINDOW_MINIMIZED:
        case SDL_EVENT_DID_ENTER_BACKGROUND:
            if (g_enhance.rest != 0.0f)
                rest();
            break;
        case SDL_EVENT_FINGER_DOWN:
        case SDL_EVENT_FINGER_MOTION:
        case SDL_EVENT_FINGER_UP:
        case SDL_EVENT_FINGER_CANCELED:
            if (const uint32_t bits = input_finger(e)) {
                if (bits != FINGER_MENU)
                    input_tap(bits);
                else if (g_renderer)
                    run_options();
            } else if (g_renderer && e.type == SDL_EVENT_FINGER_DOWN && touch_menu()) {
                run_options();
            }
            break;
        default:
            if (turns_full(e))
                break;
            if (g_renderer && opens_options(e))
                run_options();
            else
                input_event(e);
            break;
        }
    }
    memset(g_sticks, 0x80, sizeof g_sticks);
    if (g_pad) {
        g_sticks[0] = axis(SDL_GAMEPAD_AXIS_RIGHTX);
        g_sticks[1] = axis(SDL_GAMEPAD_AXIS_RIGHTY);
        g_sticks[2] = axis(SDL_GAMEPAD_AXIS_LEFTX);
        g_sticks[3] = axis(SDL_GAMEPAD_AXIS_LEFTY);
        static Stick left;
        left.steady(g_sticks + 2);
    }
    for (const auto &p : g_opt.presses)
        for (int i = 0; i < 4; i++)
            if (p.bit & PRESS_LOOK << i && g_vsyncs >= p.from && g_vsyncs < p.to)
                g_sticks[i / 2] = i & 1 ? 0xFF : 0;
    if (gs_wants_card())
        gl_prepare();
    if (g_window) {     // the mouse belongs to the camera while she can be moved
        const bool mine = (g_enhance.camera != 0.0f && input_playing()) || input_photo();
        if (mine != SDL_GetWindowRelativeMouseMode(g_window))
            SDL_SetWindowRelativeMouseMode(g_window, mine);
    }
    g_buttons = input_read(g_sticks);
    if (item_now(PRESS_PHOTO))
        input_still();
    if (item_now(PRESS_FILM))
        film_ask();
    if (item_now(PRESS_RECORD))
        g_record = record_next(g_record, 1);
    if (item_now(PRESS_SAVE) || item_now(PRESS_LOAD))
        input_save(item_now(PRESS_SAVE) ? ROR_ASK_SAVE : ROR_ASK_LOAD);
    // The game swaps its buffers every other vsync: the second has the
    // picture between this one and the next.
    static unsigned swaps;
    const bool between = g_enhance.smooth != 0.0f && swaps == gfx_swaps();
    swaps = gfx_swaps();
    if (shot_at(g_vsyncs)) {
        GsPicture now;
        if (shown(now)) {
            gfx_picture_later(now, between);
            gfx_picture_wait(now);
        }
        screenshot(now);
    }
    if (g_photo) {
        g_photo = false;
        GsPicture now;
        if (shown(now)) {
            gfx_picture_later(now, false);
            gfx_picture_wait(now);
        }
        photo(now);
    }
    g_hurry = input_hurry(pad_buttons()) || tour_hurries();
    if (g_renderer && (!g_hurry || g_vsyncs % HURRY_SHOWS == 0)) {
        // The threads draw while the game goes on. The window shows the last
        // picture that is ready: usually the vsync before's. The game waits
        // only when kPictures - 1 are on their way.
        while (g_waiting) {
            const int oldest = (g_showing + 1) % kPictures;
            if (g_waiting < kPictures - 1 && !gfx_picture_ready(g_pictures[oldest]))
                break;
            const Spend time(SPENT_WAIT);
            gfx_picture_wait(g_pictures[oldest]);
            g_showing = oldest;
            g_waiting--;
        }
        present(g_pictures[g_showing]);
        const int next = (g_showing + 1 + g_waiting) % kPictures;
        g_pictures[next].slot = next;
        if (shown(g_pictures[next]))
            gfx_picture_later(g_pictures[next], between);
        g_waiting++;
    }
    // NTSC: 59.94 vsyncs a second.
    const Uint64 frame_ns = 16683350;
    g_next_frame_ns += frame_ns;
    Uint64 now = SDL_GetTicksNS();
    if (g_opt.fast || g_hurry)
        g_next_frame_ns = now;
    else if (g_next_frame_ns > now) {
        const Spend time(SPENT_SCREEN);
        SDL_DelayNS(g_next_frame_ns - now);
    } else if (now - g_next_frame_ns > 4 * frame_ns)
        g_next_frame_ns = now;   // far behind (a breakpoint, a slow stub): do not run fast
    if (g_opt.frames >= 0 && g_vsyncs >= g_opt.frames)
        finish(EXIT_FRAMES, "--frames reached");
    wait_for_more();
    if (g_opt.draw_last)
        gfx_skip_drawing(!draws_now());
    else    // a picture takes the game some vsyncs, and uses the one before
        gfx_skip_drawing(g_hurry && (g_vsyncs + 5) % HURRY_SHOWS >= 5);
}

uint16_t pad_buttons()
{
    uint16_t bits = g_buttons | gamepad_bits() | touch_buttons() | (uint16_t)tour_buttons();
    for (const auto &p : g_opt.presses)
        if (g_vsyncs >= p.from && g_vsyncs < p.to && (!p.every || (g_vsyncs - p.from) % p.every < 6))
            bits |= (uint16_t)p.bit;
    return bits;
}

void pad_sticks(uint8_t out[4]) { memcpy(out, g_sticks, 4); }

void video_shutdown()
{
    if (g_texture)
        SDL_DestroyTexture(g_texture);
    if (g_renderer)
        SDL_DestroyRenderer(g_renderer);
    if (g_window)
        SDL_DestroyWindow(g_window);
    SDL_Quit();
}

}  // namespace ror
