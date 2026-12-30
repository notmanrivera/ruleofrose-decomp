// The PC port's runtime: options, logging, guest memory, files, video.
#ifndef ROR_RUNTIME_H
#define ROR_RUNTIME_H

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

union SDL_Event;
struct SDL_Renderer;
struct RorEnhance;

#ifdef ROR_GUEST_MOVED     // target.h has them too, for the game: one name, outside the namespace
extern "C" uint8_t ror_ee_registers[], ror_vu_memory[], ror_gs_registers[], ror_scratchpad[];
#endif

namespace ror {

const unsigned PRESS_MORE = 0x10000;    // --press N:more
const unsigned PRESS_KEEP = 0x20000;    // --press N:keep
const unsigned PRESS_BACK = 0x40000;    // --press N:back
const unsigned PRESS_LOOK = 0x100000;   // the right stick: this left, then right, up, down
const unsigned PRESS_PHOTO = 0x1000000, PRESS_SAVE = 0x2000000, PRESS_LOAD = 0x4000000, PRESS_FILM = 0x8000000, PRESS_RECORD = 0x10000000;    // the photo mode's key, the quick save's, the first film seen, the next record heard

struct DevAsk { long at; int kind, value; };
struct Options {
    std::vector<DevAsk> asks;           // --do
    std::string elf;            // --elf: the game's SLUS_214.48
    std::string iso;            // --iso: the disc image
    std::string text;           // --text: the texts' language, or a file with them
    std::string euro_iso;       // --euro-iso: the European disc, for them
    std::string words = "en";   // the port's own words: en or es (the first screen)
    std::string disc;           // --disc: an extracted copy of the disc
    std::string log_path;       // --log: also write the log here
    long frames = -1;           // --frames: exit after this many vsyncs
    double timeout = 0;         // --timeout: exit after this many seconds without a vsync
    bool headless = false;      // --headless: SDL's dummy video driver, no GL
    bool no_gl = false;         // --no-gl: draw the window without the graphics card
    std::string card;           // --card: the memory card's directory
    std::string models = "models";      // --models: rooms made by port/tools/models.py
    std::string textures = "textures", dump_textures;    // --textures, --dump-textures (newtex.h)
    std::string photos;         // --photos: where the photo mode's go; empty: the user's pictures
    std::string shots;          // --screenshots: directory for PNG files
    std::string wav;            // --wav: file for the sound
    std::string gs_trace;       // --gs-trace VSYNC:FILE
    long shot_every = 60;       // --every: vsyncs between two of them
    long draw_last = 0;         // --draw-last: draw only so many vsyncs before each picture (0: draw all)
    bool fast = false;          // --fast: do not wait for the 60 Hz vsync
    struct Press {              // --press: a button down at vsyncs [from, to),
        long from, to, every;   // for 6 out of `every`, or all the time (0)
        unsigned bit;
    };
    std::vector<Press> presses;
    std::string press_file;     // its @FILE
    bool stop_at_stub = false;  // --stop-at-first-stub
    bool quiet_stubs = false;   // --quiet-stubs: no line per first call
    bool assert_abort = false;  // --assert-abort: stop at the first failed ASSERT
    bool allow_bad_elf = false; // --allow-unknown-elf: load an ELF whose SHA-1 differs
    bool fullscreen = false;    // --fullscreen, or F11
#ifdef __vita__
    long queue_mb = 4;          // --queue: drawing that may wait
#else
    long queue_mb = 0;          // 0: as the port has it
#endif
    std::string sample;         // --sample: of which threads to say what functions take the time (sampler.cpp)
    int ahead = 0;              // --ahead: another processor does some of VU1's programs before their turn (gif.cpp); 2: and all are compared
    int chain = 3;              // --chain: how what the game sends is copied (dma.h); 0: as until 2026-12-30
    int draw_threads = 0;       // --draw-threads: of the software GS; 0: by the machine
#ifdef __vita__
    int touch_buttons = 1;      // --touch-buttons: TOUCH_FRONT, of the panels that give L2, R2, L3 and R3; the hands touch the other all the time
#else
    int touch_buttons = 0;
#endif
    bool tour = false;          // --tour: by itself through all rooms, each measured (tour.cpp)
    bool folder = false;        // --folder: everything in the current folder; what goes wrong is told on a screen
    bool from_launcher = false; // --play: what goes wrong is told in a window
    std::vector<std::string> game_args;  // after `--`: the game's argv[1...]
};
extern Options g_opt;

// Log to stderr (and --log). Lines start with "[ror] ". MinGW builds with
// __USE_MINGW_ANSI_STDIO (CMakeLists.txt), so %zu and %lld work there too.
#ifdef __MINGW32__
#define ROR_PRINTF_FORMAT gnu_printf
#else
#define ROR_PRINTF_FORMAT printf
#endif
void log(const char *fmt, ...) __attribute__((format(ROR_PRINTF_FORMAT, 1, 2)));
void log_close();           // no more of it goes to the file, which another process may want
void vlog(const char *fmt, va_list ap);

// Exit codes, so CI and scripts can tell why the run ended.
enum ExitCode {
    EXIT_FRAMES = 0,        // --frames reached, or the window was closed
    EXIT_USAGE = 2,
    EXIT_CRASH = 3,         // a fault in game code (often a jump into PS2 code)
    EXIT_HANG = 4,          // --timeout: no vsync for too long
    EXIT_STUB = 5,          // --stop-at-first-stub
    EXIT_SETUP = 6,         // guest memory, ELF or SDL could not be set up
    EXIT_GAME_RETURNED = 7, // the game's main returned
    EXIT_ASSERT = 8,        // --assert-abort
};
[[noreturn]] void finish(int code, const char *why);
void log_backtrace();       // where the game is, now (Linux)
void print_summary();       // first calls of every stub, in order
void last_stubs(char *out, size_t size);  // the last few stubs hit, for crash reports

// Guest memory: the PS2's main RAM. `ps2` is always an address of the PS2, in
// [PS2_RAM, PS2_RAM_END); guest_at gives the place where the port has it, and
// guest_ps2 goes back. The two are the same unless the program was built with
// -DROR_GUEST_AT (CMakeLists.txt): then ror_guest_ram is where the PS2's
// 0x00100000 lies, a number for the linker or an array of the program.
constexpr uint32_t PS2_RAM = 0x00100000;        // the ELF's first segment (crt0)
#ifdef ROR_NO_MORE_MEMORY       // -DROR_MORE_MEMORY=OFF: no --improve models
constexpr uint32_t PS2_RAM_END = 0x02000000;    // the 32 MB of EE RAM
#else
constexpr uint32_t PS2_RAM_END = 0x06000000;    // 32 MB of EE RAM, and 64 more for --improve models (ror_memory_more)
#endif
constexpr uint32_t PS2_RAM_SIZE = PS2_RAM_END - PS2_RAM;
#ifdef ROR_GUEST_MOVED
constexpr bool GUEST_MOVED = true;
extern "C" uint8_t ror_guest_ram[];
inline uint32_t guest_distance() { return (uint32_t)(uintptr_t)ror_guest_ram - PS2_RAM; }
#else
constexpr bool GUEST_MOVED = false;
constexpr uint32_t guest_distance() { return 0; }
#endif
constexpr bool ps2_has(uint32_t ps2) { return ps2 - PS2_RAM < PS2_RAM_SIZE; }
// The PS2's other fixed places: the registers of the EE and the GS, the memories
// of the vector units, the scratchpad. hardware_at gives the place where the port
// has one of them, for an address of the PS2, and any other address as it is.
// ee_register goes back, for the EE's. With ROR_GUEST_AT they are arrays of
// the program (guest_memory.cpp), and target.h's macros give them to the game.
constexpr uint32_t PS2_EE_REGISTERS = 0x10000000, PS2_EE_REGISTERS_SIZE = 0x10000;
constexpr uint32_t PS2_VU_MEMORY = 0x11000000, PS2_VU_MEMORY_SIZE = 0x10000;
constexpr uint32_t PS2_GS_REGISTERS = 0x12000000, PS2_GS_REGISTERS_SIZE = 0x2000;
constexpr uint32_t PS2_SCRATCHPAD = 0x70000000, PS2_SCRATCHPAD_SIZE = 0x4000;
#ifdef ROR_GUEST_MOVED
inline uint8_t *hardware_at(uint32_t ps2)
{
    if (ps2 - PS2_SCRATCHPAD < PS2_SCRATCHPAD_SIZE)
        return ror_scratchpad + (ps2 - PS2_SCRATCHPAD);
    if (ps2 - PS2_EE_REGISTERS < PS2_EE_REGISTERS_SIZE)
        return ror_ee_registers + (ps2 - PS2_EE_REGISTERS);
    if (ps2 - PS2_VU_MEMORY < PS2_VU_MEMORY_SIZE)
        return ror_vu_memory + (ps2 - PS2_VU_MEMORY);
    if (ps2 - PS2_GS_REGISTERS < PS2_GS_REGISTERS_SIZE)
        return ror_gs_registers + (ps2 - PS2_GS_REGISTERS);
    return (uint8_t *)(uintptr_t)ps2;
}
inline uint32_t ee_register(uint32_t at)
{
    const uint32_t in = at - (uint32_t)(uintptr_t)ror_ee_registers;
    return in < PS2_EE_REGISTERS_SIZE ? PS2_EE_REGISTERS + in : at;
}
#else
inline uint8_t *hardware_at(uint32_t ps2) { return (uint8_t *)(uintptr_t)ps2; }
constexpr uint32_t ee_register(uint32_t at) { return at; }
#endif
inline uint8_t *guest_at(uint32_t ps2) { return (uint8_t *)(uintptr_t)(ps2 + guest_distance()); }
inline uint32_t guest_ps2(const void *at) { return (uint32_t)(uintptr_t)at - guest_distance(); }
// A pointer that may have lost its top four bits, or have the number of one of
// the PS2's views of the RAM there (2 and 3): i3d and the films hand such ones
// to the DMA. The rest of the address says whether it is in the RAM;
// guest_reserve makes sure that nothing else of the program could be meant.
// With the RAM an array of the program, the rest of the program counts too:
// the DMA also reads our own tables (the films' first data, i3d's). On Linux the
// program is one block; a PS Vita puts its code and its data apart.
struct Block {
    uint32_t first, size;
};
#ifdef ROR_GUEST_IN_PROGRAM
extern Block g_own_blocks[2];      // guest_reserve asks the system; the second may be empty
#endif
inline uint32_t guest_whole(uint32_t at)
{
    const uint32_t view = at >> 28;
    if (view != 0 && view != 2 && view != 3)
        return at;
#ifdef ROR_GUEST_IN_PROGRAM
    for (const Block &b : g_own_blocks) {
#else
    for (const Block b : {Block{PS2_RAM + guest_distance(), PS2_RAM_SIZE}}) {
#endif
        const uint32_t in = (at & 0x0FFFFFFF) - (b.first & 0x0FFFFFFF);
        if (in < b.size)
            return b.first + in;
    }
    return at;
}
bool guest_reserve(std::string &err);         // before anything touches guest data
bool guest_load_elf(const std::string &path, std::string &err);
bool guest_load_disc(std::string &err);       // the same, from --iso or --disc
const char *game_sha1();                      // of the executable it takes
bool guest_is_reserved();
std::string guest_places();                   // where the program lies, for addr2line (port/tools/vita_where.py)
void guest_check_scratchpad();                // GUEST_MOVED: logs once if something wrote past its end; at each vsync
void guest_vtables_install();                 // the ELF's vtables in the PC compiler's layout (before guest_code_install)
void guest_member_pointers_install();         // the ELF's pointers to member functions, likewise
void guest_pointers_install();                // GUEST_MOVED: every other pointer of the ELF's data, after those two
const void *guest_function(uint32_t ps2);     // ours for the one that starts there, or null
bool guest_code_install();                    // jumps from PS2 code addresses to the PC functions; nothing if GUEST_MOVED
void ee_init();                               // the bridge for i3d functions still in asm (ee.cpp), before guest_code_install
const char *guest_symbol(uint32_t addr, uint32_t *offset);  // function containing addr

// The optional changes to the game (enhance.h, enhance.cpp).
bool enhance_list(const std::string &list, std::string &err);    // --improve
bool enhance_file(const std::string &path, std::string &err);    // --settings, and where settings_save writes
bool enhance_set(const std::string &item, std::string &err);     // NAME[=VALUE], all, none, difficulty=LEVEL
bool enhance_is_level(const char *name);
void settings_default(std::string &err);     // ./ror-settings.txt if there is one and no --settings
void settings_keys();                        // the key.ACTION lines of the file again
void settings_save();
enum { PRESET_PS2, PRESET_RECOMMENDED, PRESETS };
struct EnhanceEntry;
void enhance_preset(int which);
bool enhance_is_preset(int which);
// What changes how the game is drawn or loaded counts from the next start: once
// the game runs, its new value waits apart, and the settings file gets that one.
void enhance_playing();
bool enhance_at_start(const EnhanceEntry &e);
float &enhance_shown(const EnhanceEntry &e);    // to show and change: the one that waits, if it does
bool enhance_waiting();                         // some differ from what runs
bool launcher_again();                          // the program once more, with --play
struct EnhanceEntry {
    const char *name;
    float RorEnhance::*value;
    float off, on, min, max;    // on: what the bare name and "all" set
    float step;                 // of the options screen; 0: on or off
    const char *label;          // there; null: no row
    const char *text;
};
extern const EnhanceEntry kEnhance[];
extern const int kEnhanceCount;
// The options screen (options.cpp).
enum { OPT_NONE, OPT_UP, OPT_DOWN, OPT_LEFT, OPT_RIGHT, OPT_CONFIRM, OPT_CANCEL };
bool options_open();
void options_show();
void options_close();
void options_press(int key);
void options_draw(SDL_Renderer *r, int w, int h);
bool board_draw(SDL_Renderer *r, int w, int h);     // the game's blackboard over all of it, if there is a disc
void enhance_report();
// The keyboard and the mouse (input.cpp).
bool keys_profile(const std::string &name, std::string &err);   // --keys, keys=NAME
bool keys_set(const std::string &action, const std::string &keys, std::string &err);    // key.ACTION=KEY,KEY
void keys_help(FILE *f);
const char *keys_now();
const char *prompts_now();
bool input_on_map();
bool input_playing();            // she can be moved
bool prompts_set(const std::string &name, std::string &err);    // --prompts, prompts=NAME
void input_event(const SDL_Event &e);
uint16_t input_read(uint8_t sticks[4]);
bool input_hurry(uint16_t pad);  // the scenes are to run fast now (--improve skip, doors)
extern bool g_hurry;
void gallery_opened(const char *path);      // gallery.cpp: any file of the disc
int record_next(int now, int by);
void feat_seen(const char *film, int films);   // feats.cpp
void feat_heard(int records);
void feat_photo();
bool feat_choose(int by, const char *&name, const char *&text);
extern int g_record;                        // rxsnd.cpp: the music played in place of the room's, -1: none
const char *film_choose(int by);
bool film_ask();
bool film_running();
uint32_t input_finger(const SDL_Event &e);   // of a touch screen: the buttons its slide or tap stands for; FINGER_MENU
const uint32_t FINGER_MENU = 1u << 31;
enum { TOUCH_FRONT = 1, TOUCH_BACK = 2 };
uint16_t touch_buttons();                    // held now on the touch panels (--touch-buttons)
bool touch_menu();                          // both lower corners in front, pressed together: the options
void input_tap(uint32_t bits);   // presses them for a moment, after those before
bool input_photo();              // the photo mode is on
std::string input_photo_help();  // its keys, or empty
void input_still();              // the photo mode, from the options screen
void video_photo();              // keeps the next picture
void input_save(int ask);        // ROR_ASK_...: from the options screen
const char *input_hurry_sign();  // --improve skip: the key that would run this scene fast, for some seconds, or null
const char *input_sign();        // --improve sign: the key something would answer now, or null
void sign_draw(SDL_Renderer *r, int w, int h, const char *label);       // (options.cpp)
void hurry_draw(SDL_Renderer *r, int w, int h, const char *label);
void photo_draw(SDL_Renderer *r, int w, int h);
void captions_draw(SDL_Renderer *r, int w, int h);
void notice_draw(SDL_Renderer *r, int w, int h);
void prints_draw(SDL_Renderer *r, int w, int h);
void marks_draw(SDL_Renderer *r, int w, int h);
bool anything_over(const char *sign, const char *hurry);    // would one of those above but the photo mode's draw now? With the two signs' labels
void enhance_help(FILE *f);

// Files: cdrom0:\X;1 and host0: paths, served from --iso or --disc.
bool vfs_init(std::string &err);
int vfs_open(const char *ps2_path, int flags);
int vfs_read(int fd, void *buf, int size);
int vfs_write(int fd, const void *buf, int size);
int vfs_seek(int fd, int offset, int whence);
int vfs_close(int fd);
bool vfs_whole(const std::string &ps2_path, std::vector<uint8_t> &out);     // a file of the disc
void vfs_patch(const std::string &ps2_path, uint32_t at, const std::vector<uint8_t> &bytes);     // what the game reads there
class VfsDisc {                     // another disc image
public:
    VfsDisc();
    ~VfsDisc();
    bool open(const std::string &path, std::string &err);
    bool whole(const std::string &path, std::vector<uint8_t> &out);
    bool ends();                // whether the file goes on to where the disc says it ends
private:
    void *m_iso;
};

// launcher.cpp
int launcher_run(const std::string &disc);     // the first screen; `disc`: a file dropped on the program, or empty
bool launcher_play(std::string &err);          // --play: what was chosen there
std::string disc_complaint(const std::string &disc, bool spanish);     // why the game cannot use it, or nothing

// start.cpp: --folder, a start with no command line and no window (a PS Vita)
#ifdef __vita__
bool screen_show(const void *pixels);          // 960 x 544, straight into the display's memory
#endif
bool start_folder(const std::string &dir, std::string &err);    // makes it the current one
bool start_disc(std::string &err);             // the image that lies there
enum {      // of a start, in order (kSteps)
    STEP_PROGRAM = 1, STEP_DISC, STEP_MEMORY, STEP_ELF, STEP_POINTERS, STEP_FILES, STEP_WINDOW, STEP_SOUND, STEP_CONSTRUCTORS, STEP_MAIN,
    STEP_FIRST_VSYNC, STEP_FIRST_PICTURE, STEP_FIRST_DRAWN, STEPS = STEP_FIRST_DRAWN,
};
void start_step(int step, const char *fmt = nullptr, ...) __attribute__((format(ROR_PRINTF_FORMAT, 2, 3)));
void start_pulse();

// ---- tour.cpp
bool tour_hurries();
void tour_told(const char *text);           // what the game prints
unsigned tour_buttons();                    // --tour: what it presses now
void start_failed(const char *why);            // says it on the screen and waits for a button

// language.cpp
bool language_init(std::string &err);
void language_words(const std::string &code);  // only the port's own words, for the launcher
// keywords.cpp
bool text_has_button(const std::string &text);
std::string text_keys(const std::string &text, const char *language);   // with the keys' names for the buttons'
std::string key_word(uint32_t button, int screen);                      // input.cpp: the shortest name of its keys there; "@R", "@L", "@M", "@W": the mouse's

// Video and input (SDL3).
bool video_init(std::string &err);
void video_frame(const char *who);   // a vsync: pump events, present, pace 60 Hz
bool read_press_file();             // again; false if it has nothing new
extern volatile bool g_paused;       // at --press N:more or N:keep
void keep_here();                    // keep.cpp: the game as it is now...
bool keep_back();                    // ...and back to it; false if nothing is kept
uint16_t pad_buttons();              // PS2 order, 1 = pressed
void sound_init();                  // sound (sdk/rxsnd.cpp): opens the sound card and --wav
void sound_report();
void sound_work();                   // mixes one vsync
void background_work();              // the game's background functions, once per vsync (libmpeg.cpp)
// First thing in a thread that calculates as the GS does. A PS Vita starts its threads with
// denormals flushed to zero, and every other system without.
inline void plain_floats()
{
#ifdef __arm__
    __builtin_arm_set_fpscr(0);
#endif
}
// Around a call from the runtime into the game's code: with -DROR_GAME_ZERO=ON its floats round
// towards zero, and denormals are zero. The other way is tools/zero_calls.py's.
struct GameFloat {
#if defined(ROR_GAME_ZERO) && defined(__arm__)
    GameFloat() : m_mode(__builtin_arm_get_fpscr()) { __builtin_arm_set_fpscr(0x01C00000); }
    ~GameFloat() { __builtin_arm_set_fpscr(m_mode); }
    unsigned m_mode;
#elif defined(ROR_GAME_ZERO)
    GameFloat()
    {
        const unsigned csr = 0xFFC0;
        const uint16_t x87 = 0x0F7F;
        __asm__ __volatile__("stmxcsr %0\n fnstcw %1\n ldmxcsr %2\n fldcw %3" : "=m"(m_csr), "=m"(m_x87) : "m"(csr), "m"(x87));
    }
    ~GameFloat() { __asm__ __volatile__("ldmxcsr %0\n fldcw %1" : : "m"(m_csr), "m"(m_x87)); }
    unsigned m_csr;
    uint16_t m_x87;
#else
    GameFloat() {}
#endif
};
void vsync(const char *who);         // video_frame and the game's vsync handler (libgraph.cpp)
void pad_sticks(uint8_t out[4]);     // right x, right y, left x, left y
void video_shutdown();
extern volatile long g_vsyncs;       // vsyncs so far

// Drawing (gif.cpp, gs.cpp): everything is drawn inside these calls.
void gfx_reset();
void gfx_queue(size_t bytes);                           // before any drawing: so much may wait between two threads, and half stays ready for more
void gfx_report();
void dma_chain(int channel, uint32_t tag, bool tte);    // 1 VIF1, 2 GIF
void start_sampler();                                   // sampler.cpp, with --sample; the game's thread asks
void sampler_report(long vsyncs);
void run_sampled(void (*game)());
void dma_waited();                                      // the game waits for a channel or for the GS
unsigned gfx_swaps();                                   // how many
void gfx_swap(uint64_t dispfb, uint64_t display);       // a new frame, to be shown there
void gfx_skip_drawing(bool skip);                        // from here on, no primitives and no VU1 programs
void gif_send(const void *data, uint32_t qwords);       // straight to the GIF (path 3)
struct GsPicture;
// These see all that was sent before them.
void gfx_read_image(void *out, uint32_t size);          // gs_read_image
void gfx_picture(GsPicture &p);                         // gs_picture
void gfx_picture_later(GsPicture &p, bool between = false);     // the same, without waiting for it
void gfx_picture_wait(GsPicture &p);
bool gfx_picture_ready(GsPicture &p);
// Around a fork (keep.cpp): all is drawn before it, and the copy starts the
// threads it needs again.
void gfx_settle();
void gfx_restart_threads();

// room.cpp: the heap, the stacks and the threads that draw.
void room_thread(const char *name, void *base = nullptr, size_t size = 0);     // first thing in a thread: its stack will be in the report
void room_look();                              // keeps how large the heap gets
void room_report();
void room_heap(size_t &used, size_t &taken);    // bytes
size_t room_refused();                         // how much was asked for when there was no memory
int drawing_threads();

void ee_report();                              // where the bridge was, for crash reports
void ee_profile_report();
void crash_install();
void watchdog_start();

}  // namespace ror

#endif
