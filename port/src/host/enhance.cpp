// The optional changes' values: --improve NAME[=VALUE],... and --settings FILE.
#include "enhance.h"
#include "runtime.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constant data: the options are read before the other constructors run.
extern "C" {
RorEnhance g_enhance = {1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f};
}

namespace ror {

namespace {
struct Entry {
    const char *name;
    float RorEnhance::*value;
    float off, on, min, max;        // on: what the bare name and "all" set
    const char *text;
};
const Entry kEntries[] = {
    {"getup", &RorEnhance::getup, 1, 2.5f, 1, 4, "speed of getting up after a fall"},
    {"mercy", &RorEnhance::mercy, 0, 60, 0, 600, "frames (30 a second) without damage after getting up"},
    {"swing", &RorEnhance::swing, 1, 1.5f, 1, 3, "speed of a blow"},
    {"reach", &RorEnhance::reach, 1, 1.5f, 1, 4, "size of what a blow hits"},
    {"cancel", &RorEnhance::cancel, 0, 1, 0, 1, "let go of R1 early to stop a blow"},
    {"aim", &RorEnhance::aim, 0, 1, 0, 1, "the revolver shoots straight"},
    {"boss", &RorEnhance::boss, 1, 2, 1, 10, "damage to bosses"},
    {"menu", &RorEnhance::menu, 0, 1, 0, 1, "item menu: starts on a usable action, wraps"},
    {"map", &RorEnhance::map, 0, 1, 0, 1, "Select opens the map without carrying it"},
    {"touch", &RorEnhance::touch, 0, 35, 0, 100, "farther reach for doors and things"},
    {"hurt", &RorEnhance::hurt, 1, 1, 0, 4, "damage she takes"},
    {"strike", &RorEnhance::strike, 1, 1, 0.1f, 10, "damage she deals"},
    {"skip", &RorEnhance::skip, 0, 1, 0, 1, "hold R3, or its key, to run scenes and films fast"},
    {"dodge", &RorEnhance::dodge, 0, 1, 0, 1, "a quick step: circle with R1 held, or its key"},
};
}

bool enhance_set(const std::string &item, std::string &err)
{
    const size_t eq = item.find('=');
    const std::string name = item.substr(0, eq);
    if (name == "all" && eq == std::string::npos) {
        for (const Entry &e : kEntries)
            g_enhance.*e.value = e.on;
        return true;
    }
    if (name == "difficulty") {
        static const struct { const char *name; float hurt, strike, boss; } kLevels[] = {
            {"story", 0.5f, 1.5f, 2}, {"original", 1, 1, 1}, {"nightmare", 1.75f, 0.75f, 1}};
        for (const auto &l : kLevels)
            if (eq != std::string::npos && item.compare(eq + 1, std::string::npos, l.name) == 0) {
                g_enhance.hurt = l.hurt;
                g_enhance.strike = l.strike;
                g_enhance.boss = l.boss;
                return true;
            }
        err = "difficulty is story, original or nightmare";
        return false;
    }
    for (const Entry &e : kEntries) {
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

// One name=value a line; # starts a comment.
bool enhance_file(const std::string &path, std::string &err)
{
    FILE *f = fopen(path.c_str(), "r");
    if (!f) {
        err = path + ": cannot be read";
        return false;
    }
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

void enhance_report()
{
    std::string on;
    for (const Entry &e : kEntries) {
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
    for (const Entry &e : kEntries)
        fprintf(f, "    %-10s %s (on = %g, off = %g)\n", e.name, e.text, e.on, e.off);
}

}  // namespace ror
