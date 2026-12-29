// The optional changes' values: --improve NAME[=VALUE],... and --settings FILE.
#include "enhance.h"
#include "runtime.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

namespace ror {

// On a PS Vita the graphics card has a filter of its own, faster than the GS's; 2: the GS's.
#ifdef __vita__
enum { CARD_MOST = 2 };
#else
enum { CARD_MOST = 1 };
#endif

#ifdef __vita__
constexpr float kGrain = 0.5f;      // its small screen, seen from near, shows the noise more (the owner's choice, on a console)
#else
constexpr float kGrain = 1;
#endif
constexpr EnhanceEntry kEnhance[] = {
    {"getup", &RorEnhance::getup, 1, 2.5f, 1, 4, 0.5f, "Quick getting up", "speed of getting up after a fall"},
    {"mercy", &RorEnhance::mercy, 0, 60, 0, 600, 15, "Safe after a fall", "frames (30 a second) without damage after getting up"},
    {"swing", &RorEnhance::swing, 1, 1.5f, 1, 3, 0.25f, "Faster blows", "speed of a blow"},
    {"reach", &RorEnhance::reach, 1, 1.5f, 1, 4, 0.25f, "Longer blows", "size of what a blow hits"},
    {"cancel", &RorEnhance::cancel, 0, 1, 0, 1, 0, "Blows can be stopped", "let go of R1 early to stop a blow"},
    {"aim", &RorEnhance::aim, 0, 1, 0, 1, 0, "Straight revolver", "the revolver shoots straight"},
    {"dodge", &RorEnhance::dodge, 0, 1, 0, 1, 0, "Dodge", "a quick step: circle with R1 held, or its key"},
    {"boss", &RorEnhance::boss, 1, 2, 1, 10, 0.5f, "Shorter boss fights", "damage to bosses"},
    {"brown", &RorEnhance::brown, 0, 100, 0, 1000, 50, "Brown fights", "what a bite of Brown takes; it also stops the foe"},
    {"stay", &RorEnhance::stay, 0, 1, 0, 1, 1, "Foes stay down", "the ones you beat do not come back until the story moves on"},
    {"menu", &RorEnhance::menu, 0, 1, 0, 1, 0, "Quicker item menu", "item menu: a usable action first, wraps, shows it in yellow"},
    {"quicksave", &RorEnhance::quicksave, 0, 1, 0, 1, 0, "Quick save", "F5 saves anywhere, F9 goes back there"},
    {"autosave", &RorEnhance::autosave, 0, 1, 0, 1, 0, "Saves by itself", "in each room, and when the story moves on"},
    {"retry", &RorEnhance::retry, 0, 1, 0, 1, 0, "Try again", "after her death, back to the last quick or own save"},
    {"space", &RorEnhance::space, 0, 1, 0, 1, 1, "Never too full", "what does not fit goes to the storage by itself"},
    {"sort", &RorEnhance::sort, 0, 1, 0, 1, 1, "Tidy items", "the item menu keeps weapons, food and keys together"},
    {"weapons", &RorEnhance::weapons, 0, 1, 0, 1, 0, "Quick weapons", "L3, or its key, takes the next weapon"},
    {"map", &RorEnhance::map, 0, 1, 0, 1, 0, "Map always at hand", "Select opens the map without carrying it"},
    {"marks", &RorEnhance::marks, 0, 1, 0, 1, 0, "Doors on the map", "the map marks the doors: open, locked, not tried yet"},
    {"goal", &RorEnhance::goal, 0, 1, 0, 1, 0, "What to do now", "a line on the map says what the story waits for"},
    {"find", &RorEnhance::find, 0, 1, 0, 1, 0, "Clearer trail", "Brown leaves prints, does not get stuck and comes when called"},
    {"touch", &RorEnhance::touch, 0, 35, 0, 100, 5, "Doors from farther", "farther reach for doors and things"},
    {"camera", &RorEnhance::camera, 0, 1, 0, 1, 0, "Camera of your own", "right stick or mouse: turn the camera; L2, R2 or C gives it back"},
    {"sign", &RorEnhance::sign, 0, 1, 0, 1, 0, "Sign for doors and things", "a key shows when something would answer it"},
    {"skip", &RorEnhance::skip, 0, 1, 0, 1, 0, "Fast scenes", "hold R3, or its key, to run scenes and films fast"},
    {"doors", &RorEnhance::doors, 0, 1, 0, 1, 0, "Quicker doors", "going from room to room takes a moment"},
    {"music", &RorEnhance::music, 1, 1, 0, 2, 0.25f, "Music", "loudness of the music"},
    {"voices", &RorEnhance::voices, 1, 1, 0, 2, 0.25f, "Voices", "loudness of the voices, not in films"},
    {"effects", &RorEnhance::effects, 1, 1, 0, 2, 0.25f, "Sounds", "loudness of steps, doors, blows and the rest"},
    {"grain", &RorEnhance::grain, kGrain, 1, 0, 1, 0.25f, "Film grain", "the noise over the picture; 0 takes it away"},
    {"finegrain", &RorEnhance::finegrain, 0, 1, 0, 1, 1, "Fine grain", "remaster: the grain small and soft, as film has it; the graphics card draws it"},
    {"resolution", &RorEnhance::resolution, 1, 2, 1, 4, 1, "Sharper picture", "drawn by the graphics card, so many times the original size"},
    {"card", &RorEnhance::card, 0, 1, 0, CARD_MOST, 1, "Lighter drawing", "the graphics card draws the original size too: for slow processors"},
    {"glows", &RorEnhance::glows, 0, 1, 0, 1, 0, "Whole glows", "the glow of a candle no longer cuts the one behind it"},
    {"letters", &RorEnhance::letters, 0, 1, 0, 1, 1, "Smooth letters", "texts without squares; needs the sharper picture"},
    {"shade", &RorEnhance::shade, 0, 0.5f, 0, 1, 0.25f, "Shade behind texts", "darkens behind the words; needs the smooth letters"},
    {"hide", &RorEnhance::hide, 0, 1, 0, 99, 1, "Hidden things move", "food, coins, films and the like trade places: each number, another way"},
    {"dress", &RorEnhance::dress, 0, 1, 0, 5, 1, "Jennifer's dress", "changes at the next door, where the story allows it"},
    {"coat", &RorEnhance::coat, 0, 1, 0, 4, 1, "Brown's costume", "changes at the next door, where the story allows it"},
    {"feats", &RorEnhance::feats, 0, 1, 0, 1, 0, "Achievements", "kept on this machine; the menu lists them"},
    {"fingers", &RorEnhance::fingers, 0, 1, 0, 1, 0, "Touch screen", "slide to choose, tap to confirm, two fingers cancel, three open this menu"},
    {"rest", &RorEnhance::rest, 0, 1, 0, 1, 0, "Wait when hidden", "the game stands still while its window is minimised"},
    {"dev", &RorEnhance::dev, 0, 1, 0, 1, 0, "Test tools", "rooms, things and the story's step at will: they can break a game"},
    {"photo", &RorEnhance::photo, 0, 1, 0, 1, 0, "Photo mode", "P stops the game and frees the camera; also below"},
    {"captions", &RorEnhance::captions, 0, 1, 0, 1, 0, "Sounds in words", "what is heard and from which side"},
    {"smooth", &RorEnhance::smooth, 0, 1, 0, 1, 1, "60 pictures", "twice as many pictures a second; the game itself goes as always"},
    {"wide", &RorEnhance::wide, 0, 1, 0, 1, 1, "Wide screen", "sees more to the sides, for a 16:9 screen; films stay as they are"},
    {"bright", &RorEnhance::bright, 1, 1, 1, 2, 0.25f, "Brighter picture", "lifts the dark parts of the picture"},
    {"textures", &RorEnhance::textures, 0, 1, 0, 1, 1, "Restored textures", "remaster: larger ones, from the textures folder"},
    {"models", &RorEnhance::models, 0, 1, 0, 1, 1, "Better models", "remaster: furniture at the next room, Jennifer at the next start"},
    {"corners", &RorEnhance::corners, 0, 0.5f, 0, 1, 0.25f, "Shade in corners", "remaster: soft shade where things meet; the graphics card draws it"},
    {"vignette", &RorEnhance::vignette, 0, 0.25f, 0, 1, 0.25f, "Dark edges", "remaster: the scene darker towards the edges of the picture"},
    {"colour", &RorEnhance::colour, 0, 0.5f, 0, 1, 0.25f, "Film colours", "remaster: cool shadows, warm lights, more contrast"},
    {"hurt", &RorEnhance::hurt, 1, 1, 0, 4, 0.25f, nullptr, "damage she takes"},
    {"strike", &RorEnhance::strike, 1, 1, 0.1f, 10, 0.25f, nullptr, "damage she deals"},
};

static constexpr RorEnhance original()
{
    RorEnhance all{};
    for (const EnhanceEntry &e : kEnhance)
        all.*e.value = e.off;
    return all;
}
static constexpr RorEnhance kOriginal = original();
const int kEnhanceCount = sizeof kEnhance / sizeof *kEnhance;

}
// Constant data: the options are read before the constructors run.
extern "C" {
RorEnhance g_enhance = ror::kOriginal;
}
namespace ror {
namespace {
const struct Level { const char *name; float hurt, strike, boss; } kLevels[] = {
    {"story", 0.5f, 1.5f, 2}, {"original", 1, 1, 1}, {"nightmare", 1.75f, 0.75f, 1}};
char g_settings[512] = "ror-settings.txt";     // no std::string: read before the constructors
bool g_settings_given;
}

bool enhance_is_level(const char *name)
{
    for (const Level &l : kLevels)
        if (!strcmp(l.name, name))
            return g_enhance.hurt == l.hurt && g_enhance.strike == l.strike;
    return false;
}

bool enhance_set(const std::string &item, std::string &err)
{
    const size_t eq = item.find('=');
    const std::string name = item.substr(0, eq);
    if ((name == "all" || name == "none") && eq == std::string::npos) {
        for (const EnhanceEntry &e : kEnhance)
            if (name == "none" || (e.value != &RorEnhance::dress && e.value != &RorEnhance::coat && e.value != &RorEnhance::hide && e.value != &RorEnhance::dev
                && e.value != &RorEnhance::textures && e.value != &RorEnhance::models && e.value != &RorEnhance::finegrain && e.value != &RorEnhance::corners && e.value != &RorEnhance::vignette && e.value != &RorEnhance::colour))    // those are for who asks for them
                g_enhance.*e.value = name == "all" ? e.on : e.off;
        return true;
    }
    if (name == "look") {           // the remaster's four at once
        const bool on = item == "look=remaster";
        if (!on && item != "look=original") {
            err = "look is original or remaster";
            return false;
        }
        for (const EnhanceEntry &e : kEnhance)
            if (e.value == &RorEnhance::finegrain || e.value == &RorEnhance::corners || e.value == &RorEnhance::vignette || e.value == &RorEnhance::colour)
                g_enhance.*e.value = on ? e.on : e.off;
        return true;
    }
    if (name == "difficulty") {
        for (const Level &l : kLevels)
            if (eq != std::string::npos && item.compare(eq + 1, std::string::npos, l.name) == 0) {
                g_enhance.hurt = l.hurt;
                g_enhance.strike = l.strike;
                g_enhance.boss = l.boss;
                return true;
            }
        err = "difficulty is story, original or nightmare";
        return false;
    }
    for (const EnhanceEntry &e : kEnhance) {
        if (name != e.name)
            continue;
        float v = e.on;
        if (eq != std::string::npos) {
            const std::string text = item.substr(eq + 1);
            char *end;
            if (text == "off") {
                v = e.off;
            } else if (text != "on") {
                v = strtof(text.c_str(), &end);
                if (text.empty() || *end || !isfinite(v) || v < e.min || v > e.max) {
                    char range[64];
                    snprintf(range, sizeof range, " (%g to %g, on or off)", e.min, e.max);
                    err = "bad value for " + name + ": " + text + range;
                    return false;
                }
            }
        }
        g_enhance.*e.value = v;
        return true;
    }
    err = "no improvement called " + name;
    return false;
}

bool enhance_list(const std::string &list, std::string &err)
{
    for (size_t at = 0; at <= list.size();) {
        size_t comma = list.find(',', at);
        if (comma == std::string::npos)
            comma = list.size();
        if (comma > at && !enhance_set(list.substr(at, comma - at), err))
            return false;
        at = comma + 1;
    }
    return true;
}

static RorEnhance g_next;            // of enhance_at_start's
static bool g_playing;

bool enhance_at_start(const EnhanceEntry &e)
{
    static float RorEnhance::*const all[] = {&RorEnhance::resolution, &RorEnhance::card, &RorEnhance::letters, &RorEnhance::smooth, &RorEnhance::wide,
        &RorEnhance::textures, &RorEnhance::models, &RorEnhance::finegrain, &RorEnhance::corners, &RorEnhance::vignette, &RorEnhance::colour};
    for (float RorEnhance::*v : all)
        if (e.value == v)
            return true;
    return false;
}

void enhance_playing()
{
    g_next = g_enhance;
    g_playing = true;
}

float &enhance_shown(const EnhanceEntry &e)
{
    RorEnhance &of = g_playing && enhance_at_start(e) ? g_next : g_enhance;     // in one expression GCC gives a copy
    return of.*e.value;
}

bool enhance_waiting()
{
    for (const EnhanceEntry &e : kEnhance)
        if (enhance_shown(e) != g_enhance.*e.value)
            return true;
    return false;
}

// What makes it look and feel right on a PC, and changes neither how hard the
// game is nor its story; nothing that needs files of the player's own making.
static const struct { float RorEnhance::*value; float is; } kRecommended[] = {{&RorEnhance::wide, 1}, {&RorEnhance::resolution, 2},
    {&RorEnhance::smooth, 1}, {&RorEnhance::letters, 1}, {&RorEnhance::quicksave, 1}, {&RorEnhance::skip, 1}};

static float preset_value(int which, const EnhanceEntry &e)
{
    if (which == PRESET_RECOMMENDED)
        for (const auto &r : kRecommended)
            if (r.value == e.value)
                return r.is;
    return e.off;
}
void enhance_preset(int which)
{
    for (const EnhanceEntry &e : kEnhance)
        enhance_shown(e) = preset_value(which, e);
}
bool enhance_is_preset(int which)
{
    for (const EnhanceEntry &e : kEnhance)
        if (enhance_shown(e) != preset_value(which, e))
            return false;
    return true;
}

// One name=value a line; # starts a comment.
bool enhance_file(const std::string &path, std::string &err)
{
    FILE *f = fopen(path.c_str(), "r");
    if (!f) {
        err = path + ": cannot be read";
        return false;
    }
    snprintf(g_settings, sizeof g_settings, "%s", path.c_str());
    g_settings_given = true;
    char line[256];
    bool ok = true;
    for (int no = 1; ok && fgets(line, sizeof line, f); no++) {
        std::string item;
        for (const char *p = line; *p && *p != '#'; p++)
            if (!strchr(" \t\r\n", *p))
                item += *p;
        const size_t eq = item.find('=');
        const std::string to = eq == std::string::npos ? "" : item.substr(eq + 1);
        if (item.compare(0, 5, "keys=") == 0)
            ok = keys_profile(to, err);
        else if (item.compare(0, 8, "prompts=") == 0)
            ok = prompts_set(to, err);
        else if (item.compare(0, 4, "key.") == 0 && eq != std::string::npos)
            ok = keys_set(item.substr(4, eq - 4), to, err);
        else if (!item.empty())
            ok = enhance_set(item, err);
        if (!ok) {
            err = path + ":" + std::to_string(no) + ": " + err;
        }
    }
    fclose(f);
    return ok;
}

void settings_default(std::string &err)
{
    FILE *f = g_settings_given ? nullptr : fopen(g_settings, "r");
    if (!f)
        return;
    fclose(f);
    enhance_file(std::string(g_settings), err);
}

static std::vector<std::string> settings_lines()
{
    std::vector<std::string> lines;
    if (FILE *f = fopen(g_settings, "r")) {
        char line[256];
        while (fgets(line, sizeof line, f)) {
            lines.push_back(line);
            while (!lines.back().empty() && strchr("\r\n", lines.back().back()))
                lines.back().pop_back();
        }
        fclose(f);
    }
    return lines;
}

static std::string settings_name(const std::string &line)
{
    std::string name;
    for (char c : line) {
        if (c == '=' || c == '#')
            break;
        if (c != ' ' && c != '\t')
            name += c;
    }
    return name;
}

void settings_keys()
{
    std::string err;
    for (const std::string &line : settings_lines()) {
        const std::string name = settings_name(line);
        const size_t eq = line.find('=');
        if (name.compare(0, 4, "key.") || eq == std::string::npos)
            continue;
        std::string to = line.substr(eq + 1, line.find('#', eq) - eq - 1);
        while (!to.empty() && to.back() == ' ')
            to.pop_back();
        keys_set(name.substr(4), to, err);
    }
}

// The other lines (comments, keys) stay as they are, after the new ones.
void settings_save()
{
    std::string out;
    char line[96];
    for (const EnhanceEntry &e : kEnhance) {
        snprintf(line, sizeof line, "%s=%g\n", e.name, enhance_shown(e));
        out += line;
    }
    out += std::string("keys=") + keys_now() + "\nprompts=" + prompts_now() + "\n";
    for (const std::string &old : settings_lines()) {
        const std::string name = settings_name(old);
        bool ours = name == "keys" || name == "prompts" || name == "all" || name == "none" || name == "difficulty" || name == "look";
        for (const EnhanceEntry &e : kEnhance)
            ours |= name == e.name;
        if (!ours)
            out += old + "\n";
    }
    FILE *f = fopen(g_settings, "w");
    if (!f || fwrite(out.data(), 1, out.size(), f) != out.size())
        log("settings: %s cannot be written", g_settings);
    else
        log("settings: written to %s", g_settings);
    if (f)
        fclose(f);
}

void enhance_report()
{
    std::string on;
    for (const EnhanceEntry &e : kEnhance) {
        if (g_enhance.*e.value == e.off)
            continue;
        char buf[64];
        snprintf(buf, sizeof buf, " %s=%g", e.name, g_enhance.*e.value);
        on += buf;
    }
    if (!on.empty())
        log("improvements:%s", on.c_str());
}

void enhance_help(FILE *f)
{
    fprintf(f, "    %-10s story, original or nightmare: sets hurt, strike and boss\n", "difficulty");
    fprintf(f, "    %-10s original or remaster: sets finegrain, corners, vignette and colour\n", "look");
    for (const EnhanceEntry &e : kEnhance)
        fprintf(f, "    %-10s %s (on = %g, off = %g)\n", e.name, e.text, e.on, e.off);
}

}  // namespace ror
