#include "stage.h"

#include <thread>

namespace ror {

bool Stage::inline_jobs;

static size_t bytes_of(const Job &job) { return 4 * job.data.size() + 64; }

Job Stage::take()
{
    std::lock_guard<std::mutex> hold(m_lock);
    Job job;
    if (!m_free.empty()) {
        job = std::move(m_free.back());
        m_free.pop_back();
    }
    return job;
}

void Stage::done(Job &&job)
{
    job.data.clear();
    job.packets.clear();
    job.arg = nullptr;
    if (m_free.size() < 64)
        m_free.push_back(std::move(job));
}

void Stage::post(Job &&job)
{
    if (inline_jobs) {
        job.run(job);
        std::lock_guard<std::mutex> hold(m_lock);
        done(std::move(job));
        return;
    }
    std::unique_lock<std::mutex> hold(m_lock);
    if (!m_started) {
        m_started = true;
        std::thread([this] { loop(); }).detach();   // until the process ends
    }
    m_done.wait(hold, [&] { return m_bytes <= kLimit; });
    m_bytes += bytes_of(job);
    m_pending++;
    m_queue.push_back(std::move(job));
    if (m_sleeps)
        m_work.notify_one();
}

void Stage::wait()
{
    std::unique_lock<std::mutex> hold(m_lock);
    m_done.wait(hold, [&] { return !m_pending; });
}

void Stage::loop()
{
    std::unique_lock<std::mutex> hold(m_lock);
    for (;;) {
        m_sleeps = true;
        m_work.wait(hold, [&] { return !m_queue.empty(); });
        m_sleeps = false;
        Job job = std::move(m_queue.front());
        m_queue.pop_front();
        const size_t bytes = bytes_of(job);
        hold.unlock();
        job.run(job);
        hold.lock();
        done(std::move(job));
        m_bytes -= bytes;
        m_pending--;
        m_done.notify_all();
    }
}

}  // namespace ror
