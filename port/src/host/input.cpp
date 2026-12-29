// The keyboard and the mouse: which key does what. Two sets of keys, `modern`
// (the left hand on WASD) and `classic` (an emulator's usual ones), and
// key.ACTION=KEY,KEY lines in the --settings file. The gamepad is in
// video.cpp.
#include "enhance.h"
#include "runtime.h"

#include <SDL3/SDL.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

#include <algorithm>

namespace ror {

namespace {

// A key: an SDL scancode (its place on the keyboard), or a part of the mouse.
enum { MOUSE_LEFT = SDL_SCANCODE_COUNT, MOUSE_MIDDLE, MOUSE_RIGHT, WHEEL_UP, WHEEL_DOWN, KEY_COUNT };
const char *const kMouse[] = {"MouseLeft", "MouseMiddle", "MouseRight", "WheelUp", "WheelDown"};

enum { EVERYWHERE, PAGES, PLAY, PHOTO, PLACES };
struct Action {
    const char *name;
    uint32_t bit;           // the pad's button, or WALK
    const char *modern, *classic;
    const char *text;
    int where;              // EVERYWHERE, or before those: on PAGES (the map, the storage), at PLAY or in the PHOTO mode
};
const uint32_t WALK = 1u << 16, DODGE = 1u << 17, HURRY = 1u << 18, WEAPON = 1u << 19, SAVE = 1u << 20, LOAD = 1u << 21, STILL = 1u << 22;
const uint32_t UP = 0x10, RIGHT = 0x20, DOWN = 0x40, LEFT = 0x80;
const Action kActions[] = {
    {"up", UP, "W,Up", "Up", "move"},
    {"down", DOWN, "S,Down", "Down", ""},
    {"left", LEFT, "A,Left", "Left", ""},
    {"right", RIGHT, "D,Right", "Right", ""},
    {"walk", WALK, "LeftCtrl", "", "held: walk, not run"},
    {"confirm", 0x4000, "E,F,Return,MouseLeft", "Z", "cross: confirm, examine, strike"},
    {"cancel", 0x2000, "Escape,Backspace", "X", "circle: cancel (and call Brown)"},
    {"find", 0x1000, "Q", "S", "triangle: Brown, find"},
    {"stay", 0x8000, "G", "A", "square: Brown, stay"},
    {"ready", 0x0800, "MouseRight,LeftShift", "W", "R1, held: ready the weapon"},
    {"reload", 0x0400, "R", "Q", "L1: load the revolver"},
    {"camera", 0x0200, "C,WheelDown,WheelUp", "2,1", "R2: the other camera"},
    {"inventory", 0x0008, "Tab", "Return", "start: the items"},
    {"map", 0x0001, "M", "Backspace", "select: the map"},
    {"skip", HURRY, "V", "V", "R3, held: run a scene fast (--improve skip)"},
    {"photo", STILL, "P", "P", "the photo mode (--improve photo)"},
    // While she can be moved these come before the ones above.
    {"call", 0x2000, "F", "", "circle, at play: call Brown", PLAY},
    {"dodge", DODGE, "Space", "C", "a quick step (--improve dodge), or as call", PLAY},
    {"weapon", WEAPON, "X", "E", "L3: the next weapon (--improve weapons)", PLAY},
    {"save", SAVE, "F5", "F5", "a quick save (--improve quicksave)", PLAY},
    {"load", LOAD, "F9", "F9", "back to it", PLAY},
    {"nothing", 0, "Escape,Backspace", "", "at play", PLAY},
    // And these on the map and in the storage; the wheel zooms or goes up and
    // down the list there.
    {"zoom", 0x8000, "Z", "", "square, on the map: zoom", PAGES},
    {"reset", 0x1000, "R", "", "triangle, on the map: back to Jennifer", PAGES},
    {"previous", 0x0400, "Q", "", "L1, there: the floor or the page before", PAGES},
    {"next", 0x0800, "E", "", "R1, there: the next floor or page", PAGES},
    // And these in the photo mode.
    {"shoot", 0x4000, "E,Return,MouseLeft", "Z", "cross: keep the picture", PHOTO},
    {"leave", 0x2000, "P,Escape,Backspace", "P,X", "circle: back to the game", PHOTO},
    {"rise", 0x0800, "Space", "W", "R1: up", PHOTO},
    {"sink", 0x0400, "LeftCtrl,C", "Q", "L1: down", PHOTO},
    {"closer", 0x0200, "WheelUp,X", "2", "R2: closer", PHOTO},
    {"farther", 0x0100, "WheelDown,Z", "1", "L2: farther", PHOTO},
};

uint8_t g_bind[PLACES][KEY_COUNT];      // 0, or the action's index + 1
bool g_down[KEY_COUNT];
bool g_tapped[KEY_COUNT];       // pressed since the last read, even if let go
int g_screen, g_zoomed;         // the last ror_keys_screen
long g_screen_end;
bool g_hurrying;                // its key is down
long g_sign_end;
long g_scene_end = -1000, g_scene_sign_end;       // a scene is running; its key is shown
float g_mouse_x, g_mouse_y;      // moved since the camera asked
float g_drag_x, g_drag_y;        // of the map, in parts of the picture
uint32_t g_taps[8];              // of a touch screen, the oldest first; each lasts TAP vsyncs of 2 * TAP
int g_tap_count;
long g_tap_from;
enum { TAP = 3 };
long g_door_end;                // a way out runs fast until then
bool g_dodging;                 // its key is down
long g_dodge_end;
int g_save_asked;
bool g_still;                   // the photo key is down
long g_still_end;
uint32_t g_photo_bits;          // pressed since the photo mode asked
uint32_t g_photo_was = ~0u;
long g_photo_said;
bool g_weapon;                  // its key is down
long g_weapon_end;
bool g_bound, g_classic;
enum { AUTO, KEYS, PAD } g_prompts;
enum { NOTHING, KEYBOARD, GAMEPAD } g_last;     // what was used last
char g_label[16][8];

std::string plain(const std::string &s)
{
    std::string out;
    for (char c : s)
        if (c != ' ')
            out += (char)tolower((unsigned char)c);
    return out;
}

int find_key(const std::string &name)
{
    const std::string want = plain(name);
    if (want.empty())
        return 0;
    for (int k = 1; k < SDL_SCANCODE_COUNT; k++)
        if (plain(SDL_GetScancodeName((SDL_Scancode)k)) == want)
            return k;
    for (int k = MOUSE_LEFT; k < KEY_COUNT; k++)
        if (plain(kMouse[k - MOUSE_LEFT]) == want)
            return k;
    return 0;
}

bool bind(int action, const std::string &keys, std::string &err)
{
    uint8_t *binds = g_bind[kActions[action].where];
    for (int k = 0; k < KEY_COUNT; k++)
        if (binds[k] == action + 1)
            binds[k] = 0;
    for (size_t at = 0; at <= keys.size();) {
        size_t comma = keys.find(',', at);
        if (comma == std::string::npos)
            comma = keys.size();
        const std::string name = keys.substr(at, comma - at);
        at = comma + 1;
        if (name.empty())
            continue;
        const int k = find_key(name);
        if (!k) {
            err = "no key called " + name;
            return false;
        }
        if (binds[k])
            log("keys: %s is now %s, not %s", name.c_str(), kActions[action].name, kActions[binds[k] - 1].name);
        binds[k] = (uint8_t)(action + 1);
    }
    return true;
}

int screen() { return g_vsyncs < g_screen_end ? g_screen : ROR_SCREEN_MENU; }

// The button of a key now, 0 when it has none.
uint32_t button(int k, int on = screen())
{
    if (on == ROR_SCREEN_PLAY && g_bind[PLAY][k]) {
        const uint32_t bit = kActions[g_bind[PLAY][k] - 1].bit;
        return bit == DODGE && g_enhance.dodge == 0.0f ? 0x2000 : bit;
    }
    if (on == ROR_SCREEN_PHOTO) {
        const uint32_t moves = g_bind[EVERYWHERE][k] ? kActions[g_bind[EVERYWHERE][k] - 1].bit & (UP | DOWN | LEFT | RIGHT) : 0;
        return g_bind[PHOTO][k] ? kActions[g_bind[PHOTO][k] - 1].bit : moves;
    }
    if (on == ROR_SCREEN_MAP || on == ROR_SCREEN_LIST) {
        if (k == WHEEL_UP || k == WHEEL_DOWN) {
            if (on == ROR_SCREEN_LIST)
                return k == WHEEL_UP ? UP : DOWN;
            return (k == WHEEL_UP) != (g_zoomed != 0) ? 0x8000 : 0;     // one of two sizes
        }
        if (g_bind[PAGES][k])
            return kActions[g_bind[PAGES][k] - 1].bit;
    }
    return g_bind[EVERYWHERE][k] ? kActions[g_bind[EVERYWHERE][k] - 1].bit : 0;
}

// A key's name on its cap: a few capitals, an arrow (^ v < >), ~ for Enter or
// @ and a letter for the mouse. Empty when it has none.
std::string cap(int k)
{
    static const struct { int key; const char *text; } known[] = {
        {SDL_SCANCODE_UP, "^"}, {SDL_SCANCODE_DOWN, "v"}, {SDL_SCANCODE_LEFT, "<"}, {SDL_SCANCODE_RIGHT, ">"},
        {SDL_SCANCODE_RETURN, "~"}, {SDL_SCANCODE_KP_ENTER, "~"}, {SDL_SCANCODE_ESCAPE, "ESC"},
        {SDL_SCANCODE_BACKSPACE, "BKSP"}, {SDL_SCANCODE_CAPSLOCK, "CAPS"}, {SDL_SCANCODE_DELETE, "DEL"},
        {SDL_SCANCODE_LSHIFT, "SHIFT"}, {SDL_SCANCODE_RSHIFT, "SHIFT"}, {SDL_SCANCODE_LCTRL, "CTRL"},
        {SDL_SCANCODE_RCTRL, "CTRL"}, {SDL_SCANCODE_LALT, "ALT"}, {SDL_SCANCODE_RALT, "ALT"},
        {MOUSE_LEFT, "@L"}, {MOUSE_MIDDLE, "@M"}, {MOUSE_RIGHT, "@R"}, {WHEEL_UP, "@W"}, {WHEEL_DOWN, "@W"},
    };
    for (const auto &n : known)
        if (n.key == k)
            return n.text;
    std::string out;
    for (const char *p = SDL_GetScancodeName((SDL_Scancode)k); *p; p++) {
        if (!isalnum((unsigned char)*p))
            return "";
        out += (char)toupper((unsigned char)*p);
    }
    return out.size() > 5 ? "" : out;
}

void press(int key, bool down)
{
    if (down)
        g_last = KEYBOARD;
    if (key <= 0 || key >= KEY_COUNT)
        return;
    g_down[key] = down;
    if (down)
        g_tapped[key] = true;
}

int mouse_key(int button)
{
    return button == SDL_BUTTON_LEFT ? MOUSE_LEFT : button == SDL_BUTTON_MIDDLE ? MOUSE_MIDDLE
         : button == SDL_BUTTON_RIGHT ? MOUSE_RIGHT : 0;
}

}  // namespace

bool keys_profile(const std::string &name, std::string &err)
{
    if (name != "modern" && name != "classic") {
        err = "no set of keys called " + name + " (modern, classic)";
        return false;
    }
    memset(g_bind, 0, sizeof g_bind);
    g_bound = true;
    g_classic = name == "classic";
    for (size_t i = 0; i < SDL_arraysize(kActions); i++)
        if (!bind((int)i, name == "modern" ? kActions[i].modern : kActions[i].classic, err))
            return false;
    return true;
}

bool keys_set(const std::string &action, const std::string &keys, std::string &err)
{
    if (!g_bound && !keys_profile("modern", err))
        return false;
    for (size_t i = 0; i < SDL_arraysize(kActions); i++)
        if (action == kActions[i].name)
            return bind((int)i, keys, err);
    err = "no action called " + action;
    return false;
}

bool prompts_set(const std::string &name, std::string &err)
{
    if (name == "auto") g_prompts = AUTO;
    else if (name == "keys") g_prompts = KEYS;
    else if (name == "pad") g_prompts = PAD;
    else {
        err = "no prompts called " + name + " (auto, keys, pad)";
        return false;
    }
    return true;
}

const char *keys_now() { return g_classic ? "classic" : "modern"; }
const char *prompts_now() { return g_prompts == AUTO ? "auto" : g_prompts == KEYS ? "keys" : "pad"; }
bool input_playing() { return screen() == ROR_SCREEN_PLAY; }
bool input_photo() { return screen() == ROR_SCREEN_PHOTO; }
bool input_on_map() { return screen() == ROR_SCREEN_MAP; }

void keys_help(FILE *f)
{
    for (const Action &a : kActions)
        fprintf(f, "    %-10s %-24s %-10s %s\n", a.name, a.modern, a.classic, a.text);
}

// The buttons that a PS Vita lacks, on its two touch panels (--touch-buttons): a finger holds one
// while it stays, where it came down. In front only the corners, which hold no more than the thumbs
// need; behind, each quarter, as the panel is not seen. L2 and R2 are above, for the hands that hold
// it rest below, where L3 and R3 do nothing in the original game.
struct Finger {
    SDL_TouchID panel;
    SDL_FingerID id;
    uint16_t bit;
    bool front;
    Uint64 since;
};
static std::vector<Finger> g_fingers_down;

static uint16_t touch_button(float x, float y, bool front)
{
    const float across = front ? 0.25f : 0.5f, up = front ? 0.35f : 0.5f;
    if ((x >= across && x < 1 - across) || (y >= up && y < 1 - up))
        return 0;
    return y < up ? x < across ? 0x0100 : 0x0200 : x < across ? 0x0002 : 0x0004;
}

// True: the finger is on a panel that is for these buttons.
static bool touch_press(const SDL_TouchFingerEvent &f)
{
    const bool front = SDL_GetTouchDeviceType(f.touchID) == SDL_TOUCH_DEVICE_DIRECT;
    if (!(g_opt.touch_buttons & (front ? TOUCH_FRONT : TOUCH_BACK)) || (front && g_enhance.fingers != 0.0f))
        return false;
    const auto at = std::find_if(g_fingers_down.begin(), g_fingers_down.end(), [&f](const Finger &d) { return d.panel == f.touchID && d.id == f.fingerID; });
    if (f.type == SDL_EVENT_FINGER_DOWN && at == g_fingers_down.end()) {
        const uint16_t bit = touch_button(f.x, f.y, front);
        g_fingers_down.push_back({f.touchID, f.fingerID, bit, front, f.timestamp});
        static uint16_t told[2];
        if (bit && !(told[front] & bit)) {
            told[front] |= bit;
            log("%s panel touched at %.2f, %.2f: %s", front ? "front" : "back", f.x, f.y, bit == 0x0100 ? "L2" : bit == 0x0200 ? "R2" : bit == 0x0002 ? "L3" : "R3");
        }
    } else if (f.type != SDL_EVENT_FINGER_DOWN && f.type != SDL_EVENT_FINGER_MOTION && at != g_fingers_down.end()) {
        g_fingers_down.erase(at);
    }
    return true;
}

uint16_t touch_buttons()
{
    uint16_t bits = 0;
    for (const Finger &f : g_fingers_down)
        bits |= f.bit;
    return bits;
}

// The options, by touch: both lower corners in front, pressed together. Not behind, where the hands
// that hold a PS Vita rest, nor a thumb that comes beside one that has been there for a while.
bool touch_menu()
{
    const Finger *left = nullptr, *right = nullptr;
    for (const Finger &f : g_fingers_down) {
        if (f.front && f.bit == 0x0002)
            left = &f;
        if (f.front && f.bit == 0x0004)
            right = &f;
    }
    if (!left || !right)
        return false;
    return (left->since > right->since ? left->since - right->since : right->since - left->since) < SDL_MS_TO_NS(300);
}

// Slides go step by step, as the pad's directions do; taps confirm (on the
// map they zoom), two fingers cancel and three open the options. On the map a
// slide drags it, and where the camera is free it turns it.
uint32_t input_finger(const SDL_Event &e)
{
    static int down, most;
    static bool moved;
    static float x, y;
    static Uint64 since;
    const float kStep = 0.08f, kStill = 0.02f;
    if (e.type < SDL_EVENT_FINGER_DOWN || e.type > SDL_EVENT_FINGER_CANCELED || touch_press(e.tfinger) || g_enhance.fingers == 0.0f)
        return 0;
    switch (e.type) {
    case SDL_EVENT_FINGER_DOWN:
        if (down++ == 0) {
            most = 0;
            moved = false;
            x = e.tfinger.x;
            y = e.tfinger.y;
            since = e.tfinger.timestamp;
        }
        most = SDL_max(most, down);
        return 0;
    case SDL_EVENT_FINGER_MOTION: {
        const float dx = e.tfinger.x - x, dy = e.tfinger.y - y;
        if (down != 1 || (!moved && fabsf(dx) < kStill && fabsf(dy) < kStill))
            return 0;
        moved = true;
        const bool free = !options_open() && (input_photo() || (input_playing() && g_enhance.camera != 0.0f));
        if (free || (!options_open() && input_on_map())) {
            if (free) {
                g_mouse_x += dx * 900;
                g_mouse_y += dy * 600;
            } else {
                g_drag_x += dx;
                g_drag_y += dy;
            }
            x = e.tfinger.x;
            y = e.tfinger.y;
            return 0;
        }
        if (!options_open() && input_playing())
            return 0;
        if (fabsf(dx) > fabsf(dy) ? fabsf(dx) < kStep : fabsf(dy) < kStep)
            return 0;
        x = e.tfinger.x;
        y = e.tfinger.y;
        return fabsf(dx) > fabsf(dy) ? (dx < 0 ? LEFT : RIGHT) : dy < 0 ? UP : DOWN;
    }
    case SDL_EVENT_FINGER_UP:
    case SDL_EVENT_FINGER_CANCELED:
        down = SDL_max(down - 1, 0);
        if (down || moved || e.type != SDL_EVENT_FINGER_UP || e.tfinger.timestamp - since > SDL_MS_TO_NS(600))
            return 0;
        if (most >= 3)
            return FINGER_MENU;
        if (!options_open() && input_playing())
            return 0;
        return most == 2 ? 0x2000 : !options_open() && input_on_map() ? 0x8000 : 0x4000;
    default:
        return 0;
    }
}

void input_tap(uint32_t bits)
{
    if (g_tap_count == 0)
        g_tap_from = g_vsyncs;
    if (g_tap_count < (int)SDL_arraysize(g_taps))
        g_taps[g_tap_count++] = bits;
}

void input_event(const SDL_Event &e)
{
    if (g_enhance.fingers != 0.0f       // SDL makes them of the first finger too
        && (((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP) && e.button.which == SDL_TOUCH_MOUSEID)
            || (e.type == SDL_EVENT_MOUSE_MOTION && e.motion.which == SDL_TOUCH_MOUSEID)))
        return;
    switch (e.type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
        if (!e.key.repeat)
            press(e.key.scancode, e.type == SDL_EVENT_KEY_DOWN);
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP:
        press(mouse_key(e.button.button), e.type == SDL_EVENT_MOUSE_BUTTON_DOWN);
        break;
    case SDL_EVENT_MOUSE_WHEEL:
        if (e.wheel.y != 0.0f) {
            const int k = e.wheel.y > 0.0f ? WHEEL_UP : WHEEL_DOWN;
            press(k, true);
            press(k, false);
        }
        break;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        g_last = GAMEPAD;
        break;
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:     // a push, not a stick at rest
        if (e.gaxis.value > 16000 || e.gaxis.value < -16000)
            g_last = GAMEPAD;
        break;
    case SDL_EVENT_MOUSE_MOTION:
        g_mouse_x += e.motion.xrel;
        g_mouse_y += e.motion.yrel;
        if (e.motion.state & SDL_BUTTON_LMASK && input_on_map()) {
            int w = 640, h = 480;
            if (SDL_Window *window = SDL_GetWindowFromID(e.motion.windowID))
                SDL_GetWindowSize(window, &w, &h);
            const float wide = SDL_min((float)w, h * 4 / 3.0f);
            g_drag_x += e.motion.xrel / wide;
            g_drag_y += e.motion.yrel / (wide * 0.75f);
        }
        break;
    case SDL_EVENT_WINDOW_FOCUS_LOST:       // no key stays down behind another window
        memset(g_down, 0, sizeof g_down);
        g_fingers_down.clear();
        break;
    default:
        break;
    }
}

// The buttons of this vsync. A tap shorter than a vsync still counts for one.
// While walking the directions go to the left stick, pushed half way.
uint16_t input_read(uint8_t sticks[4])
{
    std::string err;
    if (!g_bound)
        keys_profile("modern", err);
    uint32_t bits = 0;
    for (int k = 1; k < KEY_COUNT; k++)
        if (g_down[k] || g_tapped[k])
            bits |= button(k);
    memset(g_tapped, 0, sizeof g_tapped);
    if (g_tap_count && g_vsyncs - g_tap_from >= 2 * TAP) {
        memmove(g_taps, g_taps + 1, --g_tap_count * sizeof g_taps[0]);
        g_tap_from = g_vsyncs;
    }
    if (g_tap_count && g_vsyncs - g_tap_from < TAP)
        bits |= g_taps[0];
    if (bits & WALK) {
        const int x = !!(bits & RIGHT) - !!(bits & LEFT), y = !!(bits & DOWN) - !!(bits & UP);
        const int push = x && y ? 57 : 80;
        if (x || y) {
            sticks[2] = (uint8_t)(0x80 + x * push);
            sticks[3] = (uint8_t)(0x80 + y * push);
        }
        bits &= ~(UP | DOWN | LEFT | RIGHT);
    }
    g_hurrying = (bits & HURRY) != 0;
    if (bits & DODGE && !g_dodging)
        g_dodge_end = g_vsyncs + 8;     // so long it may wait for a blow to end
    g_dodging = (bits & DODGE) != 0;
    if (bits & (SAVE | LOAD))
        g_save_asked = bits & SAVE ? ROR_ASK_SAVE : ROR_ASK_LOAD;
    if (bits & WEAPON && !g_weapon)
        g_weapon_end = g_vsyncs + 8;
    g_weapon = (bits & WEAPON) != 0;
    if (bits & STILL && !g_still)
        g_still_end = g_vsyncs + 8;
    g_still = (bits & STILL) != 0;
    g_photo_bits |= bits;
    return (uint16_t)bits;
}

// Never while she can be moved: it ends by itself when the scene does.
bool input_hurry(uint16_t pad)
{
    if (screen() != ROR_SCREEN_MENU)
        return false;
    if (g_vsyncs < g_door_end) {
        if (!ror_enhance_stay())
            return true;
        g_door_end = 0;         // a message or a scene: not to run fast
    }
    return g_enhance.skip != 0.0f && (g_hurrying || (pad & 0x0004));
}

}  // namespace ror

// Before anything was pressed: the pad's buttons if there is one.
extern "C" int ror_prompt_keys()
{
    using namespace ror;
    if (g_prompts != AUTO)
        return g_prompts == KEYS ? 1 + screen() : 0;
    return !SDL_HasGamepad() || g_last == KEYBOARD ? 1 + screen() : 0;
}

extern "C" int ror_look(float *yaw, float *pitch)
{
    using namespace ror;
    const float kMouse = 0.0025f, kStick = 0.085f;      // radians a dot, and a game frame
    uint8_t sticks[4];
    pad_sticks(sticks);
    float turn[2] = {g_mouse_x * kMouse, g_mouse_y * kMouse};
    g_mouse_x = g_mouse_y = 0;
    for (int i = 0; i < 2; i++) {
        const float at = (sticks[i] - 128) / 127.0f, push = SDL_max(fabsf(at) - 0.25f, 0.0f) / 0.75f;
        turn[i] += (at < 0 ? -push : push) * push * kStick;
    }
    *yaw = -turn[0];
    *pitch = turn[1] * 0.7f;
    return input_playing();
}

extern "C" void ror_show_sign()
{
    ror::g_sign_end = ror::g_vsyncs + 12;       // it is asked every 8
}

const char *ror::input_sign()
{
    if (g_vsyncs >= g_sign_end || !input_playing())
        return nullptr;
    return ror_prompt_keys() ? ror_key_label(0x4000) : "@X";
}

// A scene or a film is running: its key is shown as it begins, and again when
// any other is pressed.
extern "C" void ror_scene_running()
{
    using namespace ror;
    if (g_vsyncs > g_scene_end + 60)
        g_scene_sign_end = g_vsyncs + 240;
    g_scene_end = g_vsyncs + 12;
}

const char *ror::input_hurry_sign()
{
    if (g_vsyncs >= g_scene_end || g_enhance.skip == 0.0f)
        return nullptr;
    const uint32_t pressed = pad_buttons();
    if (g_hurrying || (pressed & 0x0004))
        g_scene_sign_end = 0;
    else if (pressed)
        g_scene_sign_end = g_vsyncs + 240;
    if (g_vsyncs >= g_scene_sign_end)
        return nullptr;
    if (!ror_prompt_keys())
        return "R3";
    static std::string label;
    label = key_word(HURRY, ROR_SCREEN_MENU);
    return label.empty() ? nullptr : label.c_str();
}

extern "C" void ror_hurry_door(int vsyncs)
{
    ror::g_door_end = ror::g_vsyncs + vsyncs;
}

void ror::input_save(int ask) { g_save_asked = ask; }
void ror::input_still() { g_still_end = g_vsyncs + 8; }

extern "C" int ror_photo_key()
{
    using namespace ror;
    const bool pressed = g_vsyncs < g_still_end && screen() != ROR_SCREEN_MAP && screen() != ROR_SCREEN_LIST;
    g_still_end = 0;
    if (pressed) {
        g_photo_was = ~0u;          // what is down now is not pressed anew
        g_photo_said = g_vsyncs;
    }
    return pressed;
}

extern "C" void ror_photo_controls(RorPhoto *out)
{
    using namespace ror;
    const uint32_t bits = g_photo_bits | pad_buttons(), pressed = bits & ~g_photo_was;
    g_photo_was = bits;
    g_photo_bits = 0;
    ror_look(&out->yaw, &out->pitch);
    out->pitch = -out->pitch;
    uint8_t sticks[4];
    pad_sticks(sticks);
    out->side = (float)(!!(bits & RIGHT) - !!(bits & LEFT));
    out->ahead = (float)(!!(bits & UP) - !!(bits & DOWN));
    for (int i = 0; i < 2; i++) {
        const float at = (sticks[2 + i] - 128) / 127.0f;
        if (fabsf(at) > 0.25f)
            (i ? out->ahead : out->side) = i ? -at : at;
    }
    out->up = (float)(!!(bits & 0x0800) - !!(bits & 0x0400));
    out->zoom = (float)(!!(bits & 0x0200) - !!(bits & 0x0100));
    out->leave = (pressed & 0x2000) != 0;
    if (pressed & 0x4000)
        video_photo();
    if (!out->leave)
        ror_keys_screen(ROR_SCREEN_PHOTO, 0);
    else
        g_screen_end = 0;
}

// How the photo mode's keys go, for its first seconds.
std::string ror::input_photo_help()
{
    if (!input_photo() || g_vsyncs > g_photo_said + 480)
        return std::string();
    const bool keys = ror_prompt_keys() != 0;
    const struct { uint32_t bit, other; const char *text, *pad; } parts[] = {
        {0x4000, 0, "photo", "@X"}, {0x0800, 0x0400, "up, down", "R1 L1"}, {0x0200, 0x0100, "closer, farther", "R2 L2"}, {0x2000, 0, "back", "O"}};
    std::string line;
    for (const auto &p : parts) {
        std::string word = keys ? key_word(p.bit, ROR_SCREEN_PHOTO) : p.pad;
        if (keys && p.other)
            word += " " + key_word(p.other, ROR_SCREEN_PHOTO);
        if (word[0] == '@')
            word = keys ? ror_text("mouse") : "X";
        line += (line.empty() ? "" : p.pad[1] == '2' ? "\n" : "   ") + word + ": " + ror_text(p.text);
    }
    return line;
}

extern "C" int ror_save_key()
{
    const int asked = ror::g_save_asked;
    ror::g_save_asked = ROR_ASK_NONE;
    return asked;
}

extern "C" int ror_weapon_key()
{
    using namespace ror;
    const bool pressed = g_vsyncs < g_weapon_end;
    g_weapon_end = 0;
    return pressed;
}

extern "C" void ror_map_drag(float *x, float *y, float w, float h)
{
    *x -= ror::g_drag_x * w;
    *y -= ror::g_drag_y * h;
    ror::g_drag_x = ror::g_drag_y = 0;
}

extern "C" int ror_dodge_key()
{
    using namespace ror;
    const bool pressed = g_vsyncs < g_dodge_end;
    g_dodge_end = 0;
    return pressed;
}

extern "C" void ror_keys_screen(int screen, int zoomed)
{
    using namespace ror;
    g_screen = screen;
    g_zoomed = zoomed;
    g_screen_end = g_vsyncs + 6;
}

// The shortest cap of the keys bound to a button; the first in the table of
// keys when two are as short, the keyboard before the mouse.
std::string ror::key_word(uint32_t button, int on)
{
    std::string best;
    size_t least = 100;
    if (on == ROR_SCREEN_MAP && button == 0x8000)
        return "@W";
    for (int k = 1; k < KEY_COUNT; k++) {
        const uint32_t bit = ror::button(k, on);
        if (bit != button && !(button == 0x0100 && bit == 0x0200 && on != ROR_SCREEN_PHOTO))      // L2 does what R2 does
            continue;
        const std::string text = cap(k);
        const size_t cost = text[0] == '@' ? 4 : text.size();
        if (!text.empty() && cost < least) {
            least = cost;
            best = text;
        }
    }
    return best;
}
extern "C" const char *ror_key_label(unsigned int button)
{
    using namespace ror;
    int slot = 0;
    while (slot < 15 && !(button >> slot & 1))
        slot++;
    snprintf(g_label[slot], sizeof g_label[slot], "%s", key_word(button, screen()).c_str());
    return g_label[slot];
}
