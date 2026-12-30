#include "runtime.h"
#include "spent.h"
#include "stage.h"

#include <stdio.h>

#include <string>
#include <thread>

namespace ror {

bool Stage::inline_jobs;
size_t Stage::limit = 16 << 20, Stage::spare = ~(size_t)0;

static size_t bytes_of(const Job &job) { return 4 * job.data.size() + job.more + 64; }

static size_t held_by(const Job &job) { return 4 * job.data.capacity() + sizeof(Packet) * job.packets.capacity(); }

Job Stage::take()
{
    std::lock_guard<Lock> hold(m_lock);
    Job job;
    if (!m_free.empty()) {
        job = std::move(m_free.back());
        m_free.pop_back();
        m_held -= held_by(job);
    }
    return job;
}

void Stage::done(Job &&job)
{
    job.data.clear();
    job.packets.clear();
    job.pictures.clear();
    job.more = 0;
    job.arg = nullptr;
    const size_t held = held_by(job);
    if (m_free.size() < 64 && held <= spare && m_held <= spare - held) {
        m_held += held;
        m_free.push_back(std::move(job));
    }
}

void Stage::post(Job &&job)
{
    if (inline_jobs) {
        const Spend time(m_part, m_thread < 0 ? nullptr : g_spent_here);
        job.run(job);
        std::lock_guard<Lock> hold(m_lock);
        done(std::move(job));
        return;
    }
    std::unique_lock<Lock> hold(m_lock);
    if (!m_started) {
        m_started = true;
        // Until the process ends.
        if (!g_stage_thread || !g_stage_thread(m_thread, [](void *me) { ((Stage *)me)->loop(); }, this))
            std::thread([this] { loop(); }).detach();
    }
    if (m_bytes > limit) {
        const Spend time(SPENT_WAIT);
        wait_until(m_done, hold, [&] { return m_bytes <= limit; });
    }
    m_bytes += bytes_of(job);
    m_pending++;
    m_queue.push_back(std::move(job));
    if (m_sleeps)
        m_work.notify_one();
}

void Stage::wait()
{
    std::unique_lock<Lock> hold(m_lock);
    if (m_pending) {
        const Spend time(SPENT_WAIT);
        wait_until(m_done, hold, [&] { return !m_pending; });
    }
}

void Stage::loop()
{
    room_thread("stage");
    plain_floats();
    spent_begin(m_thread, SPENT_IDLE);
    std::unique_lock<Lock> hold(m_lock);
    for (;;) {
        m_sleeps = true;
        wait_until(m_work, hold, [&] { return !m_queue.empty(); });
        m_sleeps = false;
        Job job = std::move(m_queue.front());
        m_queue.pop_front();
        const size_t bytes = bytes_of(job);
        hold.unlock();
        {
            const Spend time(m_part);
            job.run(job);
        }
        hold.lock();
        done(std::move(job));
        m_bytes -= bytes;
        m_pending--;
        m_done.notify_all();
    }
}

static_assert(SPENT_T_FILM + 1 < WAIT_STAGE_DONE - WAIT_STAGE_WORK, "each stage has its waits");

void waits_report()
{
    uint32_t lost = 0, slow = 0, crossed = 0;
    std::string each;
    for (int k = 0; k < WAITS; k++) {
        WaitCount &c = g_waits[k];
        const uint32_t n = c.sleeps.exchange(0), late = c.slow.exchange(0), slowest = c.slowest.exchange(0), ends = c.crossed.exchange(0), longest = c.longest.exchange(0),
                       gone = c.lost.exchange(0), worst = c.worst.exchange(0), slept = c.slept.exchange(0);
        lost += gone;
        slow += late;
        crossed += ends;
        if (!late && !gone && !ends)
            continue;
        static const char *const kOwn[] = {"test", "the window's picture", "a picture half way", "pixels' work", "pixels done", "ahead's work", "ahead done"};
        static const char *const kStage[] = {"another", "game", "VU1", "half way", "GS", "films", "?", "?"};
        std::string name = k < WAIT_STAGE_WORK ? kOwn[k] : std::string(kStage[(k - WAIT_STAGE_WORK) & 7]) + (k < WAIT_STAGE_DONE ? "'s work" : " done");
        char line[240];
        int at = snprintf(line, sizeof line, "; %s: %u waits", name.c_str(), (unsigned)n);
        if (late)
            at += snprintf(line + at, sizeof line - (size_t)at, ", %u slow, at most %.1f ms", (unsigned)late, slowest / 1000.0);
        if (ends)
            at += snprintf(line + at, sizeof line - (size_t)at, ", %u crossed, at most %.1f", (unsigned)ends, longest / 1000.0);
        if (gone)
            snprintf(line + at, sizeof line - (size_t)at, ", %u LOST, at most %.1f, for one that had slept %.1f", (unsigned)gone, worst / 1000.0, slept / 1000.0);
        each += line;
    }
    if (!each.empty())
        log("waits: %u words lost, %u crossed with the end of a wait, %u heard after 5 ms or more%s", (unsigned)lost, (unsigned)crossed, (unsigned)slow, each.c_str());
}

void gfx_queue(size_t bytes)
{
    Stage::limit = bytes;
    Stage::spare = bytes / 2;
}

}  // namespace ror
