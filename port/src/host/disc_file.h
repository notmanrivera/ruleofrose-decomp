// The disc's image as a file. It has more than 2 GB, so a place in it takes 64
// bits: off_t has them on Linux (_FILE_OFFSET_BITS) and Windows has functions of
// its own, but the C library of a PS Vita has neither, and there the system is
// asked directly.
#ifndef ROR_DISC_FILE_H
#define ROR_DISC_FILE_H

#include <stdint.h>
#include <stdio.h>

#include <algorithm>
#include <string>

#ifdef __vita__
#include <psp2/io/fcntl.h>
#include <unistd.h>
#define ROR_SCE_IO
#elif defined(ROR_TEST_SCE_IO)      // tests/disc.cpp: the same calls, on Linux
#include "../../tests/sce_io.h"
#define ROR_SCE_IO
#endif

namespace ror {

inline bool file_seek(FILE *f, int64_t o)
{
#ifdef _WIN32
    return _fseeki64(f, o, SEEK_SET) == 0;
#else
    return (off_t)o == o && fseeko(f, (off_t)o, SEEK_SET) == 0;
#endif
}

class DiscFile {
public:
    DiscFile() = default;
    DiscFile(const DiscFile &) = delete;
    DiscFile &operator=(const DiscFile &) = delete;
    ~DiscFile() { close(); }

#ifdef ROR_SCE_IO
    bool open(const std::string &path)
    {
        close();
        std::string whole = path;
#ifdef __vita__
        // The system knows no current folder; the C library keeps one.
        char here[1024];
        if (path.find(':') == std::string::npos && getcwd(here, sizeof here))
            whole = std::string(here) + "/" + path;
#endif
        m_id = sceIoOpen(whole.c_str(), SCE_O_RDONLY, 0);
        return m_id >= 0;
    }
    bool read(int64_t at, void *buf, size_t size)
    {
        for (uint8_t *to = (uint8_t *)buf; size;) {
            const int n = sceIoPread(m_id, to, (SceSize)std::min<size_t>(size, 1 << 20), at);
            if (n <= 0)
                return false;
            to += n;
            at += n;
            size -= (size_t)n;
        }
        return true;
    }
    void close()
    {
        if (m_id >= 0)
            sceIoClose(m_id);
        m_id = -1;
    }

private:
    SceUID m_id = -1;
#else
    bool open(const std::string &path)
    {
        close();
        m_file = fopen(path.c_str(), "rb");
        return m_file != nullptr;
    }
    bool read(int64_t at, void *buf, size_t size)
    {
        return file_seek(m_file, at) && fread(buf, 1, size, m_file) == size;
    }
    void close()
    {
        if (m_file)
            fclose(m_file);
        m_file = nullptr;
    }

private:
    FILE *m_file = nullptr;
#endif
};

}  // namespace ror

#endif
