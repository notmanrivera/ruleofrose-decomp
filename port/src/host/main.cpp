// rorpc: milestone 1 of the PC port (notes/research/duet-2026-12/report.md,
// task 4). Reserves the PS2's memory at its own addresses,
// copies the user's ELF there, opens a window with SDL3 and calls the
// game's main, which runs as far as the C code goes; every function still
// in assembly is a stub that logs its first call.
#include "enhance.h"
#include "runtime.h"
#include "spent.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#elif !defined(__vita__)
#include <sys/mman.h>
#include <ucontext.h>
#endif

#include <SDL3/SDL.h>
// Our own main: SDL_main.h only for SDL_SetMainReady.
#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>

// The game's main (src/unk/002043DC.cpp, compiled with -Dmain=ror_game_main).
int ror_game_main(int argc, char **argv);

// The functions of the game's .ctors list, which crt0 (__do_global_ctors,
// 0x00272938) calls last to first before main. They construct the global
// objects: BedMemory, MagSystem, GamMan, GamTaskMan, EmyManager...
extern "C" {
void wrdSrvStaticCtor();       // snd/sndman
void gameGlobalsStaticCtor();       // unk/002039A4
void scrStaticInit();
void mnuMcdStaticCtor();
}

namespace ror {

// Set by the early constructor: constructed before it (see below).
static std::string g_arg_error __attribute__((init_priority(101)));
static std::string g_setup_error __attribute__((init_priority(101)));
static bool g_help;
static bool g_launcher;             // opened with no options: the first screen
static bool g_no_disc;              // --folder: there was none, and the player knows
static std::string g_dropped __attribute__((init_priority(101)));      // the file dropped on the program

static const char kUsage[] =
    "usage: rorpc [options] [-- game arguments]\n"
    "Without options, or with a disc image alone: the first screen, which asks for the\n"
    "disc, keeps where it is and starts the game.\n"
    "  --play              start the game with what was chosen there\n"
    "  --elf PATH          your copy of SLUS_214.48 (Rule of Rose, USA): its data is\n"
    "                      copied to the PS2 addresses the game uses (default: the\n"
    "                      one in the disc)\n"
    "  --iso PATH          your disc image (ISO 9660), served as cdrom0:\n"
    "  --disc DIR          or a directory with the disc's files\n"
    "  --card DIR          the memory card in slot 1 (default: ./ror-card)\n"
    "  --improve LIST      optional changes, off by default: all, or name[=value],...\n"
    "  --settings FILE     the same from a file, one name=value a line\n"
    "  --folder DIR        everything is in DIR, as on a PS Vita: options.txt, if there is\n"
    "                      one, and the disc's image, which needs no option; what goes\n"
    "                      wrong is told on a plain screen and in messages.txt\n"
    "  --options FILE      options like these from a file, one a line with its value\n"
    "  --keys NAME         the keys: modern (the default) or classic\n"
    "  --prompts NAME      the menus' button pictures: auto (what was used last), keys or pad\n"
    "  --frames N          exit after N vsyncs\n"
    "  --timeout SECONDS   exit if no vsync comes for this long, saying where the game is\n"
    "  --headless          SDL's dummy video driver, no OpenGL (CI)\n"
    "  --fullscreen        all the screen; F11 or Alt+Enter change it\n"
    "  --no-gl             a window that does not use the graphics card\n"
    "  --models DIR        rooms for --improve models (default: models)\n"
    "  --textures DIR      larger textures for --improve textures (default: textures)\n"
    "  --dump-textures DIR write the game's textures there, by the names those need\n"
    "  --photos DIR        where the photo mode's pictures go (default: the folder\n"
    "                      Rule of Rose in your pictures)\n"
    "  --screenshots DIR   write the picture as DIR/<vsync>.png, also with --headless\n"
    "  --every N           one screenshot every N vsyncs (default 60)\n"
    "  --draw-last N       draw only the N vsyncs before each screenshot, to play a long\n"
    "                      list of --press faster; an N:more already answered takes none\n"
    "  --queue MB          less memory for drawing that waits for its thread (4 on a PS\n"
    "                      Vita; the game waits sooner)\n"
    "  --touch-buttons W   L2, R2, L3 and R3 on touch panels: front, back, both or off\n"
    "  --tour              the game goes by itself through all rooms and measures each\n"
    "                      (tour.txt); it has a memory card of its own, tour-card\n"
    "  --draw-threads N    how many threads draw the pixels (default: by the machine)\n"
    "  --ahead W           a processor with nothing to do does some of VU1's programs before\n"
    "                      their turn: off, on, or check (does them twice and compares)\n"
    "  --chain N           how what the game sends to be drawn is copied: 3 (default), or 0,\n"
    "                      the old way, to compare with\n"
    "  --sample[=THREADS]  the functions that take the most time, every minute: of the\n"
    "                      game, or of game,vu1,gs,films or all (PS Vita; elsewhere the\n"
    "                      game's alone, in a build with -DROR_CALLS=ON)\n"
    "  --gs-trace N:FILE   list what the GS draws in the frame that ends at vsync N\n"
    "  --wav FILE          write the sound as a WAV file, also with --headless\n"
    "  --fast              do not hold the game to 60 vsyncs a second\n"
    "  --do N:WHAT[=V],..  for tests, at vsync N: room, thing, foes, hurt, health, step, chapter, smell or drop\n"
    "  --press N:BUTTON,.. press buttons by themselves, each at vsync N for 6 vsyncs:\n"
    "                      up down left right start select cross circle square\n"
    "                      triangle l1 l2 r1 r2 (for tests). N-M:BUTTON holds it from N\n"
    "                      to M; N-M/P:BUTTON presses it every P vsyncs. @FILE reads\n"
    "                      the list from a file, separated by commas or lines; at N:more\n"
    "                      the game stops until the file has more items; N:keep does\n"
    "                      the same and keeps the game as it is, N:back returns to it\n"
    "  --stop-at-first-stub  exit at the first call of a function without a body\n"
    "  --quiet-stubs       no line per first call (the summary at exit stays)\n"
    "  --assert-abort      exit at the first failed ASSERT (default: log and go on)\n"
    "  --allow-unknown-elf load an ELF whose SHA-1 is not SLUS_214.48's\n"
    "  --log PATH          also write the log to PATH\n"
    "Without --elf and a disc the game's data is zero: the run shows how far init gets.\n";

// "900:start,1000-1200:up": see --press.
static void parse_presses(std::string list)
{
    g_opt.presses.clear();
    if (list[0] == '@') {
        g_opt.press_file = list;
        FILE *f = fopen(list.c_str() + 1, "r");
        if (!f) {
            g_arg_error = "--press: cannot read " + list.substr(1);
            return;
        }
        list.clear();
        for (int c; (c = fgetc(f)) != EOF;)
            list += c == '\n' ? ',' : (char)c;
        fclose(f);
    }
    static const struct { const char *name; unsigned bit; } buttons[] = {
        {"select", 0x0001}, {"l3", 0x0002}, {"r3", 0x0004}, {"start", 0x0008}, {"up", 0x0010}, {"right", 0x0020},
        {"down", 0x0040}, {"left", 0x0080}, {"l2", 0x0100}, {"r2", 0x0200},
        {"l1", 0x0400}, {"r1", 0x0800}, {"triangle", 0x1000}, {"circle", 0x2000},
        {"cross", 0x4000}, {"square", 0x8000}, {"more", PRESS_MORE},
        {"keep", PRESS_KEEP}, {"back", PRESS_BACK}, {"lookleft", PRESS_LOOK},
        {"lookright", PRESS_LOOK << 1}, {"lookup", PRESS_LOOK << 2}, {"lookdown", PRESS_LOOK << 3}, {"photo", PRESS_PHOTO},
        {"save", PRESS_SAVE}, {"load", PRESS_LOAD}, {"film", PRESS_FILM}, {"record", PRESS_RECORD},
    };
    for (size_t at = 0; at < list.size();) {
        size_t end = std::min(list.find(',', at), list.size());
        std::string item = list.substr(at, end - at);
        while (!item.empty() && isspace((unsigned char)item.back()))
            item.pop_back();
        at = end + 1;
        if (item.empty())
            continue;
        size_t colon = item.find(':');
        unsigned bit = 0;
        if (colon != std::string::npos)
            for (const auto &b : buttons)
                if (item.substr(colon + 1) == b.name)
                    bit = b.bit;
        char *rest;
        Options::Press p = {strtol(item.c_str(), &rest, 10), 0, 0, bit};
        p.to = p.from + 6;
        if (*rest == '-')
            p.to = strtol(rest + 1, &rest, 10);
        if (*rest == '/')
            p.every = strtol(rest + 1, &rest, 10);
        if (!bit || *rest != ':' || p.every < 0)
            g_arg_error = "--press: bad item " + item;
        g_opt.presses.push_back(p);
    }
}

bool read_press_file()
{
    if (g_opt.press_file.empty())
        return false;
    const size_t had = g_opt.presses.size();
    parse_presses(std::string(g_opt.press_file));
    return g_opt.presses.size() > had;
}

// --options: a line is an option and, after a space, its value to the end of the
// line. Empty lines and those that start with # say nothing.
static bool read_options(const std::string &path, std::vector<std::string> &out)
{
    FILE *f = fopen(path.c_str(), "r");
    if (!f)
        return false;
    std::string line;
    const auto trim = [](std::string s) {
        const size_t from = s.find_first_not_of(" \t\r"), to = s.find_last_not_of(" \t\r");
        return from == std::string::npos ? std::string() : s.substr(from, to + 1 - from);
    };
    for (int c = 0; c != EOF;) {
        c = fgetc(f);
        if (c != EOF && c != '\n') {
            line += (char)c;
            continue;
        }
        if (out.empty() && line.compare(0, 3, "\xEF\xBB\xBF") == 0)
            line.erase(0, 3);       // some editors put this first
        line = trim(line);
        if (!line.empty() && line[0] != '#') {
            const size_t space = line.find_first_of(" \t");
            out.push_back(line.substr(0, space));
            if (space != std::string::npos)
                out.push_back(trim(line.substr(space)));
        }
        line.clear();
    }
    fclose(f);
    return true;
}

static void parse_args(int argc, char **argv)
{
    if (argc < 2 || (argc == 2 && argv[1][0] != '-')) {
        g_launcher = true;
        g_dropped = argc < 2 ? "" : argv[1];
        return;
    }
    std::vector<std::string> args(argv, argv + argc);
    int files = 0;
    for (size_t i = 1; i < args.size(); i++) {
        std::string a = args[i];
        auto value = [&](const char *name) -> const char * {
            if (i + 1 >= args.size()) {
                g_arg_error = std::string(name) + " needs a value";
                return "";
            }
            return args[++i].c_str();
        };
        if (a == "--") {
            for (i++; i < args.size(); i++)
                g_opt.game_args.push_back(args[i]);
        } else if (a == "--options") {
            const std::string path = value("--options");
            std::vector<std::string> more;
            if (!g_arg_error.empty())
                break;
            if (++files > 8 || !read_options(path, more)) {
                g_arg_error = files > 8 ? "--options: files that ask for each other" : "--options: cannot read " + path;
                break;
            }
            args.insert(args.begin() + (long)i + 1, more.begin(), more.end());
        } else if (a == "--folder") {
            const std::string dir = value("--folder");
            std::vector<std::string> more;
            if (!g_arg_error.empty() || !start_folder(dir, g_arg_error))
                break;
            read_options("options.txt", more);
            args.insert(args.begin() + (long)i + 1, more.begin(), more.end());
        } else if (a == "--play") {
            launcher_play(g_arg_error);
        } else if (a == "--fullscreen") {
            g_opt.fullscreen = true;
        } else if (a == "--elf") {
            g_opt.elf = value("--elf");
        } else if (a == "--iso") {
            g_opt.iso = value("--iso");
        } else if (a == "--text") {
            g_opt.text = value("--text");
        } else if (a == "--euro-iso") {
            g_opt.euro_iso = value("--euro-iso");
        } else if (a == "--disc") {
            g_opt.disc = value("--disc");
        } else if (a == "--log") {
            g_opt.log_path = value("--log");
        } else if (a == "--frames") {
            g_opt.frames = atol(value("--frames"));
        } else if (a == "--timeout") {
            g_opt.timeout = atof(value("--timeout"));
        } else if (a == "--headless") {
            g_opt.headless = true;
        } else if (a == "--no-gl") {
            g_opt.no_gl = true;
        } else if (a == "--card") {
            g_opt.card = value("--card");
        } else if (a == "--models") {
            g_opt.models = value("--models");
        } else if (a == "--textures") {
            g_opt.textures = value("--textures");
        } else if (a == "--dump-textures") {
            g_opt.dump_textures = value("--dump-textures");
        } else if (a == "--photos") {
            g_opt.photos = value("--photos");
        } else if (a == "--screenshots") {
            g_opt.shots = value("--screenshots");
        } else if (a == "--every") {
            g_opt.shot_every = std::max(1L, atol(value("--every")));
        } else if (a == "--draw-last") {
            g_opt.draw_last = std::max(0L, atol(value("--draw-last")));
        } else if (a == "--queue") {
            g_opt.queue_mb = std::min(64L, std::max(1L, atol(value("--queue"))));
        } else if (a == "--touch-buttons") {
            const std::string v = value("--touch-buttons");
            if (v != "front" && v != "back" && v != "both" && v != "off")
                g_arg_error = "--touch-buttons: front, back, both or off";
            g_opt.touch_buttons = v == "front" ? TOUCH_FRONT : v == "back" ? TOUCH_BACK : v == "both" ? TOUCH_FRONT | TOUCH_BACK : 0;
        } else if (a == "--ahead") {
            const std::string v = value("--ahead");
            if (v != "on" && v != "off" && v != "check")
                g_arg_error = "--ahead: on, off or check";
            g_opt.ahead = v == "on" ? 1 : v == "check" ? 2 : 0;
        } else if (a == "--chain") {
            const std::string v = value("--chain");
            if (v != "0" && v != "3")
                g_arg_error = "--chain: 0 or 3";
            g_opt.chain = v == "0" ? 0 : 3;
        } else if (a == "--tour") {
            g_opt.tour = true;
        } else if (a == "--draw-threads") {
            g_opt.draw_threads = std::min(8, std::max(1, atoi(value("--draw-threads"))));
        } else if (a == "--sample") {
            g_opt.sample = "game";
        } else if (a.compare(0, 9, "--sample=") == 0) {
            g_opt.sample = a.substr(9);
            for (size_t at = 0; at <= g_opt.sample.size();) {
                const std::string one = g_opt.sample.substr(at, g_opt.sample.find(',', at) - at);
                if (one != "game" && one != "vu1" && one != "gs" && one != "films" && one != "all")
                    g_arg_error = "--sample=: game, vu1, gs and films, with commas, or all";
                at += one.size() + 1;
            }
        } else if (a == "--gs-trace") {
            g_opt.gs_trace = value("--gs-trace");
        } else if (a == "--wav") {
            g_opt.wav = value("--wav");
        } else if (a == "--improve") {
            enhance_list(value("--improve"), g_arg_error);
        } else if (a == "--settings") {
            enhance_file(value("--settings"), g_arg_error);
        } else if (a == "--keys") {
            keys_profile(value("--keys"), g_arg_error);
        } else if (a == "--prompts") {
            prompts_set(value("--prompts"), g_arg_error);
        } else if (a == "--fast") {
            g_opt.fast = true;
        } else if (a == "--do") {
            static const char *const kinds[ROR_DEV_KINDS] = {"room", "thing", "foes", "hurt", "health", "step", "chapter", "smell", "drop"};
            for (const char *s = value("--do"); *s;) {
                char what[12] = "";
                long at;
                int v = 0, used = 0, kind = 0;
                if (sscanf(s, "%ld:%11[a-z]%n", &at, what, &used) == 2)
                    while (kind < ROR_DEV_KINDS && strcmp(what, kinds[kind]) != 0)
                        kind++;
                if (!used || kind == ROR_DEV_KINDS) {
                    g_arg_error = std::string("--do: bad item ") + s;
                    break;
                }
                s += used;
                if (*s == '=')
                    v = (int)strtol(s + 1, const_cast<char **>(&s), 0);
                g_opt.asks.push_back({at, kind, v});
                s += *s == ',';
            }
        } else if (a == "--press") {
            parse_presses(value("--press"));
        } else if (a == "--stop-at-first-stub") {
            g_opt.stop_at_stub = true;
        } else if (a == "--quiet-stubs") {
            g_opt.quiet_stubs = true;
        } else if (a == "--assert-abort") {
            g_opt.assert_abort = true;
        } else if (a == "--allow-unknown-elf") {
            g_opt.allow_bad_elf = true;
        } else if (a == "-h" || a == "--help") {
            g_help = true;
        } else {
            g_arg_error = "unknown option " + a;
        }
    }
    if (!g_opt.headless)
        settings_default(g_arg_error);
    if (!g_opt.iso.empty() && !g_opt.disc.empty())
        g_arg_error = "--iso and --disc are exclusive";
    if (g_opt.folder && g_arg_error.empty() && g_opt.iso.empty() && g_opt.disc.empty() && g_opt.elf.empty())
        g_no_disc = !start_disc(g_arg_error);
}

}  // namespace ror

using namespace ror;

// Before any static constructor of the game's objects (they run at the
// default priority, 65535): they may touch guest data, which must be mapped
// and loaded. Priority 101 constructs what this uses (g_opt, the log).
#ifdef _WIN32
extern "C" int __argc;
extern "C" char **__argv;
__attribute__((constructor(102))) static void ror_early_init()
{
    // A windowed program: its messages go to the console it was started from.
    const HANDLE told = GetStdHandle(STD_ERROR_HANDLE);
    if ((!told || told == INVALID_HANDLE_VALUE) && AttachConsole(ATTACH_PARENT_PROCESS)) {
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
    }
    int argc = __argc;
    char **argv = __argv;
#elif defined(__vita__)
// Nobody gives a program options here, and only glibc would hand them to a
// constructor. Everything is in one folder (start.cpp).
__attribute__((constructor(102))) static void ror_early_init()
{
    static char name[] = "rorpc", option[] = "--folder", folder[] = "ux0:data/ruleofrose";
    static char *argv[] = {name, option, folder, nullptr};
    const int argc = 3;
#else
__attribute__((constructor(102))) static void ror_early_init(int argc, char **argv, char **)
{
#endif
    parse_args(argc, argv);
    if (!g_arg_error.empty() || g_help)
        return;
    start_step(STEP_DISC, "%s", (g_opt.iso + g_opt.disc + g_opt.elf).c_str());
    std::string err;
    if (!guest_reserve(err)) {
        g_setup_error = "guest memory: " + err;
        return;
    }
    start_step(STEP_MEMORY, "%08X-%08X", (unsigned)(uintptr_t)guest_at(PS2_RAM), (unsigned)(uintptr_t)guest_at(PS2_RAM_END));
    if (!g_opt.elf.empty() && !guest_load_elf(g_opt.elf, err))
        g_setup_error = g_opt.elf + ": " + err;
    if (g_opt.elf.empty() && (!g_opt.iso.empty() || !g_opt.disc.empty()) && !guest_load_disc(err))
        g_setup_error = g_opt.iso + g_opt.disc + ": " + err;
    if (g_setup_error.empty())
        start_step(STEP_ELF);
}

static int g_game_argc;
static char **g_game_argv;

static void run_game()
{
    if (g_enhance.models != 0.0f && PS2_RAM_END == 0x02000000) {
        log("models: this program was built without the memory they need (-DROR_MORE_MEMORY=ON)");
        g_enhance.models = 0.0f;
    }
    enhance_report();
    enhance_playing();
    log("running the game's global constructors");
    start_step(STEP_CONSTRUCTORS);
    {
        GameFloat game;
        mnuMcdStaticCtor();
        scrStaticInit();
        gameGlobalsStaticCtor();
        wrdSrvStaticCtor();
    }
    log("calling the game's main");
    start_step(STEP_MAIN);
    int r;
    {
        GameFloat game;
        r = ror_game_main(g_game_argc, g_game_argv);
    }
    char why[64];
    snprintf(why, sizeof why, "the game's main returned %d", r);
    finish(EXIT_GAME_RETURNED, why);
}

// The game does signed arithmetic on addresses (`0x40 - (int)buf % 0x40`),
// which are all below 0x80000000 on the PS2 and in a 32-bit Windows process.
// Linux puts the stack at the top of the address space, so the game gets one
// of its own lower down. If the PS2's RAM was moved above 0x80000000, the stack
// goes there too, as a system that puts one there would put the other.
static void *g_low_stack;
static const size_t kLowStack = 8 << 20;
static void run_game_there()
{
    room_thread("game", g_low_stack, kLowStack);
    spent_begin(SPENT_T_GAME, SPENT_GAME);
    start_sampler();
    run_game();
}
static void run_game_on_low_stack()
{
#if !defined(_WIN32) && !defined(__vita__)
    const uint32_t ram = (uint32_t)(uintptr_t)guest_at(PS2_RAM);
    void *want = (void *)(uintptr_t)(ram >> 31 ? (ram & 0xF0000000) + 0x0E000000 : 0x60000000);
    void *stack = mmap(want, kLowStack, PROT_READ | PROT_WRITE,
                       MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (stack != want)
        finish(EXIT_SETUP, "no memory for the game's stack where it has to be");
    g_low_stack = stack;
    static ucontext_t game;
    getcontext(&game);
    game.uc_stack.ss_sp = stack;
    game.uc_stack.ss_size = kLowStack;
    game.uc_link = nullptr;
    makecontext(&game, run_game_there, 0);
    setcontext(&game);
#else
    room_thread("game");
    spent_begin(SPENT_T_GAME, SPENT_GAME);
    start_sampler();
    run_game();
#endif
}

// The window, the sound and the game: for SDL the thread that comes here is the main one.
static void play()
{
    std::string err;
    SDL_SetMainReady();
    if (!video_init(err))
        finish(EXIT_SETUP, err.c_str());
    start_step(STEP_WINDOW);
    sound_init();
    start_step(STEP_SOUND);
    if (g_opt.tour)                     // it must not write over anybody's saves
        g_opt.card = "tour-card";
    start_pulse();
    watchdog_start();

    // The PS2 starts the game with the executable's path on the disc.
    static std::vector<char *> args;
    static char argv0[] = "cdrom0:\\SLUS_214.48;1";
    args.push_back(argv0);
    for (std::string &s : g_opt.game_args)
        args.push_back(&s[0]);
    args.push_back(nullptr);
    g_game_argc = (int)args.size() - 1;
    g_game_argv = args.data();
    run_game_on_low_stack();
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    if (g_help) {
        fputs(kUsage, stdout);
        fputs("improvements:\n", stdout);
        enhance_help(stdout);
        fputs("keys (action, modern, classic); key.ACTION=KEY,KEY in the settings file changes one:\n", stdout);
        keys_help(stdout);
        return 0;
    }
    if (!g_arg_error.empty() && g_opt.folder) {
        fprintf(stderr, "[ror] exit %d: %s\n", EXIT_USAGE, g_arg_error.c_str());
        if (!g_no_disc)
            start_failed(g_arg_error.c_str());
        fflush(stderr);
        _Exit(EXIT_USAGE);
    }
    if (!g_arg_error.empty()) {
        fprintf(stderr, "rorpc: %s\n%s", g_arg_error.c_str(), kUsage);
        return EXIT_USAGE;
    }
    if (g_launcher)
        return launcher_run(g_dropped);
    crash_install();
    if (!guest_is_reserved() && g_setup_error.empty())
        g_setup_error = "guest memory was not reserved (the early constructor did not run)";
    if (!g_setup_error.empty())
        finish(EXIT_SETUP, g_setup_error.c_str());
    log("guest memory: 0x%08X-0x%08X reserved%s", (unsigned)(uintptr_t)guest_at(PS2_RAM), (unsigned)(uintptr_t)guest_at(PS2_RAM_END),
        g_opt.elf.empty() && g_opt.iso.empty() && g_opt.disc.empty() ? ", zero (no --elf)" : ", ELF loaded");
    if (g_opt.queue_mb)
        gfx_queue((size_t)g_opt.queue_mb << 20);
    gfx_reset();
    ee_init();                    // reads the MIPS code guest_code_install overwrites
    guest_vtables_install();
    guest_member_pointers_install();
    guest_pointers_install();
    if (!guest_code_install())
        finish(EXIT_SETUP, "guest code could not be made executable");
    start_step(STEP_POINTERS);
    std::string err;
    if (!vfs_init(err))
        finish(EXIT_SETUP, err.c_str());
    if (!language_init(err))
        finish(EXIT_SETUP, err.c_str());
    start_step(STEP_FILES);
    run_sampled(play);
}
