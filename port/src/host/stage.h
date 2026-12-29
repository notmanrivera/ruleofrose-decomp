// A thread that does jobs in the order they are posted. The way from the game
// to the screen is a chain of two: VIF1 with VU1, then the GIF with the GS
// (gif.cpp).
#ifndef ROR_STAGE_H
#define ROR_STAGE_H

#include "picture.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <memory>
#include <new>
#include <utility>
#include <vector>

namespace ror {

// Words, as much as a std::vector as is needed here, that are not cleared before they are written. A vector with an
// allocator of ours for that copies them one at a time: it asks the allocator for each.
class Words {
public:
    Words() {}
    Words(Words &&o) noexcept { swap(o); }
    Words &operator=(Words &&o) noexcept
    {
        Words(std::move(o)).swap(*this);
        return *this;
    }
    ~Words() { free(m_data); }
    void swap(Words &o)
    {
        std::swap(m_data, o.m_data);
        std::swap(m_size, o.m_size);
        std::swap(m_room, o.m_room);
    }
    uint32_t *data() { return m_data; }
    const uint32_t *data() const { return m_data; }
    uint32_t &operator[](size_t k) { return m_data[k]; }
    const uint32_t &operator[](size_t k) const { return m_data[k]; }
    size_t size() const { return m_size; }
    size_t capacity() const { return m_room; }
    void clear() { m_size = 0; }
    void resize(size_t n)
    {
        if (n > m_room)
            grow(n);
        m_size = n;
    }
    // Not of its own words.
    void append(const void *from, size_t words)
    {
        const size_t at = m_size;
        resize(at + words);
        if (words)
            memcpy(m_data + at, from, 4 * words);
    }
    void assign(const void *from, size_t words)
    {
        clear();
        append(from, words);
    }

private:
    void grow(size_t n)
    {
        n = std::max(n, 2 * m_room);
        if (!m_size) {                      // nothing to take along
            free(m_data);
            m_data = nullptr;
            m_room = 0;
        }
        void *const more = realloc(m_data, 4 * n);
        if (!more)
            throw std::bad_alloc();
        m_data = (uint32_t *)more;
        m_room = n;
    }
    uint32_t *m_data = nullptr;
    size_t m_size = 0, m_room = 0;
};

struct Packet {             // GIF data inside a job's
    int path;
    uint32_t at, qwords;
    uint32_t from = 0;      // the model data it comes from (smooth.cpp)
    int32_t picture = -1;   // not in the job's data: which of its pictures it is
};
struct Job {
    void (*run)(Job &) = nullptr;
    Words data;
    std::vector<Packet> packets;
    std::vector<PictureRef> pictures;
    size_t more = 0;            // bytes that it alone keeps, beside its data
    void *arg = nullptr;
};

// Starts the thread of a stage that is sampled (sampler.cpp); false: as usual.
inline bool (*g_stage_thread)(int thread, void (*run)(void *), void *arg);

class Stage {
public:
    // Which of SpentThread it is, and what its jobs are (spent.h); -1: not counted.
    explicit Stage(int thread = -1, int part = 0) : m_thread(thread), m_part(part) {}
    // An empty job, with the memory of one already done.
    Job take();
    // Waits while more than `limit` bytes wait in the queue. Without threads
    // (inline_jobs), does the job at once.
    void post(Job &&job);
    // Until everything posted is done.
    void wait();
    bool idle() const { return !m_pending; }
    // In the copy after a fork, where its thread is gone (idle before it).
    // The spare jobs stay: dropping them lost some 38 MB at every keep.
    void restart()
    {
        std::vector<Job> free = std::move(m_free);
        const size_t held = m_held;
        new (this) Stage(m_thread, m_part);
        m_free = std::move(free);
        m_held = held;
    }
    static bool inline_jobs;
    static size_t limit;        // a frame twice (smooth.cpp) is some 7 MB
    static size_t spare;        // memory that the jobs already done may keep

private:
    void loop();
    void done(Job &&job);
    int m_thread, m_part;
    std::mutex m_lock;
    std::condition_variable m_work, m_done;
    std::deque<Job> m_queue;
    std::vector<Job> m_free;
    size_t m_bytes = 0, m_held = 0;
    std::atomic<int> m_pending{0};
    bool m_started = false, m_sleeps = false;
};

}  // namespace ror

#endif
