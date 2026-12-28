// The disc's image past 2 and 4 GB (host/vfs.cpp, host/disc_file.h). The image is
// made up here: a few sectors at the right places of a file of 5 GB that takes
// some KB on the disk. `disc-sce` is the same with the Vita's calls (sce_io.h).
//
//   cmake --build build/port --target disc disc-sce && build/port/disc && build/port/disc-sce
#include "enhance.h"
#include "../src/host/runtime.h"

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

RorEnhance g_enhance;

namespace ror {
Options g_opt;
void log(const char *, ...) {}
}

using namespace ror;

static int g_image, g_wrong;

static void ask(const char *what, bool good)
{
    printf("%s  %s\n", good ? "ok   " : "WRONG", what);
    g_wrong += !good;
}

static void le_be(uint8_t *p, uint32_t v)
{
    for (int k = 0; k < 4; k++)
        p[k] = p[7 - k] = (uint8_t)(v >> 8 * k);
}

struct Entry {
    const char *name;
    uint32_t lba, size;
    bool dir;
};

static void sector(uint32_t lba, const uint8_t *data)
{
    if (pwrite64(g_image, data, 2048, (int64_t)lba * 2048) != 2048) {
        perror("the test's image");
        _exit(1);
    }
}

static size_t record(uint8_t *r, const Entry &e)
{
    const size_t n = strlen(e.name), size = (33 + n + 1) & ~1u;
    r[0] = (uint8_t)size;
    le_be(r + 2, e.lba);
    le_be(r + 10, e.size);
    r[25] = e.dir ? 2 : 0;
    r[32] = (uint8_t)n;
    memcpy(r + 33, e.name, n);
    return size;
}

static void directory(uint32_t lba, std::initializer_list<Entry> list)
{
    uint8_t d[2048] = {};
    size_t at = 0;
    for (const Entry &e : list)
        at += record(d + at, e);
    sector(lba, d);
}

// Each byte says which sector it is in, and where there.
static uint8_t byte_at(uint32_t lba, uint32_t k) { return (uint8_t)(lba * 7 + (lba >> 8) + k + (k >> 8)); }

static const uint32_t SECTORS = 4;
static const Entry kFiles[] = {
    {"NEAR.BIN;1", 100, SECTORS * 2048, false},
    {"HALF.BIN;1", (1u << 20) - 2, SECTORS * 2048 - 5, false},     // across 2 GB
    {"WHOLE.BIN;1", (1u << 21) - 2, SECTORS * 2048, false},        // across 4 GB
    {"FAR.BIN;1", 2621440 - 8, SECTORS * 2048, false},             // at the end
};

static bool right(const Entry &e, uint32_t from, const uint8_t *p, size_t n)
{
    for (size_t k = 0; k < n; k++)
        if (p[k] != byte_at(e.lba + (uint32_t)(from + k) / 2048, (uint32_t)(from + k) % 2048))
            return false;
    return true;
}

int main(int argc, char **argv)
{
    const std::string path = argc > 1 ? argv[1] : "disc-test.iso";
    g_image = open(path.c_str(), O_RDWR | O_CREAT | O_TRUNC | O_LARGEFILE, 0666);
    uint8_t s[2048] = {1, 'C', 'D', '0', '0', '1', 1};
    le_be(s + 80, 2621440);
    record(s + 156, {"\1", 20, 2048, true});
    sector(16, s);
    directory(20, {{"DATA", 1200000, 2048, true}});         // the folder too is past 2 GB
    directory(1200000, {kFiles[0], kFiles[1], kFiles[2], kFiles[3]});
    for (const Entry &e : kFiles)
        for (uint32_t k = 0; k < SECTORS; k++) {
            for (uint32_t i = 0; i < sizeof s; i++)
                s[i] = byte_at(e.lba + k, i);
            sector(e.lba + k, s);
        }
    close(g_image);

    std::string err;
    {
        VfsDisc none;
        ask("an image that is not there", !none.open(path + ".none", err) && err.find("cannot open") == 0);
    }
    VfsDisc disc;
    ask("the image opens", disc.open(path, err));
    ask("its size", disc.size() == 5368709120ull);
    std::vector<uint8_t> all;
    for (const Entry &e : kFiles) {
        const std::string name = std::string("DATA/") + std::string(e.name).substr(0, strlen(e.name) - 2);
        ask((name + ": whole").c_str(), disc.whole(name, all) && all.size() == e.size && right(e, 0, all.data(), all.size()));
    }
    ask("a file that is not there", !disc.whole("DATA/NONE.BIN", all));

    g_opt.iso = path;
    ask("the game's disc", vfs_init(err));
    for (const Entry &e : kFiles) {
        const int fd = vfs_open((std::string("cdrom0:\\DATA\\") + e.name).c_str(), 1);
        uint8_t part[5000];
        bool good = fd >= 0 && vfs_seek(fd, 0, 2) == (int)e.size && vfs_seek(fd, 2000, 0) == 2000;
        good = good && vfs_read(fd, part, sizeof part) == (int)sizeof part && right(e, 2000, part, sizeof part);
        const int rest = (int)e.size - 7000;                // it asks for more than there is
        good = good && vfs_read(fd, part, sizeof part) == rest && right(e, 7000, part, (size_t)rest);
        good = good && vfs_read(fd, part, sizeof part) == 0;
        vfs_close(fd);
        ask((std::string(e.name) + ": in parts, as the game reads").c_str(), good);
    }
    remove(path.c_str());
    printf(g_wrong ? "disc: %d WRONG\n" : "disc: OK\n", g_wrong);
    return g_wrong != 0;
}
