// A thread that does jobs in the order they are posted. The way from the game
// to the screen is a chain of two: VIF1 with VU1, then the GIF with the GS
// (gif.cpp).
#ifndef ROR_STAGE_H
#define ROR_STAGE_H

#include "lock.h"
#include "picture.h"
#include "raw.h"
#include "spent.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <memory>
#include <utility>
#include <vector>

namespace ror {

typedef Raw<uint32_t> Words;

struct Packet {             // GIF data inside a job's
    int path;
    uint32_t at, qwords;
    uint32_t from = 0;      // the model data it comes from (smooth.cpp)
    int32_t picture = -1;   // not in the job's data: which of its pictures it is
    uint32_t corners = 0;   // not a packet as it was, but so many SentCorners (gs.h) after its tag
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

// Says to who waits that something is there, with the lock that it is made with. It keeps when, for wait_until; and with nobody
// waiting it says nothing to the system.
struct Word {
    Cond at;
    int waiting = 0;                                        // with the lock
    std::atomic<uint32_t> since{0};
    explicit Word(Lock &lock) : at(lock) {}
    void notify_one() { since.store(spent_now(), std::memory_order_relaxed); if (waiting) at.tell_one(); }
    void notify_all() { since.store(spent_now(), std::memory_order_relaxed); if (waiting) at.tell_all(); }
};
// Waits for `there`, which somebody makes true and then notifies `at`. On a PS Vita it also looks by itself now and then:
// should a word get lost on the way, the wait ends late, in place of never. One that finds it there and has not been told is
// counted: as lost when the word was given long before, or else it was only on its way.
#ifdef __vita__
inline std::atomic<int> g_look_again{100};                  // milliseconds; 0: only when told
#else
inline std::atomic<int> g_look_again{0};
#endif
struct NotTold { std::atomic<uint32_t> chance{0}, lost{0}, worst{0}; };     // the longest that one lay there, in microseconds
inline NotTold g_not_told;
template <class There> void wait_until(Word &word, std::unique_lock<Lock> &hold, There there)
{
    enum { ON_ITS_WAY = 5000 };                             // microseconds: a thread of a higher priority may be in between
    const int often = g_look_again.load(std::memory_order_relaxed);
    word.waiting++;
    while (!there())
        if (!word.at.wait(hold, often) && there()) {
            const uint32_t lay = spent_now() - word.since.load(std::memory_order_relaxed);
            (lay > ON_ITS_WAY ? g_not_told.lost : g_not_told.chance)++;
            if (lay > g_not_told.worst)
                g_not_told.worst = lay;
        }
    word.waiting--;
}
// For who has the C++ library's own (film.cpp).
template <class There> void wait_until(std::condition_variable &at, std::unique_lock<std::mutex> &hold, There there)
{
    while (!there())
        if (const int often = g_look_again.load(std::memory_order_relaxed))
            at.wait_for(hold, std::chrono::milliseconds(often));
        else
            at.wait(hold);
}
void waits_report();        // to the log, when some ended so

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
    // For the log, when nothing goes on: read without the lock, which may be what it hangs on.
    struct State { int thread, pending; bool sleeps; };
    State state() const { return State{m_thread, m_pending, *(const volatile bool *)&m_sleeps}; }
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
    Lock m_lock;
    Word m_work{m_lock}, m_done{m_lock};
    std::deque<Job> m_queue;
    std::vector<Job> m_free;
    size_t m_bytes = 0, m_held = 0;
    std::atomic<int> m_pending{0};
    bool m_started = false, m_sleeps = false;
};

void gfx_states(Stage::State (&of)[2]);     // gif.cpp: VU1's and the GS's

}  // namespace ror

#endif
