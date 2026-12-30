// A start with everything in one folder: no command line, no window to choose a
// file and no second process, as on a PS Vita. There it is the only way; on a PC
// it is --folder DIR, so that it can be tried. The folder becomes the current
// one, options.txt in it is optional, and the disc's image is the one that lies
// there. What goes wrong is told on a plain screen of text, and in messages.txt.
//
// All of this runs before any constructor of the game's (main.cpp), so it counts
// on nothing but the C library, SDL's software renderer and, on a Vita, the
// system's own calls for the display and the pad.
#include "gsgl.h"
#include "gsgl_chip.h"
#include "runtime.h"
#include "spent.h"
#include "stage.h"

#include <SDL3/SDL.h>

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <exception>
#include <thread>

#ifdef __vita__
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/power.h>
#endif

namespace ror {

namespace {

// ------------------------------------------------------------ the plain screen
enum { WIDTH = 960, HEIGHT = 544, SCALE = 2, LETTER = 8 * SCALE, LINE = 11 * SCALE, MARGIN = 24 };
enum { COLUMNS = (WIDTH - 2 * MARGIN) / LETTER };

SDL_Surface *g_board;
SDL_Renderer *g_pen;
#ifndef __vita__
SDL_Window *g_board_window;
#endif

bool spanish()
{
    static int is = -1;
    if (is < 0) {
        is = 0;
        int n = 0;
        if (SDL_Locale **all = SDL_GetPreferredLocales(&n)) {
            is = n > 0 && !strcmp(all[0]->language, "es");
            SDL_free(all);
        }
    }
    return is;
}
const char *say(const char *en, const char *es) { return spanish() ? es : en; }

// SDL's own small letters are one byte wide on the screen and up to two in the text.
size_t letters(const std::string &s)
{
    return (size_t)std::count_if(s.begin(), s.end(), [](char c) { return (c & 0xC0) != 0x80; });
}

// A line of text in as many as the screen needs, cut at spaces.
void wrap(const std::string &text, std::vector<std::string> &out)
{
    std::string line;
    for (size_t at = 0; at <= text.size();) {
        const size_t end = std::min(text.find(' ', at), text.size());
        std::string word = text.substr(at, end - at);
        at = end + 1;
        if (!line.empty() && letters(line) + 1 + letters(word) > COLUMNS) {
            out.push_back(line);
            line.clear();
        }
        while (letters(word) > COLUMNS) {       // a path
            out.push_back(word.substr(0, COLUMNS));
            word.erase(0, COLUMNS);
        }
        line += (line.empty() ? "" : " ") + word;
    }
    out.push_back(line);
}

bool make_board()
{
    if (g_pen)
        return true;
    g_board = SDL_CreateSurface(WIDTH, HEIGHT, SDL_PIXELFORMAT_ABGR8888);
    g_pen = g_board ? SDL_CreateSoftwareRenderer(g_board) : nullptr;
    if (!g_pen) {
        fprintf(stderr, "rorpc: no plain screen: %s\n", SDL_GetError());
        return false;
    }
    return true;
}

// Puts the picture where it is seen. On a Vita again and again while a question
// waits: the game's own pictures may still be on their way there.
void show_board()
{
#ifdef __vita__
    screen_show(g_board->pixels);
#else
    if (g_opt.headless)
        return;
    if (!g_board_window) {
        if (!SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMEPAD))
            return;
        g_board_window = SDL_CreateWindow("Rule of Rose", WIDTH, HEIGHT, 0);
    }
    if (SDL_Surface *to = g_board_window ? SDL_GetWindowSurface(g_board_window) : nullptr) {
        SDL_BlitSurface(g_board, nullptr, to, nullptr);
        SDL_UpdateWindowSurface(g_board_window);
    }
#endif
}

void close_board()
{
#ifndef __vita__
    if (!g_board_window)
        return;
    SDL_DestroyWindow(g_board_window);
    g_board_window = nullptr;
    SDL_QuitSubSystem(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMEPAD);
#endif
}

// `chosen`: the row, counted from the first of `rows`, with a mark; -1: none.
void draw_board(const std::string &title, const std::vector<std::string> &text, const std::vector<std::string> &rows, int chosen, const std::string &buttons)
{
    if (!make_board())
        return;
    SDL_SetRenderScale(g_pen, 1, 1);
    SDL_SetRenderDrawColor(g_pen, 24, 30, 28, 255);
    SDL_RenderClear(g_pen);
    SDL_SetRenderScale(g_pen, SCALE, SCALE);
    int y = MARGIN;
    auto print = [&y](const std::string &s, int r, int g, int b) {
        SDL_SetRenderDrawColor(g_pen, (Uint8)r, (Uint8)g, (Uint8)b, 255);
        SDL_RenderDebugText(g_pen, (float)MARGIN / SCALE, (float)y / SCALE, s.c_str());
        y += LINE;
    };
    print(title, 226, 120, 120);
    y += LINE / 2;
    std::vector<std::string> lines;
    for (const std::string &t : text)
        wrap(t, lines);
    for (const std::string &l : lines)
        if (y < HEIGHT - 3 * LINE)
            print(l, 228, 228, 216);
    y += rows.empty() ? 0 : LINE / 2;
    const int room = std::max(1, (HEIGHT - 3 * LINE - y) / LINE), first = std::max(0, std::min(chosen - room / 2, (int)rows.size() - room));
    for (int i = first; i < (int)rows.size() && i < first + room; i++) {
        const std::string row = (i == chosen ? "> " : "  ") + rows[i].substr(0, COLUMNS - 2);
        i == chosen ? print(row, 255, 226, 120) : print(row, 170, 170, 160);
    }
    y = HEIGHT - MARGIN - LINE;
    print(buttons, 150, 190, 200);
    SDL_RenderPresent(g_pen);
    show_board();
}

enum { UP = 1, DOWN = 2, YES = 4, NO = 8 };

// Which button is down now, or for a test (ROR_SCREEN_PRESS=down,x;FILE.bmp: one a
// question's look, and the last picture as a file) the next of its list.
int button_now()
{
    static std::string *test;
    if (!test) {
        const char *asked = getenv("ROR_SCREEN_PRESS");
        test = new std::string(asked ? asked : "");
    }
    if (!test->empty() || g_opt.headless) {
        const size_t file = test->find(';');
        if (file != std::string::npos && g_board)
            SDL_SaveBMP(g_board, test->c_str() + file + 1);
        const std::string keys = test->substr(0, file), now = keys.substr(0, keys.find(','));
        test->erase(0, now.size() + (now.size() < keys.size()));
        return now == "up" ? UP : now == "down" ? DOWN : now == "x" ? YES : NO;
    }
#ifdef __vita__
    SceCtrlData pad = {};
    sceCtrlPeekBufferPositive(0, &pad, 1);
    return (pad.buttons & SCE_CTRL_UP ? UP : 0) | (pad.buttons & SCE_CTRL_DOWN ? DOWN : 0)
        | (pad.buttons & SCE_CTRL_CROSS ? YES : 0) | (pad.buttons & SCE_CTRL_CIRCLE ? NO : 0);
#else
    if (!g_board_window)
        return NO;
    int down = 0;
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT)
            return NO;
        if (e.type == SDL_EVENT_GAMEPAD_ADDED)
            SDL_OpenGamepad(e.gdevice.which);
        if (e.type == SDL_EVENT_KEY_DOWN)
            down |= e.key.key == SDLK_UP ? UP : e.key.key == SDLK_DOWN ? DOWN : e.key.key == SDLK_RETURN || e.key.key == SDLK_X ? YES
                : e.key.key == SDLK_ESCAPE || e.key.key == SDLK_O ? NO : 0;
        if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
            down |= e.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_UP ? UP : e.gbutton.button == SDL_GAMEPAD_BUTTON_DPAD_DOWN ? DOWN
                : e.gbutton.button == SDL_GAMEPAD_BUTTON_SOUTH ? YES : e.gbutton.button == SDL_GAMEPAD_BUTTON_EAST ? NO : 0;
    }
    return down;
#endif
}

// Shows the text, and the rows to choose from if there are any, until X or O. The
// row, or -1 for O.
int ask(const std::string &title, const std::vector<std::string> &text, const std::vector<std::string> &rows, const std::string &buttons)
{
    fprintf(stderr, "[ror] screen: %s\n", title.c_str());
    for (const std::string &t : text)
        fprintf(stderr, "[ror] screen:   %s\n", t.c_str());
    for (const std::string &r : rows)
        fprintf(stderr, "[ror] screen:   - %s\n", r.c_str());
    fflush(stderr);
    int chosen = rows.empty() ? -1 : 0;
    [[maybe_unused]] int held = getenv("ROR_SCREEN_PRESS") ? 0 : ~0;     // what is down already does not count
    bool again = true;
    for (;;) {
        if (again)
            draw_board(title, text, rows, chosen, buttons);
        else
            show_board();
        again = false;
        const int now = button_now();
#ifdef __vita__
        const int fresh = now & ~held;      // the pad says what is down, not what changed
#else
        const int fresh = now;
#endif
        held = now;
        if (fresh & (UP | DOWN) && !rows.empty()) {
            const int n = (int)rows.size();
            chosen = (chosen + (fresh & UP ? n - 1 : 1)) % n;
            again = true;
        }
        if (fresh & NO)
            return -1;
        if (fresh & YES)
            return std::max(chosen, 0);
        SDL_Delay(30);
    }
}

// ------------------------------------------------------------------ the folder
// As it was given. Constructed before main.cpp's early constructor, which sets it.
std::string g_folder __attribute__((init_priority(101)));

// The messages of the runs before stay: a second try must not lose the first.
void turn_messages()
{
    enum { KEPT = 4 };
    auto name = [](int k) { return "messages-" + std::to_string(k) + ".txt"; };
    struct stat st;
    if (stat("messages.txt", &st) != 0)
        return;
    remove(name(KEPT).c_str());
    for (int k = KEPT; k > 1; k--)
        rename(name(k - 1).c_str(), name(k).c_str());
    rename("messages.txt", name(1).c_str());
}

// What std::terminate stops for, in words.
[[noreturn]] void uncaught()
{
    static bool once;
    if (!once) {
        once = true;
        std::string what = "an exception that nobody caught";
        try {
            if (std::current_exception())
                std::rethrow_exception(std::current_exception());
        } catch (const std::bad_alloc &) {
            what = "there was no memory left (std::bad_alloc)";
            if (const size_t asked = room_refused())
                what += ", for " + std::to_string(asked) + " bytes";
        } catch (const std::exception &e) {
            what += std::string(": ") + e.what();
        } catch (...) {
        }
        finish(EXIT_CRASH, what.c_str());
    }
    abort();
}

std::vector<std::string> images()
{
    std::vector<std::string> all;
    if (DIR *d = opendir(".")) {
        while (const dirent *e = readdir(d)) {
            const std::string name = e->d_name;
            // "._NAME.iso" is what a Mac leaves beside a file it copies.
            if (name.size() > 4 && name[0] != '.' && SDL_strcasecmp(name.c_str() + name.size() - 4, ".iso") == 0)
                all.push_back(name);
        }
        closedir(d);
    }
    std::sort(all.begin(), all.end());
    return all;
}

}  // namespace

#ifdef __vita__
// The display's memory is asked for once, before SDL's renderer takes what there is.
bool screen_show(const void *pixels)
{
    static void *shown;
    static bool asked;
    if (!asked) {
        asked = true;
        // 256 KB is what this kind of memory comes in.
        const SceSize size = (4 * WIDTH * HEIGHT + 0x3FFFF) & ~0x3FFFFu;
        const SceUID block = sceKernelAllocMemBlock("plain screen", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, size, nullptr);
        if (block < 0 || sceKernelGetMemBlockBase(block, &shown) < 0) {
            fprintf(stderr, "rorpc: no memory for the plain screen: %08X\n", (unsigned)block);
            shown = nullptr;
        }
    }
    if (!shown)
        return false;
    memcpy(shown, pixels, 4 * WIDTH * HEIGHT);
    SceDisplayFrameBuf frame = {};
    frame.size = sizeof frame;
    frame.base = shown;
    frame.pitch = WIDTH;
    frame.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;
    frame.width = WIDTH;
    frame.height = HEIGHT;
    return sceDisplaySetFrameBuf(&frame, SCE_DISPLAY_SETBUF_NEXTFRAME) >= 0;
}
#endif

bool start_folder(const std::string &dir, std::string &err)
{
    if (g_opt.folder) {
        err = "--folder: only once";
        return false;
    }
    g_opt.folder = true;
    g_folder = dir;
    std::set_terminate(uncaught);
#ifdef _WIN32
    mkdir(dir.c_str());
#else
    mkdir(dir.c_str(), 0777);
#endif
    if (chdir(dir.c_str()) != 0) {
        err = say("There is no folder ", "No existe la carpeta ") + dir + say(", and it cannot be made.", ", y no se puede crear.");
        return false;
    }
    turn_messages();
    if (!freopen("messages.txt", "w", stderr)) {
        err = say("Nothing can be written in ", "No se puede escribir en ") + dir + say(". Is the memory card full?", ". ¿Está llena la tarjeta de memoria?");
        return false;
    }
    setvbuf(stderr, nullptr, _IOLBF, 1024);
    start_step(STEP_PROGRAM, "%s %s; %s", __DATE__, __TIME__, guest_places().c_str());
#ifdef __vita__
    const int asked = scePowerSetArmClockFrequency(444);        // the most there is; 333 if nobody asks (G)
    log("processor: %d MHz%s", scePowerGetArmClockFrequency(), asked < 0 ? ", and it takes no more" : "");
#endif
    room_report();
    return true;
}

// The disc's image in the folder. If only one of several is the right disc there is
// nothing to ask.
bool start_disc(std::string &err)
{
    std::vector<std::string> good, rows, bad;
    for (;;) {
        good.clear();
        bad.clear();
        for (const std::string &name : images()) {
            const std::string wrong = disc_complaint(name, spanish());
            log("disc image %s: %s", name.c_str(), wrong.empty() ? "right" : wrong.c_str());
            if (wrong.empty())
                good.push_back(name);
            else
                bad.push_back(name + ": " + wrong);
        }
        if (!good.empty())
            break;
        std::vector<std::string> text;
        if (bad.empty()) {
            text = {say("There is no disc image (a file that ends in .iso) in this folder:", "No hay ninguna imagen del disco (un archivo que termine en .iso) en esta carpeta:"),
                "  " + g_folder, "",
                say("Copy there the .iso of your own Rule of Rose disc, the American one (SLUS-21448).",
                    "Copia ahí el .iso de tu propio disco de Rule of Rose, el americano (SLUS-21448).")};
        } else {
            text = {say("The disc image cannot be used:", "La imagen del disco no sirve:"), ""};
            text.insert(text.end(), bad.begin(), bad.end());
            text.insert(text.end(), {"", say("It has to be the .iso of your own Rule of Rose disc, the American one (SLUS-21448), in this folder:",
                    "Tiene que ser el .iso de tu propio disco de Rule of Rose, el americano (SLUS-21448), en esta carpeta:"), "  " + g_folder});
        }
        if (ask(say("Rule of Rose: no disc", "Rule of Rose: falta el disco"), text, {}, say("X  look again     O  leave", "X  buscar otra vez     O  salir")) < 0) {
            err = say("no disc image in ", "no hay imagen del disco en ") + g_folder;
            close_board();
            return false;
        }
    }
    int n = 0;
    if (good.size() > 1) {
        n = ask("Rule of Rose", {say("There are several images of the disc. Which one?", "Hay varias imágenes del disco. ¿Cuál?")}, good,
            say("Up, down  choose     X  play     O  leave", "Arriba, abajo  elegir     X  jugar     O  salir"));
        if (n < 0) {
            err = say("no disc image was chosen", "no se eligió ninguna imagen del disco");
            close_board();
            return false;
        }
    }
    close_board();
    g_opt.iso = good[(size_t)n];
    return true;
}

// ------------------------------------------------------------------- the trail
// A start in numbered steps, the same number for the same thing every time. Each is on
// the card before the next begins, so the last one says where a start ended.
static const char *const kSteps[] = {
    nullptr, "the program runs", "the disc's image", "the PS2's memory", "the game's program", "its pointers",
    "the disc is open", "the window", "the sound", "the game's own constructors", "the game's main",
    "the first vsync", "the first picture on the screen", "the first picture that is not all one colour",
};
static_assert(sizeof kSteps / sizeof kSteps[0] == STEPS + 1, "a name for each step");
static std::atomic<int> g_step;

void start_step(int step, const char *fmt, ...)
{
    if (!g_opt.folder)
        return;
    char more[300] = "";
    if (fmt) {
        va_list ap;
        va_start(ap, fmt);
        vsnprintf(more, sizeof more, fmt, ap);
        va_end(ap);
    }
    g_step = step;
    char line[400];
    snprintf(line, sizeof line, "step %d of %d: %s%s%s", step, STEPS, kSteps[step], more[0] ? ": " : "", more);
    log("%s", line);
#ifndef _WIN32
    fsync(fileno(stderr));
#endif
#ifdef __vita__
    // The same on the screen until the game has something to show. If it stays, it says where.
    static std::vector<std::string> *shown;
    static bool over;                   // the screen is the game's now
    over |= step >= STEP_FIRST_VSYNC;
    if (over)
        return;
    if (!shown)
        shown = new std::vector<std::string>;
    shown->push_back(line);
    draw_board("Rule of Rose", *shown, {}, -1, say("Starting...", "Arrancando..."));
#endif
}

// What the graphics card did since the last time, for each picture of the game's shown.
static void card_report(long vsyncs)
{
    static GlCounts was;
    const GlCounts now = gl_counts();
    const unsigned pictures = now.pictures - was.pictures;
    if (!pictures) {
        // Without a window nothing is shown, but what is brought back from the card must be seen on a PC too.
        if (vsyncs > 0 && now.draws != was.draws)
            log("card: each vsync %.1f draws, %.2f loads, %.2f stores, %.2f reads", (double)(now.draws - was.draws) / (double)vsyncs, (double)(now.loads - was.loads) / (double)vsyncs,
                (double)(now.stores - was.stores) / (double)vsyncs, (double)(now.reads - was.reads) / (double)vsyncs);
        was = now;
        return;
    }
    const auto each = [&](unsigned GlCounts::*what) { return (double)(now.*what - was.*what) / pictures; };
    log("card: %u pictures drawn, shown %u times; in each drawn one %.0f draws in %.0f passes, %.0f vertices, %.0f thousand pixels; %.2f new textures of %.0f thousand texels in all; "
        "%.2f loads, %.2f stores, %.2f reads", pictures, now.shows - was.shows, each(&GlCounts::draws), each(&GlCounts::passes), each(&GlCounts::vertices), each(&GlCounts::pixels) / 100,
        each(&GlCounts::textures), each(&GlCounts::texels) / 1000, each(&GlCounts::loads), each(&GlCounts::stores), each(&GlCounts::reads));
    static const char *const kWhy[GL_ENDS] = {"another target", "another depth", "a target as texture", "reading the picture", "a load", "a store", "a read", "the end", "no room"};
    std::string why, reads;
    char part[80];
    for (int k = 0; k < GL_ENDS; k++)
        if (const unsigned n = now.ended[k] - was.ended[k]) {
            snprintf(part, sizeof part, ", %.2f %s", (double)n / pictures, kWhy[k]);
            why += part;
        }
    for (int k = 0; k < GL_READS; k++)
        if (const unsigned n = now.read_by[k] - was.read_by[k]) {
            if (k < GL_READ_DATE)
                snprintf(part, sizeof part, ", %.2f with %d%d%d%d", (double)n / pictures, k / 27, k / 9 % 3, k / 3 % 3, k % 3);
            else
                snprintf(part, sizeof part, ", %.2f %s", (double)n / pictures, k == GL_READ_DATE ? "by its alpha test" : k == GL_READ_PABE ? "by PABE" : "of itself");
            reads += part;
        }
    log("card: %.2f scenes%s%s%s", each(&GlCounts::scenes), why.c_str(), reads.empty() ? "" : "; draws that read the picture (A B C D)", reads.c_str());
    if (now.alphas != was.alphas)
        log("card: %.0f passes in each %s the alpha alone, %.0f of them for nothing%s", each(&GlCounts::alphas), now.memory_most ? "are for" : "would, on a PS Vita, be for",
            each(&GlCounts::spared), now.memory_most ? ": left out" : "");
    // The alpha tests, by what they keep when they fail, and what was left of them (gl_less). Before that: each a draw or two of a Vita's chip.
    std::string tests;
    for (int k = 0; k < 4; k++) {
        static const char *const kKeeps[] = {"nothing", "colour and alpha", "depth", "colour"};
        static const char *const kLeft[] = {"draw nothing", "need no test", "what fails is not seen", "stay"};
        std::string how;
        for (int t = 0; t < GlCounts::TESTS; t++)
            if (const unsigned n = now.tests[k][t].draws - was.tests[k][t].draws) {
                snprintf(part, sizeof part, "%s %s %.0f in %.1f", how.empty() ? "" : ",", kLeft[t], (double)(now.tests[k][t].pixels - was.tests[k][t].pixels) / pictures / 100, (double)n / pictures);
                how += part;
            }
        if (!how.empty())
            tests += std::string("; failing keeps ") + kKeeps[k] + ":" + how;
    }
    if (!tests.empty())
        log("card: alpha tests, thousands of pixels in each and in how many draws%s", tests.c_str());
    // What the pixels are: the kinds of draws with the most of them. Those behind something count too.
    struct { unsigned look, draws, pixels; } kinds[GlCounts::KINDS];
    for (int k = 0; k < GlCounts::KINDS; k++)
        kinds[k] = {now.kinds[k].look, now.kinds[k].draws - was.kinds[k].draws, now.kinds[k].pixels - was.kinds[k].pixels};
    std::sort(kinds, kinds + GlCounts::KINDS, [](const auto &a, const auto &b) { return a.pixels > b.pixels; });
    std::string most;
    for (int k = 0; k < 8 && kinds[k].pixels; k++) {
        const unsigned l = kinds[k].look, blend = l / GL_KIND_BLEND;
        char how[16] = "";
        if (blend)
            snprintf(how, sizeof how, "%u%u%u%u", (blend - 1) / 27, (blend - 1) / 9 % 3, (blend - 1) / 3 % 3, (blend - 1) % 3);
        snprintf(part, sizeof part, "; %.0f in %.1f draws:", (double)kinds[k].pixels / pictures / 100, (double)kinds[k].draws / pictures);
        most += part;
        most += !l ? " others" : l & GL_KIND_SCREEN ? " the whole screen" : " shapes";
        most += l & GL_KIND_SMALL ? " in a small target" : "";
        most += l & GL_KIND_TARGET ? ", of a picture drawn" : l & GL_KIND_TEXTURE ? ", textured" : "";
        most += l & GL_KIND_FOG ? ", fog" : "";
        most += l & GL_KIND_TEST ? ", alpha test" : "";
        most += blend ? std::string(", blended ") + how : "";
        most += l & GL_KIND_BEHIND ? "" : ", no depth test";
        most += l & GL_KIND_DEPTH ? "" : ", no depth written";
    }
    if (!most.empty())
        log("card: thousands of pixels in each%s", most.c_str());
    // What the chip works at: its programs with the most instructions, and why not a shorter one (gsgl_chip.h).
    struct { unsigned look, pixels, work; } programs[GlCounts::PROGRAMS];
    for (int k = 0; k < GlCounts::PROGRAMS; k++)
        programs[k] = {now.programs[k].look, now.programs[k].pixels - was.programs[k].pixels, now.programs[k].work - was.programs[k].work};
    std::sort(programs, programs + GlCounts::PROGRAMS, [](const auto &a, const auto &b) { return a.work > b.work; });
    most.clear();
    for (int k = 0; k < 10 && programs[k].work; k++) {
        static const char *const kFamily[] = {"short", "quick", "usual"}, *const kTexture[] = {"", "", ", nearest", ", wraps by itself", ", two filters or clear"};
        static const char *const kNot[CHIP_WHYS] = {"reads the picture", "FBA", "TFX", "another test", "colours alone", "nearest", "two filters", "wraps by itself", "clear where black"};
        const unsigned l = programs[k].look, family = l >> 1 & 3, last = l >> 7 & 7, why = l >> 11;
        snprintf(part, sizeof part, "; %.1f for %.0f:", (double)programs[k].work / pictures / 1000, (double)programs[k].pixels / pictures / 100);
        most += part;
        most += std::string(l ? " " : " others") + (l ? kFamily[family] : "");
        most += l && family == 0 && last >= 3 ? ", a region" : "";
        most += !l || family < 2 ? "" : last ? kTexture[last] : ", no texture";
        most += l >> 5 & 1 ? ", fog" : "";
        most += l >> 6 & 1 ? ", alpha test" : "";
        most += l >> 10 & 1 ? ", for the alpha" : "";
        std::string not_short;
        for (int w = 0; w < CHIP_WHYS; w++)
            if (why >> w & 1)
                not_short += (not_short.empty() ? "" : ", ") + std::string(kNot[w]);
        most += not_short.empty() ? "" : " (" + not_short + ")";
    }
    if (!most.empty())
        log("card: %.1f million instructions for the pixels in each%s; of these, and for how many thousand pixels%s", each(&GlCounts::work) / 1000,
            now.memory_most ? "" : " on a PS Vita, without the alpha's own passes", most.c_str());
    if (now.memory_most) {
        const unsigned lates = now.lates - was.lates;
        const auto ms = [&](unsigned GlCounts::*what) { return each(what) / 1000; };
        log("card: ms in each: orders %.1f, textures and loads %.1f, stores and reads %.1f, of these %.1f waiting; the window waited %.1f; the chip ended %.1f after "
            "its last order; memory %u of %u MB", ms(&GlCounts::drawing), ms(&GlCounts::loading), ms(&GlCounts::storing), ms(&GlCounts::waited), ms(&GlCounts::shown),
            lates ? (double)(now.late - was.late) / lates / 1000 : 0.0, now.memory >> 10, now.memory_most >> 10);
        log("card: %.0f settings in each for the chip, and %.0f that it had already; %.0f draws were as the one before but for their triangles", each(&GlCounts::told),
            each(&GlCounts::known), each(&GlCounts::alike));
        log("card: %.1f waits for the chip in each, with %.0f looks at it", each(&GlCounts::waits), each(&GlCounts::looks));
    }
    was = now;
}

// Where the time went since the last time, in ms for each vsync. The threads work side
// by side: each has a line, whose numbers add up to the vsync's own time.
static void spent_report(long vsyncs)
{
    struct Now {
        uint64_t in[SPENT_THREADS][SPENT_PARTS], processor[SPENT_THREADS], looks;
        uint32_t i3d, sent[SENT_PARTS];
    };
    static Now was;
    Now now = {};
    for (int t = 0; t < SPENT_THREADS; t++) {
        const Spent &s = g_spent[t];
        for (int p = 0; p < SPENT_PARTS; p++)
            now.in[t][p] = s.in[p];
        now.processor[t] = s.processor();
        now.looks += s.looks;
    }
    now.i3d = g_spent_i3d;
    for (int p = 0; p < SENT_PARTS; p++)
        now.sent[p] = g_sent[p];
    const auto each = [&](uint64_t a, uint64_t b) { return a > b ? (double)(a - b) / 1000 / (double)vsyncs : 0.0; };
    static const char *const kPart[SPENT_PARTS] = {"nothing to do", "waiting for another thread", "waiting for the chip", "the game's own code", "i3d and its interpreter",
        "decoding films", "their colours", "sound", "disc", "copying what goes to the GS", "looking at the pictures in it", "the window's events and pads", "showing the picture", "waiting for a vsync", "paused", "VIF1 and VU1", "GIF and GS",
        "the game's pictures into GS memory", "GS memory to and from the card's", "orders to the card", "drawing pixels"};
    std::string processor;
    char part[96];
    for (int t = 0; vsyncs > 0 && t < SPENT_THREADS; t++) {
        const std::string name = t == SPENT_T_GAME ? "game" : t == SPENT_T_VU ? "VU1" : t == SPENT_T_BETWEEN ? "half way" : t == SPENT_T_GS ? "GS" : t == SPENT_T_FILM ? "films" : t == SPENT_T_FILM_TOO ? "films too" : t == SPENT_T_CARD ? "OpenGL" : t == SPENT_T_AHEAD ? "VU1 ahead" : "pixels " + std::to_string(t - SPENT_T_PIXELS + 1);
        double ms[SPENT_PARTS], all = 0;
        for (int p = 0; p < SPENT_PARTS; p++)
            ms[p] = each(now.in[t][p], was.in[t][p]);
        // Its time was looked at in one vsync of so many, and was the game's in the others.
        const double hidden = std::min(ms[SPENT_GAME], ms[SPENT_I3D] * (SPENT_I3D_OF - 1));
        ms[SPENT_GAME] -= hidden;
        ms[SPENT_I3D] += hidden;
        for (int p = 0; p < SPENT_PARTS; p++)
            all += ms[p];
        if (all - ms[SPENT_IDLE] < 0.05)
            continue;
        std::string line;
        for (int n = 0; n < SPENT_PARTS; n++) {         // the longest first
            const int p = (int)(std::max_element(ms, ms + SPENT_PARTS) - ms);
            if (ms[p] < 0.05)
                break;
            snprintf(part, sizeof part, "%s%s %.1f", line.empty() ? "" : ", ", kPart[p], ms[p]);
            line += part;
            ms[p] = 0;
        }
        log("time: %s, %.1f ms each vsync: %s", name.c_str(), all, line.c_str());
        if (const double given = each(now.processor[t], was.processor[t])) {
            snprintf(part, sizeof part, "%s%s %.1f", processor.empty() ? "" : ", ", name.c_str(), given);
            processor += part;
        }
    }
    if (vsyncs > 0 && now.looks != was.looks) {
        static double look;             // what one costs, in microseconds
        if (look == 0) {
            const uint32_t from = spent_now();
            volatile uint32_t seen = 0;
            for (int k = 0; k < 1998; k++)
                seen = spent_now();
            (void)seen;
            look = (spent_now() - from) / 2000.0 + 0.001;
        }
        const double looks = (double)(now.looks - was.looks) / (double)vsyncs;
        log("time: a processor's ms each vsync: %s; %.0f calls of i3d; %.0f looks at the clock, %.2f ms", processor.empty() ? "not known here" : processor.c_str(),
            (double)(now.i3d - was.i3d) / (double)vsyncs, looks, looks * look / 1000);
    }
    if (vsyncs > 0 && now.sent[SENT_COPIED] != was.sent[SENT_COPIED]) {
        double n[SENT_PARTS];
        for (int p = 0; p < SENT_PARTS; p++)
            n[p] = (double)(uint32_t)(now.sent[p] - was.sent[p]) / (double)vsyncs;
        log("time: sent each vsync: %.0f KB copied, in %.0f pieces; %.1f pictures of %.0f KB by reference, %.2f of %.1f KB new; put into the GS's memory %.0f KB, moved in it %.0f",
            n[SENT_COPIED] / 64, n[SENT_PIECES], n[SENT_PICTURES], n[SENT_TEXELS] / 64, n[SENT_NEW], n[SENT_NEW_TEXELS] / 64, n[SENT_PUT] / 4, n[SENT_MOVED] / 4);
        log("time: looked at each vsync: %.0f KB of those; %.1f pictures of %.0f KB the same chain had sent already", (n[SENT_TEXELS] - n[SENT_TWICE_TEXELS]) / 64, n[SENT_TWICE],
            n[SENT_TWICE_TEXELS] / 64);
        log("time: VU1 each vsync: %.0f programs, %.0f quadwords unpacked, %.0f of them the slower way, %.0f vertices, %.0f lit; %.0f corners of strips, %.0f of them near the view's edge, %.0f of no triangle that shows, %.0f triangles cut; "
            "%.0f corners the slower way, %.1f routines interpreted",
            n[SENT_PROGRAMS], n[SENT_UNPACKED], n[SENT_UNPACKED_SLOWLY], n[SENT_PLACED], n[SENT_LIT], n[SENT_CORNERS], n[SENT_CORNERS_NEAR], n[SENT_CORNERS_UNSEEN], n[SENT_CUT], n[SENT_CORNERS_SLOW],
            n[SENT_INTERPRETED]);
        if (n[SENT_GS_BEGUN] > 0)
            log("time: GS each vsync: %.0f corners of strips, %.0f of them the quick way; %.0f draws worked out, and %.0f that had the last one's registers", n[SENT_GS_CORNERS], n[SENT_GS_CORNERS_QUICK],
                n[SENT_GS_BEGUN], n[SENT_GS_AGAIN]);
        if (n[SENT_AHEAD_GIVEN] > 0)
            log("time: ahead of VU1 each vsync: %.0f programs of those; asked %.1f times, %.1f of them good; else the memory was another %.1f, too late %.1f, not known %.1f",
                n[SENT_AHEAD], n[SENT_AHEAD_GIVEN], n[SENT_AHEAD_TAKEN], n[SENT_AHEAD_CHANGED], n[SENT_AHEAD_LATE], n[SENT_AHEAD_UNKNOWN]);
    }
    was = now;
}

// Every so often a line that says that the game goes on, how fast, and with how much
// memory: a slow console and one that hangs look the same on the screen.
// With --folder; else ROR_PULSE=1 in the environment asks for it.
void start_pulse()
{
    if (!g_opt.folder && !getenv("ROR_PULSE")) {
        g_gl_looked_at = false;
        return;
    }
    std::thread([] {
        const auto began = std::chrono::steady_clock::now();
        long last = 0, still = 0;
        for (int at = 10, before = 0;; at += 10) {
            std::this_thread::sleep_until(began + std::chrono::seconds(at));
#ifdef __vita__
            // Else it dims its screen and goes to sleep in the middle of a film or a long wait.
            sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);
#endif
            if (at > 30 && at % 60)
                continue;
            const long now = g_vsyncs;
            if (now != last) {
                log("pulse: %d s, vsync %ld, %.1f a second (60 is full speed)", at, now, (double)(now - last) / (at - before));
                still = 0;
            } else if (!g_paused && still++ < 3) {
                char stubs[512];
                last_stubs(stubs, sizeof stubs);
                log("pulse: %d s, still at vsync %ld, after step %d; last stubs called: %s", at, now, (int)g_step, stubs[0] ? stubs : "(none)");
                ee_report();
            }
            const long vsyncs = now - last;
            last = now;
            before = at;
            spent_report(vsyncs);
            sampler_report(vsyncs);
            waits_report();
            room_report();
            card_report(vsyncs);
#ifndef _WIN32
            fsync(fileno(stderr));
#endif
        }
    }).detach();
}

// The end, told where it is seen.
void start_failed(const char *why)
{
    ask(say("Rule of Rose stopped", "Rule of Rose se detuvo"), {why, "",
        say("The whole story is in this file. To get help, send it:", "Todo lo que pasó está en este archivo. Para pedir ayuda, mándalo:"), "  " + g_folder + "/messages.txt"}, {},
        say("X or O  leave", "X u O  salir"));
}

}  // namespace ror
