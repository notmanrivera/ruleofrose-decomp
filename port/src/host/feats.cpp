// Achievements (--improve feats), kept on this machine only: feats.txt beside
// the memory card's files. The options menu goes through them.
#include "enhance.h"
#include "runtime.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <filesystem>
#include <set>

namespace ror {

namespace {
enum { FELL, TRAIL, THING, PHOTO, FILM, RECORD, UNHURT, END_BAD, CHAPTER, COUNTERS = CHAPTER + 11 };
// The chapters in the order they are played, by the film of their title.
const char *const kTitles[] = {"MV01_TIT", "MV02_TIT", "MV03_TIT", "MV08_TIT", "MV10_TIT", "MV12_TIT", "MV11_TIT", "MV04_TIT", "MV05_TIT", "MV06_TIT", "MV07_TIT"};

struct Feat { int counter, needed; const char *name, *how; };
const Feat kFeats[] = {
    {CHAPTER, 1, "The Little Princess", "Finish the first chapter"},
    {CHAPTER + 1, 1, "The Unlucky Clover Field", "Finish the chapter of April"},
    {CHAPTER + 2, 1, "Sir Peter", "Finish the chapter of May"},
    {CHAPTER + 3, 1, "The Gingerbread House", "Finish the chapter of June"},
    {CHAPTER + 4, 1, "The Bird of Happiness", "Finish the chapter of July"},
    {CHAPTER + 5, 1, "The Mermaid Princess", "Finish the chapter of August"},
    {CHAPTER + 6, 1, "The Goat Sisters", "Finish the chapter of September"},
    {CHAPTER + 7, 1, "The Rag Princess Sews", "Finish the chapter of October"},
    {CHAPTER + 8, 1, "The Funeral", "Finish the chapter of November"},
    {CHAPTER + 9, 1, "Stray Dog", "Finish the chapter of December"},
    {CHAPTER + 10, 1, "Once Upon a Time", "Reach the end of the story"},
    {END_BAD, 1, "The other ending", "Let the story end before its time"},
    {UNHURT, 1, "Ever after", "Finish a chapter without dying"},
    {FELL, 1, "First blow", "Bring down a foe"},
    {FELL, 50, "Not so helpless", "Bring down 50 foes"},
    {FELL, 200, "Duchess of the airship", "Bring down 200 foes"},
    {TRAIL, 1, "Good boy", "Let Brown find something"},
    {TRAIL, 25, "Best friends", "Let Brown find something 25 times"},
    {THING, 25, "Full pockets", "Pick up 25 different things"},
    {THING, 100, "The gift collector", "Pick up 100 different things"},
    {FILM, 20, "At the pictures", "See 20 films"},
    {RECORD, 12, "A full gramophone", "Hear 12 pieces of music"},
    {PHOTO, 1, "Say cheese", "Take a photo"},
};
enum { FEATS = sizeof kFeats / sizeof kFeats[0] };

bool g_read;
int g_count[COUNTERS];
int g_alive;                    // the chapter she began (from 1) and has not died in; 0: none
std::set<int> g_things;
int g_shown;

std::string file_name()
{
    return (std::filesystem::path(g_opt.card.empty() ? "ror-card" : g_opt.card) / "feats.txt").string();
}

void read_file()
{
    if (g_read)
        return;
    g_read = true;
    FILE *f = fopen(file_name().c_str(), "r");
    if (!f)
        return;
    char word[16];
    int a, b;
    while (fscanf(f, "%15s", word) == 1) {
        if (!strcmp(word, "count") && fscanf(f, "%d %d", &a, &b) == 2 && a >= 0 && a < COUNTERS)
            g_count[a] = b;
        else if (!strcmp(word, "thing") && fscanf(f, "%d", &a) == 1)
            g_things.insert(a);
        else if (!strcmp(word, "alive") && fscanf(f, "%d", &a) == 1)
            g_alive = a;
    }
    fclose(f);
}

void write_file()
{
    const std::string name = file_name(), part = name + ".new";
    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::path(name).parent_path(), ec);
    FILE *f = fopen(part.c_str(), "w");
    if (!f)
        return;
    for (int i = 0; i < COUNTERS; i++)
        if (g_count[i])
            fprintf(f, "count %d %d\n", i, g_count[i]);
    for (const int thing : g_things)
        fprintf(f, "thing %d\n", thing);
    if (g_alive)
        fprintf(f, "alive %d\n", g_alive);
    const bool whole = !ferror(f);
    if (fclose(f) == 0 && whole)
        std::filesystem::rename(part, name, ec);
}

void set(int counter, int value)
{
    if (value <= g_count[counter])
        return;
    for (const Feat &feat : kFeats)
        if (feat.counter == counter && g_count[counter] < feat.needed && value >= feat.needed) {
            char line[160];
            snprintf(line, sizeof line, "%s: ", ror_text("Achievement"));
            const size_t n = strlen(line);
            snprintf(line + n, sizeof line - n, "%s", ror_text(feat.name));
            ror_notice(line);
        }
    g_count[counter] = value;
    write_file();
}
}

// A film of the disc begins, or a piece of music, neither of them because the menu asked.
void feat_heard(int records)
{
    if (g_enhance.feats == 0)
        return;
    read_file();
    set(RECORD, records);
}

void feat_seen(const char *film, int films)
{
    if (g_enhance.feats == 0)
        return;
    read_file();
    set(FILM, films);
    for (int i = 0; i < 11; i++) {
        if (strcmp(film, kTitles[i]) != 0)
            continue;
        if (i > 0) {
            set(CHAPTER + i - 1, 1);
            if (g_alive == i)
                set(UNHURT, 1);
        }
        g_alive = i + 1;
        write_file();
    }
    if (!strcmp(film, "MV07_KOI"))
        set(CHAPTER + 10, 1);
    else if (!strcmp(film, "MV00_ED"))
        set(END_BAD, 1);
}

void feat_photo()
{
    if (g_enhance.feats == 0)
        return;
    read_file();
    set(PHOTO, 1);
}

// The one the menu shows, after moving `by`: its name and what it asks for. True: she has it.
bool feat_choose(int by, const char *&name, const char *&text)
{
    static char line[200];
    read_file();
    g_shown = (g_shown + by + FEATS) % FEATS;
    const Feat &feat = kFeats[g_shown];
    const int now = g_count[feat.counter];
    int had = 0;
    for (const Feat &f : kFeats)
        had += g_count[f.counter] >= f.needed;
    name = feat.name;
    int n = snprintf(line, sizeof line, "%s", ror_text(feat.how));
    if (n < (int)sizeof line && feat.needed > 1 && now < feat.needed)
        n += snprintf(line + n, sizeof line - n, " (%d)", now);
    if (n < (int)sizeof line)
        n += snprintf(line + n, sizeof line - n, ". %s", ror_text(now >= feat.needed ? "Done." : "Not yet."));
    if (n < (int)sizeof line)
        snprintf(line + n, sizeof line - n, " %d/%d", had, (int)FEATS);
    text = line;
    return now >= feat.needed;
}

}  // namespace ror

extern "C" void ror_feat(int kind, int value)
{
    using namespace ror;
    if (g_enhance.feats == 0)
        return;
    read_file();
    switch (kind) {
    case ROR_FEAT_FELL:
        set(FELL, g_count[FELL] + 1);
        break;
    case ROR_FEAT_TRAIL:
        set(TRAIL, g_count[TRAIL] + 1);
        break;
    case ROR_FEAT_THING:
        if (g_things.insert(value).second)
            set(THING, (int)g_things.size());
        break;
    case ROR_FEAT_DIED:
        if (g_alive) {
            g_alive = 0;
            write_file();
        }
        break;
    }
}
