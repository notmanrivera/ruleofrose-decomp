// The keyboard and the mouse: which key does what. Two sets of keys, `modern`
// (the left hand on WASD) and `classic` (an emulator's usual ones), and
// key.ACTION=KEY,KEY lines in the --settings file. The gamepad is in
// video.cpp.
#include "runtime.h"

#include <SDL3/SDL.h>
#include <ctype.h>
#include <string.h>

namespace ror {

namespace {

// A key: an SDL scancode (its place on the keyboard), or a part of the mouse.
enum { MOUSE_LEFT = SDL_SCANCODE_COUNT, MOUSE_MIDDLE, MOUSE_RIGHT, WHEEL_UP, WHEEL_DOWN, KEY_COUNT };
const char *const kMouse[] = {"MouseLeft", "MouseMiddle", "MouseRight", "WheelUp", "WheelDown"};

struct Action {
    const char *name;
    uint32_t bit;           // the pad's button, or WALK
    const char *modern, *classic;
    const char *text;
};
const uint32_t WALK = 1u << 16;
const uint32_t UP = 0x10, RIGHT = 0x20, DOWN = 0x40, LEFT = 0x80;
const Action kActions[] = {
    {"up", UP, "W,Up", "Up", "move"},
    {"down", DOWN, "S,Down", "Down", ""},
    {"left", LEFT, "A,Left", "Left", ""},
    {"right", RIGHT, "D,Right", "Right", ""},
    {"walk", WALK, "LeftCtrl", "", "held: walk, not run"},
    {"confirm", 0x4000, "F,Return,MouseLeft", "Z", "cross: confirm, examine, strike"},
    {"cancel", 0x2000, "Space,Backspace,Escape", "X", "circle: cancel, call Brown"},
    {"find", 0x1000, "Q", "S", "triangle: Brown, find"},
    {"stay", 0x8000, "G", "A", "square: Brown, stay"},
    {"ready", 0x0800, "MouseRight,LeftShift", "W", "R1, held: ready the weapon"},
    {"reload", 0x0400, "R", "Q", "L1: load the revolver"},
    {"camera", 0x0200, "C,WheelDown,WheelUp", "2,1", "R2: the other camera"},
    {"inventory", 0x0008, "Tab", "Return", "start: the items"},
    {"map", 0x0001, "M", "Backspace", "select: the map"},
};

uint8_t g_bind[KEY_COUNT];      // 0, or the action's index + 1
bool g_down[KEY_COUNT];
uint32_t g_tapped;              // pressed since the last read, even if let go
bool g_bound;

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
    for (uint8_t &b : g_bind)
        if (b == action + 1)
            b = 0;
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
        if (g_bind[k])
            log("keys: %s is now %s, not %s", name.c_str(), kActions[action].name, kActions[g_bind[k] - 1].name);
        g_bind[k] = (uint8_t)(action + 1);
    }
    return true;
}

void press(int key, bool down)
{
    if (key <= 0 || key >= KEY_COUNT)
        return;
    g_down[key] = down;
    if (down && g_bind[key])
        g_tapped |= kActions[g_bind[key] - 1].bit;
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

void keys_help(FILE *f)
{
    for (const Action &a : kActions)
        fprintf(f, "    %-10s %-24s %-10s %s\n", a.name, a.modern, a.classic, a.text);
}

void input_event(const SDL_Event &e)
{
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
    case SDL_EVENT_WINDOW_FOCUS_LOST:       // no key stays down behind another window
        memset(g_down, 0, sizeof g_down);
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
    uint32_t bits = g_tapped;
    g_tapped = 0;
    for (int k = 1; k < KEY_COUNT; k++)
        if (g_down[k] && g_bind[k])
            bits |= kActions[g_bind[k] - 1].bit;
    if (bits & WALK) {
        const int x = !!(bits & RIGHT) - !!(bits & LEFT), y = !!(bits & DOWN) - !!(bits & UP);
        const int push = x && y ? 57 : 80;
        if (x || y) {
            sticks[2] = (uint8_t)(0x80 + x * push);
            sticks[3] = (uint8_t)(0x80 + y * push);
        }
        bits &= ~(UP | DOWN | LEFT | RIGHT);
    }
    return (uint16_t)bits;
}

}  // namespace ror
