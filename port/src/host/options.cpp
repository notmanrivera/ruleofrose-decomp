// The port's own options screen, over the stopped game: Esc while she can be
// moved, F1 at any time, or both sticks pressed in. What it changes is kept
// in the settings file (enhance.cpp).
#include "enhance.h"
#include "runtime.h"

#include <SDL3/SDL.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

namespace ror {

namespace {
enum { DIFFICULTY, FIRST_ENTRY };       // rows: that one, the improvements, then these
enum { ROW_KEYS, ROW_PROMPTS, ROW_ALL, ROW_CLOSE, LAST_ROWS };
const char *const kLevels[] = {"story", "original", "nightmare"};
const char *const kKeys[] = {"modern", "classic"};
const char *const kPrompts[] = {"auto", "keys", "pad"};
enum { VISIBLE = 14 };

bool g_open, g_changed;
int g_row, g_top;
int g_items[32], g_count;       // the improvements with a row of their own

int rows() { return FIRST_ENTRY + g_count + LAST_ROWS; }

int find(const char *const *list, int n, const char *what)
{
    for (int i = 0; i < n; i++)
        if (!strcmp(list[i], what))
            return i;
    return -1;
}

int level()
{
    for (int i = 0; i < 3; i++)
        if (enhance_is_level(kLevels[i]))
            return i;
    return -1;
}

struct Row { const char *label; char value[24]; const char *text; bool on; };

Row describe(int row)
{
    Row r = {"", "", "", false};
    const char *value = "";
    if (row == DIFFICULTY) {
        r.label = "Difficulty";
        const int at = level();
        value = at < 0 ? "custom" : kLevels[at];
        r.on = at != 1;
        r.text = "How hard the blows are, hers and theirs. Original is the game as it was.";
    } else if (row < FIRST_ENTRY + g_count) {
        const EnhanceEntry &e = kEnhance[g_items[row - FIRST_ENTRY]];
        const float v = g_enhance.*e.value;
        r.label = e.label;
        r.text = e.text;
        r.on = v != e.off;
        if (!r.on)
            value = "off";
        else if (e.step == 0)
            value = "on";
        else
            snprintf(r.value, sizeof r.value, e.off == 1 ? "x%g" : "%g", v);
    } else {
        switch (row - FIRST_ENTRY - g_count) {
        case ROW_KEYS:
            r.label = "Keyboard";
            value = keys_now();
            r.text = "Modern: WASD and the mouse. Classic: the arrows and Z X S A.";
            break;
        case ROW_PROMPTS:
            r.label = "Button pictures";
            value = prompts_now();
            r.text = "What the menus show. Auto: the keys or the pad, whichever was used last.";
            break;
        case ROW_ALL:
            r.label = "All improvements";
            value = "< on  off >";
            r.text = "Left turns all of them on, right goes back to the original game.";
            break;
        case ROW_CLOSE:
            r.label = "Back to the game";
            break;
        }
    }
    if (*value)
        snprintf(r.value, sizeof r.value, "%s", value);
    return r;
}

const char *turn(const char *const *list, int n, const char *now, int by)
{
    return list[(find(list, n, now) + by + n) % n];
}

void change(int row, int by, bool confirm)
{
    std::string err;
    if (row == DIFFICULTY) {
        const int at = level();
        enhance_set(std::string("difficulty=") + kLevels[at < 0 ? 1 : (at + by + 3) % 3], err);
    } else if (row < FIRST_ENTRY + g_count) {
        const EnhanceEntry &e = kEnhance[g_items[row - FIRST_ENTRY]];
        float &v = g_enhance.*e.value;
        if (confirm || e.step == 0)
            v = v == e.off ? e.on : e.off;
        else
            v = SDL_clamp(roundf((v + by * e.step) * 100) / 100, e.min, e.max);
    } else {
        switch (row - FIRST_ENTRY - g_count) {
        case ROW_KEYS:
            keys_profile(turn(kKeys, 2, keys_now(), by), err);
            settings_keys();
            break;
        case ROW_PROMPTS:
            prompts_set(turn(kPrompts, 3, prompts_now(), by), err);
            break;
        case ROW_ALL:
            if (confirm)
                return;
            enhance_set(by < 0 ? "all" : "none", err);
            break;
        case ROW_CLOSE:
            if (confirm)
                options_close();
            return;
        }
    }
    g_changed = true;
}

// Text of the panel, `limit` letters a line at most; returns the lines used.
int paragraph(SDL_Renderer *r, float x, float y, const char *text, int limit)
{
    int lines = 0;
    while (*text) {
        int n = (int)strlen(text);
        if (n > limit) {
            n = limit;
            while (n > 1 && text[n] != ' ')
                n--;
        }
        char line[64];
        snprintf(line, sizeof line, "%.*s", n, text);
        if (lines == 0)
            line[0] = (char)SDL_toupper(line[0]);
        SDL_RenderDebugText(r, x, y + 10.0f * lines++, line);
        text += n;
        while (*text == ' ')
            text++;
    }
    return lines;
}
}

bool options_open() { return g_open; }

void options_show()
{
    g_count = 0;
    for (int i = 0; i < kEnhanceCount; i++)
        if (kEnhance[i].label)
            g_items[g_count++] = i;
    g_open = true;
    g_changed = false;
    g_row = g_top = 0;
}

void options_close()
{
    g_open = false;
    if (g_changed)
        settings_save();
}

void options_press(int key)
{
    switch (key) {
    case OPT_UP:
        g_row = (g_row + rows() - 1) % rows();
        break;
    case OPT_DOWN:
        g_row = (g_row + 1) % rows();
        break;
    case OPT_LEFT:
        change(g_row, -1, false);
        break;
    case OPT_RIGHT:
        change(g_row, 1, false);
        break;
    case OPT_CONFIRM:
        change(g_row, 1, true);
        break;
    case OPT_CANCEL:
        options_close();
        break;
    }
    g_top = SDL_clamp(g_top, g_row - VISIBLE + 1, g_row);
}

// 312 x 232 units in the middle of the picture, as large as fits in whole
// steps, so that the letters stay sharp.
void options_draw(SDL_Renderer *r, int w, int h)
{
    const float s = (float)SDL_max(1, SDL_min(w / 312, h / 232));
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 130);
    SDL_RenderFillRect(r, nullptr);
    SDL_SetRenderScale(r, s, s);
    const float x = SDL_floorf((w / s - 312) / 2), y = SDL_floorf((h / s - 232) / 2);
    const SDL_FRect panel = {x, y, 312, 232};
    SDL_SetRenderDrawColor(r, 18, 15, 16, 235);
    SDL_RenderFillRect(r, &panel);
    SDL_SetRenderDrawColor(r, 120, 40, 44, 255);
    SDL_RenderRect(r, &panel);
    SDL_SetRenderDrawColor(r, 226, 214, 200, 255);
    SDL_RenderDebugText(r, x + 12, y + 10, "IMPROVEMENTS");
    SDL_SetRenderDrawColor(r, 120, 40, 44, 255);
    SDL_RenderLine(r, x + 12, y + 22, x + 299, y + 22);
    for (int i = 0; i < VISIBLE && g_top + i < rows(); i++) {
        const int n = g_top + i;
        const Row row = describe(n);
        const float at = y + 29 + 11 * i;
        if (n == g_row) {
            const SDL_FRect bar = {x + 6, at - 2, 300, 11};
            SDL_SetRenderDrawColor(r, 96, 30, 36, 255);
            SDL_RenderFillRect(r, &bar);
        }
        SDL_SetRenderDrawColor(r, 226, 214, 200, 255);
        SDL_RenderDebugText(r, x + 12, at, row.label);
        if (row.on)
            SDL_SetRenderDrawColor(r, 240, 190, 110, 255);
        else if (n != g_row)
            SDL_SetRenderDrawColor(r, 150, 140, 132, 255);
        SDL_RenderDebugText(r, x + 300 - 8 * (float)strlen(row.value), at, row.value);
    }
    SDL_SetRenderDrawColor(r, 150, 140, 132, 255);
    if (g_top > 0)
        SDL_RenderDebugText(r, x + 152, y + 13, "^");
    if (g_top + VISIBLE < rows())
        SDL_RenderDebugText(r, x + 152, y + 29 + 11 * VISIBLE - 2, "v");
    SDL_SetRenderDrawColor(r, 120, 40, 44, 255);
    SDL_RenderLine(r, x + 12, y + 192, x + 299, y + 192);
    SDL_SetRenderDrawColor(r, 196, 186, 174, 255);
    paragraph(r, x + 12, y + 198, describe(g_row).text, 36);
    SDL_SetRenderScale(r, 1, 1);
}

}  // namespace ror
