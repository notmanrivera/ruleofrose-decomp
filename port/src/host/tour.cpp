// --tour: the game goes by itself through all rooms of all chapters, and tour.txt says of each how fast it was and what took
// the time. For a PS Vita, whose slow rooms and faults only it can show. A room's line is written when it is done, and before
// it a line that it was begun: who starts again goes on after that one, and says that the program stopped there. With a file
// tour-rooms.txt (lines like "W001 A168") it goes to those alone.
#include "enhance.h"
#include "runtime.h"
#include "spent.h"

#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <chrono>
#include <set>
#include <string>
#include <vector>

namespace ror {

enum { CHAPTERS = 13, ROOMS = 512, SETTLES = 150, LOOKS = 240, SEES = 60, LIGHT = 500, ARRIVES = 2400, BEGINS = 60000, AWAY = 150, TURN = 128 };     // the last ones in vsyncs

struct Stop { int chapter, room; };
static struct {
    std::vector<Stop> stops;
    size_t at;
    int chapter;                        // where she is
    bool ready, over;
    bool dark;                          // at play, but a chapter's first scene goes on, or its black: nothing to see yet
    long seen, light;                   // when that was looked at, and since when there is something
    uint32_t placed;
    long since;                         // when it was sent there
    long asked = -100000, there = -1, measured = -1, played = -100000, question = -100000;
    std::chrono::steady_clock::time_point began;
    uint64_t processor[SPENT_THREADS];
    uint32_t sent[SENT_PARTS];
} g_tour;

static const char *const kBuild = "the program of " __DATE__ " " __TIME__;

static void tell(const std::string &line)
{
    if (FILE *f = fopen("tour.txt", "a")) {
        fprintf(f, "%s\n", line.c_str());
        fclose(f);
    }
    log("tour: %s", line.c_str());
}

static std::string name_of(const Stop &s)
{
    char name[24];
    snprintf(name, sizeof name, "W%03d A%03d", s.chapter, s.room);
    return name;
}

// What there is on the disc, less what tour.txt already has.
static void tour_begin()
{
    std::set<std::string> done;
    std::string open;                   // begun and not ended
    bool mine = false, ended = false;
    if (FILE *f = fopen("tour.txt", "r")) {
        char line[512], name[24];
        int w, a;
        while (fgets(line, sizeof line, f)) {
            mine |= strstr(line, kBuild) != nullptr;
            ended |= !strncmp(line, "the end", 7);
            if (sscanf(line, "to W%d A%d", &w, &a) == 2) {
                snprintf(name, sizeof name, "W%03d A%03d", w, a);
                open = name;
            } else if (sscanf(line, "W%d A%d", &w, &a) == 2) {
                snprintf(name, sizeof name, "W%03d A%03d", w, a);
                done.insert(name);
                if (open == name)
                    open.clear();
            }
        }
        fclose(f);
    }
    if (!mine || ended) {               // another program's, or a whole one: it is kept beside
        remove("tour-1.txt");
        rename("tour.txt", "tour-1.txt");
        done.clear();
        open.clear();
        tell(kBuild);
    }
    if (!open.empty()) {
        tell(open + ": THE PROGRAM STOPPED HERE");
        done.insert(open);
    }
    const auto add = [&](int w, int a) {
        char path[64];
        snprintf(path, sizeof path, "data/SEQ/W%03d/A%03d/A%03d.ARA", w, a, a);
        if (!done.count(name_of({w, a})) && ror_file_exists(path))
            g_tour.stops.push_back({w, a});
    };
    if (FILE *f = fopen("tour-rooms.txt", "r")) {   // these alone, in this order
        char line[64];
        int w, a;
        while (fgets(line, sizeof line, f))
            if (sscanf(line, "W%d A%d", &w, &a) == 2)
                add(w, a);
        fclose(f);
    } else
        for (int w = 0; w <= CHAPTERS; w++)
            for (int a = 0; a < ROOMS; a++)
                add(w, a);
    tell(std::to_string(g_tour.stops.size()) + " rooms to go, " + std::to_string(done.size()) + " done");
    g_tour.ready = true;
}

static void next_stop()
{
    g_tour.at++;
    g_tour.asked = -100000;
    g_tour.there = g_tour.measured = -1;
    g_tour.since = g_vsyncs;
    if (g_tour.at < g_tour.stops.size())
        tell("to " + name_of(g_tour.stops[g_tour.at]));
    else if (!g_tour.over) {
        g_tour.over = true;
        tell("the end");
        ror_notice("The tour is over");
    }
}

static void measure_from_now()
{
    g_tour.measured = g_vsyncs;
    g_tour.began = std::chrono::steady_clock::now();
    for (int t = 0; t < SPENT_THREADS; t++)
        g_tour.processor[t] = g_spent[t].processor();
    for (int p = 0; p < SENT_PARTS; p++)
        g_tour.sent[p] = g_sent[p];
}

static void measured(const Stop &stop)
{
    const double vsyncs = (double)(g_vsyncs - g_tour.measured), s = std::chrono::duration<double>(std::chrono::steady_clock::now() - g_tour.began).count();
    const auto ms = [&](int t) { return (double)(g_spent[t].processor() - g_tour.processor[t]) / 1000 / vsyncs; };
    const auto n = [&](int p) { return (double)(uint32_t)(g_sent[p] - g_tour.sent[p]) / vsyncs; };
    size_t used, taken;
    room_heap(used, taken);
    char line[400];
    snprintf(line, sizeof line, "%s: %.1f a second; ms: game %.1f, VU1 %.1f, GS %.1f, ahead %.1f; %.0f programs, %.0f vertices, %.0f lit, %.0f corners, %.0f KB in %.0f pieces, "
        "%.2f new pictures; heap %.1f MB of %.1f; story %d", name_of(stop).c_str(), vsyncs / s, ms(SPENT_T_GAME), ms(SPENT_T_VU), ms(SPENT_T_GS), ms(SPENT_T_AHEAD), n(SENT_PROGRAMS), n(SENT_PLACED),
        n(SENT_LIT), n(SENT_CORNERS), n(SENT_COPIED) / 64, n(SENT_PIECES), n(SENT_NEW), (double)used / 1048576, (double)taken / 1048576, ror_dev_step());
    tell(line);
}

// Each frame at play.
void tour_at_play(int chapter, int room, bool changing)
{
    if (!g_opt.tour || g_tour.over)
        return;
    const long now = g_vsyncs;
    if (!g_tour.ready) {
        tour_begin();
        g_tour.at = (size_t)-1;
        next_stop();
        if (g_tour.over)
            return;
    }
    g_tour.played = now;
    g_tour.chapter = chapter;
    const Stop &stop = g_tour.stops[g_tour.at];
    if (now % 30 < 2)
        g_opt.asks.push_back({now, ROR_DEV_HEALTH, 0});
    if (changing) {
        g_tour.there = g_tour.measured = -1;
        return;
    }
    // Whether there is something to see: models with so many vertices.
    if (now - g_tour.seen >= SEES) {
        const bool black = now - g_tour.seen > 2 * SEES || (g_sent[SENT_PLACED] - g_tour.placed) / (uint32_t)(now - g_tour.seen) < LIGHT;
        g_tour.light = black ? 0 : g_tour.light ? g_tour.light : now;
        g_tour.seen = now;
        g_tour.placed = g_sent[SENT_PLACED];
    }
    if (g_tour.dark && chapter == stop.chapter) {       // its first scene, minutes long, is seen to its end: cut short, it leaves the screen black
        if (!g_tour.light || now - g_tour.light < 2 * SEES)
            return;
        g_tour.dark = false;
        g_tour.asked = -100000;
        g_tour.since = now;
    }
    if (chapter == stop.chapter && room != stop.room && ror_dev_next(ROR_DEV_ROOM, stop.room, 0) != stop.room) {
        tell(name_of(stop) + ": on the disc, but not in this chapter's world");
        next_stop();
        return;
    }
    if (chapter != stop.chapter || room != stop.room) {
        g_tour.there = g_tour.measured = -1;
        // A chapter has its own beginning, films too; and what goes on in a room may take a jump away.
        if (now - g_tour.asked > (chapter != stop.chapter ? BEGINS : ARRIVES / 3)) {
            g_tour.asked = now;
            g_tour.dark = chapter != stop.chapter;
            g_tour.light = 0;
            g_opt.asks.push_back(chapter != stop.chapter ? DevAsk{now, ROR_DEV_CHAPTER, stop.chapter} : DevAsk{now, ROR_DEV_ROOM, stop.room});
        }
        return;
    }
    if (g_tour.there < 0)
        g_tour.there = now;
    if (g_tour.measured < 0 && now - g_tour.there >= SETTLES)
        measure_from_now();
    if (g_tour.measured >= 0 && now - g_tour.measured >= LOOKS) {
        measured(stop);
        next_stop();
    }
}

// Scenes go by as with the button for that (input_hurry).
bool tour_hurries() { return g_opt.tour && !g_tour.over && g_vsyncs - g_tour.played >= AWAY; }

// What the game prints. Between two chapters it asks whether to save, and prints that.
void tour_told(const char *text)
{
    if (g_opt.tour && strstr(text, "Would you like to save"))
        g_tour.question = g_vsyncs;
}

// Each vsync: the buttons it presses. Away from play there is a title, a film, a page or a question. No to saving is at the
// right: were it yes, the menu of the saves would not let it go.
unsigned tour_buttons()
{
    if (!g_opt.tour || g_tour.over)
        return 0;
    const long now = g_vsyncs;
    if (g_tour.ready) {
        const Stop stop = g_tour.stops[g_tour.at];
        const bool other = g_tour.chapter != stop.chapter || g_tour.dark;
        if (now - g_tour.since > (other ? BEGINS : ARRIVES)) {
            tell(name_of(stop) + ": not reached");
            while (other && g_tour.at + 1 < g_tour.stops.size() && g_tour.stops[g_tour.at + 1].chapter == stop.chapter)
                tell(name_of(g_tour.stops[++g_tour.at]) + ": not reached, nor its chapter");
            next_stop();
            return 0;
        }
    }
    if (now - g_tour.played < AWAY)
        return 0;
    enum { START = 0x0008, CROSS = 0x4000, CIRCLE = 0x2000, RIGHT = 0x0020 };
    static const unsigned kPress[] = {RIGHT, CROSS, RIGHT, CROSS, CIRCLE, CROSS, START, 0};
    if (const long after = now - g_tour.question; after < 480)
        return after >= 300 && after < 306 ? RIGHT : after >= 360 && after < 366 ? CROSS : 0;
    const long phase = now % TURN, each = TURN / (long)(sizeof kPress / sizeof kPress[0]);
    return phase % each < 6 ? kPress[phase / each] : 0;
}

}  // namespace ror

extern "C" void ror_tour(int chapter, int room, int changing) { ror::tour_at_play(chapter, room, changing != 0); }
