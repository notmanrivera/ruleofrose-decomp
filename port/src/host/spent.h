// Where the time goes. Each thread that works for the game says what it is at,
// and the time between two such words belongs to the first: nothing is counted
// twice, and what is left over is the game's own code. start.cpp writes it
// beside the pulse. All here, for the tests link only some of the host's files.
#ifndef ROR_SPENT_H
#define ROR_SPENT_H

#include <stdint.h>

#include <atomic>

#ifdef __vita__
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#else
#include <chrono>
#ifdef __linux__
#include <pthread.h>
#include <time.h>
#endif
#endif

namespace ror {

enum SpentPart {
    SPENT_IDLE,             // nothing to do
    SPENT_WAIT,             // for another of our threads
    SPENT_CHIP,             // for the graphics chip
    SPENT_GAME,             // the game's own code, and all that has no name here
    SPENT_I3D,              // its mw/i3d: the interpreter, or what replaces it
    SPENT_FILM,             // taking a film apart and decoding it
    SPENT_RGB,              // its pictures from YCbCr to RGB
    SPENT_SOUND,
    SPENT_DISC,
    SPENT_SEND,             // a copy of what the game sends to the GS
    SPENT_LOOK,             // whether the pictures it sends are those it sent before
    SPENT_WINDOW,           // its keys and pads, and the rest of a vsync
    SPENT_SHOW,             // putting a picture in it, with what is drawn over it
    SPENT_SCREEN,           // for the next vsync, of the game or of the display
    SPENT_PAUSED,           // the options, or the window put away
    SPENT_VU,               // VIF1 and VU1
    SPENT_GS,               // GIF and GS, but for these:
    SPENT_IMAGES,           // the pictures that the game puts in GS memory
    SPENT_COPIES,           // GS memory's to and from the card's, pixel by pixel
    SPENT_CARD,             // the orders for the card
    SPENT_PIXELS,           // the software GS's threads, drawing
    SPENT_PARTS
};
enum SpentThread { SPENT_T_GAME, SPENT_T_VU, SPENT_T_BETWEEN, SPENT_T_GS, SPENT_T_FILM, SPENT_T_FILM_TOO, SPENT_T_CARD, SPENT_T_AHEAD, SPENT_T_PIXELS, SPENT_THREADS = SPENT_T_PIXELS + 16 };

inline uint32_t spent_now()                 // microseconds
{
#ifdef __vita__
    return sceKernelGetProcessTimeLow();
#else
    return (uint32_t)std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
#endif
}

// One thread's. It writes, another reads now and then.
struct Spent {
    std::atomic<uint64_t> in[SPENT_PARTS];
    std::atomic<uint32_t> looks;            // at the clock
    std::atomic<int> known;                 // the thread has begun
    int part;
    uint32_t since;
#ifdef __vita__
    SceUID id;
#elif defined __linux__
    clockid_t clock;
#endif
    int turn(int to)
    {
        const uint32_t now = spent_now();
        in[part].store(in[part].load(std::memory_order_relaxed) + (uint32_t)(now - since), std::memory_order_relaxed);
        looks.store(looks.load(std::memory_order_relaxed) + 1, std::memory_order_relaxed);
        since = now;
        const int was = part;
        part = to;
        return was;
    }
    // The microseconds that a processor gave it; 0 where nobody says.
    uint64_t processor() const
    {
#ifdef __vita__
        SceKernelThreadInfo info = {};
        info.size = sizeof info;
        if (known && sceKernelGetThreadInfo(id, &info) >= 0)
            return info.runClocks;
#elif defined __linux__
        timespec t;
        if (known && !clock_gettime(clock, &t))
            return (uint64_t)t.tv_sec * 1000000 + (uint64_t)t.tv_nsec / 1000;
#endif
        return 0;
    }
};
inline Spent g_spent[SPENT_THREADS];
inline thread_local Spent *g_spent_here;    // null: a thread that is not counted
inline std::atomic<uint32_t> g_spent_i3d;   // calls of it
// Of the calls of mw/i3d there may be thousands in a vsync, too many to look at
// the clock for each: those of one vsync in seven count for all.
enum { SPENT_I3D_OF = 7 };
inline bool g_spent_i3d_now;

// How much was there to do, since the start. Sizes in quadwords (16 bytes).
enum SentPart {
    SENT_COPIED, SENT_PIECES,           // of the DMA's chains, and in how many pieces
    SENT_PICTURES, SENT_TEXELS,         // by reference (picture.h), and how much
    SENT_NEW, SENT_NEW_TEXELS,          // of those, not seen before
    SENT_TWICE, SENT_TWICE_TEXELS,      // of those, sent already by the same chain: known without a look
    SENT_PUT,               // blocks of 256 bytes of them that did go into the GS's memory
    SENT_MOVED,             // blocks moved inside it
    SENT_UNPACKED, SENT_PROGRAMS,       // quadwords that VIF1 unpacks, and what it starts in VU1
    SENT_UNPACKED_SLOWLY,   // and those that did not go the short way (gif.cpp: unpack_plain)
    SENT_INTERPRETED,       // routines that vu1.cpp has not
    SENT_PLACED, SENT_LIT,  // vertices, and once more for each light
    SENT_CORNERS, SENT_CORNERS_NEAR,    // of strips; of those, in strips that may need cutting
    SENT_CORNERS_SLOW,      // and those that the quicker loops did not take
    SENT_CUT,               // triangles that were cut
    SENT_CORNERS_UNSEEN,    // of no triangle that shows, not made (vu1.cpp: strip_sent)
    SENT_AHEAD,             // programs that another processor did before their turn (gif.cpp: Ahead)
    SENT_AHEAD_GIVEN, SENT_AHEAD_TAKEN,     // how often it was asked, and its work was good; if not, because
    SENT_AHEAD_CHANGED, SENT_AHEAD_LATE, SENT_AHEAD_UNKNOWN,    // VU1's memory was another, it came too late, or found what it does not know
    SENT_GS_CORNERS, SENT_GS_CORNERS_QUICK,     // of strips and fans, on the GS's thread with the card; and those that strip_made took (gs.cpp)
    SENT_GS_BEGUN, SENT_GS_AGAIN,       // draws whose registers were gone through, and those that had the last one's
    SENT_PARTS
};
inline std::atomic<uint32_t> g_sent[SENT_PARTS];
inline void sent(SentPart what, uint32_t n)         // each by one thread alone
{
    g_sent[what].store(g_sent[what].load(std::memory_order_relaxed) + n, std::memory_order_relaxed);
}

// First thing in a thread that is counted.
inline void spent_begin(int thread, int part)
{
    if (thread < 0 || thread >= SPENT_THREADS)
        return;
    Spent &s = g_spent[thread];
    s.part = part;
    s.since = spent_now();
#ifdef __vita__
    s.id = sceKernelGetThreadId();
#elif defined __linux__
    if (pthread_getcpuclockid(pthread_self(), &s.clock))
        return;
#endif
    s.known = 1;
    g_spent_here = &s;
}

// Until the end of the block this thread is at `part`.
struct Spend {
    Spent *const on;
    const int was;
    explicit Spend(int part, Spent *who = g_spent_here) : on(who), was(who ? who->turn(part) : 0) {}
    ~Spend()
    {
        if (on)
            on->turn(was);
    }
    Spend(const Spend &) = delete;
    Spend &operator=(const Spend &) = delete;
};

}  // namespace ror

#endif
