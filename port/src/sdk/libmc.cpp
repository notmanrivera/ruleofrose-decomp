// libmc: the memory card. Slot 1 holds a formatted card whose files are
// ordinary files in a directory (--card DIR, ./ror-card by default, created
// at the first save); slot 2 is empty. Every request is done at once and
// sceMcSync gives its result.
#include "../host/runtime.h"
#include "enhance.h"
#include "../host/stub_runtime.h"
#include "sdk/libmc.h"

#include <string.h>
#include <sys/stat.h>
#include <time.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using namespace ror;

enum { RES_OK = 0, RES_NO_FORMAT = -2, RES_FULL = -3, RES_NO_ENTRY = -4, RES_DENIED = -5, RES_NO_CARD = -11 };
enum { CARD_KB = 8000 };

static int g_cmd, g_result;     // the last request, 0: none
static FILE *g_files[8];
static std::string g_cwd = "/";

static int done(int cmd, int result)
{
    g_cmd = cmd;
    g_result = result;
    return 0;
}

static fs::path root() { return g_opt.card.empty() ? fs::path("ror-card") : fs::path(g_opt.card); }

// The host's path of a name on the card; empty if it would leave the card.
static fs::path host_path(const std::string &name)
{
    const std::string full = !name.empty() && name[0] == '/' ? name : g_cwd + "/" + name;
    std::vector<std::string> parts;
    for (size_t at = 0; at < full.size();) {
        const size_t end = std::min(full.find('/', at), full.size());
        const std::string part = full.substr(at, end - at);
        at = end + 1;
        if (part.empty() || part == ".")
            continue;
        if (part == "..") {
            if (!parts.empty())
                parts.pop_back();
        } else if (part.find_first_of("\\:") != std::string::npos) {
            return {};
        } else {
            parts.push_back(part);
        }
    }
    fs::path p = root();
    for (const std::string &part : parts)
        p /= part;
    return p;
}

static bool matches(const char *pattern, const char *name)
{
    if (*pattern == '*')
        return matches(pattern + 1, name) || (*name && matches(pattern, name + 1));
    if (!*pattern || !*name)
        return !*pattern && !*name;
    return (*pattern == '?' || *pattern == *name) && matches(pattern + 1, name + 1);
}

static FILE *file(int fd) { return fd >= 0 && fd < 8 ? g_files[fd] : nullptr; }

// The port's own saves lie beside the game's directory on the card. A new one
// replaces the old only when it is whole.
static fs::path own_save(int which) { return root() / (which == ROR_SAVE_QUICK ? "ror-quick.sav" : "ror-auto.sav"); }

extern "C" int ror_save_file(int which, void *buf, int size, int write)
{
    std::error_code ec;
    const fs::path p = own_save(which);
    fs::path part = p;
    part += ".new";
    if (write)
        fs::create_directories(root(), ec);
    FILE *f = fopen((write ? part : p).string().c_str(), write ? "wb" : "rb");
    if (!f)
        return 0;
    bool all = (write ? fwrite(buf, 1, size, f) : fread(buf, 1, size, f)) == (size_t)size;
    all = fclose(f) == 0 && all;
    if (write && all) {
        fs::rename(part, p, ec);
        all = !ec;
    }
    return all;
}

extern "C" int ror_save_newest()
{
    std::error_code none, no_quick;
    const auto quick = fs::last_write_time(own_save(ROR_SAVE_QUICK), no_quick), own = fs::last_write_time(own_save(ROR_SAVE_AUTO), none);
    return none || (!no_quick && quick > own) ? ROR_SAVE_QUICK : ROR_SAVE_AUTO;
}

extern "C" {

int sceMcInit(void)
{
    ROR_SDK("libmc");
    g_cmd = 0;
    return 0;
}

int sceMcEnd(void)
{
    ROR_SDK("libmc");
    for (FILE *&f : g_files)
        if (f) {
            fclose(f);
            f = nullptr;
        }
    return 0;
}

int sceMcGetSlotMax(int)
{
    ROR_SDK("libmc");
    return 1;
}

int sceMcGetInfo(int port, int slot, int *type, int *free, int *format)
{
    ROR_SDK("libmc");
    const bool here = port == 0 && slot == 0;
    uintmax_t used = 0;
    std::error_code ec;
    if (here)
        for (fs::recursive_directory_iterator it(root(), ec), end; !ec && it != end; it.increment(ec))
            used += it->is_regular_file(ec) ? (it->file_size(ec) + 1023) / 1024 : 1;
    if (type)
        *type = here ? 2 : 0;       // a PS2 card
    if (free)
        *free = here ? (int)(CARD_KB - std::min<uintmax_t>(used, CARD_KB)) : 0;
    if (format)
        *format = here;
    return done(0x01, here ? RES_OK : RES_NO_CARD);
}

int sceMcOpen(int port, int, const char *name, int mode)
{
    ROR_SDK("libmc");
    if (port != 0)
        return done(0x02, RES_NO_CARD);
    const fs::path p = host_path(name);
    std::error_code ec;
    if (p.empty() || fs::is_directory(p, ec))
        return done(0x02, RES_DENIED);
    const bool exists = fs::exists(p, ec);
    if (!exists && !(mode & 0x200))
        return done(0x02, RES_NO_ENTRY);
    for (int fd = 0; fd < 8; fd++) {
        if (g_files[fd])
            continue;
        g_files[fd] = fopen(p.string().c_str(), !exists ? "w+b" : (mode & 3) == 1 ? "rb" : "r+b");
        return done(0x02, g_files[fd] ? fd : RES_NO_ENTRY);
    }
    return done(0x02, -7);
}

int sceMcClose(int fd)
{
    ROR_SDK("libmc");
    if (!file(fd))
        return done(0x03, RES_NO_ENTRY);
    fclose(g_files[fd]);
    g_files[fd] = nullptr;
    return done(0x03, RES_OK);
}

int sceMcSeek(int fd, int offset, int origin)
{
    ROR_SDK("libmc");
    FILE *f = file(fd);
    if (!f || fseek(f, offset, origin == 0 ? SEEK_SET : origin == 1 ? SEEK_CUR : SEEK_END) != 0)
        return done(0x04, RES_NO_ENTRY);
    return done(0x04, (int)ftell(f));
}

int sceMcRead(int fd, void *buff, int size)
{
    ROR_SDK("libmc");
    FILE *f = file(fd);
    if (!f)
        return done(0x05, RES_NO_ENTRY);
    fseek(f, 0, SEEK_CUR);
    return done(0x05, (int)fread(buff, 1, size, f));
}

int sceMcWrite(int fd, const void *buff, int size)
{
    ROR_SDK("libmc");
    FILE *f = file(fd);
    if (!f)
        return done(0x06, RES_NO_ENTRY);
    fseek(f, 0, SEEK_CUR);
    const int n = (int)fwrite(buff, 1, size, f);
    return done(0x06, n == size ? n : RES_FULL);
}

int sceMcFlush(int fd)
{
    ROR_SDK("libmc");
    FILE *f = file(fd);
    return done(0x0A, f && fflush(f) == 0 ? RES_OK : RES_NO_ENTRY);
}

int sceMcMkdir(int port, int, const char *name)
{
    ROR_SDK("libmc");
    if (port != 0)
        return done(0x0B, RES_NO_CARD);
    const fs::path p = host_path(name);
    std::error_code ec;
    if (p.empty() || fs::exists(p, ec))
        return done(0x0B, RES_NO_ENTRY);
    fs::create_directories(p, ec);
    return done(0x0B, ec ? RES_DENIED : RES_OK);
}

int sceMcChdir(int port, int, const char *newdir, char *currentdir)
{
    ROR_SDK("libmc");
    if (port != 0)
        return done(0x0C, RES_NO_CARD);
    const std::string to = newdir ? newdir : "";
    const std::string full = to.empty() ? g_cwd : to[0] == '/' ? to : g_cwd + "/" + to;
    const fs::path p = host_path(full);
    std::error_code ec;
    if (p.empty() || (p != root() && !fs::is_directory(p, ec)))
        return done(0x0C, RES_NO_ENTRY);
    g_cwd = "/" + fs::path(p).lexically_relative(root()).generic_string();
    if (g_cwd == "/.")
        g_cwd = "/";
    if (currentdir)
        strcpy(currentdir, g_cwd.c_str());
    return done(0x0C, RES_OK);
}

// When a file was last written, in the time zone of the host: the saves' list
// shows it as it is (sceScfGetLocalTimefromRTC does nothing here).
static sceMcStDateTime file_time(const fs::path &p)
{
    sceMcStDateTime d;
    memset(&d, 0, sizeof d);
    struct stat st;
    const tm *t = stat(p.string().c_str(), &st) == 0 ? localtime(&st.st_mtime) : nullptr;
    if (!t) {
        d.Day = d.Month = 1;
        d.Year = 2006;
        return d;
    }
    d.Sec = (unsigned char)std::min(t->tm_sec, 59);
    d.Min = (unsigned char)t->tm_min;
    d.Hour = (unsigned char)t->tm_hour;
    d.Day = (unsigned char)t->tm_mday;
    d.Month = (unsigned char)(t->tm_mon + 1);
    d.Year = (unsigned short)(t->tm_year + 1900);
    return d;
}

// The entries of a directory that match the last part of `name`.
int sceMcGetDir(int port, int, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table)
{
    ROR_SDK("libmc");
    if (port != 0)
        return done(0x0D, RES_NO_CARD);
    static std::vector<sceMcTblGetDir> found;
    static size_t given;
    if (mode == 0) {
        found.clear();
        given = 0;
        const std::string full = name;
        const size_t slash = full.rfind('/');
        const std::string dir = slash == std::string::npos ? "" : full.substr(0, slash + 1);
        const std::string pattern = slash == std::string::npos ? full : full.substr(slash + 1);
        const fs::path p = host_path(dir);
        auto add = [&](const std::string &entry, bool is_dir, uintmax_t size) {
            if (entry.size() >= 32 || !matches(pattern.c_str(), entry.c_str()))
                return;
            sceMcTblGetDir e;
            memset(&e, 0, sizeof e);
            e._Create = e._Modify = file_time(p / entry);
            e.FileSizeByte = (unsigned int)size;
            e.AttrFile = is_dir ? 0x8427 : 0x8497;
            memcpy(e.EntryName, entry.c_str(), entry.size());
            found.push_back(e);
        };
        std::error_code ec;
        if (p.empty() || (p != root() && !fs::is_directory(p, ec)))
            return done(0x0D, RES_NO_ENTRY);
        if (p != root()) {
            add(".", true, 0);
            add("..", true, 0);
        }
        std::vector<fs::directory_entry> entries;
        for (fs::directory_iterator it(p, ec), end; !ec && it != end; it.increment(ec))
            entries.push_back(*it);
        std::sort(entries.begin(), entries.end());
        for (const fs::directory_entry &e : entries) {
            const bool is_dir = e.is_directory(ec);
            add(e.path().filename().string(), is_dir, is_dir ? 0 : e.file_size(ec));
        }
    }
    int n = 0;
    for (; n < maxent && given < found.size(); n++)
        table[n] = found[given++];
    return done(0x0D, n);
}

int sceMcDelete(int port, int, const char *name)
{
    ROR_SDK("libmc");
    if (port != 0)
        return done(0x0F, RES_NO_CARD);
    const fs::path p = host_path(name);
    std::error_code ec;
    if (p.empty() || p == root() || !fs::exists(p, ec))
        return done(0x0F, RES_NO_ENTRY);
    fs::remove(p, ec);              // a directory only if it is empty, as on the card
    return done(0x0F, ec ? -6 : RES_OK);
}

// The card is always formatted; its files are never erased all at once.
int sceMcFormat(int port, int)
{
    ROR_SDK("libmc");
    return done(0x10, port == 0 ? RES_OK : RES_NO_CARD);
}

int sceMcUnformat(int port, int)
{
    ROR_SDK("libmc");
    return done(0x11, port == 0 ? RES_DENIED : RES_NO_CARD);
}

int sceMcGetEntSpace(int port, int, const char *path)
{
    ROR_SDK("libmc");
    return done(0x12, port == 0 ? 100 : RES_NO_CARD);
}

int sceMcRename(int port, int, const char *org, const char *newname)
{
    ROR_SDK("libmc");
    if (port != 0)
        return done(0x13, RES_NO_CARD);
    const fs::path from = host_path(org), to = from.parent_path() / fs::path(newname).filename();
    std::error_code ec;
    if (from.empty() || from == root() || !fs::exists(from, ec) || fs::exists(to, ec))
        return done(0x13, RES_NO_ENTRY);
    fs::rename(from, to, ec);
    return done(0x13, ec ? RES_DENIED : RES_OK);
}

int sceMcSync(int, int *cmd, int *result)
{
    ROR_SDK("libmc");
    if (!g_cmd)
        return -1;
    if (cmd)
        *cmd = g_cmd;
    if (result)
        *result = g_result;
    g_cmd = 0;
    return 1;
}

}  // extern "C"
