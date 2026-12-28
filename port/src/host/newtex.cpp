// See newtex.h.
#include "newtex.h"
#include "enhance.h"
#include "runtime.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <unordered_set>

namespace ror {
namespace {

std::unordered_set<uint64_t> g_files, g_dumped, g_pending;      // pending: asked for, not taken yet
std::mutex g_mutex;
std::condition_variable g_more, g_done;
std::deque<uint64_t> g_asked;
Uint64 g_took;
int g_num;
std::unordered_map<uint64_t, SDL_Surface *> g_read;     // null: not a picture

std::string path_of(const std::string &dir, uint64_t name)
{
    char file[32];
    snprintf(file, sizeof file, "/%016llx.png", (unsigned long long)name);
    return dir + file;
}

void reader()
{
    std::unique_lock<std::mutex> lock(g_mutex);
    for (;;) {
        g_more.wait(lock, [] { return !g_asked.empty(); });
        const uint64_t name = g_asked.front();
        g_asked.pop_front();
        lock.unlock();
        const Uint64 start = SDL_GetTicksNS();
        SDL_Surface *s = SDL_LoadPNG(path_of(g_opt.textures, name).c_str());
        if (s && s->format != SDL_PIXELFORMAT_ABGR8888) {
            SDL_Surface *const other = SDL_ConvertSurface(s, SDL_PIXELFORMAT_ABGR8888);
            SDL_DestroySurface(s);
            s = other;
        }
        if (!s)
            log("textures: %016llx.png: %s", (unsigned long long)name, SDL_GetError());
        const Uint64 took = SDL_GetTicksNS() - start;
        lock.lock();
        g_read[name] = s;
        g_took += took;
        g_num++;
        if (g_num % 50 == 0)
            log("textures: %d read, %.0f ms each", g_num, (double)g_took / 1e6 / g_num);
        g_done.notify_all();
    }
}

bool find_files()
{
    static bool looked;
    if (!looked) {
        looked = true;
        int n = 0;
        if (char **files = SDL_GlobDirectory(g_opt.textures.c_str(), "*.png", 0, &n)) {
            for (int k = 0; k < n; k++) {
                char *end;
                const uint64_t name = strtoull(files[k], &end, 16);
                if (end == files[k] + 16)
                    g_files.insert(name);
            }
            SDL_free(files);
        }
        log("textures: %d in %s", (int)g_files.size(), g_opt.textures.c_str());
        if (!g_files.empty())
            for (int k = 0; k < std::clamp(SDL_GetNumLogicalCPUCores() / 2, 2, 6); k++)
                std::thread(reader).detach();
    }
    return !g_files.empty();
}

}  // namespace

uint64_t new_name(const std::vector<uint32_t> &pixels, int w, int h, int &alpha)
{
    uint32_t differ = 0;
    for (size_t k = 0; k < (size_t)w * h; k++)
        differ |= pixels[k] ^ pixels[0];
    alpha = differ >> 24 ? -1 : (int)(pixels[0] >> 24);
    const uint32_t change = alpha < 0 ? 0 : (uint32_t)(alpha ^ 128) << 24;
    uint64_t v = 0xCBF29CE484222325ull ^ ((uint64_t)w << 32 | (uint32_t)h);       // FNV-1a, a pixel at a time
    for (size_t k = 0; k < (size_t)w * h; k++) {
        v = (v ^ pixels[k] ^ change) * 0x100000001B3ull;
        v ^= v >> 29;
    }
    return v;
}

bool new_wanted()
{
    const bool some = g_enhance.textures != 0.0f && find_files();
    return some || !g_opt.dump_textures.empty();
}

void new_dump(uint64_t name, const std::vector<uint32_t> &pixels, int w, int h)
{
    if (g_opt.dump_textures.empty() || !g_dumped.insert(name).second)
        return;
    SDL_CreateDirectory(g_opt.dump_textures.c_str());
    if (SDL_Surface *s = SDL_CreateSurfaceFrom(w, h, SDL_PIXELFORMAT_ABGR8888, (void *)pixels.data(), w * 4)) {
        if (!SDL_SavePNG(s, path_of(g_opt.dump_textures, name).c_str()))
            log("textures: not written: %s", SDL_GetError());
        SDL_DestroySurface(s);
    }
}

bool new_exists(uint64_t name)
{
    if (g_enhance.textures == 0.0f || !g_files.count(name))
        return false;
    const std::lock_guard<std::mutex> lock(g_mutex);
    if (g_pending.insert(name).second) {
        g_asked.push_back(name);
        g_more.notify_one();
    }
    return true;
}

NewState new_take(uint64_t name, int w, int h, int alpha, std::vector<uint32_t> &pixels, int &times)
{
    SDL_Surface *s;
    {
        std::unique_lock<std::mutex> lock(g_mutex);
        if (g_opt.headless && !getenv("ROR_TEXTURES_LATE"))     // tests: the same pictures each time
            g_done.wait(lock, [&] { return g_read.count(name) != 0 || !g_pending.count(name); });
        const auto at = g_read.find(name);
        if (at == g_read.end())
            return g_pending.count(name) ? NEW_WAIT : NEW_NONE;
        s = at->second;
        g_read.erase(at);
        g_pending.erase(name);
    }
    if (!s) {
        g_files.erase(name);
        return NEW_NONE;
    }
    times = s->w / w;
    const bool fits = times >= 1 && times <= 8 && s->w == w * times && s->h == h * times;
    if (fits) {
        pixels.resize((size_t)s->w * s->h);
        for (int y = 0; y < s->h; y++)
            memcpy(&pixels[(size_t)y * s->w], (const char *)s->pixels + (size_t)y * s->pitch, (size_t)s->w * 4);
        for (uint32_t &p : pixels)
            p = alpha < 0 ? p : (p & 0xFFFFFF) | (uint32_t)alpha << 24;
    } else {
        log("textures: %016llx.png is %dx%d, for one of %dx%d", (unsigned long long)name, s->w, s->h, w, h);
    }
    SDL_DestroySurface(s);
    if (!fits)
        g_files.erase(name);
    return fits ? NEW_READY : NEW_NONE;
}

}  // namespace ror
