// The game's files: it opens them by PS2 device paths (cdrom0:\X\Y.BIN;1,
// host0:...). The port serves cdrom0: from the user's own disc image
// (--iso, ISO 9660) or from a directory with the disc's files (--disc),
// matching names without case and without the ";1" version. host0: (the
// development host, for logs and dumps) is ./ror-host0/. Nothing is read
// from the repository.
#include "enhance.h"
#include "runtime.h"

#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <filesystem>
#include <map>
#include <memory>

namespace fs = std::filesystem;

namespace ror {

namespace {

int64_t file_tell(FILE *f)
{
#ifdef _WIN32
    return _ftelli64(f);
#else
    return ftello(f);
#endif
}

bool file_seek(FILE *f, int64_t o)
{
#ifdef _WIN32
    return _fseeki64(f, o, SEEK_SET) == 0;
#else
#ifdef __vita__
    if ((off_t)o != o)
        return false;       // 32 bits there, and the disc has more than 2 GB (notes/VITA.md)
#endif
    return fseeko(f, (off_t)o, SEEK_SET) == 0;
#endif
}

std::string upper(std::string s)
{
    for (char &c : s)
        if (c >= 'a' && c <= 'z')
            c -= 32;
    return s;
}

// A PS2 path without its device and version, '/'-separated, upper case.
std::string normalize(const char *p, std::string *device)
{
    const char *colon = strchr(p, ':');
    std::string dev = colon ? std::string(p, colon - p) : "";
    std::string s = colon ? colon + 1 : p;
    for (char &c : s)
        if (c == '\\')
            c = '/';
    size_t semi = s.rfind(';');
    if (semi != std::string::npos)
        s.erase(semi);
    while (!s.empty() && s[0] == '/')
        s.erase(0, 1);
    if (device)
        *device = upper(dev);
    return upper(s);
}

struct IsoEntry {
    uint32_t lba, size;
    bool dir;
};

class Iso {
public:
    FILE *f = nullptr;
    IsoEntry root{};
    uint64_t size = 0;

    bool open(const std::string &path, std::string &err)
    {
        f = fopen(path.c_str(), "rb");
        if (!f) {
            err = "cannot open " + path;
            return false;
        }
        uint8_t pvd[2048];
        if (!read(16, 0, pvd, sizeof pvd) || pvd[0] != 1 || memcmp(pvd + 1, "CD001", 5) != 0) {
            err = path + ": no ISO 9660 primary volume descriptor at sector 16";
            return false;
        }
        root = record(pvd + 156);
        size = 2048ull * (pvd[80] | pvd[81] << 8 | pvd[82] << 16 | (uint32_t)pvd[83] << 24);
        return true;
    }

    bool read(uint32_t lba, uint32_t off, void *buf, uint32_t size)
    {
        return file_seek(f, (int64_t)lba * 2048 + off) && fread(buf, 1, size, f) == size;
    }

    static IsoEntry record(const uint8_t *r)
    {
        IsoEntry e;
        e.lba = r[2] | r[3] << 8 | r[4] << 16 | (uint32_t)r[5] << 24;
        e.size = r[10] | r[11] << 8 | r[12] << 16 | (uint32_t)r[13] << 24;
        e.dir = (r[25] & 2) != 0;
        return e;
    }

    bool find(const std::string &path, IsoEntry &out)
    {
        IsoEntry cur = root;
        size_t pos = 0;
        while (pos < path.size()) {
            size_t slash = path.find('/', pos);
            std::string part = path.substr(pos, slash == std::string::npos ? std::string::npos : slash - pos);
            pos = slash == std::string::npos ? path.size() : slash + 1;
            if (part.empty())
                continue;
            if (!cur.dir || !lookup(cur, part, cur))
                return false;
        }
        out = cur;
        return true;
    }

private:
    bool lookup(const IsoEntry &dir, const std::string &name, IsoEntry &out)
    {
        std::vector<uint8_t> data(dir.size);
        if (!read(dir.lba, 0, data.data(), dir.size))
            return false;
        for (uint32_t o = 0; o < dir.size;) {
            uint8_t len = data[o];
            if (len == 0) {     // records do not cross sectors
                o = (o / 2048 + 1) * 2048;
                continue;
            }
            uint8_t nlen = data[o + 32];
            std::string n((const char *)&data[o + 33], nlen);
            size_t semi = n.find(';');
            if (semi != std::string::npos)
                n.erase(semi);
            if (!n.empty() && n.back() == '.')
                n.pop_back();
            if (upper(n) == name) {
                out = record(&data[o]);
                return true;
            }
            o += len;
        }
        return false;
    }
};

typedef std::map<uint32_t, std::vector<uint8_t>> Patches;       // by offset
std::map<std::string, Patches> g_patches;

// Rooms and characters with other models (--improve models): files of the user's
// that stand after the end of the game's, and headers that say so.
struct Added {
    uint32_t at, size;
    std::string path;
};
struct Extended {
    bool looked = false;
    std::vector<Added> files;
    Patches headers;
    int64_t end() const { return (int64_t)files.back().at + files.back().size; }
};
const char kUnits[] = "DATA/BG/MAPUNIT.BIN", kCharacters[] = "DATA/CH/CHARA.RPK";
Extended g_units, g_characters;

struct Handle {
    const Extended *added = nullptr;    // goes on where the file ends
    const Patches *patches = nullptr;
    FILE *host = nullptr;   // --disc or host0:
    IsoEntry iso{};
    bool is_iso = false;
    int64_t pos = 0;
    int64_t size() const { return added ? added->end() : (int64_t)iso.size; }
};

Iso g_iso;
bool g_have_iso;
std::map<int, std::unique_ptr<Handle>> g_handles;
int g_next_fd = 3;

// A path under `base` matching `rel` without case.
bool find_ci(const fs::path &base, const std::string &rel, fs::path &out)
{
    fs::path cur = base;
    size_t pos = 0;
    std::error_code ec;
    while (pos < rel.size()) {
        size_t slash = rel.find('/', pos);
        std::string part = rel.substr(pos, slash == std::string::npos ? std::string::npos : slash - pos);
        pos = slash == std::string::npos ? rel.size() : slash + 1;
        if (part.empty())
            continue;
        bool found = false;
        for (const auto &e : fs::directory_iterator(cur, ec)) {
            if (upper(e.path().filename().string()) == part) {
                cur = e.path();
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }
    out = cur;
    return true;
}

}  // namespace

bool vfs_init(std::string &err)
{
    if (!g_opt.iso.empty()) {
        if (!g_iso.open(g_opt.iso, err))
            return false;
        g_have_iso = true;
        log("disc: ISO 9660 image %s", g_opt.iso.c_str());
    } else if (!g_opt.disc.empty()) {
        if (!fs::is_directory(g_opt.disc)) {
            err = g_opt.disc + " is not a directory";
            return false;
        }
        log("disc: directory %s", g_opt.disc.c_str());
    } else {
        log("disc: none (--iso or --disc): every cdrom0: open fails");
    }
    return true;
}

static bool whole(Iso &iso, const std::string &path, std::vector<uint8_t> &out)
{
    IsoEntry e;
    if (!iso.find(upper(path), e) || e.dir)
        return false;
    out.resize(e.size);
    return iso.read(e.lba, 0, out.data(), e.size);
}
VfsDisc::VfsDisc() : m_iso(new Iso) {}
VfsDisc::~VfsDisc()
{
    if (((Iso *)m_iso)->f)
        fclose(((Iso *)m_iso)->f);
    delete (Iso *)m_iso;
}
bool VfsDisc::open(const std::string &path, std::string &err) { return ((Iso *)m_iso)->open(path, err); }
uint64_t VfsDisc::size() { return ((Iso *)m_iso)->size; }
bool VfsDisc::whole(const std::string &path, std::vector<uint8_t> &out) { return ror::whole(*(Iso *)m_iso, path, out); }

bool vfs_whole(const std::string &ps2_path, std::vector<uint8_t> &out)
{
    std::string device;
    const std::string rel = normalize(ps2_path.c_str(), &device);
    if (g_have_iso)
        return whole(g_iso, rel, out);
    fs::path p;
    if (g_opt.disc.empty() || !find_ci(g_opt.disc, rel, p))
        return false;
    FILE *f = fopen(p.string().c_str(), "rb");
    if (!f)
        return false;
    out.resize((size_t)fs::file_size(p));
    const bool ok = fread(out.data(), 1, out.size(), f) == out.size();
    fclose(f);
    return ok;
}

void vfs_patch(const std::string &ps2_path, uint32_t at, const std::vector<uint8_t> &bytes)
{
    g_patches[normalize(ps2_path.c_str(), nullptr)][at] = bytes;
}

static void patch(const Patches &patches, int64_t pos, uint8_t *buf, int64_t n)
{
    for (const auto &p : patches) {
        const int64_t from = std::max<int64_t>(pos, p.first), to = std::min<int64_t>(pos + n, p.first + (int64_t)p.second.size());
        if (from < to)
            memcpy(buf + (from - pos), &p.second[(size_t)(from - p.first)], (size_t)(to - from));
    }
}

// Looks in g_opt.models for PREFIX + NAME + ".rpk", NAME being a file's of the pack
// whose header is at `at`: an RTPK's with sizes, offsets and names
// (docs/formats/mapunit.md). `bytes`: what the game reads of that header.
static void find_added(const Handle &h, Extended &x, uint32_t at, size_t bytes, const std::string &prefix)
{
    std::vector<uint8_t> d(bytes);
    if (!g_iso.read(h.iso.lba, at, d.data(), (uint32_t)d.size()) || memcmp(d.data(), "RTPK", 4) != 0)
        return;
    const auto u32 = [&](size_t o) -> uint32_t & { return *(uint32_t *)&d[o]; };
    const size_t n = d[14] | d[15] << 8, before = x.files.size();
    size_t name = 0x20 + 8 * n;
    uint32_t end = x.files.empty() ? (h.iso.size + 0x7FF) / 0x800 * 0x800 : (uint32_t)x.end();
    for (size_t k = 0; k < n && name < d.size(); k++) {
        const std::string unit((const char *)&d[name], strnlen((const char *)&d[name], d.size() - name));
        name += unit.size() + 1;
        const std::string path = g_opt.models + "/" + prefix + unit.substr(0, unit.find('.')) + ".rpk";
        std::error_code ec;
        const auto size = fs::file_size(path, ec);
        if (ec || size < 0x20 || size > 0x1000000)
            continue;
        u32(0x20 + 4 * k) = (uint32_t)size;
        u32(0x20 + 4 * (n + k)) = end - at;
        x.files.push_back(Added{end, ((uint32_t)size + 0x7FF) / 0x800 * 0x800, path});
        end += x.files.back().size;
    }
    if (x.files.size() != before)
        x.headers[at] = d;
}

// The characters' pack is one of packs: PC, BWN, ACTION...
static void find_characters(const Handle &h, Extended &x)
{
    std::vector<uint8_t> d(0x800);
    if (!g_iso.read(h.iso.lba, 0, d.data(), (uint32_t)d.size()) || memcmp(d.data(), "RTPK", 4) != 0)
        return;
    const size_t n = d[14] | d[15] << 8;
    size_t name = 0x20 + 8 * n;
    for (size_t k = 0; k < n && name < d.size(); k++) {
        const std::string group((const char *)&d[name], strnlen((const char *)&d[name], d.size() - name));
        name += group.size() + 1;
        find_added(h, x, *(uint32_t *)&d[0x20 + 4 * (n + k)], 0x2000, "chara_" + group + "_");
    }
}

static void extend(Handle &h, bool rooms)
{
    Extended &x = rooms ? g_units : g_characters;
    if (g_enhance.models != 0.0f && !x.looked) {
        x.looked = true;
        if (rooms)
            find_added(h, x, 0, 0x1800, "");
        else
            find_characters(h, x);
        log("models: %d %s in %s", (int)x.files.size(), rooms ? "rooms" : "characters", g_opt.models.c_str());
    }
    // The game keeps the header it read: what it points to stays there.
    if (x.files.empty())
        return;
    h.added = &x;
    if (g_enhance.models != 0.0f)
        h.patches = &x.headers;
}

static bool read_added(const Extended &x, int64_t pos, uint8_t *buf, int64_t n)
{
    for (const Added &a : x.files) {
        const int64_t from = std::max<int64_t>(pos, a.at), to = std::min<int64_t>(pos + n, (int64_t)a.at + a.size);
        if (from >= to)
            continue;
        if (from == a.at && !g_opt.log_path.empty())
            log("models: %s", a.path.c_str() + g_opt.models.size() + 1);
        FILE *f = fopen(a.path.c_str(), "rb");
        if (!f || !file_seek(f, from - a.at)) {
            log("models: cannot read %s", a.path.c_str());
            if (f)
                fclose(f);
            return false;
        }
        const size_t got = fread(buf + (from - pos), 1, (size_t)(to - from), f);
        memset(buf + (from - pos) + got, 0, (size_t)(to - from) - got);
        fclose(f);
    }
    return true;
}

int vfs_open(const char *ps2_path, int flags)
{
    std::string device;
    std::string rel = normalize(ps2_path, &device);
    auto h = std::make_unique<Handle>();
    const int SCE_WRONLY = 2, SCE_RDWR = 3, SCE_CREAT = 0x200, SCE_TRUNC = 0x400;
    bool write = (flags & 3) == SCE_WRONLY || (flags & 3) == SCE_RDWR || (flags & SCE_CREAT);
    if (device.rfind("HOST", 0) == 0) {
        fs::path p = fs::path("ror-host0") / rel;
        std::error_code ec;
        fs::create_directories(p.parent_path(), ec);
        const char *mode = !write ? "rb" : (flags & SCE_TRUNC) || !fs::exists(p) ? "w+b" : "r+b";
        h->host = fopen(p.string().c_str(), mode);
    } else if (write) {
        log("open %s: writing to %s is not supported", ps2_path, device.c_str());
        return -1;
    } else if (g_have_iso) {
        if (g_iso.find(rel, h->iso) && !h->iso.dir)
            h->is_iso = true;
    } else if (!g_opt.disc.empty()) {
        fs::path p;
        if (find_ci(g_opt.disc, rel, p))
            h->host = fopen(p.string().c_str(), "rb");
    }
    if (!h->host && !h->is_iso) {
        log("open %s: not found", ps2_path);
        return -1;
    }
    const auto patches = g_patches.find(rel);
    if (patches != g_patches.end() && device.rfind("HOST", 0) != 0)
        h->patches = &patches->second;
    if (h->is_iso && (rel == kUnits || rel == kCharacters))
        extend(*h, rel == kUnits);
    int fd = g_next_fd++;
    g_handles[fd] = std::move(h);
    return fd;
}

int vfs_read(int fd, void *buf, int size)
{
    auto it = g_handles.find(fd);
    if (it == g_handles.end() || size < 0)
        return -1;
    Handle &h = *it->second;
    if (h.is_iso) {
        const int n = (int)std::min<int64_t>(size, std::max<int64_t>(h.size() - h.pos, 0));
        const int disc = (int)std::min<int64_t>(n, std::max<int64_t>((int64_t)h.iso.size - h.pos, 0));
        if (disc && !(file_seek(g_iso.f, (int64_t)h.iso.lba * 2048 + h.pos) && fread(buf, 1, disc, g_iso.f) == (size_t)disc))
            return -1;
        if (n > disc && h.added && !read_added(*h.added, h.pos, (uint8_t *)buf, n))
            return -1;
        if (h.patches)
            patch(*h.patches, h.pos, (uint8_t *)buf, n);
        h.pos += n;
        return n;
    }
    const int64_t pos = h.patches ? file_tell(h.host) : 0;
    size_t n = fread(buf, 1, size, h.host);
    if (h.patches)
        patch(*h.patches, pos, (uint8_t *)buf, (int64_t)n);
    return (int)n;
}

int vfs_write(int fd, const void *buf, int size)
{
    auto it = g_handles.find(fd);
    if (it == g_handles.end() || !it->second->host || size < 0)
        return -1;
    return (int)fwrite(buf, 1, size, it->second->host);
}

int vfs_seek(int fd, int offset, int whence)
{
    auto it = g_handles.find(fd);
    if (it == g_handles.end())
        return -1;
    Handle &h = *it->second;
    if (h.is_iso) {
        int64_t base = whence == 0 ? 0 : whence == 1 ? h.pos : h.size();
        int64_t p = base + offset;
        if (p < 0)
            return -1;
        h.pos = p;
        return (int)p;
    }
    if (fseek(h.host, offset, whence) != 0)
        return -1;
    return (int)file_tell(h.host);
}

int vfs_close(int fd)
{
    auto it = g_handles.find(fd);
    if (it == g_handles.end())
        return -1;
    if (it->second->host)
        fclose(it->second->host);
    g_handles.erase(it);
    return 0;
}

}  // namespace ror
