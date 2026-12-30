#include "film.h"

#include "gs.h"
#include "picture.h"
#include "runtime.h"
#include "spent.h"
#include "stage.h"

#include <stdlib.h>
#include <string.h>

namespace ror {

Film g_film;

// The game feeds whole sectors of what comes (movieOnNoData), and at the end codes of its own: what is
// left of a sector then never gets here.
enum { SECTOR = 2048 };

// How many threads. 1 or 2 on a PC: to try it.
static int wanted()
{
    const char *const said = getenv("ROR_FILMS_AHEAD");
#ifdef __vita__
    return !said ? 2 : atoi(said);
#else
    return !said ? 0 : atoi(said);
#endif
}

FilmHelper::FilmHelper(int thread) : m_stage(*new Stage(thread, SPENT_FILM)) {}
void FilmHelper::settle() { m_stage.wait(); }
void FilmHelper::restart_thread() { m_stage.restart(); }

void FilmHelper::both(void (*part)(void *), void *on)
{
    bool call;
    {
        std::lock_guard<std::mutex> hold(m_lock);
        m_part = part;
        m_on = on;
        m_what = g_spent_here ? g_spent_here->part : (int)SPENT_FILM;
        call = !m_called;           // one that was posted for something before will do
        m_called = true;
    }
    if (call) {
        Job job = m_stage.take();
        job.arg = this;
        job.run = [](Job &j) { static_cast<FilmHelper *>(j.arg)->come(); };
        m_stage.post(std::move(job));
    }
    part(on);
    std::unique_lock<std::mutex> hold(m_lock);
    m_part = nullptr;
    if (m_in) {
        const Spend time(SPENT_WAIT);
        wait_until(m_news, hold, [&] { return !m_in; });
    }
}

void FilmHelper::come()
{
    std::unique_lock<std::mutex> hold(m_lock);
    m_called = false;
    if (!m_part)
        return;
    void (*const part)(void *) = m_part;
    void *const on = m_on;
    const int what = m_what;
    m_in = true;
    hold.unlock();
    {
        const Spend time(what);
        part(on);
    }
    hold.lock();
    m_in = false;
    m_news.notify_all();
}

Film::Film() : m_thread(wanted() > 0), m_ahead(m_thread), m_stage(*new Stage(SPENT_T_FILM, SPENT_FILM)), m_helper(*new FilmHelper(SPENT_T_FILM_TOO))
{
    if (wanted() > 1)
        m_decoder.help(&m_helper);
}
void Film::settle()
{
    m_stage.wait();
    m_helper.settle();
}
void Film::restart_thread()
{
    m_stage.restart();
    m_helper.restart_thread();
}

void Film::reset()
{
    if (m_thread) {
        m_stop = true;
        m_stage.wait();
        m_stop = false;
    }
    m_decoder.reset();
    m_read = m_came = m_fed = m_seen = 0;
    m_width = m_height = 0;
    m_given.clear();
    m_queue.clear();
    m_fed_of_it = m_given_of_it = 0;
    m_ready.clear();
    m_pictures.clear();
    g_films_there.forget();
    m_ahead = m_thread;
}

void Film::go_on()
{
    Job job = m_stage.take();
    job.arg = this;
    job.run = [](Job &j) { static_cast<Film *>(j.arg)->work(); };
    m_stage.post(std::move(job));
}

// A picture that nobody has any more, or a new one. With m_lock, if there is a thread.
std::shared_ptr<FilmPicture> Film::room()
{
    for (const auto &p : m_pictures)
        if (p.use_count() == 1) {
            std::atomic_thread_fence(std::memory_order_acquire);    // whoever let it go has read it
            return p;
        }
    m_pictures.push_back(std::make_shared<FilmPicture>());
    return m_pictures.back();
}

void Film::colour(const Mpeg2::Frame &f, int width, int height, FilmPicture &to)
{
    const Spend time(SPENT_RGB);
    to.shape((uint32_t)(width + 15) / 16, (uint32_t)(height + 15) / 16 * 16, ++m_number ? m_number : ++m_number);
    m_decoder.rgb(f, to.pixels.data());
}

// The first `size` bytes of the queue that the decoder does not have. With m_lock.
void Film::give(size_t size)
{
    const uint8_t *const from = m_queue.data() + m_given_of_it;
    m_given.insert(m_given.end(), from, from + size);
    m_given_of_it += size;
}

void Film::coming(const uint8_t *data, size_t size)
{
    if (!m_ahead)
        return;
    {
        std::lock_guard<std::mutex> hold(m_lock);
        if (m_fed_of_it > 1 << 16) {
            m_queue.erase(m_queue.begin(), m_queue.begin() + (long)m_fed_of_it);
            m_given_of_it -= m_fed_of_it;
            m_fed_of_it = 0;
        }
        m_queue.insert(m_queue.end(), data, data + size);
        const uint64_t before = m_came / SECTOR;
        m_came += size;
        if (m_came / SECTOR == before)
            return;
        give((size_t)(m_queue.size() - m_given_of_it - m_came % SECTOR));
    }
    go_on();
}

void Film::feed(const uint8_t *data, size_t size)
{
    if (m_ahead) {
        {
            std::lock_guard<std::mutex> hold(m_lock);
            if (m_queue.size() - m_fed_of_it >= size && !memcmp(m_queue.data() + m_fed_of_it, data, size)) {
                m_fed_of_it += size;
                m_fed += size;
                if (m_fed_of_it <= m_given_of_it)
                    return;
                give(m_fed_of_it - m_given_of_it);
            } else if (m_fed_of_it == m_given_of_it) {      // the end codes: something in between
                m_given.insert(m_given.end(), data, data + size);
                m_fed += size;
            } else {
                m_ahead = false;
            }
        }
        if (m_ahead) {
            go_on();
            return;
        }
        // The decoder is past this place. It does not happen; if it does, the film goes on at its next whole picture.
        log("movie: the game feeds the decoder something else than what came");
        reset();
        m_ahead = false;
    }
    m_decoder.feed(data, size);
}

// On the thread: until there are pictures enough, or no more data.
void Film::work()
{
    std::vector<uint8_t> more;
    for (;;) {
        Ready r;
        {
            std::lock_guard<std::mutex> hold(m_lock);
            if (m_stop || m_ready.size() >= AHEAD || (!m_ready.empty() && !m_ready.back().picture))
                return;
            more.clear();
            more.swap(m_given);
            r.pixels = room();
        }
        if (!more.empty())
            m_decoder.feed(more.data(), more.size());
        m_read += more.size();
        const Mpeg2::Frame *const f = m_decoder.next();
        r.picture = f != nullptr;
        r.need = m_decoder.needed();
        r.width = m_decoder.width();
        r.height = m_decoder.height();
        if (f)
            colour(*f, r.width, r.height, *r.pixels);
        std::lock_guard<std::mutex> hold(m_lock);
        const bool dry = !f && !m_decoder.error();
        if (dry)
            m_seen = m_read;
        else
            m_ready.push_back(std::move(r));
        m_news.notify_all();
        if (dry && m_given.empty())
            return;
    }
}

Film::Answer Film::next(uint32_t *out, int most)
{
    if (!m_ahead) {
        const Mpeg2::Frame *const f = m_decoder.next();
        if (!f)
            return m_decoder.error() ? FAILED : NOTHING;
        m_width = m_decoder.width();
        m_height = m_decoder.height();
        if (((m_width + 15) / 16) * ((m_height + 15) / 16) > most)
            return TOO_LARGE;
        if (g_card_draws) {
            const std::shared_ptr<FilmPicture> to = room();
            colour(*f, m_width, m_height, *to);
            memcpy(out, to->pixels.data(), to->pixels.size() * 4);
            g_films_there.put(out, to);
            return PICTURE;
        }
        g_films_there.put(out, nullptr, (size_t)((m_width + 15) / 16) * (size_t)((m_height + 15) / 16) * 1024);
        const Spend time(SPENT_RGB);
        m_decoder.rgb(*f, out);
        return PICTURE;
    }
    Ready r;
    {
        std::unique_lock<std::mutex> hold(m_lock);
        if (m_ready.empty() && m_seen < m_fed) {
            const Spend time(SPENT_WAIT);
            wait_until(m_news, hold, [&] { return !m_ready.empty() || m_seen >= m_fed; });
        }
        if (m_ready.empty() || m_ready.front().need > m_fed)
            return NOTHING;
        if (!m_ready.front().picture)
            return FAILED;
        r = std::move(m_ready.front());
        m_ready.pop_front();
    }
    m_width = r.width;
    m_height = r.height;
    const bool fits = ((r.width + 15) / 16) * ((r.height + 15) / 16) <= most;
    if (fits) {
        memcpy(out, r.pixels->pixels.data(), r.pixels->pixels.size() * 4);
        g_films_there.put(out, g_card_draws ? r.pixels : nullptr, r.pixels->pixels.size() * 4);
    }
    r.pixels.reset();
    go_on();
    return fits ? PICTURE : TOO_LARGE;
}

}  // namespace ror
