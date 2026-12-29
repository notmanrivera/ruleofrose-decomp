// A thread that does jobs in the order they are posted. The way from the game
// to the screen is a chain of two: VIF1 with VU1, then the GIF with the GS
// (gif.cpp).
#ifndef ROR_STAGE_H
#define ROR_STAGE_H

#include "picture.h"

#include <stdint.h>

#include <atomic>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <memory>
#include <new>
#include <utility>
#include <vector>

namespace ror {

// Words that are not cleared before they are written.
template <class T> struct Uncleared : std::allocator<T> {
    template <class U> struct rebind { typedef Uncleared<U> other; };
    template <class U> void construct(U *) {}
    template <class U, class... A> void construct(U *p, A &&...a) { ::new ((void *)p) U(std::forward<A>(a)...); }
};
typedef std::vector<uint32_t, Uncleared<uint32_t>> Words;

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
