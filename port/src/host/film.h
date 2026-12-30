// A film's pictures for libmpeg.cpp: the decoder (mpeg2.h), by itself or on a thread of its own that is
// some pictures ahead.
//
// The game hands the decoder its data 2 KB at a time, when it asks for a picture and there is none. But
// it has long had the data by then: the demuxer gives it to the game's queue of 512 KB, a second or so
// before. So the thread takes the data there (coming), and the game sees nothing of it: a picture
// counts only when the game has fed what the decoder needs for it, and each question gets the answer
// that it would get without the thread.
#ifndef ROR_FILM_H
#define ROR_FILM_H

#include "mpeg2.h"

#include <atomic>
#include <condition_variable>
#include <deque>
#include <memory>
#include <mutex>
#include <vector>

namespace ror {

class Stage;
struct FilmPicture;             // picture.h
class Film {
public:
    Film();
    void reset();
    // Data that the game puts in its queue, and will feed.
    void coming(const uint8_t *data, size_t size);
    void feed(const uint8_t *data, size_t size);
    enum Answer { PICTURE, NOTHING, TOO_LARGE, FAILED };
    // The next picture, as the IPU leaves it; TOO_LARGE: it has more than `most` blocks of 16x16, and is gone.
    Answer next(uint32_t *out, int most);
    int width() const { return m_width; }       // the last one's
    int height() const { return m_height; }
    const char *error() const { return m_decoder.error(); }     // after FAILED
    // Around a fork (keep.cpp).
    void settle();
    void restart_thread();

private:
    // A picture, or that the decoder gave up; and how much of the stream it had to see for that.
    struct Ready { bool picture; uint64_t need; int width, height; std::shared_ptr<FilmPicture> pixels; };
    enum { AHEAD = 3 };             // pictures; 1 MB each

    void work();
    void go_on();
    void give(size_t size);
    std::shared_ptr<FilmPicture> room();
    void colour(const Mpeg2::Frame &f, int width, int height, FilmPicture &to);

    Mpeg2 m_decoder;                // the thread's, when there is one
    uint64_t m_read = 0;            // bytes that the decoder has
    int m_width = 0, m_height = 0;
    const bool m_thread;            // there is one
    bool m_ahead;                   // and it is of use: false once the game feeds something else
    std::atomic<bool> m_stop{false};
    std::mutex m_lock;              // of all below
    std::condition_variable m_news;
    std::vector<uint8_t> m_given;   // for the decoder
    std::vector<uint8_t> m_queue;   // what comes and is not fed yet
    size_t m_fed_of_it = 0, m_given_of_it = 0;
    uint64_t m_came = 0, m_fed = 0, m_seen = 0;     // m_seen: up to there the decoder has nothing left to show
    std::deque<Ready> m_ready;
    // All that there are. One that nobody else holds is free: the GS's thread may have one long after the game.
    std::vector<std::shared_ptr<FilmPicture>> m_pictures;
    uint32_t m_number = 0;          // of the last one, never 0 again; of whoever decodes
    Stage &m_stage;
};
extern Film g_film;

}  // namespace ror
#endif
