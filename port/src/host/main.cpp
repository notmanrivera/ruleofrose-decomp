// rorpc: milestone 1 of the PC port (notes/research/duet-2026-12/report.md,
// task 4). Reserves the PS2's memory at its own addresses,
// copies the user's ELF there, opens a window with SDL3 and calls the
// game's main, which runs as far as the C code goes; every function still
// in assembly is a stub that logs its first call.
#include "runtime.h"

#include <SDL3/SDL.h>
// Our own main: SDL_main.h only for SDL_SetMainReady.
#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The game's main (src/unk/002043DC.cpp, compiled with -Dmain=ror_game_main).
int ror_game_main(int argc, char **argv);

namespace ror {

// Set by the early constructor: constructed before it (see below).
static std::string g_arg_error __attribute__((init_priority(101)));
static std::string g_setup_error __attribute__((init_priority(101)));
static bool g_help;

static const char kUsage[] =
    "usage: rorpc [options] [-- game arguments]\n"
    "  --elf PATH          your copy of SLUS_214.48 (Rule of Rose, USA): its data is\n"
    "                      copied to the PS2 addresses the game uses\n"
    "  --iso PATH          your disc image (ISO 9660), served as cdrom0:\n"
    "  --disc DIR          or a directory with the disc's files\n"
    "  --frames N          exit after N vsyncs\n"
    "  --timeout SECONDS   exit if no vsync comes for this long, saying where the game is\n"
    "  --headless          SDL's dummy video driver, no OpenGL (CI)\n"
    "  --no-gl             a window without an OpenGL context\n"
    "  --stop-at-first-stub  exit at the first call of a function without a body\n"
    "  --quiet-stubs       no line per first call (the summary at exit stays)\n"
    "  --assert-abort      exit at the first failed ASSERT (default: log and go on)\n"
    "  --allow-unknown-elf load an ELF whose SHA-1 is not SLUS_214.48's\n"
    "  --log PATH          also write the log to PATH\n"
    "Without --elf the game's data is zero: the run shows how far init gets.\n";

static void parse_args(int argc, char **argv)
{
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto value = [&](const char *name) -> const char * {
            if (i + 1 >= argc) {
                g_arg_error = std::string(name) + " needs a value";
                return "";
            }
            return argv[++i];
        };
        if (a == "--") {
            for (i++; i < argc; i++)
                g_opt.game_args.push_back(argv[i]);
        } else if (a == "--elf") {
            g_opt.elf = value("--elf");
        } else if (a == "--iso") {
            g_opt.iso = value("--iso");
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
    if (!g_opt.iso.empty() && !g_opt.disc.empty())
        g_arg_error = "--iso and --disc are exclusive";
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
    int argc = __argc;
    char **argv = __argv;
#else
__attribute__((constructor(102))) static void ror_early_init(int argc, char **argv, char **)
{
#endif
    parse_args(argc, argv);
    if (!g_arg_error.empty() || g_help)
        return;
    std::string err;
    if (!guest_reserve(err)) {
        g_setup_error = "guest memory: " + err;
        return;
    }
    if (!g_opt.elf.empty() && !guest_load_elf(g_opt.elf, err))
        g_setup_error = g_opt.elf + ": " + err;
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    if (g_help) {
        fputs(kUsage, stdout);
        return 0;
    }
    if (!g_arg_error.empty()) {
        fprintf(stderr, "rorpc: %s\n%s", g_arg_error.c_str(), kUsage);
        return EXIT_USAGE;
    }
    crash_install();
    if (!guest_is_reserved() && g_setup_error.empty())
        g_setup_error = "guest memory was not reserved (the early constructor did not run)";
    if (!g_setup_error.empty())
        finish(EXIT_SETUP, g_setup_error.c_str());
    log("guest memory: 0x%08X-0x%08X reserved%s", GUEST_BASE, GUEST_END,
        g_opt.elf.empty() ? ", zero (no --elf)" : ", ELF loaded");
    std::string err;
    if (!vfs_init(err))
        finish(EXIT_SETUP, err.c_str());
    SDL_SetMainReady();
    if (!video_init(err))
        finish(EXIT_SETUP, err.c_str());
    watchdog_start();

    // The PS2 starts the game with the executable's path on the disc.
    std::vector<char *> args;
    static char argv0[] = "cdrom0:\\SLUS_214.48;1";
    args.push_back(argv0);
    for (std::string &s : g_opt.game_args)
        args.push_back(&s[0]);
    args.push_back(nullptr);
    log("calling the game's main");
    int r = ror_game_main((int)args.size() - 1, args.data());
    char why[64];
    snprintf(why, sizeof why, "the game's main returned %d", r);
    finish(EXIT_GAME_RETURNED, why);
}
