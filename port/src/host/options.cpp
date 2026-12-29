// The port's own options screen, over the stopped game: Esc while she can be
// moved, F1 at any time, or both sticks pressed in. What it changes is kept
// in the settings file (enhance.cpp).
//
// It looks like the game's own Option menu: the blackboard, the chalk and the
// font are read from data/mnurpk/mnuopt.rpk of the user's disc when it opens
// (docs/formats/rpk.md, rtft.md); nothing of them is in this repository. With
// no disc it is plain.
#include "enhance.h"
#include "runtime.h"

#include <SDL3/SDL.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

namespace ror {

namespace {
enum { DIFFICULTY, FIRST_ENTRY };       // rows: that one, the improvements, then these
enum { ROW_FEATS, ROW_FILM, ROW_RECORD, ROW_PHOTO, ROW_SAVE, ROW_LOAD, ROW_KEYS, ROW_PROMPTS, ROW_ALL, ROW_CLOSE, ROW_ROOM, ROW_THING, ROW_STEP, ROW_FOES, ROW_HEALTH, LAST_ROWS };     // from ROW_ROOM on with `dev`
const char *const kLevels[] = {"story", "original", "nightmare"};
const char *const kKeys[] = {"modern", "classic"};
const char *const kPrompts[] = {"auto", "keys", "pad"};
const char *const kDresses[] = {"doll", "gothic", "tennis", "nurse", "octopus"}, *const kCoats[] = {"crab", "stuffed", "chair", "gothic"};
enum { VISIBLE = 14, CHALK_VISIBLE = 11 };

bool g_open, g_changed;
bool g_ask, g_asked_for;         // the question at the end is on the screen; something changed that it is about
int g_answer;                   // 0: restart now, 1: the next time
int g_dev[ROR_DEV_KINDS] = {-1, -1, 0, 0, 0, -1};       // what each test tool is at
int g_row, g_top;
int g_items[64], g_count;       // the improvements with a row of their own

int rows() { return FIRST_ENTRY + g_count + (g_enhance.dev != 0 ? LAST_ROWS : ROW_ROOM); }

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

struct Row { const char *label; char value[40]; const char *text; bool on; };

const char *const kDevText = "Left and right choose, confirm does it.";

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
        const float v = enhance_shown(e);
        r.label = e.label;
        r.text = e.text;
        if (g_opt.from_launcher && enhance_at_start(e)) {
            static std::string more;
            more = std::string(ror_text(e.text)) + ". " + ror_text("The game must start again for it.");
            r.text = more.c_str();
        }
        r.on = v != e.off;
        if (!r.on && e.off != 1)
            value = "off";
        else if (e.step == 0)
            value = "on";
        else if (e.value == &RorEnhance::dress)
            value = kDresses[SDL_clamp((int)v, 1, 5) - 1];
        else if (e.value == &RorEnhance::coat)
            value = kCoats[SDL_clamp((int)v, 1, 4) - 1];
        else
            snprintf(r.value, sizeof r.value, e.off == 1 ? "x%g" : "%g", v);
    } else {
        switch (row - FIRST_ENTRY - g_count) {
        case ROW_SAVE:
        case ROW_LOAD: {
            const bool to_save = row - FIRST_ENTRY - g_count == ROW_SAVE;
            r.label = to_save ? "Save here" : "Back to the quick save";
            r.text = g_enhance.quicksave == 0 ? "Turn Quick save on first."
                : to_save ? "Saves where she stands." : "What came after it is lost.";
            break;
        }
        case ROW_FILM: {
            const char *film = film_choose(0);
            r.label = "Films";
            value = film ? film : "none yet";
            r.text = "Those seen so far. Confirm shows it again; the inventory's button ends it.";
            break;
        }
        case ROW_ROOM:
        case ROW_THING: {
            const bool room = row - FIRST_ENTRY - g_count == ROW_ROOM;
            const int kind = room ? ROR_DEV_ROOM : ROR_DEV_THING;
            int &now = g_dev[kind];
            if (now < 0)
                now = ror_dev_next(kind, now, 0);
            const char *name = now < 0 ? nullptr : ror_dev_name(kind, now);
            r.label = room ? "Test: go to a room" : "Test: get a thing";
            if (name)
                snprintf(r.value, sizeof r.value, "%s", ror_text(name));
            r.text = kDevText;
            break;
        }
        case ROW_STEP:
            r.label = "Test: the story's step";
            if (g_dev[ROR_DEV_STEP] < 0)
                g_dev[ROR_DEV_STEP] = ror_dev_step();
            snprintf(r.value, sizeof r.value, "%d", g_dev[ROR_DEV_STEP]);
            r.text = "The room must be entered again for it to count.";
            break;
        case ROW_FOES:
            r.label = "Test: the foes here fall";
            r.text = kDevText;
            break;
        case ROW_HEALTH:
            r.label = "Test: full health";
            r.text = kDevText;
            break;
        case ROW_FEATS:
            r.label = "Achievement";
            r.on = feat_choose(0, value, r.text);
            if (g_enhance.feats == 0)
                r.text = "Turn Achievements on first.";
            break;
        case ROW_RECORD:
            r.label = "Record";
            if (g_record < 0)
                value = record_next(-1, 1) < 0 ? "none yet" : "off";
            else
                snprintf(r.value, sizeof r.value, "%d", g_record + 1);
            r.text = "The music heard so far, in place of the room's.";
            break;
        case ROW_PHOTO:
            r.label = "Take a photo";
            r.text = g_enhance.photo == 0 ? "Turn Photo mode on first." : "The game stands still and the camera is free.";
            break;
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
    r.label = ror_text(r.label);
    r.text = ror_text(r.text);
    return r;
}

// Out of the menu; first, when it must, the question about starting again.
void leave()
{
    g_ask = g_opt.from_launcher && g_asked_for && enhance_waiting();
    g_answer = 0;
    if (!g_ask)
        options_close();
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
        float &v = enhance_shown(e);
        g_asked_for |= enhance_at_start(e);
        if (confirm || e.step == 0)
            v = v == e.off ? e.on : e.off;
        else
            v = SDL_clamp(roundf((v + by * e.step) * 100) / 100, e.min, e.max);
    } else {
        switch (row - FIRST_ENTRY - g_count) {
        case ROW_FILM:
            if (!confirm)
                film_choose(by);
            else if (film_ask())
                options_close();
            return;
        case ROW_ROOM:
        case ROW_THING:
        case ROW_STEP:
        case ROW_FOES:
        case ROW_HEALTH: {
            static const int kinds[] = {ROR_DEV_ROOM, ROR_DEV_THING, ROR_DEV_STEP, ROR_DEV_FOES, ROR_DEV_HEALTH};
            const int kind = kinds[row - FIRST_ENTRY - g_count - ROW_ROOM];
            int &now = g_dev[kind];
            if (confirm) {
                g_opt.asks.push_back({0, kind, now});
                options_close();
            } else if (kind == ROR_DEV_STEP) {
                now += by;
            } else if (kind == ROR_DEV_ROOM || kind == ROR_DEV_THING) {
                now = ror_dev_next(kind, now, by);
            }
            return;
        }
        case ROW_FEATS: {
            const char *name, *text;
            feat_choose(by < 0 ? -1 : 1, name, text);
            return;
        }
        case ROW_RECORD:
            g_record = record_next(g_record, by < 0 ? -1 : 1);
            return;
        case ROW_PHOTO:
            if (confirm && g_enhance.photo != 0) {
                input_still();
                options_close();
            }
            return;
        case ROW_SAVE:
        case ROW_LOAD:
            if (confirm && g_enhance.quicksave != 0) {
                input_save(row - FIRST_ENTRY - g_count == ROW_SAVE ? ROR_ASK_SAVE : ROR_ASK_LOAD);
                options_close();
            }
            return;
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
            {
                // What waits for the next start is chosen too, but does not go in now.
                const RorEnhance runs = g_enhance;
                for (int i = 0; i < kEnhanceCount; i++)
                    g_enhance.*kEnhance[i].value = enhance_shown(kEnhance[i]);
                enhance_set(by < 0 ? "all" : "none", err);
                const RorEnhance now = g_enhance;
                for (int i = 0; i < kEnhanceCount; i++) {
                    const EnhanceEntry &e = kEnhance[i];
                    if (enhance_at_start(e))
                        g_enhance.*e.value = runs.*e.value;
                    enhance_shown(e) = now.*e.value;
                }
                g_asked_for = true;
            }
            break;
        case ROW_CLOSE:
            if (confirm)
                leave();
            return;
        }
    }
    g_changed = true;
}

// ---- the game's look
struct Picture { int w = 0, h = 0; std::vector<uint32_t> pixels; };
enum { GLYPHS = 160 };              // ASCII, then the letters of --text (letters.cpp)
struct Font { std::vector<uint32_t> pixels; uint8_t left[GLYPHS], width[GLYPHS]; };
enum { FONT_CELL = 16, FONT_FIRST = 0x20 };
int glyph(char c) { return (uint8_t)c >= 0xA0 ? ((uint8_t)c - 0x40) % GLYPHS : (uint8_t)(c - FONT_FIRST) % 96; }
Picture g_board, g_chalk;           // option_yogore.tm2, option.tm2
Font g_font;                        // fnt16US.bin's ASCII, side by side
bool g_look;
SDL_Renderer *g_for;                // what the textures belong to
SDL_Texture *g_board_tex, *g_chalk_tex, *g_font_tex;

using Bytes = std::vector<uint8_t>;

template <class T> T get(const Bytes &b, size_t at)
{
    T v = 0;
    if (at + sizeof v <= b.size())
        memcpy(&v, &b[at], sizeof v);
    return v;
}

Bytes member(const Bytes &pack, const char *name)
{
    const int flags = get<uint16_t>(pack, 0x0A), n = get<uint16_t>(pack, 0x0E);
    if (memcmp(pack.data(), "RTPK", 4) || (flags & 3) != 3)
        return Bytes();
    size_t at = 0x20 + 8 * n;
    for (int bit = 0x10; bit < 0x4000 && flags & bit; bit <<= 1)
        at += 2 * n;
    for (int i = 0; i < n; i++) {
        std::string is;
        while (at < pack.size() && pack[at])
            is += (char)pack[at++];
        at++;
        if (is == name) {
            const size_t size = get<uint32_t>(pack, 0x20 + 4 * i), from = get<uint32_t>(pack, 0x20 + 4 * n + 4 * i);
            if (from <= pack.size() && size <= pack.size() - from)
                return Bytes(pack.begin() + from, pack.begin() + from + size);
        }
    }
    return Bytes();
}

// A TIM2 picture of 8 bits a pixel and 32-bit colours (the only kind here).
bool tim2(const Bytes &b, Picture &p)
{
    const size_t head = 16;
    if (b.size() < head + 0x30 || memcmp(b.data(), "TIM2", 4) || b[head + 0x13] != 5 || (b[head + 0x12] & 0x3F) != 3)
        return false;
    const size_t pixels = head + get<uint16_t>(b, head + 0x0C), colours = pixels + get<uint32_t>(b, head + 8);
    p.w = get<uint16_t>(b, head + 0x14);
    p.h = get<uint16_t>(b, head + 0x16);
    if (pixels + (size_t)p.w * p.h > b.size() || colours + 1024 > b.size())
        return false;
    const bool straight = b[head + 0x12] & 0x80;
    p.pixels.resize((size_t)p.w * p.h);
    for (size_t i = 0; i < p.pixels.size(); i++) {
        int c = b[pixels + i];
        if (!straight)
            c = (c & ~0x18) | (c & 8) << 1 | (c & 16) >> 1;
        const uint32_t v = get<uint32_t>(b, colours + 4 * c);
        p.pixels[i] = (v & 0xFFFFFF) | SDL_min((v >> 24) * 2, 255u) << 24;      // the PS2's 0x80 is opaque
    }
    return true;
}

bool rtft(Bytes b, Font &f)
{
    if (b.size() < 0x24 || memcmp(b.data(), "RTFT", 4) || b[0x0E] != FONT_CELL || b[0x0F] != FONT_CELL || b[0x10] != 1)
        return false;
    const size_t metrics = 4 + get<uint32_t>(b, 0x1C), bits = 4 + get<uint32_t>(b, 0x20);
    if (metrics + 2 * GLYPHS > b.size() || bits + 32 * GLYPHS > b.size())
        return false;
    ror_enhance_font((FntDataHdr *)b.data());
    f.pixels.assign(GLYPHS * FONT_CELL * FONT_CELL, 0);
    for (int g = 0; g < GLYPHS; g++) {
        f.left[g] = b[metrics + 2 * g];
        f.width[g] = b[metrics + 2 * g + 1];
        for (int y = 0; y < FONT_CELL; y++)
            for (int x = 0; x < FONT_CELL; x++)
                if (b[bits + 32 * g + 2 * y + x / 8] >> (7 - x % 8) & 1)
                    f.pixels[(size_t)y * GLYPHS * FONT_CELL + g * FONT_CELL + x] = 0xFFFFFFFF;
    }
    return true;
}

void load_look()
{
    static bool tried, letters;
    const char *some;
    const bool now = ror_letters(0, &some) != 0;     // the font is drawn with a language's own
    if (tried && now == letters)
        return;
    tried = true;
    letters = now;
    g_for = nullptr;
    const int fd = vfs_open("cdrom0:\\DATA\\MNURPK\\MNUOPT.RPK;1", 1);
    if (fd < 0)
        return;
    const int size = vfs_seek(fd, 0, SEEK_END);
    Bytes pack(size > 0x20 ? size : 0);
    vfs_seek(fd, 0, SEEK_SET);
    const bool all = !pack.empty() && vfs_read(fd, pack.data(), size) == size;
    vfs_close(fd);
    g_look = all && tim2(member(pack, "option_yogore.tm2"), g_board) && tim2(member(pack, "option.tm2"), g_chalk)
        && rtft(member(pack, "fnt16US.bin"), g_font);
    if (!g_look)
        log("options: the game's own pictures could not be read, so it is plain");
}

SDL_Texture *texture(SDL_Renderer *r, const std::vector<uint32_t> &pixels, int w, int h)
{
    SDL_Texture *t = SDL_CreateTexture(r, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, w, h);
    if (t) {
        SDL_UpdateTexture(t, nullptr, pixels.data(), w * 4);
        SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    }
    return t;
}

// A quarter of the width of the 4:3 part of the picture, which is as high as
// all of it.
float unit(int w, int h) { return SDL_min((float)w / (g_enhance.wide != 0.0f ? 16.0f / 3.0f : 4.0f), (float)h / 3.0f); }

// The game's 512 x 448 on the 4:3 picture.
struct Chalk {
    SDL_Renderer *r;
    float x0, y0, sx, sy;

    void copy(SDL_Texture *t, SDL_FRect from, float x, float y, float w, float h) const
    {
        const SDL_FRect to = {x0 + x * sx, y0 + y * sy, w * sx, h * sy};
        SDL_RenderTexture(r, t, &from, &to);
    }
    void piece(SDL_FRect from, float x, float y, uint8_t alpha = 255) const
    {
        SDL_SetTextureAlphaMod(g_chalk_tex, alpha);
        copy(g_chalk_tex, from, x, y, from.w, from.h);
    }
    static float width(const char *text)
    {
        float w = 0;
        for (; *text; text++)
            w += g_font.width[glyph(*text)] + 1;
        return w;
    }
    void text(float x, float y, const char *text, int red, int green, int blue) const
    {
        for (int pass = 0; pass < 2; pass++) {      // a shadow first
            SDL_SetTextureColorMod(g_font_tex, pass ? red : 0, pass ? green : 0, pass ? blue : 0);
            float at = x + (pass ? 0 : 1);
            for (const char *c = text; *c; c++) {
                const int g = glyph(*c);
                copy(g_font_tex, {(float)g * FONT_CELL, 0, FONT_CELL, FONT_CELL}, at - g_font.left[g], y + (pass ? 0 : 1), FONT_CELL, FONT_CELL);
                at += g_font.width[g] + 1;
            }
        }
    }
};

// Where things are in option.tm2.
const SDL_FRect kTitle = {28, 10, 104, 56}, kUnderline = {4, 70, 146, 9}, kFish = {118, 370, 390, 116};
const SDL_FRect kLines[] = {{2, 134, 236, 14}, {2, 154, 236, 10}};
const SDL_FRect kDots[] = {{4, 170, 212, 8}, {4, 188, 212, 8}, {4, 203, 212, 7}, {4, 220, 212, 8}};
const SDL_FRect kMark = {96, 254, 48, 20}, kOn = {386, 36, 23, 20}, kOff = {412, 36, 32, 20};

void look_textures(SDL_Renderer *r)
{
    if (g_for != r) {
        g_for = r;
        g_board_tex = texture(r, g_board.pixels, g_board.w, g_board.h);
        g_chalk_tex = texture(r, g_chalk.pixels, g_chalk.w, g_chalk.h);
        g_font_tex = texture(r, g_font.pixels, GLYPHS * FONT_CELL, FONT_CELL);
    }
}

}

bool board_draw(SDL_Renderer *r, int w, int h)
{
    load_look();
    if (!g_look)
        return false;
    look_textures(r);
    const SDL_FRect from = {0, 0, 512, 448}, to = {0, 0, (float)w, (float)h};
    SDL_RenderTexture(r, g_board_tex, &from, &to);
    return true;
}

namespace {

const char *const kAsk[] = {"Some changes need the game to start again.", "What was not saved is lost.", "Restart now", "The next time I play"};

void draw_ask(SDL_Renderer *r, int w, int h)
{
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);
    if (!g_look) {
        const float s = (float)SDL_max(1, SDL_min(w / 380, h / 232)), x = SDL_floorf((w / s - 340) / 2);
        SDL_SetRenderScale(r, s, s);
        for (int i = 0; i < 4; i++) {
            const bool here = i - 2 == g_answer;
            SDL_SetRenderDrawColor(r, 226, here ? 180 : 214, here ? 90 : 200, 255);
            SDL_RenderDebugText(r, x + (i < 2 ? 0 : 20), 70 + 20.0f * i, ror_text(kAsk[i]));
        }
        SDL_SetRenderScale(r, 1, 1);
        return;
    }
    look_textures(r);
    const float s = unit(w, h);
    const Chalk c = {r, (w - 4 * s) / 2, (h - 3 * s) / 2, 4 * s / 512, 3 * s / 448};
    c.copy(g_board_tex, {0, 0, 512, 448}, 0, 0, 512, 448);
    c.piece(kFish, 112, -8, 110);
    c.piece(kTitle, 44, 14);
    c.piece(kUnderline, 32, 68);
    for (int i = 0; i < 4; i++) {
        const char *text = ror_text(kAsk[i]);
        const bool here = i - 2 == g_answer;
        const float x = (512 - Chalk::width(text)) / 2, y = i < 2 ? 150 + 24.0f * i : 226 + 30.0f * (i - 2);
        if (here)
            c.piece(kMark, x - 54, y - 2);
        const int light = i < 2 ? 200 : here ? 255 : 150;
        c.text(x, y, text, light, light, light - 8);
    }
}

void draw_chalk(SDL_Renderer *r, int w, int h)
{
    look_textures(r);
    const float s = unit(w, h);
    const Chalk c = {r, (w - 4 * s) / 2, (h - 3 * s) / 2, 4 * s / 512, 3 * s / 448};
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);
    c.copy(g_board_tex, {0, 0, 512, 448}, 0, 0, 512, 448);
    c.piece(kFish, 112, -8, 110);
    c.piece(kTitle, 44, 14);
    c.piece(kUnderline, 32, 68);
    const float left = 62, right = 456, top = 100;
    // each line of the menu twice as wide as the sheet's: two pieces
    c.piece(kLines[0], left - 14, top - 14);
    c.piece(kLines[1], left + 172, top - 12);
    for (int i = 0; i < CHALK_VISIBLE && g_top + i < rows(); i++) {
        const int n = g_top + i;
        const Row row = describe(n);
        const float y = top + 22 * i;
        const bool here = n == g_row;
        if (here)
            c.piece(kMark, left - 46, y);
        const int light = here ? 255 : 176;
        c.text(left + 4, y + 2, row.label, light, light, light - 8);
        const bool on = !strcmp(row.value, "on"), off = !strcmp(row.value, "off");
        if (on || off)
            c.piece(on ? kOn : kOff, right - (on ? kOn : kOff).w, y, here ? 255 : on ? 230 : 110);
        else if (row.on)
            c.text(right - Chalk::width(ror_text(row.value)), y + 2, ror_text(row.value), light, light * 5 / 6, light * 3 / 5);
        else
            c.text(right - Chalk::width(ror_text(row.value)), y + 2, ror_text(row.value), light, light, light - 8);
        if (i + 1 < CHALK_VISIBLE && n + 1 < rows()) {
            c.piece(kDots[n % 4], left, y + 17, 130);
            c.piece(kDots[(n + 1) % 4], left + 186, y + 17, 130);
        }
    }
    const float under = top + 22 * CHALK_VISIBLE;
    c.piece(kLines[1], left - 14, under - 2);
    c.piece(kLines[0], left + 172, under - 5);
    const char *more = g_top > 0 ? g_top + CHALK_VISIBLE < rows() ? "more above and below" : "more above" : "more below";
    more = ror_text(more);
    c.text(right - Chalk::width(more), under + 74, more, 110, 108, 102);
    // the description, broken at spaces
    const char *text = describe(g_row).text;
    float y = under + 14;
    while (*text) {
        std::string line;
        while (*text) {
            const char *end = strchr(text, ' ');
            const std::string word = end ? std::string(text, end - text) : text;
            if (!line.empty() && Chalk::width((line + " " + word).c_str()) > right - left)
                break;
            line += (line.empty() ? "" : " ") + word;
            text += word.size();
            while (*text == ' ')
                text++;
        }
        if (y == under + 14)
            line[0] = (char)SDL_toupper(line[0]);
        c.text(left + 4, y, line.c_str(), 200, 198, 188);
        y += 19;
    }
}

// Text of the plain panel, `limit` letters a line at most; returns the lines used.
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
    load_look();
    g_open = true;
    g_changed = g_ask = g_asked_for = false;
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
    if (g_ask) {
        if (key == OPT_UP || key == OPT_DOWN)
            g_answer = !g_answer;
        else if (key == OPT_CANCEL)
            g_ask = false;              // back to the menu
        else if (key == OPT_CONFIRM) {
            g_ask = false;
            options_close();
            if (g_answer == 0) {
                log("the player starts the game again, for the new improvements");
                log_close();                // the new one would hold this file open too, and could not put it aside
                if (launcher_again())
                    finish(EXIT_FRAMES, "starts again with the new improvements");
                ror_notice("It could not start again: open the game anew.");
            }
        }
        return;
    }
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
        leave();
        break;
    }
    g_top = SDL_clamp(g_top, g_row - (g_look ? CHALK_VISIBLE : VISIBLE) + 1, g_row);
}

// The plain one: 312 x 232 units in the middle of the picture, as large as fits in whole
// steps, so that the letters stay sharp.
void options_draw(SDL_Renderer *r, int w, int h)
{
    if (g_ask) {
        draw_ask(r, w, h);
        return;
    }
    if (g_look) {
        draw_chalk(r, w, h);
        return;
    }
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

namespace {
std::string g_notice;
long g_notice_end;
}

// One line, high in the picture, for some two seconds.
void notice_draw(SDL_Renderer *r, int w, int h)
{
    if (g_vsyncs >= g_notice_end || g_notice.empty())
        return;
    const float s = unit(w, h);
    const char *text = g_notice.c_str();
    load_look();
    if (!g_look) {
        const float k = SDL_max(1.0f, SDL_floorf(s / 100));
        SDL_SetRenderScale(r, k, k);
        SDL_SetRenderDrawColor(r, 226, 214, 200, 255);
        SDL_RenderDebugText(r, (w / k - 8 * (float)g_notice.size()) / 2, (h / 2.0f - 1.3f * s) / k, text);
        SDL_SetRenderScale(r, 1, 1);
        return;
    }
    look_textures(r);
    const Chalk c = {r, (w - 4 * s) / 2, (h - 3 * s) / 2, 4 * s / 512, 3 * s / 448};
    c.text((512 - Chalk::width(text)) / 2, 30, text, 235, 233, 226);
}

// The photo mode's keys, low in the picture.
void photo_draw(SDL_Renderer *r, int w, int h)
{
    const std::string line = input_photo_help();
    load_look();
    if (line.empty() || !g_look)
        return;
    look_textures(r);
    const float s = unit(w, h);
    const Chalk c = {r, (w - 4 * s) / 2, (h - 3 * s) / 2, 4 * s / 512, 3 * s / 448};
    float y = 406;
    for (size_t at = 0; at < line.size(); y += 19) {
        const size_t end = SDL_min(line.find('\n', at), line.size());
        const std::string part = line.substr(at, end - at);
        c.text((512 - Chalk::width(part.c_str())) / 2, y, part.c_str(), 235, 233, 226);
        at = end + 1;
    }
}

namespace {
struct Heard { std::string text; int side; long end; };
std::vector<Heard> g_heard;
}

// One line for each sound, the newest lowest, over where the subtitles go.
void captions_draw(SDL_Renderer *r, int w, int h)
{
    while (!g_heard.empty() && g_vsyncs >= g_heard.front().end)
        g_heard.erase(g_heard.begin());
    if (g_heard.empty())
        return;
    load_look();
    if (!g_look)
        return;
    look_textures(r);
    const float s = unit(w, h);
    const Chalk c = {r, (w - 4 * s) / 2, (h - 3 * s) / 2, 4 * s / 512, 3 * s / 448};
    float y = 330;
    for (size_t i = g_heard.size(); i-- > 0; y -= 20) {
        const std::string line = "(" + g_heard[i].text + ")";
        const float free = 512 - Chalk::width(line.c_str());
        c.text(g_heard[i].side < 0 ? 20 : g_heard[i].side > 0 ? free - 20 : free / 2, y, line.c_str(), 188, 202, 206);
    }
}

namespace {
std::vector<RorMapMark> g_marks;
int g_mark_chosen;
std::string g_goal;
long g_goal_end;
std::string g_mark_line[2];
long g_marks_end;

struct MarkLook { uint8_t red, green, blue; const char *name; };
const MarkLook kMarkLook[] = {{150, 196, 150, "Open"}, {222, 92, 76, "Locked"}, {236, 200, 92, "Key in hand"}, {235, 233, 226, "Not tried"}};

// The picture of one mark, 8 of the game's pixels wide: a dot, a cross, a
// filled square and a ring, so that the colour is not all there is.
void mark_draw(const Chalk &c, float x, float y, int kind)
{
    const int n = SDL_clamp((int)(8 * c.sy), 8, 48);
    const float side = 8.0f / n;
    for (int pass = 0; pass < 2; pass++) {
        if (pass)
            SDL_SetRenderDrawColor(c.r, kMarkLook[kind].red, kMarkLook[kind].green, kMarkLook[kind].blue, 255);
        else
            SDL_SetRenderDrawColor(c.r, 0, 0, 0, 255);
        const float grow = pass ? 0 : 0.9f;
        for (int i = -n / 4; i < n + n / 4; i++) {
            for (int k = -n / 4; k < n + n / 4; k++) {
                const float u = (k + 0.5f) * side - 4, v = (i + 0.5f) * side - 4, far = SDL_sqrtf(u * u + v * v);
                const float au = SDL_fabsf(u), av = SDL_fabsf(v);
                const bool in = kind == ROR_MARK_OPEN ? far < 2.4f + grow : kind == ROR_MARK_LOCKED ? SDL_fabsf(au - av) < 1.3f + grow && SDL_max(au, av) < 3.4f + grow
                    : kind == ROR_MARK_KEY ? SDL_max(au, av) < 3.0f + grow : SDL_fabsf(far - 2.9f) < 0.8f + grow;
                if (in) {
                    const SDL_FRect dot = {c.x0 + (x + u - side / 2) * c.sx, c.y0 + (y + v - side / 2) * c.sy, side * c.sx + 0.5f, side * c.sy + 0.5f};
                    SDL_RenderFillRect(c.r, &dot);
                }
            }
        }
    }
}
}

void marks_draw(SDL_Renderer *r, int w, int h)
{
    if (g_vsyncs < g_goal_end) {
        load_look();
        if (g_look) {
            look_textures(r);
            const float s = unit(w, h);
            const Chalk c = {r, (w - 4 * s) / 2, (h - 3 * s) / 2, 4 * s / 512, 3 * s / 448};
            c.text((512 - Chalk::width(g_goal.c_str())) / 2, 3, g_goal.c_str(), 240, 214, 120);
        }
    }
    if (g_vsyncs >= g_marks_end)
        return;
    load_look();
    if (!g_look)
        return;
    look_textures(r);
    const float s = unit(w, h);
    const Chalk c = {r, (w - 4 * s) / 2, (h - 3 * s) / 2, 4 * s / 512, 3 * s / 448};
    for (size_t i = 0; i < g_marks.size(); i++)
        mark_draw(c, g_marks[i].x, g_marks[i].y, g_marks[i].kind);
    if (g_mark_chosen >= 0) {       // four corners around it
        const RorMapMark &m = g_marks[g_mark_chosen];
        SDL_SetRenderDrawColor(r, 235, 233, 226, 255);
        for (int i = 0; i < 4; i++) {
            const float dx = i & 1 ? 1 : -1, dy = i & 2 ? 1 : -1, x = m.x + 8 * dx, y = m.y + 8 * dy;
            const SDL_FRect a = {c.x0 + (dx > 0 ? x - 4 : x) * c.sx, c.y0 + y * c.sy, 4 * c.sx, SDL_max(1.0f, c.sy)};
            const SDL_FRect b = {c.x0 + x * c.sx, c.y0 + (dy > 0 ? y - 4 : y) * c.sy, SDL_max(1.0f, c.sx), 4 * c.sy};
            SDL_RenderFillRect(r, &a);
            SDL_RenderFillRect(r, &b);
        }
    }
    // the words, right of the title
    for (int i = 0; i < 4; i++) {
        const float x = i & 1 ? 350 : 232, y = 20 + 17 * (float)(i / 2);
        mark_draw(c, x, y + 8, i);
        c.text(x + 9, y, ror_text(kMarkLook[i].name), 176, 176, 168);
    }
    for (int i = 0; i < 2; i++)
        c.text(232, 60 + 17 * (float)i, g_mark_line[i].c_str(), 235, 233, 226);
}

namespace {
std::vector<RorDot> g_prints;
long g_prints_end;
}

void prints_draw(SDL_Renderer *r, int w, int h)
{
    enum { SIDE = 32 };
    static SDL_Renderer *made_for;
    static SDL_Texture *t;
    if (g_vsyncs >= g_prints_end)
        return;
    if (made_for != r) {
        std::vector<uint32_t> pixels(SIDE * SIDE);
        for (int i = 0; i < SIDE * SIDE; i++) {
            const float x = (i % SIDE + 0.5f) / (SIDE / 2) - 1, y = (i / SIDE + 0.5f) / (SIDE / 2) - 1;
            pixels[i] = (uint32_t)(255 * SDL_clamp((1 - SDL_sqrtf(x * x + y * y)) * 3, 0.0f, 1.0f)) << 24 | 0xFFFFFFu;
        }
        t = texture(r, pixels, SIDE, SIDE);
        made_for = r;
    }
    const float s = unit(w, h), sx = 4 * s / 512, sy = 3 * s / 448;
    SDL_SetTextureColorMod(t, 236, 206, 142);
    for (size_t i = 0; i < g_prints.size(); i++) {
        const RorDot &d = g_prints[i];
        SDL_SetTextureAlphaMod(t, (uint8_t)(150 * d.light));
        const SDL_FRect to = {(w - 4 * s) / 2 + (d.x - d.w) * sx, (h - 3 * s) / 2 + (d.y - d.h) * sy, 2 * d.w * sx, 2 * d.h * sy};
        SDL_RenderTexture(r, t, nullptr, &to);
    }
}

// The key by itself, low in the middle of the 4:3 picture. It comes and goes
// in some frames.
namespace {
struct Cap {        // a key's picture, kept while its name is the same
    SDL_Renderer *made_for;
    SDL_Texture *t;
    std::string made;
    float light;
    bool make(SDL_Renderer *r, const char *label);
};
Cap g_sign_cap, g_hurry_cap;

bool Cap::make(SDL_Renderer *r, const char *label)     // true: something to draw
{
    enum { CELL = 24, SCALE = 4, SIDE = CELL * SCALE, SAMPLES = 3 };
    light = SDL_clamp(light + (label ? 0.12f : -0.12f), 0.0f, 1.0f);
    if (label && (made != label || made_for != r)) {
        static const int kInk[4] = {0, 14, 38, 205};
        std::vector<uint32_t> pixels(SIDE * SIDE);
        for (int i = 0; i < SIDE * SIDE; i++) {
            int n = 0, sum = 0;
            for (int s = 0; s < SAMPLES * SAMPLES; s++) {
                const float x = i % SIDE + (s % SAMPLES + 0.5f) / SAMPLES, y = i / SIDE + (s / SAMPLES + 0.5f) / SAMPLES;
                if (const int kind = ror_keycap(label, x / SCALE, y / SCALE, CELL, CELL)) {
                    n++;
                    sum += kInk[kind];
                }
            }
            if (n)
                pixels[i] = (uint32_t)(255 * n / (SAMPLES * SAMPLES)) << 24 | (uint32_t)(sum / n) * 0x010101u;
        }
        if (t && made_for == r)
            SDL_DestroyTexture(t);
        t = texture(r, pixels, SIDE, SIDE);
        made = label;
        made_for = r;
    }
    return t && light > 0.0f;
}
}

void sign_draw(SDL_Renderer *r, int w, int h, const char *label)
{
    if (!g_sign_cap.make(r, label))
        return;
    const float s = unit(w, h), side = 0.2f * s;
    const SDL_FRect to = {w / 2.0f - side / 2, h / 2.0f + 1.12f * s, side, side};
    SDL_SetTextureAlphaMod(g_sign_cap.t, (uint8_t)(g_sign_cap.light * 225));
    SDL_RenderTexture(r, g_sign_cap.t, nullptr, &to);
}

// A scene's: the key that runs it fast, low at the right.
void hurry_draw(SDL_Renderer *r, int w, int h, const char *label)
{
    if (!g_hurry_cap.make(r, label))
        return;
    const float s = unit(w, h), side = 0.17f * s, light = g_hurry_cap.light * 0.8f;
    const char *text = ror_text("Hold: fast");
    load_look();
    float across = 0.0f;
    if (g_look) {
        look_textures(r);
        const Chalk c = {r, (w - 4 * s) / 2, (h - 3 * s) / 2, 4 * s / 512, 3 * s / 448};
        across = Chalk::width(text) * c.sx;
        SDL_SetTextureAlphaMod(g_font_tex, (uint8_t)(light * 255));
        c.text(488 - Chalk::width(text), 407, text, 235, 233, 226);
        SDL_SetTextureAlphaMod(g_font_tex, 255);
    }
    const SDL_FRect to = {w / 2.0f + 2 * s * 0.905f - across - side * 1.05f, h / 2.0f + 1.21f * s, side, side};
    SDL_SetTextureAlphaMod(g_hurry_cap.t, (uint8_t)(light * 225));
    SDL_RenderTexture(r, g_hurry_cap.t, nullptr, &to);
}

bool anything_over(const char *sign, const char *hurry)
{
    return sign || hurry || g_sign_cap.light > 0.0f || g_hurry_cap.light > 0.0f || !g_heard.empty()
        || g_vsyncs < g_notice_end || g_vsyncs < g_goal_end || g_vsyncs < g_marks_end || g_vsyncs < g_prints_end;
}

}  // namespace ror

extern "C" void ror_prints(const RorDot *dots, int num)
{
    ror::g_prints.assign(dots, dots + num);
    ror::g_prints_end = ror::g_vsyncs + 3;
}

extern "C" void ror_map_goal(const char *line)
{
    ror::g_goal = ror_text(line);
    ror::g_goal_end = ror::g_vsyncs + 3;
}

extern "C" void ror_map_marks(const RorMapMark *marks, int num, int chosen, const char *line, const char *more)
{
    ror::g_marks.assign(marks, marks + num);
    ror::g_mark_chosen = chosen;
    ror::g_mark_line[0] = ror_text(line);
    ror::g_mark_line[1] = more;
    ror::g_marks_end = ror::g_vsyncs + 3;
}

extern "C" int ror_ticks(void) { return (int)(ror::g_vsyncs / 2); }

extern "C" void ror_caption(const char *text, int side)
{
    if (ror::g_heard.size() == 3)
        ror::g_heard.erase(ror::g_heard.begin());
    ror::g_heard.push_back({ror_text(text), side, ror::g_vsyncs + 150});
    ror::log("heard at %ld: %s (%d)", ror::g_vsyncs, text, side);
}

extern "C" int ror_dev_asked(int *kind, int *value)
{
    std::vector<ror::DevAsk> &asks = ror::g_opt.asks;
    for (size_t i = 0; i < asks.size(); i++)
        if (asks[i].at <= ror::g_vsyncs) {
            *kind = asks[i].kind;
            *value = asks[i].value;
            asks.erase(asks.begin() + i);
            return 1;
        }
    return 0;
}

extern "C" int ror_file_exists(const char *path)
{
    const int fd = ror::vfs_open(path, 1);
    if (fd >= 0)
        ror::vfs_close(fd);
    return fd >= 0;
}

extern "C" void ror_notice(const char *text)
{
    ror::g_notice = ror_text(text);
    ror::g_notice_end = ror::g_vsyncs + 130;
    ror::log("notice: %s", text);
}
