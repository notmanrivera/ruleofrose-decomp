#include "runtime.h"
#include "spent.h"
#include "stage.h"

#include <thread>

namespace ror {

bool Stage::inline_jobs;
size_t Stage::limit = 16 << 20, Stage::spare = ~(size_t)0;

static size_t bytes_of(const Job &job) { return 4 * job.data.size() + job.more + 64; }

static size_t held_by(const Job &job) { return 4 * job.data.capacity() + sizeof(Packet) * job.packets.capacity(); }

Job Stage::take()
{
    std::lock_guard<std::mutex> hold(m_lock);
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
        std::lock_guard<std::mutex> hold(m_lock);
        done(std::move(job));
        return;
    }
    std::unique_lock<std::mutex> hold(m_lock);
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
    std::unique_lock<std::mutex> hold(m_lock);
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
    std::unique_lock<std::mutex> hold(m_lock);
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

void waits_report()
{
    const uint32_t chance = g_not_told.chance.exchange(0), lost = g_not_told.lost.exchange(0), worst = g_not_told.worst.exchange(0);
    if (chance || lost)
        log("waits: %u ended by themselves with the word still on its way, %u whose word was lost; the longest had been there for %.1f ms", (unsigned)chance, (unsigned)lost,
            worst / 1000.0);
}

void gfx_queue(size_t bytes)
{
    Stage::limit = bytes;
    Stage::spare = bytes / 2;
}

}  // namespace ror
