// The films seen and the music heard so far, for the options screen. Their
// names on the disc are kept in gallery.txt beside the memory card's files as
// the game opens them.
#include "enhance.h"
#include "runtime.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <filesystem>

namespace ror {

namespace {
struct Film { const char *file, *name; bool seen; };
Film g_films[] = {
    {"MV00_AD", "The roses"}, {"MV01_OPE", "On the bus"}, {"MV01_TIT", "The Little Princess"}, {"MV01_ANA", "The burial"},
    {"MV02_TIT", "The Unlucky Clover Field"}, {"MV02_MEZ", "Tied up"}, {"MV02_HEY", "The girl in the corridor"},
    {"MV02_CHO", "The blue butterfly"}, {"MV02_DEA", "The fall"}, {"MV02_LAS", "Between the candles"},
    {"MV03_TIT", "Sir Peter"}, {"MV03_KAT", "The bound man"}, {"MV03_SYU", "A light in the woods"},
    {"MV03_TOU", "Behind the door"}, {"MV03_ZAN", "On top of the airship"},
    {"MV04_TIT", "The Rag Princess Sews"}, {"MV04_KOB", "The candles again"}, {"MV04_NIN", "Out in the fields"},
    {"MV05_TIT", "The Funeral"}, {"MV05_MEZ", "The loudspeaker"}, {"MV05_NAG", "The empty hall"}, {"MV05_SOU", "The rose on the floor"},
    {"MV06_TIT", "Stray Dog"}, {"MV06_KIZ", "Rain at the gate"}, {"MV06_NOR", "The front door"},
    {"MV07_TIT", "Once Upon a Time"}, {"MV07_MEZ", "Waking up"}, {"MV07_KOI", "In the shed"},
    {"MV08_TIT", "The Gingerbread House"}, {"MV10_TIT", "The Bird of Happiness"}, {"MV10_KOT", "The red feathers"},
    {"MV11_TIT", "The Goat Sisters"}, {"MV11_TOK", "Inside the clock"}, {"MV12_TIT", "The Mermaid Princess"},
    {"MV12_NIN", "The mermaid"}, {"MV12_TAT", "The covered bed"},
    {"MV00_ED", "The man in the rain"}, {"MV00_GD", "The revolver"}, {"MV00_GED", "The credits"}, {"DEATH_J", "Her death"},
};
enum { FILMS = sizeof g_films / sizeof g_films[0] };
bool g_read;
bool g_heard[22];               // S1000NN.STR of data/snd/xws/, the game's M00 to M21
int g_chosen = -1;
const char *g_asked;
char g_path[24];

std::string list_file()
{
    return (std::filesystem::path(g_opt.card.empty() ? "ror-card" : g_opt.card) / "gallery.txt").string();
}

int find_music(const char *name)
{
    int n;
    if (toupper((unsigned char)name[0]) != 'S' || strlen(name) < 7 || sscanf(name + 1, "%6d", &n) != 1)
        return -1;
    n -= 100000;
    return n >= 0 && n < (int)(sizeof g_heard / sizeof g_heard[0]) ? n : -1;
}

int find(const char *name)
{
    for (int i = 0; i < FILMS; i++) {
        const size_t n = strlen(g_films[i].file);
        size_t k = 0;
        while (k < n && toupper((unsigned char)name[k]) == g_films[i].file[k])
            k++;
        if (k == n && !isalnum((unsigned char)name[k]) && name[k] != '_')
            return i;
    }
    return -1;
}

void read_list()
{
    if (g_read)
        return;
    g_read = true;
    if (FILE *f = fopen(list_file().c_str(), "r")) {
        char line[64];
        while (fgets(line, sizeof line, f))
            if (const int i = find(line); i >= 0)
                g_films[i].seen = true;
            else if (const int m = find_music(line); m >= 0)
                g_heard[m] = true;
        fclose(f);
    }
}

void keep(const char *name)
{
    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::path(list_file()).parent_path(), ec);
    if (FILE *f = fopen(list_file().c_str(), "a")) {
        fprintf(f, "%s\n", name);
        fclose(f);
    }
}
}

void gallery_opened(const char *path)
{
    const char *const slash = strrchr(path, '/'), *const name = slash ? slash + 1 : path;
    if (strncmp(path, "movie/", 6) == 0) {
        read_list();
        const int i = find(name);
        if (i >= 0 && !g_films[i].seen) {
            g_films[i].seen = true;
            keep(g_films[i].file);
        }
        if (i >= 0 && !film_running()) {
            int seen = 0;
            for (const Film &film : g_films)
                seen += film.seen;
            feat_seen(g_films[i].file, seen);
        }
    } else if (strncmp(path, "data/snd/xws/", 13) == 0) {
        const int m = find_music(name);
        if (m < 0)
            return;
        read_list();
        if (!g_heard[m]) {
            g_heard[m] = true;
            keep(name);
        }
        int heard = 0;
        for (const bool h : g_heard)
            heard += h;
        feat_heard(heard);
    }
}

// The record that follows (by 1) or precedes (-1) `now` among those heard; -1: none, the game's own music.
int record_next(int now, int by)
{
    read_list();
    const int all = sizeof g_heard / sizeof g_heard[0];
    for (now = now < 0 && by < 0 ? all - 1 : now + by; now >= 0 && now < all; now += by)
        if (g_heard[now])
            return now;
    return -1;
}

// The one the options screen shows, after moving `by` of those seen; null: none yet.
const char *film_choose(int by)
{
    read_list();
    int i = g_chosen < 0 ? 0 : g_chosen + by;
    for (int n = 0; n < FILMS; n++, i += by < 0 ? -1 : 1) {
        i = (i + FILMS) % FILMS;
        if (g_films[i].seen) {
            g_chosen = i;
            return g_films[i].name;
        }
    }
    return nullptr;
}

bool film_ask()
{
    if (!film_choose(0))
        return false;
    snprintf(g_path, sizeof g_path, "%s.PSS", g_films[g_chosen].file);
    g_asked = g_path;
    return true;
}

static long g_running_end;
bool film_running() { return g_vsyncs < g_running_end; }

}  // namespace ror

extern "C" const char *ror_film_asked()
{
    const char *name = ror::g_asked;
    ror::g_asked = nullptr;
    return name;
}

extern "C" void ror_film_running(int on) { ror::g_running_end = on ? ror::g_vsyncs + 6 : 0; }
