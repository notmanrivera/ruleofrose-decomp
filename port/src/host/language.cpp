// The game's texts in another language, for `--text`. The US game has them in
// English, in its executable and in the files of the disc. The European one
// has the same texts, in the same places and order, in five languages: with
// both discs the texts of one are paired with those of the other, and what
// the game is about to show is changed for its pair. Nothing of either is in
// this repository; the pairs are kept beside the memory card's files, as
// plain text, which also serves for a translation made by hand.
#include "runtime.h"
#include "../enhance.h"
#include "words_es.h"

#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <map>
#include <set>
#include <unordered_map>

namespace ror {

namespace {

typedef std::vector<uint8_t> Bytes;
struct Text { uint32_t at; std::string s; };

struct File { std::string first; Bytes second; uint32_t at; };

struct Language { const char *code, *folder, *table; int room; const char *item, *title, *suffix; };
// `table`: how its list of the menus' texts begins. `room`: which of the five
// names of a room. The others: how its menu pictures' files are named.
const Language kLanguages[] = {
    {"en", "ENG", "english", -1, "U", "US", "us"}, {"fr", "FRE", "french", 0, "F", "FR", "fe"},
    {"de", "GER", "german", 1, "G", "GE", "ge"}, {"es", "SPA", "spanish", 2, "S", "SP", "sp"},
    {"it", "ITA", "italian", 3, "I", "IT", "it"},
};

// The font's places for the half-width Japanese letters, 0xA0-0xDF, which the
// US game never writes, hold the letters it lacks (ror_letters).
const char *const kLetters[64] = {
    "á", "é", "í", "ó", "ú", "ü", "ñ", "¿", "¡", "ç", "ã", "õ", "â", "ê", "ô", "à",
    "è", "ì", "ò", "ù", "ä", "ö", "ß", "î", "ï", "û", "ë", "œ", "ª", "º", "«", "»",
    "Á", "É", "Í", "Ó", "Ú", "Ü", "Ñ", "Ç", "Ã", "Õ", "Â", "Ê", "Ô", "À", "È", "Ù",
    "Ä", "Ö", "Î", "Û", "Ë", "Œ", "Ì", "Ò", "°", "", "", "", "", "", "", "",
};

std::unordered_map<std::string, std::string> g_pairs;       // the bytes in the game: those to show
std::unordered_map<std::string, std::string> g_loose;       // the same without spaces, signs and line ends
std::unordered_map<std::string, std::string> g_missed;      // asked for and not found
bool g_on;
std::string g_language = "en";
std::set<std::string> g_keyed;      // the texts with keys in them; the callers hold on to them

uint32_t word(const Bytes &d, size_t at)
{
    uint32_t v = 0;
    if (at + 4 <= d.size())
        memcpy(&v, &d[at], 4);
    return v;
}
std::string text_at(const Bytes &d, size_t at)
{
    std::string s;
    while (at < d.size() && d[at])
        s += (char)d[at++];
    return s;
}

// The files of a pack (docs/formats/rpk.md).
std::vector<File> unpack(const Bytes &d)
{
    std::vector<File> out;
    if (d.size() < 0x20 || memcmp(d.data(), "RTPK", 4) != 0)
        return out;
    const uint32_t flags = word(d, 8) >> 16, align = std::max(1u, word(d, 12) & 0xFFFF), n = word(d, 12) >> 16;
    size_t p = 0x20;
    const size_t sizes = p;
    p += flags & 1 ? 4 * n : 0;
    const size_t offsets = p;
    p += flags & 2 ? 4 * n : 0;
    size_t name = p, next = (p + (flags & 0x8000 ? word(d, 16) : 0) + align - 1) / align * align;
    for (uint32_t k = 0; k < n; k++) {
        const size_t at = flags & 2 ? word(d, offsets + 4 * k) : next;
        size_t size = flags & 1 ? word(d, sizes + 4 * k) : (k + 1 < n && flags & 2 ? word(d, offsets + 4 * k + 4) : d.size()) - at;
        std::string s;
        if (flags & 0x8000) {
            s = text_at(d, name);
            name += s.size() + 1;
        }
        if (at > d.size() || size > d.size() - at)
            size = at > d.size() ? 0 : d.size() - at;
        out.push_back({s, size ? Bytes(d.begin() + at, d.begin() + at + size) : Bytes(), (uint32_t)at});
        next = (at + size + align - 1) / align * align;
    }
    return out;
}

// UTF-8, as the European disc and the files of pairs have it, to the bytes
// the game's font will have it at.
std::string to_game(const std::string &s)
{
    static std::map<std::string, char> letters;
    if (letters.empty()) {
        for (int k = 0; k < 64; k++)
            if (kLetters[k][0])
                letters[kLetters[k]] = (char)(0xA0 + k);
        letters["’"] = letters["‘"] = '\'';
        letters["“"] = letters["”"] = letters["„"] = '"';
        letters["＊"] = '*';
        letters["–"] = letters["—"] = '-';
        letters["\xC2\xA0"] = ' ';
    }
    std::string out;
    for (size_t k = 0; k < s.size();) {
        const uint8_t c = (uint8_t)s[k];
        const size_t n = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
        const std::string one = s.substr(k, n);
        k += n;
        if (one == "×" || one == "÷")               // the pad's buttons; the second is the European font's
            out += "\x81~";
        else if (one == "○" || one == "@")
            out += "\x81\x9B";
        else if (one == "△" || one == "¶")
            out += "\x81\xA2";
        else if (one == "□" || one == "¬")
            out += "\x81\xA0";
        else if (n == 1)
            out += one;
        else if (one == "…")
            out += "...";
        else if (letters.count(one))
            out += letters[one];
        else
            out += '?';
    }
    return out;
}

std::string loose(const std::string &s)
{
    std::string out;
    for (size_t k = 0; k < s.size(); k++) {
        const uint8_t c = (uint8_t)s[k];
        if ((c >= 0x81 && c < 0xA0) || (c >= 0xE0 && c < 0xF0)) {
            k++;
        } else if (c == '#' && k + 1 < s.size()) {
            k++;                                    // a code: its letter, and numbers
            if (s[k] != 'n' && s[k] != '#')
                out += '#', out += s[k];
            while (k + 1 < s.size() && s[k] >= 'A' && s[k + 1] >= '0' && s[k + 1] <= '9')
                k++;
        } else if (c >= '0' && c <= '9') {
            out += (char)c;
        } else if ((c | 32) >= 'a' && (c | 32) <= 'z') {
            out += (char)(c | 32);
        }
    }
    return out;
}

std::vector<std::string> cut(const std::string &s, const char *at)
{
    std::vector<std::string> out;
    for (size_t k = 0, next; k <= s.size(); k = next + strlen(at)) {
        next = std::min(s.find(at, k), s.size());
        out.push_back(s.substr(k, next - k));
    }
    return out;
}

// The line of help under a menu: its words go beside the pictures of the
// buttons, which the European game has somewhere else.
std::string beside_buttons(const std::string &from, const std::string &to)
{
    if (from.find("#n") != std::string::npos || to.find("#n") != std::string::npos)
        return to;
    const auto a = cut(from, "#X"), b = cut(to, "#X");
    auto place = [](const std::string &s) { size_t n = 0; while (n < s.size() && s[n] >= '0' && s[n] <= '9') n++; return n; };
    auto word = [&](const std::string &s) { return s.substr(s.find_first_not_of(' ', place(s))); };
    std::string out = b[0];
    if (a.size() == b.size() && a.size() > 2) {
        for (size_t k = 1; k < b.size(); k++)
            out += "#X" + a[k].substr(0, place(a[k])) + b[k].substr(place(b[k]));
        return out;
    }
    if (a.size() == 1 && b.size() == 3 && from.find("      ") != std::string::npos)
        return out + "#X174" + word(b[1]) + "#X295" + word(b[2]);
    if (a.size() == 1 && b.size() == 1) {       // one word: at the place of the US one
        auto lead = [](const std::string &s) {
            size_t n = 0;
            while (s[n] == ' ' || (s[n] == '#' && s[n + 1] == 'L'))
                n += s[n] == ' ' ? 1 : 2;
            return n;
        };
        return from.substr(0, lead(from)) + to.substr(lead(to));
    }
    return to;
}

void pair(const std::string &from, std::string to)
{
    if (from.empty() || to.empty() || from == to)
        return;
    const auto a = cut(from, "#0#0"), b = cut(to, "#0#0");      // things to choose from
    if (a.size() == b.size() && a.size() > 2)
        for (size_t k = 0; k < a.size(); k++)
            pair(a[k], b[k]);
    to = beside_buttons(from, to);
    auto ends = [](const std::string &s) { return s.size() > 2 && s.compare(s.size() - 2, 2, "##") == 0; };
    if (ends(to) && !ends(from))                // the end of the message
        to.resize(to.size() - 2);
    g_pairs.insert({from, to});
    const std::string l = loose(from);
    if (l.size() > 3)
        g_loose.insert({l, to});
}

std::vector<Text> texts(const Bytes &d, size_t from)
{
    std::vector<Text> out;
    for (size_t k = from; k < d.size();) {
        if (!d[k]) {
            k++;
            continue;
        }
        const std::string s = text_at(d, k);
        bool plain = s.size() >= 4;
        for (char c : s)
            plain = plain && (uint8_t)c >= 0x20;
        if (plain)
            out.push_back({(uint32_t)k, s});
        k += s.size() + 1;
    }
    return out;
}

// What stays the same in a translation: its codes, but for line ends.
std::string codes(const std::string &s)
{
    std::string out;
    for (size_t k = 0; k + 1 < s.size(); k++)
        if (s[k] == '#') {
            k++;
            if (s[k] != 'n' && s[k] != '#')
                out += s[k];
        }
    return out;
}

// Something to read, not a name of the scripts or a piece of their code.
bool reads(const std::string &s)
{
    size_t good = 0, spaces = std::count(s.begin(), s.end(), ' ');
    for (char c : s)
        good += (uint8_t)(c | 32) >= 'a' && (uint8_t)(c | 32) <= 'z';
    return good * 2 >= s.size() - spaces && s.find('_') == std::string::npos && (s.find(' ') != std::string::npos || s.find('#') != std::string::npos);
}

// Two versions of a file: the longest way to walk both lists together, where
// a text equal in both weighs most, and one with the same codes some.
void pair_lists(const std::vector<Text> &a, const std::vector<Text> &b)
{
    const size_t n = a.size(), m = b.size();
    std::vector<std::string> ca(n), cb(m);
    for (size_t i = 0; i < n; i++)
        ca[i] = codes(a[i].s);
    for (size_t j = 0; j < m; j++)
        cb[j] = codes(b[j].s);
    auto worth = [&](size_t i, size_t j) {
        if (a[i].s == b[j].s)
            return 12;
        const double la = a[i].s.size(), lb = b[j].s.size();
        const int size = la < lb * 2.5 + 8 && lb < la * 2.5 + 8 ? 2 : -6;
        return (ca[i] == cb[j] ? ca[i].empty() ? 1 : 6 : ca[i].empty() != cb[j].empty() ? -4 : 1) + size;
    };
    std::vector<int> best((n + 1) * (m + 1));
    auto at = [&](size_t i, size_t j) -> int & { return best[i * (m + 1) + j]; };
    for (size_t i = n; i-- > 0;)
        for (size_t j = m; j-- > 0;)
            at(i, j) = std::max({at(i + 1, j), at(i, j + 1), at(i + 1, j + 1) + worth(i, j)});
    for (size_t i = 0, j = 0; i < n && j < m;) {
        const int here = at(i, j);
        if (here == at(i + 1, j + 1) + worth(i, j)) {
            if (reads(a[i].s) && reads(b[j].s))
                pair(a[i].s, to_game(b[j].s));
            i++, j++;
        } else if (here == at(i + 1, j)) {
            i++;
        } else {
            j++;
        }
    }
}

void pair_script(const Bytes &a, const Bytes &b)
{
    if (a.size() > 0x30 && b.size() > 0x30 && !memcmp(a.data(), "ELFR101", 7) && !memcmp(b.data(), "ELFR101", 7))
        pair_lists(texts(a, word(a, 0x14)), texts(b, word(b, 0x14)));
}

// The texts the executables know by number.
void pair_numbers(const Bytes &elf, const Language &to)
{
    enum { TEXTS = 468 };
    static const uint32_t kTable = 0x298FE8;                // g_msgSystemTextTable
    const uint32_t head = word(elf, 28), offset = word(elf, head + 4), base = word(elf, head + 8);
    const std::string mark = std::string("-- ") + to.table + " --";
    const auto found = std::search(elf.begin(), elf.end(), mark.begin(), mark.end());
    if (found == elf.end())
        return;
    size_t first = found - elf.begin();
    while (first && elf[first - 1])
        first--;
    const uint32_t where = (uint32_t)first - offset + base;
    for (size_t p = 0; p + 4 * TEXTS <= elf.size(); p += 4)
        if (word(elf, p) == where) {
            for (int k = 1; k < TEXTS; k++) {
                const char *from = ((const char *const *)guest_at(kTable))[k];
                const uint32_t at = word(elf, p + 4 * k) - base + offset;
                if (from && at < elf.size())
                    pair(from, to_game(text_at(elf, at)));
            }
            return;
        }
}

// Names of rooms and decks, by their place in the list.
void pair_rooms(const Bytes &a, const Bytes &b, const Language &to)
{
    const uint32_t n = std::min(word(a, 12), word(b, 12)), pa = word(a, 16), pb = word(b, 16);
    for (uint32_t k = 0; k < n; k++) {
        const uint32_t ra = pa + 0x40 * k, rb = pb + 0x60 * k;
        const uint32_t deck = word(b, rb + 0x28 + 4 * to.room), room = word(b, rb + 0x18 + 4 * to.room);
        if (word(a, ra + 4) == 0 || text_at(a, word(a, ra + 4)) != text_at(b, word(b, rb + 4)))
            continue;
        pair(text_at(a, word(a, ra + 0x0C)), to_game(text_at(b, deck)));
        pair(text_at(a, word(a, ra + 0x10)), to_game(text_at(b, room)));
        pair(text_at(a, word(a, ra + 0x14)), to_game(text_at(b, room)));
    }
}

// Names and descriptions of things, by the word the scripts know them by.
void pair_things(const Bytes &a, const Bytes &b)
{
    enum { WORD = 0x20, NAME = 0xB0, TELLS_US = 0xBA, TELLS = 0xD0 };
    std::unordered_map<std::string, size_t> known;
    auto thing = [](const Bytes &d, size_t p, std::string &key) {
        if (p + 0x320 > d.size() || d[p] < 0x20 || d[p + WORD] < 0x20 || (p && d[p - 1]))
            return false;
        const std::string name = text_at(d, p);
        key = name + "\n" + text_at(d, p + WORD);
        return name.size() < WORD;
    };
    std::string key;
    for (size_t p = 0; p < b.size(); p += 16)
        if (thing(b, p, key))
            known.insert({key, p});
    for (size_t p = 0; p < a.size(); p += 16) {
        if (!thing(a, p, key) || !known.count(key))
            continue;
        const size_t q = known[key];
        key = text_at(a, p);
        const std::string name = to_game(text_at(b, q + NAME)), tells = text_at(a, p + TELLS_US);
        if (name.size() > 1 && (uint8_t)name[0] >= 0x20 && name[0] != '?' && tells.size() > 8 && (key[0] < 'a' || key[0] > 'z')) {
            pair(text_at(a, p), name);
            pair(tells, to_game(text_at(b, q + TELLS)));
        }
    }
}

std::string quoted(const std::string &s)
{
    std::string out;
    char hex[8];
    for (char c : s) {
        const uint8_t b = (uint8_t)c;
        if (b >= 0x80 || b < 0x20 || b == '\\') {
            snprintf(hex, sizeof hex, "\\%02X", b);
            out += hex;
        } else {
            out += c;
        }
    }
    return out;
}
std::string unquoted(const std::string &s)
{
    std::string out;
    for (size_t k = 0; k < s.size(); k++)
        if (s[k] == '\\' && k + 2 < s.size()) {
            out += (char)strtol(s.substr(k + 1, 2).c_str(), nullptr, 16);
            k += 2;
        } else {
            out += s[k];
        }
    return out;
}
std::string shown(const std::string &s)                    // of the game's bytes, UTF-8
{
    std::string out;
    for (size_t k = 0; k < s.size(); k++) {
        const char c = s[k];
        const uint8_t b = (uint8_t)c;
        if (b == 0x81 && k + 1 < s.size()) {
            const uint8_t next = (uint8_t)s[++k];
            out += next == 0x9B ? "○" : next == 0xA2 ? "△" : next == 0xA0 ? "□" : "×";
        } else if (b >= 0xA0 && b < 0xE0)
            out += kLetters[b - 0xA0];
        else
            out += c;
    }
    return out;
}

bool load(const std::string &path)
{
    FILE *f = fopen(path.c_str(), "rb");
    if (!f)
        return false;
    std::string line;
    for (int c; (c = fgetc(f)) != EOF || !line.empty();) {
        if (c != '\n' && c != EOF) {
            if (c != '\r')
                line += (char)c;
            continue;
        }
        const size_t tab = line.find('\t');
        if (tab != std::string::npos && line[0] != ';')
            pair(unquoted(line.substr(0, tab)), to_game(line.substr(tab + 1)));
        line.clear();
        if (c == EOF)
            break;
    }
    fclose(f);
    return true;
}
void save(const std::string &path)
{
    std::map<std::string, std::string> sorted(g_pairs.begin(), g_pairs.end());
    FILE *f = fopen(path.c_str(), "wb");
    if (!f)
        return;
    fprintf(f, "; Made from the player's own discs. The text of the US game, a tab, and what to show instead (UTF-8).\n");
    for (const auto &p : sorted)
        fprintf(f, "%s\t%s\n", quoted(p.first).c_str(), shown(p.second).c_str());
    fclose(f);
}

// A picture with colours by number (TIM2).
struct Picture {
    size_t pixels, colours;
    int depth, w, h, count;
    bool mixed;                 // the colours in the order the GS has them

    explicit Picture(const Bytes &d) : pixels(0), colours(0), depth(0), w(0), h(0), count(0), mixed(false)
    {
        const size_t at = d.size() > 5 && d[5] ? 128 : 16;
        if (d.size() < at + 48 || memcmp(d.data(), "TIM2", 4) != 0)
            return;
        const uint32_t clut = word(d, at + 4), image = word(d, at + 8), more = word(d, at + 12);
        pixels = at + (more & 0xFFFF);
        colours = pixels + image;
        count = (int)(clut / 4);
        w = (int)(word(d, at + 20) & 0xFFFF);
        h = (int)(word(d, at + 20) >> 16);
        depth = d[at + 19] == 4 ? 4 : d[at + 19] == 5 ? 8 : 0;
        mixed = !(d[at + 18] & 0x80);
        if ((d[at + 18] & 0x3F) != 3 || colours + clut > d.size() || image < (uint32_t)(w * h * depth / 8))
            depth = 0;
    }
    const uint8_t *colour(const Bytes &d, int k) const
    {
        if (mixed)
            k = (k & ~0x18) | (k & 8) << 1 | (k & 16) >> 1;     // rows of 16, two for each 32
        return &d[colours + 4 * (size_t)std::min(k, count - 1)];
    }
};

long apart(const uint8_t *x, const uint8_t *y)       // two colours, as they look over black
{
    long sum = 3L * (x[3] - y[3]) * (x[3] - y[3]);
    for (int c = 0; c < 3; c++) {
        const long d = (x[c] * x[3] - y[c] * y[3]) / 128;
        sum += d * d;
    }
    return sum;
}

// `now` as the game expects `was`: some European pictures have 256 colours
// where the US ones have 16, of the same drawing. With 16, only the squares
// that changed are, in the US colours.
Bytes picture_like(const Bytes &was, const Bytes &now)
{
    const Picture a(was), b(now);
    if (!a.depth || !b.depth || a.w != b.w || a.h != b.h || !a.count || !b.count)
        return Bytes();
    if (a.depth == 8)
        return a.depth == b.depth && was.size() == now.size() && a.pixels == b.pixels ? now : Bytes();
    uint8_t nearest[256];
    for (int k = 0; k < 256; k++) {
        const uint8_t *x = b.colour(now, k);
        long best = -1;
        for (int j = 0; j < a.count && j < 16; j++) {
            const long d = apart(x, a.colour(was, j));
            if (best < 0 || d < best) {
                best = d;
                nearest[k] = (uint8_t)j;
            }
        }
    }
    auto at = [](const Bytes &d, const Picture &p, int k) {
        const int two = d[p.pixels + (p.depth == 4 ? k / 2 : k)];
        return p.depth == 8 ? two : k & 1 ? two >> 4 : two & 15;
    };
    const int SIDE = 8, CHANGED = 2000;
    Bytes out = was;
    for (int y = 0; y < a.h; y += SIDE)
        for (int x = 0; x < a.w; x += SIDE) {
            long most = 0;
            for (int k = 0; k < SIDE * SIDE; k++) {
                const int p = (y + k / SIDE) * a.w + x + k % SIDE;
                most = std::max(most, apart(a.colour(was, at(was, a, p)), b.colour(now, at(now, b, p))));
            }
            for (int k = 0; k < SIDE * SIDE && most > CHANGED; k++) {
                const int p = (y + k / SIDE) * a.w + x + k % SIDE;
                uint8_t &two = out[a.pixels + p / 2];
                two = (uint8_t)(p & 1 ? (two & 15) | nearest[at(now, b, p)] << 4 : (two & 0xF0) | nearest[at(now, b, p)]);
            }
        }
    return out;
}

struct Drawn { std::string path; uint32_t at; Bytes bytes; };

// The words that are drawn: the menus' pictures.
std::vector<Drawn> pair_pictures(VfsDisc &euro, const Language &to)
{
    const std::string dir = "DATA/MNURPK/", item = std::string("MNUITM_") + to.item, title = std::string("MNUTT_") + to.title, x = to.suffix;
    const struct { std::string us, eu, was, now; } all[] = {
        {"MNUITEM", item, "tex01.tm2", "tex01.tm2"}, {"MNUITEM", item, "tex01_eu.tm2", "tex01.tm2"},
        {"MNUITEM", item, "tex02.tm2", "tex02.tm2"}, {"MNUITEM", item, "tex03.tm2", "tex03.tm2"},
        {"MNUTITLE", title, "ti_06.tm2", "ti_06_" + x + ".tm2"},
        {"MNUOPT", "MNUOPT", "option.tm2", "option_" + x + ".tm2"},
        {"MNUSTOCK", "MNUSTOCK", "texstock.tm2", "texstock_" + x + ".tm2"},
        {"MNUSVLD", "MNUSVLD", "tex00.tm2", "tex00_" + x + ".tm2"}, {"MNUSVLD", "MNUSVLD", "tex02.tm2", "tex02_" + x + ".tm2"},
        {"MNUMAP", "MNUMAP", "map01_tcc.tm2", "map01" + x + "_tcc.tm2"},
    };
    std::vector<Drawn> out;
    std::string last;
    std::vector<File> us, eu;
    for (const auto &one : all) {
        if (last != one.us) {
            Bytes d;
            last = one.us;
            us = vfs_whole("cdrom0:\\" + dir + one.us + ".RPK", d) ? unpack(d) : std::vector<File>();
            d.clear();
            eu = euro.whole(dir + one.eu + ".RPK", d) ? unpack(d) : std::vector<File>();
        }
        for (const File &a : us)
            for (const File &b : eu)
                if (a.first == one.was && b.first == one.now) {
                    const Bytes d = picture_like(a.second, b.second);
                    if (d.empty())
                        log("text: %s %s: another size, left in English", one.us.c_str(), one.was.c_str());
                    else
                        out.push_back({dir + one.us + ".RPK", a.at, d});
                }
    }
    return out;
}

// Beside the pairs: for each picture a line with its file, place and size,
// and then its bytes.
void save_pictures(const std::string &path, const std::vector<Drawn> &all)
{
    FILE *f = fopen(path.c_str(), "wb");
    if (!f)
        return;
    for (const Drawn &d : all) {
        fprintf(f, "%s %u %u\n", d.path.c_str(), d.at, (unsigned)d.bytes.size());
        fwrite(d.bytes.data(), 1, d.bytes.size(), f);
    }
    fclose(f);
}
bool load_pictures(const std::string &path)
{
    FILE *f = fopen(path.c_str(), "rb");
    if (!f)
        return false;
    char line[256], name[128];
    unsigned at, size;
    bool any = false;
    while (fgets(line, sizeof line, f) && sscanf(line, "%127s %u %u", name, &at, &size) == 3 && size < 0x1000000) {
        Bytes d(size);
        if (fread(d.data(), 1, size, f) != size)
            break;
        vfs_patch(name, at, d);
        any = true;
    }
    fclose(f);
    return any;
}

// What is said in a scene: in its part called MESSAGE, a list like the scene's
// own (a name of 8 letters, a place and a size), where the texts are the
// parts called "strings".
std::vector<std::string> said(const Bytes &scene)
{
    std::vector<std::string> out;
    size_t at = 0;
    for (size_t k = 0; k + 16 <= scene.size() && scene[k] && !at; k += 16)
        if (memcmp(&scene[k], "MESSAGE", 8) == 0)
            at = word(scene, k + 8);
    for (size_t k = at; at && k + 16 <= scene.size() && scene[k]; k += 16)
        if (memcmp(&scene[k], "strings", 8) == 0)
            out.push_back(text_at(scene, at + word(scene, k + 8)));
    return out;
}

bool pair_discs(VfsDisc &euro, const Language &to, std::string &err)
{
    auto us = [](const std::string &path) { Bytes d; vfs_whole("cdrom0:\\" + path, d); return d; };
    auto eu = [&](const std::string &path) { Bytes d; euro.whole(path, d); return d; };
    const std::string seq = std::string("DATA/SEQ_") + to.folder, evt = std::string("DATA/EVT_") + to.folder;
    const Bytes elf = eu("SLES_542.18");
    if (elf.empty()) {
        err = g_opt.euro_iso + ": not the European Rule of Rose (SLES-54218)";
        return false;
    }
    pair_numbers(elf, to);
    const auto ga = unpack(us("DATA/SEQ/G000.GRB")), gb = unpack(eu(seq + "/G000.GRB"));
    if (ga.size() > 4 && gb.size() > 4) {
        pair_things(ga[0].second, gb[0].second);
        pair_script(ga[4].second, gb[4].second);
    }
    const auto wa = unpack(us("DATA/WRD/WRD.BIN")), wb = unpack(eu("DATA/WRD/WRD.BIN"));
    for (size_t k = 0; k < wa.size() && k < wb.size(); k++)
        pair_rooms(wa[k].second, wb[k].second, to);
    char path[64];
    for (int w = 1; w <= 13; w++) {
        snprintf(path, sizeof path, "/W%03d/AREA.RPK", w);
        for (const auto &area : unpack(eu(seq + path))) {
            const std::string a = area.first.substr(0, 4);          // "a164"
            snprintf(path, sizeof path, "DATA/SEQ/W%03d/%s/%s.ARA", w, a.c_str(), a.c_str());
            const auto x = unpack(us(path)), y = unpack(area.second);
            if (x.size() == y.size() && x.size() > 4)
                pair_script(x[x.size() - 4].second, y[y.size() - 4].second);
        }
    }
    int apart = 0;
    for (int k = 1; k <= 12; k++) {
        snprintf(path, sizeof path, "/EVT%02d.RPK", k);
        const auto x = unpack(us(std::string("DATA/EVT") + path)), y = unpack(eu(evt + path));
        for (size_t j = 0; j < x.size() && j < y.size(); j++) {
            const auto p = unpack(x[j].second), q = unpack(y[j].second);
            const auto a = said(p.empty() ? Bytes() : p[0].second), b = said(q.empty() ? Bytes() : q[0].second);
            if (a.size() != b.size())
                apart++;
            for (size_t i = 0; i < a.size() && a.size() == b.size(); i++)
                pair(a[i], to_game(b[i]));
        }
    }
    if (apart)
        log("text: %d scenes with another number of texts, left in English", apart);
    return true;
}

}  // namespace

void language_words(const std::string &code)
{
    g_pairs.clear();
    for (const auto &w : kWordsEs)
        if (code == "es")
            g_pairs[w[0]] = to_game(w[1]);
    g_on = !g_pairs.empty();
    g_language = code;
}

// --text LANGUAGE or FILE.
bool language_init(std::string &err)
{
    const std::string &what = g_opt.text;
    if (what.empty() || what == "en") {
        if (g_opt.words == "es") {      // the game in English, the port's own words not
            language_words("es");
            g_language = "en";
        }
        return true;
    }
    const Language *to = nullptr;
    for (const Language &l : kLanguages)
        if (what == l.code)
            to = &l;
    if (!to) {
        if (!load(what)) {
            err = "--text " + what + ": neither fr, de, es or it, nor a file";
            return false;
        }
    } else {
        const std::string file = g_opt.card + "/text-" + to->code + ".tsv", drawn = g_opt.card + "/text-" + to->code + ".pic";
        VfsDisc euro;
        const bool have = load(file), have_drawn = load_pictures(drawn);
        if ((!have || !have_drawn) && !g_opt.euro_iso.empty() && !euro.open(g_opt.euro_iso, err))
            return false;
        if (!have_drawn && !g_opt.euro_iso.empty()) {
            const std::vector<Drawn> all = pair_pictures(euro, *to);
            if (!all.empty())
                save_pictures(drawn, all);
            load_pictures(drawn);
        }
        auto own = [&] {
            for (const auto &w : kWordsEs)
                if (!strcmp(to->code, "es"))
                    g_pairs[w[0]] = to_game(w[1]);
        };
        own();
        if (!have) {
            if (g_opt.euro_iso.empty()) {
                err = "--text " + what + " takes the texts from the European disc: --euro-iso FILE";
                return false;
            }
            if (!pair_discs(euro, *to, err))
                return false;
            own();
            save(file);
        }
    }
    g_on = !g_pairs.empty();
    g_language = to ? to->code : "en";
    log("text: %s, %d pairs", what.c_str(), (int)g_pairs.size());
    return true;
}

}  // namespace ror

using namespace ror;

extern "C" int ror_letters(int slot, const char **letter)
{
    if (!g_on)
        return 0;
    *letter = kLetters[slot & 63];
    return 1;
}

static const char *in_language(const char *s)
{
    if (!g_on || !s || !*s)
        return s;
    auto it = g_pairs.find(s);
    if (it != g_pairs.end())
        return it->second.c_str();
    it = g_loose.find(loose(s));
    if (it != g_loose.end())
        return it->second.c_str();
    // Some callers put codes of their own before it.
    const std::string all = s;
    for (size_t k = 0; k + 1 < all.size() && all[k] == '#' && k < 32;) {
        k += 2;
        while (k < all.size() && all[k] >= '0' && all[k] <= '9')
            k++;
        it = g_pairs.find(all.substr(k));
        if (it != g_pairs.end())
            return g_pairs.insert({all, all.substr(0, k) + it->second}).first->second.c_str();
    }
    static const bool tell = getenv("ROR_TEXT_LOG") != nullptr;
    if (tell && all.size() > 3 && g_missed.insert({s, ""}).second)
        log("text: no pair for \"%s\"", s);
    return s;
}

extern "C" const char *ror_text(const char *s)
{
    s = in_language(s);
    if (!s || !*s || !ror_prompt_keys())
        return s;
    static std::unordered_map<std::string, bool> names;
    const auto known = names.find(s);
    if (!(known != names.end() ? known->second : names[s] = text_has_button(s)))
        return s;
    return g_keyed.insert(text_keys(s, g_language.c_str())).first->c_str();
}
