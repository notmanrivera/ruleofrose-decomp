// The first screen, when the program is opened by a double click: it asks for
// the player's own disc once, checks it, and keeps where it is. Everything it
// draws is ours (chalk.cpp) until there is a disc; then the blackboard is the
// game's. Playing starts the program again with --play: the game's objects
// are constructed before main, over the data of the disc's executable.
//
// All it keeps (launcher.txt, the memory card, the settings, the log) goes to
// one folder of the user, or beside the program if a launcher.txt is there.
#include "chalk.h"
#include "enhance.h"
#include "runtime.h"
#include "sha1.h"

#include <SDL3/SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <filesystem>
#include <mutex>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace fs = std::filesystem;

namespace ror {

namespace {

const char kFile[] = "launcher.txt";
struct Kept {
    std::string disc, euro, text = "en", words;     // the game's texts; this program's own words, en or es
    bool full = true;
};

// Constructors of the program run after launcher_play: nothing here may need one.
Kept read_kept()
{
    Kept k;
    if (FILE *f = fopen(kFile, "rb")) {
        char line[2048];
        while (fgets(line, sizeof line, f)) {
            std::string s = line;
            while (!s.empty() && (s.back() == '\n' || s.back() == '\r'))
                s.pop_back();
            const size_t eq = s.find('=');
            if (eq == std::string::npos)
                continue;
            const std::string name = s.substr(0, eq), value = s.substr(eq + 1);
            if (name == "disc") k.disc = value;
            else if (name == "euro") k.euro = value;
            else if (name == "text") k.text = value;
            else if (name == "words") k.words = value;
            else if (name == "fullscreen") k.full = value == "1";
        }
        fclose(f);
    }
    if (k.words != "en" && k.words != "es")
        k.words = k.text == "es" ? "es" : "en";
    return k;
}

bool write_kept(const Kept &k)
{
    FILE *f = fopen(kFile, "wb");
    if (!f)
        return false;
    const std::string all = "disc=" + k.disc + "\neuro=" + k.euro + "\ntext=" + k.text + "\nwords=" + k.words + "\nfullscreen=" + (k.full ? "1" : "0") + "\n";
    const bool ok = fwrite(all.data(), 1, all.size(), f) == all.size();
    return fclose(f) == 0 && ok;
}

// The folder, made the current one: every default path of the program is in it.
bool go_home(std::string &err)
{
    std::error_code ec;
    const char *base = SDL_GetBasePath(), *asked = getenv("ROR_HOME");
    std::string home = asked ? asked : base && fs::exists(fs::path(base) / kFile, ec) ? base : "";
    if (home.empty())
        if (char *p = SDL_GetPrefPath(nullptr, "ruleofrose-decomp")) {
            home = p;
            SDL_free(p);
        }
    if (home.empty()) {
        err = "there is no folder to keep the saved games in";
        return false;
    }
    fs::create_directories(home, ec);
    fs::current_path(home, ec);
    if (ec)
        err = home + ": " + ec.message();
    return !ec;
}

// A disc is an image, or the folder of its files (a disc in the drive).
bool is_folder(const std::string &disc)
{
    std::error_code ec;
    return fs::is_directory(disc, ec);
}

enum Found { RIGHT, EUROPEAN, OTHER_EDITION, OTHER_DISC, CHANGED, CUT_SHORT, COMPRESSED, UNREADABLE };

bool file_whole(const std::string &path, std::vector<uint8_t> &out)
{
    FILE *f = fopen(path.c_str(), "rb");
    if (!f)
        return false;
    uint8_t buf[65536];
    out.clear();
    for (size_t n; (n = fread(buf, 1, sizeof buf, f)) > 0;)
        out.insert(out.end(), buf, buf + n);
    fclose(f);
    return true;
}

bool disc_file(const std::string &disc, const char *name, std::vector<uint8_t> &out)
{
    std::string err;
    if (is_folder(disc))
        return file_whole((fs::path(disc) / name).string(), out);
    VfsDisc image;
    return image.open(disc, err) && image.whole(name, out);
}

Found check(const std::string &disc)
{
    std::vector<uint8_t> elf, boot;
    if (!is_folder(disc)) {
        FILE *f = fopen(disc.c_str(), "rb");
        if (!f)
            return UNREADABLE;
        char head[16] = "";
        const size_t n = fread(head, 1, sizeof head, f);
        fclose(f);
        if (n >= 8 && (!memcmp(head, "MComprHD", 8) || !memcmp(head, "CISO", 4) || !memcmp(head, "ZISO", 4) || !memcmp(head, "7z\xBC\xAF", 4)
            || !memcmp(head, "PK\3\4", 4) || !memcmp(head, "Rar!", 4) || !memcmp(head, "\x1F\x8B", 2)))
            return COMPRESSED;
        VfsDisc image;
        std::string err;
        if (!image.open(disc, err))
            return OTHER_DISC;
        if (!image.ends())
            return CUT_SHORT;
    }
    if (disc_file(disc, "SLUS_214.48", elf))
        return sha1_hex(elf.data(), elf.size()) == game_sha1() ? RIGHT : CHANGED;
    if (!disc_file(disc, "SYSTEM.CNF", boot))
        return OTHER_DISC;
    const std::string s(boot.begin(), boot.end());
    if (s.find("SLES_542.18") != std::string::npos)
        return EUROPEAN;
    return s.find("BOOT2") != std::string::npos ? OTHER_EDITION : OTHER_DISC;
}

bool g_spanish;
const char *say(const char *en, const char *es) { return g_spanish ? es : en; }

const char *complaint(Found f)
{
    switch (f) {
    case EUROPEAN:
        return say("That is the European edition. The game needs the American one (SLUS-21448).", "Ese es el disco europeo. El juego necesita el americano (SLUS-21448).");
    case OTHER_EDITION:
        return say("That is another PlayStation 2 disc. It has to be the American one (SLUS-21448).", "Ese es otro disco de PlayStation 2. Tiene que ser el americano (SLUS-21448).");
    case OTHER_DISC:
        return say("That is not the image of a Rule of Rose disc.", "Esa no es la imagen de un disco de Rule of Rose.");
    case CHANGED:
        return say("The game on that disc was modified or is damaged.", "El juego de ese disco fue modificado o está dañado.");
    case CUT_SHORT:
        return say("That copy is not complete: part of the disc is missing.", "Esa copia no está completa: le falta parte del disco.");
    case COMPRESSED:
        return say("That file is compressed. Turn it into an .iso first.", "Ese archivo está comprimido. Conviértelo primero a .iso.");
    default:
        return say("That file cannot be read.", "Ese archivo no se puede leer.");
    }
}

// What the file window or a drop brings: the image, or a file of the disc in
// the drive, which stands for its folder.
std::string as_disc(const std::string &path)
{
    std::string name = fs::path(path).filename().string();
    for (char &c : name)
        c = (char)SDL_toupper((unsigned char)c);
    return name == "SYSTEM.CNF" || name.compare(0, 5, "SLUS_") == 0 || name.compare(0, 5, "SLES_") == 0 ? fs::path(path).parent_path().string() : path;
}

std::mutex g_lock;
std::string g_chosen;           // by the file window, from any thread
bool g_choosing, g_no_window;    // the file window is asked for; it could not open
void SDLCALL chosen(void *, const char *const *files, int)
{
    std::lock_guard<std::mutex> hold(g_lock);
    g_chosen = files && files[0] ? files[0] : "";
    g_no_window = !files;
    if (!files)
        log("the file window did not open: %s", SDL_GetError());
    g_choosing = false;
}

std::string own_path()
{
#ifdef _WIN32
    char path[4096];
    const DWORD n = GetModuleFileNameA(nullptr, path, sizeof path);
    return std::string(path, n);
#else
    std::error_code ec;
    return fs::read_symlink("/proc/self/exe", ec).string();
#endif
}

const struct { const char *code, *name; } kTexts[] = {{"en", "English"}, {"es", "Español"}, {"fr", "Français"}, {"de", "Deutsch"}, {"it", "Italiano"}};
enum { TEXTS = 5 };

enum Row { PLAY, IMPROVE, WORDS, LANGUAGE, SCREEN, DISC, FOLDER, LEAVE, RECOMMENDED, AS_PS2, MYSELF, BACK };

const char kSettings[] = "ror-settings.txt", kSettingsBefore[] = "ror-settings-before.txt";

const ChalkColour kWhite = {226, 222, 210}, kGrey = {160, 158, 150}, kYellow = {240, 204, 104}, kRed = {214, 84, 74};

class Launcher {
public:
    explicit Launcher(const std::string &given) : m_kept(read_kept())
    {
        pick_words();
        if (!m_kept.disc.empty() && check(m_kept.disc) != RIGHT) {
            m_say = say("The disc is not where it was. Choose it again.", "El disco ya no está donde estaba. Elígelo de nuevo.");
            m_bad = true;
            m_kept.disc.clear();
        }
        if (!given.empty())
            take(given);
        std::error_code ec;
        m_first = !fs::exists(kSettings, ec);
        disc_ready();
        make_rows();
    }

    int run()
    {
        SDL_SetHint(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, "1");    // the click that wakes the window counts too
        if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_EVENTS))
            return EXIT_SETUP;
        SDL_SetHint(SDL_HINT_RENDER_VSYNC, "1");
        m_window = SDL_CreateWindow("Rule of Rose", 960, 720, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
        m_renderer = m_window ? SDL_CreateRenderer(m_window, nullptr) : nullptr;
        if (!m_renderer)
            return EXIT_SETUP;
        SDL_SetWindowMinimumSize(m_window, 480, 360);
        while (!m_done) {
            SDL_Event e;
            while (SDL_PollEvent(&e))
                event(e);
            {
                std::lock_guard<std::mutex> hold(g_lock);
                if (!g_chosen.empty()) {
                    m_dropped = g_chosen;
                    g_chosen.clear();
                }
                if (m_opening && !g_choosing) {
                    m_opening = false;
                    if (g_no_window) {
                        m_bad = true;
                        m_say = say("The window to choose a file did not open. Drop the file on this one.", "No se abrió la ventana para elegir el archivo. Suéltalo en esta.");
                    }
                }
            }
            if (!m_dropped.empty()) {
                take(m_dropped);
                m_dropped.clear();
                disc_ready();
                make_rows();
            }
            test();
            draw();
            SDL_Delay(8);
            m_frame++;
        }
        SDL_DestroyRenderer(m_renderer);
        SDL_DestroyWindow(m_window);
        return EXIT_FRAMES;
    }

private:
    Kept m_kept;
    std::string m_say;          // the line under the rows
    bool m_bad = false;             // it is a complaint
    bool m_opening = false;         // the file window was asked for: Windows can take seconds
    std::string m_dropped;
    std::vector<Row> m_rows;
    int m_at = 0;
    bool m_first = false;           // no improvements were ever chosen: the welcome asks
    bool m_presets = false;         // the rows are the ways to play
    bool m_done = false, m_for_euro = false, m_ready = false;
    long m_frame = 0;
    Uint64 m_since = SDL_GetTicks();
    SDL_Window *m_window = nullptr;
    SDL_Renderer *m_renderer = nullptr;
    SDL_Texture *m_board = nullptr, *m_chalk = nullptr;
    ChalkPicture m_picture;
    std::string m_drawn;        // what the picture shows
    std::vector<SDL_FRect> m_places;    // of the rows, in the window

    void pick_words() { g_spanish = m_kept.words == "es"; }

    void make_rows()
    {
        const Row was = m_rows.empty() ? PLAY : m_rows[m_at];
        const bool had = m_rows.size() > 4;
        if (m_kept.disc.empty())
            m_rows = {DISC, WORDS, LEAVE};
        else if (m_first)
            m_rows = {RECOMMENDED, AS_PS2, MYSELF, WORDS};
        else if (m_presets)
            m_rows = {RECOMMENDED, AS_PS2, MYSELF, BACK};
        else
            m_rows = {PLAY, IMPROVE, WORDS, LANGUAGE, SCREEN, DISC, FOLDER, LEAVE};
        m_at = 0;
        if (had)
            for (size_t i = 0; i < m_rows.size(); i++)
                if (m_rows[i] == was)
                    m_at = (int)i;
    }

    void disc_ready()
    {
        if (m_ready || m_kept.disc.empty())
            return;
        std::string err;
        (is_folder(m_kept.disc) ? g_opt.disc : g_opt.iso) = m_kept.disc;
        m_ready = vfs_init(err);        // the options screen's look
        language_words(m_kept.words);
    }

    void take(const std::string &path)
    {
        const std::string disc = as_disc(path);
        const Found is = check(disc);
        m_bad = false;
        if (is == RIGHT) {
            m_kept.disc = disc;
            m_say = say("That is the right disc.", "Es el disco correcto.");
        } else if (is == EUROPEAN && !m_kept.disc.empty() && !is_folder(disc)) {
            m_kept.euro = disc;
            m_say = say("The other languages are ready.", "Ya están listos los otros idiomas.");
        } else {
            m_bad = true;
            m_say = m_for_euro ? say("The languages come from the European disc (SLES-54218).", "Los idiomas vienen en el disco europeo (SLES-54218).") : complaint(is);
        }
        m_for_euro = false;
        write_kept(m_kept);
    }

    bool needs_euro() const
    {
        std::error_code ec;
        return m_kept.text != "en" && (m_kept.euro.empty() || !fs::exists(m_kept.euro, ec))
            && !fs::exists("ror-card/text-" + m_kept.text + ".tsv", ec);
    }

    void choose(bool euro)
    {
        static const SDL_DialogFileFilter filters[] = {{"PlayStation 2 disc", "iso;bin;img;cnf"}, {"*", "*"}};
        {
            std::lock_guard<std::mutex> hold(g_lock);       // not while SDL may call chosen() at once
            if (g_choosing)
                return;
            g_choosing = true;
        }
        m_for_euro = euro;
        m_opening = true;
        SDL_ShowOpenFileDialog(chosen, nullptr, m_window, filters, 2, nullptr, false);
    }

    // The first time, or from "Improvements". A choice made by hand is not lost:
    // its file stays beside the new one.
    void improve(Row how)
    {
        const bool first = m_first;
        if (how == MYSELF) {
            if (first)
                enhance_preset(PRESET_RECOMMENDED);
        } else {
            std::error_code ec;
            if (!first && !enhance_is_preset(PRESET_RECOMMENDED) && !enhance_is_preset(PRESET_PS2))
                fs::copy_file(kSettings, kSettingsBefore, fs::copy_options::overwrite_existing, ec);
            enhance_preset(how == AS_PS2 ? PRESET_PS2 : PRESET_RECOMMENDED);
        }
        if (first || how != MYSELF)
            settings_save();
        m_first = m_presets = m_bad = false;
        m_say.clear();
        make_rows();
        m_at = first ? 0 : 1;
        if (how == MYSELF)
            options_show();
    }

    void play()
    {
        if (needs_euro()) {
            m_bad = false;
            m_say = say("Choose the European disc too: the languages come from it.", "Elige también el disco europeo: de él salen los idiomas.");
            choose(true);
            return;
        }
        write_kept(m_kept);
        if (launcher_again()) {
            m_done = true;
            return;
        }
        m_bad = true;
        m_say = SDL_GetError();
    }

    void press(int key)
    {
        if (options_open()) {
            options_press(key);
            return;
        }
        const int n = (int)m_rows.size(), by = key == OPT_LEFT ? -1 : 1;
        const Row row = m_rows[m_at];
        if (key == OPT_UP || key == OPT_DOWN) {
            m_at = (m_at + (key == OPT_UP ? n - 1 : 1)) % n;
        } else if (key == OPT_LEFT || key == OPT_RIGHT || key == OPT_CONFIRM) {
            if (row == WORDS) {
                m_kept.words = m_kept.words == "es" ? "en" : "es";
                pick_words();
                language_words(m_kept.words);
                m_bad = false;
                m_say.clear();          // it was in the other language
                write_kept(m_kept);
            } else if (row == LANGUAGE) {
                int at = 0;
                for (int i = 0; i < TEXTS; i++)
                    if (m_kept.text == kTexts[i].code)
                        at = i;
                m_kept.text = kTexts[(at + by + TEXTS) % TEXTS].code;
                m_bad = false;
                m_say = needs_euro() ? say("This language needs the European disc as well.", "Este idioma necesita además el disco europeo.") : "";
                write_kept(m_kept);
            } else if (row == SCREEN) {
                m_kept.full = !m_kept.full;
                write_kept(m_kept);
            } else if (key == OPT_CONFIRM) {
                switch (row) {
                case PLAY: play(); break;
                case IMPROVE:
                    m_presets = true;
                    m_say.clear();
                    make_rows();
                    m_at = enhance_is_preset(PRESET_RECOMMENDED) ? 0 : enhance_is_preset(PRESET_PS2) ? 1 : 2;
                    break;
                case RECOMMENDED: case AS_PS2: case MYSELF: improve(row); break;
                case BACK: back(); break;
                case DISC: choose(false); break;
                case FOLDER: {
                    std::string here = fs::current_path().generic_string();
                    SDL_OpenURL(("file:///" + here.substr(here[0] == '/')).c_str());
                    break;
                }
                case LEAVE: m_done = true; break;
                default: break;
                }
            }
        }
    }

    void back()
    {
        if (!m_presets)
            return;
        m_presets = false;
        make_rows();
        m_at = 1;
    }

    int row_under(float x, float y) const
    {
        for (size_t i = 0; i < m_places.size(); i++) {
            const SDL_FPoint p = {x, y};
            if (SDL_PointInRectFloat(&p, &m_places[i]))
                return (int)i;
        }
        return -1;
    }

    void event(SDL_Event &e)
    {
        SDL_ConvertEventToRenderCoordinates(m_renderer, &e);
        switch (e.type) {
        case SDL_EVENT_QUIT: m_done = true; return;
        case SDL_EVENT_DROP_FILE: m_dropped = e.drop.data; return;
        case SDL_EVENT_GAMEPAD_ADDED: SDL_OpenGamepad(e.gdevice.which); return;
        case SDL_EVENT_MOUSE_MOTION:
            if (!options_open() && row_under(e.motion.x, e.motion.y) >= 0)
                m_at = row_under(e.motion.x, e.motion.y);
            return;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            if (options_open() || row_under(e.button.x, e.button.y) < 0)
                return;
            m_at = row_under(e.button.x, e.button.y);
            press(e.button.button == SDL_BUTTON_RIGHT ? OPT_LEFT : OPT_CONFIRM);
            return;
        case SDL_EVENT_KEY_DOWN:
            switch (e.key.scancode) {
            case SDL_SCANCODE_UP: case SDL_SCANCODE_W: press(OPT_UP); return;
            case SDL_SCANCODE_DOWN: case SDL_SCANCODE_S: press(OPT_DOWN); return;
            case SDL_SCANCODE_LEFT: case SDL_SCANCODE_A: press(OPT_LEFT); return;
            case SDL_SCANCODE_RIGHT: case SDL_SCANCODE_D: press(OPT_RIGHT); return;
            case SDL_SCANCODE_RETURN: case SDL_SCANCODE_KP_ENTER: case SDL_SCANCODE_SPACE: case SDL_SCANCODE_E:
                if (!e.key.repeat)
                    press(OPT_CONFIRM);
                return;
            case SDL_SCANCODE_ESCAPE:
                if (options_open())
                    press(OPT_CANCEL);
                else
                    back();
                return;
            default: return;
            }
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
            switch (e.gbutton.button) {
            case SDL_GAMEPAD_BUTTON_DPAD_UP: press(OPT_UP); return;
            case SDL_GAMEPAD_BUTTON_DPAD_DOWN: press(OPT_DOWN); return;
            case SDL_GAMEPAD_BUTTON_DPAD_LEFT: press(OPT_LEFT); return;
            case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: press(OPT_RIGHT); return;
            case SDL_GAMEPAD_BUTTON_SOUTH: case SDL_GAMEPAD_BUTTON_START: press(OPT_CONFIRM); return;
            case SDL_GAMEPAD_BUTTON_EAST:
                if (options_open())
                    press(OPT_CANCEL);
                else
                    back();
                return;
            default: return;
            }
        default: return;
        }
    }

    std::string words(Row row) const
    {
        switch (row) {
        case PLAY: return say("Play", "Jugar");
        case IMPROVE:
            return std::string(say("Improvements", "Mejoras")) + "  (" + (enhance_is_preset(PRESET_RECOMMENDED) ? say("recommended", "recomendadas")
                : enhance_is_preset(PRESET_PS2) ? say("none", "ninguna") : say("my own", "a mi gusto")) + ")";
        case RECOMMENDED: return say("Recommended", "Recomendado");
        case AS_PS2: return say("As on the PS2", "Como en PS2");
        case MYSELF: return say("Choose one by one", "Personalizar");
        case BACK: return say("Back", "Volver");
        case WORDS: return std::string("Language / Idioma  < ") + (g_spanish ? "Español" : "English") + " >";
        case LANGUAGE: {
            std::string name = "?";
            for (const auto &t : kTexts)
                if (m_kept.text == t.code)
                    name = t.name;
            return std::string(say("Game texts", "Textos del juego")) + "  < " + name + " >";
        }
        case SCREEN:
            return std::string(say("Screen", "Pantalla")) + "  < " + (m_kept.full ? say("Full", "Completa") : say("Window", "Ventana")) + " >";
        case DISC: return m_kept.disc.empty() ? say("Choose my disc", "Elegir mi disco") : say("Another disc", "Cambiar de disco");
        case FOLDER: return say("My saved games", "Mis partidas");
        default: return say("Leave", "Salir");
        }
    }

    // In lines that fit.
    static std::vector<std::string> folded(const std::string &s, float high, float width)
    {
        std::vector<std::string> out(1);
        for (size_t at = 0; at < s.size();) {
            const size_t end = std::min(s.find(' ', at), s.size());
            const std::string word = s.substr(at, end - at), more = out.back().empty() ? word : out.back() + " " + word;
            if (!out.back().empty() && ChalkPicture::text_width(high, more) > width)
                out.push_back(word);
            else
                out.back() = more;
            at = end + 1;
        }
        return out;
    }

    void draw()
    {
        int w = 0, h = 0;
        SDL_GetCurrentRenderOutputSize(m_renderer, &w, &h);
        if (w < 16 || h < 16)
            return;
        if (options_open()) {
            options_draw(m_renderer, w, h);
            show();
            return;
        }
        const int high = std::min(h, 1080), wide = std::max(16, (int)((float)w * high / h));
        if (!m_board || m_picture.w != wide || m_picture.h != high) {
            SDL_DestroyTexture(m_board);
            SDL_DestroyTexture(m_chalk);
            std::vector<uint32_t> board;
            chalk_board(wide, high, board);
            m_board = SDL_CreateTexture(m_renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, wide, high);
            m_chalk = SDL_CreateTexture(m_renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, wide, high);
            if (!m_board || !m_chalk)
                return;
            SDL_UpdateTexture(m_board, nullptr, board.data(), wide * 4);
            SDL_SetTextureBlendMode(m_chalk, SDL_BLENDMODE_BLEND);
            m_picture.resize(wide, high);
            m_drawn.clear();
        }
        // The rose and the title come stroke by stroke; then the lines tremble a little.
        const float seconds = (SDL_GetTicks() - m_since) / 1000.0f, in = std::min(1.0f, seconds / 2.2f);
        const unsigned shake = in < 1 ? 1 : 1 + (unsigned)(seconds * 3) % 3;
        std::string now = std::to_string(shake) + (in < 1 ? std::to_string(seconds) : "") + "|" + std::to_string(m_at) + (m_opening ? "..." : m_say);
        for (Row r : m_rows)
            now += "|" + words(r);
        if (now != m_drawn) {
            m_drawn = now;
            write(in, shake);
            SDL_UpdateTexture(m_chalk, nullptr, m_picture.pixels.data(), wide * 4);
        }
        const float back = (float)h / high;
        m_places.clear();
        for (const SDL_FRect &p : m_places_drawn)
            m_places.push_back({p.x * back, p.y * back, p.w * back, p.h * back});
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);
        SDL_RenderClear(m_renderer);
        if (!m_ready || !board_draw(m_renderer, w, h))
            SDL_RenderTexture(m_renderer, m_board, nullptr, nullptr);
        SDL_RenderTexture(m_renderer, m_chalk, nullptr, nullptr);
        show();
    }
    std::vector<SDL_FRect> m_places_drawn;

    void write(float in, unsigned shake)
    {
        ChalkPicture &p = m_picture;
        const float s = p.h / 480.0f, x0 = (p.w - 640 * s) / 2;     // 640 x 480, in the middle
        auto X = [&](float x) { return x0 + x * s; };
        p.clear();
        p.rose(X(132), 152 * s, 150 * s, shake, in);
        p.text(X(262), 58 * s, 34 * s, "Rule of Rose", kWhite, 1, shake, std::min(1.0f, in * 1.8f));
        p.stroke({{X(258), 108 * s}, {X(340), 104 * s}, {X(450), 109 * s}, {X(585), 105 * s}}, 2.2f * s, kGrey, 0.8f, shake, std::min(1.0f, std::max(0.0f, in * 2 - 0.8f)));
        m_places_drawn.clear();
        const float shown = std::max(0.0f, in * 2 - 1);
        float y = 136;
        const float letters = 16.5f;
        if (m_kept.disc.empty()) {
            const std::string first = say("To play you need your own Rule of Rose disc, the American edition, as an .iso file. The game does not come with this program.",
                "Para jugar necesitas tu propio disco de Rule of Rose, la edición americana, en un archivo .iso. El juego no viene con este programa.");
            for (const std::string &line : folded(first, 13, 322)) {
                p.text(X(262), y * s, 13 * s, line, kGrey, 1, 1, shown);
                y += 22;
            }
            y += 18;
        }
        const bool ways = m_rows[0] == RECOMMENDED;
        if (ways) {
            p.text(X(262), y * s, 14 * s, m_first ? say("Welcome. How do you want to play?", "Hola. ¿Cómo quieres jugar?") : say("How do you want to play?", "¿Cómo quieres jugar?"),
                kGrey, 1, 1, shown);
            y += 38;
        }
        for (size_t i = 0; i < m_rows.size(); i++) {
            const bool here = (int)i == m_at;
            const std::string t = words(m_rows[i]);
            const float high = letters, width = ChalkPicture::text_width(high, t);
            p.text(X(278), y * s, high * s, t, here ? kYellow : kWhite, here ? 1.0f : 0.85f, here ? shake : 1, shown);
            if (here && shown >= 1) {
                p.stroke({{X(255), (y + 6) * s}, {X(262), (y + 9) * s}, {X(270), (y + 8) * s}}, 3 * s, kYellow, 1, shake);
                p.stroke({{X(277), (y + 22) * s}, {X(278 + width / 2), (y + 20) * s}, {X(280 + width), (y + 22.5f) * s}}, 1.6f * s, kYellow, 0.8f, shake);
            }
            m_places_drawn.push_back({X(250), (y - 6) * s, 340 * s, 30 * s});
            y += m_rows.size() > 7 ? 29 : 31;
        }
        if (ways) {                     // what the one chosen means
            const char *what = "";
            switch (m_rows[m_at]) {
            case RECOMMENDED:
                what = say("Wide screen, a sharper picture, 60 pictures a second, smooth letters, quick save (F5 and F9) and fast scenes. The game is as hard as always.",
                    "Pantalla ancha, imagen más nítida, 60 imágenes por segundo, letras suaves, guardado rápido (F5 y F9) y escenas rápidas. La dificultad es la de siempre.");
                break;
            case AS_PS2: what = say("The game as it was, with nothing added.", "El juego tal como era, sin añadir nada."); break;
            case MYSELF: what = say("Opens the list: combat, help, sound, picture and more.", "Abre la lista: combate, ayudas, sonido, imagen y más."); break;
            default: break;
            }
            y += 14;
            for (const std::string &line : folded(what, 13, 322)) {
                p.text(X(262), y * s, 13 * s, line, kGrey, 1, 1, shown);
                y += 21;
            }
            return;
        }
        y = 372;
        if (m_opening) {
            p.text(X(262), y * s, 13 * s, say("Opening the window to choose the file...", "Abriendo la ventana para elegir el archivo..."), kYellow, 1, 1, shown);
        } else if (!m_say.empty()) {
            for (const std::string &line : folded(m_say, 13, 322)) {
                p.text(X(262), y * s, 13 * s, line, m_bad ? kRed : kYellow, 1, 1, shown);
                y += 21;
            }
        } else if (m_kept.disc.empty()) {
            p.text(X(262), y * s, 12 * s, say("Or drop the file on this window.", "O suelta el archivo en esta ventana."), kGrey, 0.8f, 1, shown);
        } else {
            for (const std::string &line : folded(say("In the game: Enter skips the films, F1 opens the improvements, F11 changes the full screen.",
                     "En el juego: Enter salta las películas, F1 abre las mejoras, F11 cambia la pantalla completa."), 12, 322)) {
                p.text(X(262), y * s, 12 * s, line, kGrey, 0.8f, 1, shown);
                y += 20;
            }
        }
    }

    // ROR_LAUNCHER_TEST: "FRAME:up;FRAME:drop=PATH;FRAME:shot=FILE.bmp;...", in order.
    std::string m_shot;
    void test()
    {
        static const char *at = getenv("ROR_LAUNCHER_TEST");
        while (at && *at && strtol(at, nullptr, 10) <= m_frame) {
            const char *what = strchr(at, ':'), *end = at + strcspn(at, ";");
            if (!what || what > end)
                break;
            const std::string item(what + 1, end);
            static const char *const keys[] = {"", "up", "down", "left", "right", "confirm", "cancel"};
            for (int k = 1; k < 7; k++)
                if (item == keys[k])
                    press(k);
            if (item.compare(0, 5, "drop=") == 0)
                m_dropped = item.substr(5);
            else if (item.compare(0, 5, "shot=") == 0)
                m_shot = item.substr(5);
            else if (item == "quit")
                m_done = true;
            at = *end ? end + 1 : end;
            if (!m_shot.empty())
                break;
        }
    }

    void show()
    {
        if (!m_shot.empty()) {
            if (SDL_Surface *s = SDL_RenderReadPixels(m_renderer, nullptr)) {
                SDL_SaveBMP(s, m_shot.c_str());
                SDL_DestroySurface(s);
            }
            m_shot.clear();
        }
        SDL_RenderPresent(m_renderer);
    }
};

// The logs of the last games stay, to tell what went wrong in one. The game that
// starts this one again may still hold its own for a moment.
void turn_logs(const char *path)
{
    enum { KEPT = 4 };
    std::error_code ec;
    auto name = [](int k) { return "ror-log-" + std::to_string(k) + ".txt"; };
    if (!fs::exists(path, ec))
        return;
    for (int k = KEPT; k > 1; k--)
        fs::rename(name(k - 1), name(k), ec);
    for (int i = 0; i < 20; i++) {
        fs::rename(path, name(1), ec);
        if (!ec)
            return;
        SDL_Delay(100);
    }
}

}  // namespace

std::string disc_complaint(const std::string &disc, bool spanish)
{
    const Found f = check(disc);
    g_spanish = spanish;
    return f == RIGHT ? "" : complaint(f);
}

bool launcher_again()
{
    const std::string self = own_path();
    const char *args[] = {self.c_str(), "--play", nullptr};
    return SDL_CreateProcess(args, false) != nullptr;
}

bool launcher_play(std::string &err)
{
    if (!go_home(err))
        return false;
    const Kept k = read_kept();
    if (k.disc.empty()) {
        err = "no disc was chosen yet: open the program without options";
        return false;
    }
    (is_folder(k.disc) ? g_opt.disc : g_opt.iso) = k.disc;
    g_opt.text = k.text;
    g_opt.words = k.words;
    g_opt.euro_iso = k.euro;
    g_opt.fullscreen = k.full;
    g_opt.card = "ror-card";
    std::error_code ec;
    fs::create_directories(g_opt.card, ec);     // the texts of a language are kept there
    g_opt.log_path = "ror-log.txt";
    turn_logs("ror-log.txt");
    g_opt.quiet_stubs = true;
    g_opt.from_launcher = true;
    return true;
}

int launcher_run(const std::string &disc)
{
    std::string err;
    std::error_code ec;
    const std::string given = disc.empty() ? "" : fs::absolute(disc, ec).string();
    if (go_home(err)) {
        g_opt.card = "ror-card";
        settings_default(err);
        Launcher l(given);
        const int code = l.run();
        if (code == EXIT_FRAMES)
            return code;
        err = SDL_GetError();
    }
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Rule of Rose", err.c_str(), nullptr);
    return EXIT_SETUP;
}

}  // namespace ror
