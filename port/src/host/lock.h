// The lock and the wait of the threads that draw (stage.h). On a PS Vita they are the system's own: those of the C++ library go
// through vitasdk's pthread, where one that waits also wakes now and then to see whether its thread is to be cancelled, a limit
// is in whole milliseconds, what the system refuses is not told, and a thread made with sceKernelCreateThread stops the program.
// Elsewhere they are the C++ library's.
#ifndef ROR_LOCK_H
#define ROR_LOCK_H

#include <condition_variable>
#include <mutex>

#ifdef __vita__
#include <psp2/kernel/error.h>
#include <psp2/kernel/threadmgr.h>

#include <atomic>
#else
#include <chrono>
#endif

namespace ror {

#ifdef __vita__
void log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));      // runtime.h
// Once to the log; a moment later whoever wanted it tries again.
inline void lock_refused(const char *what, int error)
{
    static std::atomic<bool> told{false};
    if (!told.exchange(true))
        log("waits: the system refused %s, 0x%08X", what, (unsigned)error);
    sceKernelDelayThread(1000);
}

// Neither is ever given back: all that have one last as long as the program.
class Lock {                    // for std::lock_guard and std::unique_lock; not twice by one thread
public:
    Lock()
    {
        for (int r; (r = sceKernelCreateLwMutex(&m_work, "ror lock", 0, 0, nullptr)) < 0;)
            lock_refused("making a lock", r);
    }
    Lock(const Lock &) = delete;
    Lock &operator=(const Lock &) = delete;
    void lock()
    {
        for (int r; (r = sceKernelLockLwMutex(&m_work, 1, nullptr)) < 0;)
            lock_refused("a lock", r);
    }
    void unlock()
    {
        if (const int r = sceKernelUnlockLwMutex(&m_work, 1); r < 0)
            lock_refused("an unlock", r);
    }

private:
    friend class Cond;
    SceKernelLwMutexWork m_work;
};
class Cond {                    // of one lock, which whoever waits or tells has
public:
    explicit Cond(Lock &lock)
    {
        for (int r; (r = sceKernelCreateLwCond(&m_work, "ror wait", 0, &lock.m_work, nullptr)) < 0;)
            lock_refused("making a wait", r);
    }
    Cond(const Cond &) = delete;
    Cond &operator=(const Cond &) = delete;
    void tell_one()
    {
        if (const int r = sceKernelSignalLwCond(&m_work); r < 0)
            lock_refused("a word", r);
    }
    void tell_all()
    {
        if (const int r = sceKernelSignalLwCondAll(&m_work); r < 0)
            lock_refused("a word to all", r);
    }
    // At most so many milliseconds, or 0: as long as it takes. False: the time is over.
    bool wait(std::unique_lock<Lock> &, int most)
    {
        unsigned us = (unsigned)most * 1000;
        const int r = sceKernelWaitLwCond(&m_work, most ? &us : nullptr);
        if (r < 0 && r != (int)SCE_KERNEL_ERROR_WAIT_TIMEOUT)
            lock_refused("a wait", r);
        return r != (int)SCE_KERNEL_ERROR_WAIT_TIMEOUT;
    }

private:
    SceKernelLwCondWork m_work;
};
#else
typedef std::mutex Lock;
class Cond {
public:
    explicit Cond(Lock &) {}
    void tell_one() { m_cond.notify_one(); }
    void tell_all() { m_cond.notify_all(); }
    bool wait(std::unique_lock<Lock> &hold, int most)
    {
        if (!most)
            return m_cond.wait(hold), true;
        return m_cond.wait_for(hold, std::chrono::milliseconds(most)) != std::cv_status::timeout;
    }

private:
    std::condition_variable m_cond;
};
#endif

}  // namespace ror

#endif
