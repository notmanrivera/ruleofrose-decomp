// The game's texts that say which button to press ("press the X button"),
// with the key instead while it is the keyboard that is used. The menus'
// pictures are changed by keycaps.cpp, under the same setting (--prompts).
#include "enhance.h"
#include "runtime.h"

#include <string.h>

#include <map>
#include <regex>

namespace ror {

namespace {

struct Words { const char *code, *right, *left, *middle, *wheel, *move; };
const Words kWords[] = {        // as they go in place of a button's name
    {"en", "right mouse", "left mouse", "middle mouse", "mouse wheel", "movement keys"},
    {"es", "derecho", "izquierdo", "central", "rueda", "teclas de moverse"},
    {"fr", "souris droite", "souris gauche", "souris centre", "molette", ""},
    {"de", "rechte Maus", "linke Maus", "mittlere Maus", "Mausrad", ""},
    {"it", "destro", "sinistro", "centrale", "rotella", ""},
};

const std::string GAP = "((?: |#n|#L|#X[0-9]+)+)";      // between two words, a line's end too

const struct Button { const char *name; uint32_t bit; } kButtons[] = {
    {"\x81~", 0x4000}, {"X", 0x4000}, {"\x81\x9B", 0x2000}, {"\x81\xA2", 0x1000}, {"\x81\xA0", 0x8000},
    {"R1", 0x0800}, {"L1", 0x0400}, {"R2", 0x0200}, {"L2", 0x0200}, {"SELECT", 0x0001}, {"START", 0x0008},
};

}

std::string text_keys(const std::string &text, const char *language)
{
    const Words *w = kWords;
    for (const Words &k : kWords)
        if (!strcmp(k.code, language))
            w = &k;
    const bool english = w == kWords, spanish = w == kWords + 1;
    const char *const kBefore = spanish ? "bot\xA3n" : !strcmp(w->code, "fr") ? "touche" : !strcmp(w->code, "it") ? "tasto" : "";
    std::string out = text;
    for (const Button &b : kButtons) {
        // the square is used in play, for Brown, and on the map, to look closer
        bool map = false;
        for (const char *word : {"Maps", "mapas", "cartes", "Karten", "mappe"})
            map = map || (b.bit == 0x8000 && text.find(word) != text.npos);
        const std::string label = key_word(b.bit, map ? ROR_SCREEN_MAP : ROR_SCREEN_PLAY);
        if (label.empty())
            continue;
        const bool wheel = label == "@W", mouse = label[0] == '@' && !wheel;
        const std::string word = wheel ? w->wheel : !mouse ? label : label == "@R" ? w->right : label == "@L" ? w->left : w->middle;
        if (english) {
            out = std::regex_replace(out, std::regex(std::string(b.name) + " *" + GAP + "button"), word + (wheel ? "" : mouse ? "$1button" : "$1key"));
        } else if (*kBefore) {
            const std::string key = std::string(kBefore) + GAP + b.name;
            if (spanish && !mouse)
                out = std::regex_replace(out, std::regex("el" + GAP + key), wheel ? "la$1" + word : "la$1tecla$2" + word);
            out = std::regex_replace(out, std::regex(key), std::string(kBefore) + "$1" + word);
        } else {
            out = std::regex_replace(out, std::regex(std::string(b.name) + "-Taste"), word + (wheel ? "" : mouse ? "taste" : "-Taste"));
        }
    }
    if (english)
        out = std::regex_replace(out, std::regex("left analog stick"), w->move);
    if (spanish && out.find("joystick") != out.npos) {
        out = std::regex_replace(out, std::regex("el" + GAP + "joystick anal\xA3gico"), std::string("las$1") + w->move);
        out = std::regex_replace(out, std::regex(GAP + "con izquierdo"), "");
        out = std::regex_replace(out, std::regex("izquierdo#n"), "");
    }
    return out;
}

// Whether it names a button at all: most texts do not. The port's own have
// no codes, and say the keys already.
bool text_has_button(const std::string &text)
{
    if (text.find('#') == text.npos)
        return false;
    if (text.find("analog") != text.npos || text.find("anal\xA3gico") != text.npos)
        return true;
    for (const Button &b : kButtons)
        for (size_t at = 0; (at = text.find(b.name, at)) != text.npos; at++)
            if (b.name[0] != 'X' || (text.compare(at + 1, 7, " button") == 0 && (at < 2 || text[at - 1] == ' ' || text.compare(at - 2, 2, "#n") == 0)))
                return true;
    return false;
}

}  // namespace ror
