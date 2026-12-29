// Save states for tests: at N:keep of the --press file the game is kept as it
// is, and at N:back it goes on from the last keep, in a moment, however long
// the way there was. A kept game is a process that waits: keep forks, and the
// copy plays on. So a keep lasts as long as the run and does not outlive a
// new build, whose addresses are others; the memory card is not put back.
#include "film.h"
#include "runtime.h"

#include <stdio.h>

#ifdef __linux__
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/prctl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include <filesystem>
#endif

namespace ror {

static long g_kept = -1;            // the vsync of the last keep

#ifdef __linux__

static const int EXIT_BACK = 9;     // from the copy to the kept game

// An open file and where it is. A fork shares the place, and the copy moves it.
struct OpenFile {
    int fd, access;
    off_t at;
};

static std::vector<OpenFile> open_files()
{
    std::vector<OpenFile> all;
    std::error_code ec;
    for (const auto &e : std::filesystem::directory_iterator("/proc/self/fd", ec)) {
        const int fd = atoi(e.path().filename().c_str());
        struct stat st;
        if (fstat(fd, &st) || !S_ISREG(st.st_mode))
            continue;
        const int access = fcntl(fd, F_GETFL) & O_ACCMODE;
        // Written only (--log, --wav): one after the other is right.
        if (access != O_WRONLY)
            all.push_back({fd, access, lseek(fd, 0, SEEK_CUR)});
    }
    return all;
}

static void own_files(const std::vector<OpenFile> &all)
{
    for (const OpenFile &f : all) {
        const int again = open(("/proc/self/fd/" + std::to_string(f.fd)).c_str(), f.access);
        if (again < 0 || lseek(again, f.at, SEEK_SET) < 0 || dup2(again, f.fd) < 0) {
            log("keep: file %d cannot be opened again: %s", f.fd, strerror(errno));
            _exit(EXIT_SETUP);
        }
        close(again);
    }
}

static std::string press_text()
{
    std::string text;
    if (FILE *f = fopen(g_opt.press_file.c_str() + 1, "r")) {
        for (int c; (c = fgetc(f)) != EOF;)
            text += (char)c;
        fclose(f);
    }
    return text;
}

// Where the item starts in the list, or npos.
static size_t find_item(const std::string &text, const std::string &item)
{
    for (size_t at = 0; (at = text.find(item, at)) != std::string::npos; at++)
        if (!at || text[at - 1] == ',' || text[at - 1] == '\n')
            return at;
    return std::string::npos;
}

static bool write_text(const std::string &path, const std::string &text)
{
    FILE *f = fopen(path.c_str(), "w");
    if (!f)
        return false;
    const bool all = fwrite(text.data(), 1, text.size(), f) == text.size();
    return !fclose(f) && all;
}

// The list ends at the keep again, so the file is always the way to the
// present; what came after goes to FILE.dropped.
static void shorten_press_file()
{
    const std::string path = g_opt.press_file.substr(1), text = press_text();
    const std::string item = std::to_string((long)g_vsyncs) + ":keep";
    const size_t at = find_item(text, item);
    if (at == std::string::npos)
        return;
    const size_t end = at + item.size();
    if (!write_text(path + ".dropped", text.substr(end)) || !write_text(path, text.substr(0, end) + "\n"))
        log("back: cannot write %s", path.c_str());
}

void keep_here()
{
    if (g_opt.press_file.empty() || !g_opt.headless) {
        log("keep: needs --headless and --press @FILE");
        return;
    }
    if (g_kept == g_vsyncs)
        return;
    gfx_settle();
    g_film.settle();
    fflush(nullptr);
    const std::vector<OpenFile> files = open_files();
    const bool outer = g_kept >= 0;
    bool again = false;
    for (;;) {
        g_paused = true;                // for the watchdog of the kept game
        const pid_t parent = getpid(), child = fork();
        if (child < 0) {
            log("keep: %s", strerror(errno));
            return;
        }
        if (!child) {
            prctl(PR_SET_PDEATHSIG, SIGKILL);
            if (getppid() != parent)
                _exit(EXIT_SETUP);
            own_files(files);
            gfx_restart_threads();
            g_film.restart_thread();
            g_kept = g_vsyncs;
            g_paused = false;
            watchdog_start();
            if (again)
                read_press_file();
            log("%s vsync %ld", again ? "back at" : "kept", (long)g_vsyncs);
            return;
        }
        int status = 0;
        while (waitpid(child, &status, 0) < 0 && errno == EINTR)
            ;
        const int code = WIFEXITED(status) ? WEXITSTATUS(status) : EXIT_CRASH;
        if (code == EXIT_BACK) {
            // Asked for at the keep itself: the one before.
            const std::string here = std::to_string((long)g_vsyncs) + ":back";
            if (outer && find_item(press_text(), here) != std::string::npos)
                _exit(EXIT_BACK);
        } else if (code == EXIT_CRASH || code == EXIT_HANG || code == EXIT_ASSERT) {
            log("the game ended with code %d after the keep", code);
        } else {
            _exit(code);
        }
        shorten_press_file();
        again = true;
    }
}

bool keep_back()
{
    if (g_kept < 0) {
        log("back: nothing is kept");
        return false;
    }
    fflush(nullptr);
    _exit(EXIT_BACK);
}

#else

void keep_here() { log("keep: only on Linux"); }
bool keep_back()
{
    log("back: only on Linux");
    return false;
}

#endif

}  // namespace ror
