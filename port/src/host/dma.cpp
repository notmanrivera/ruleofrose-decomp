// The DMA: a chain as the game's library makes it, read where it lies in the game's memory. What it sends goes to VIF1 or to
// the GIF (gif.cpp).
#include "dma.h"
#include "enhance.h"
#include "gs.h"
#include "runtime.h"
#include "simd.h"
#include "spent.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <string>
#include <vector>

namespace ror {

// The scratchpad (bit 31, or 0x7000xxxx), the RAM at any of its views,
// or a PC address: packets can also be on the game's stack.
const uint32_t *guest(uint32_t addr)
{
    addr &= ~15u;
    if (GUEST_MOVED) {
        // RAM can also lie above 0x80000000, and a stack at 0x7.......: only an
        // address inside the scratchpad is one of it. A pointer to ours is as any.
        if (addr - PS2_SCRATCHPAD < PS2_SCRATCHPAD_SIZE || addr - 0x80000000 < PS2_SCRATCHPAD_SIZE)
            return (const uint32_t *)hardware_at(PS2_SCRATCHPAD | (addr & 0x3FFF));
        return addr < 0x1000 ? nullptr : (const uint32_t *)(uintptr_t)guest_whole(addr);
    }
    if ((addr & 0x80000000) || addr >> 28 == 7)
        return (const uint32_t *)(uintptr_t)(0x70000000 | (addr & 0x3FFF));
    const uint32_t ram = addr & 0x0FFFFFFF, view = addr >> 28;
    if ((view == 0 || view == 2 || view == 3) && ram < PS2_RAM_END)
        return ram >= PS2_RAM ? (const uint32_t *)(uintptr_t)ram : nullptr;
    return (const uint32_t *)(uintptr_t)addr;
}

// Whether the next `qwords` of a chain on VIF1's channel are the pixels of a transfer
// and nothing else, as i3dWriteImageTransfer sends them: DIRECT with a tag for an image
// of that size, and DIRECT again, whose data they are. `n` words are there.
static bool sends_image(const uint32_t *end, size_t n, uint32_t qwords)
{
    enum { SMALL = 32 };                    // below that a copy is as quick
    if (qwords < SMALL || qwords > 0x7FFF || n < 8)
        return false;
    const uint32_t *w = end - 7;
    return w[0] == 0x50000001 && (w[1] & 0x7FFF) == qwords && (w[2] >> 26 & 3) == 2 && !w[5] && w[6] == (0x50000000 | qwords);
}

// The same of a column of a film's picture, as movieDraw sends it: the image's tag comes after two registers, in one DIRECT.
static bool sends_film(const uint32_t *end, size_t n, uint32_t qwords)
{
    if (n < 20 || end[-1] != (0x50000000 | qwords) || end[-2] || end[-19] != 0x50000004)
        return false;
    const uint32_t *const tag = end - 6;
    return tag[0] == (0x8000 | qwords) && tag[1] == 0x08000000;
}

static Pictures g_pictures;                 // of the game's thread

// Where --chain points. The first is what all of them are measured against.
const ChainWay g_chain_ways[CHAIN_WAYS] = {
    {"as always", 0, true}, {"as always, but not asking for the place it goes to", 0, false}, {"quick, 8 lines ahead", 8, false}, {"quick, 16 lines ahead", 16, false},
    {"quick, 24 lines ahead", 24, false}, {"quick, 16 lines ahead, and the place it goes to", 16, true}};

// The pieces of a chain, one after the other. They lie all over the memory, some hundreds of bytes each, and a Cortex-A9
// fetches nothing by itself: one at a time, nearly every line was waited for. So each is asked for when the walk comes
// to it, and copied a few pieces later.
class Pieces {
public:
    // `room`: words that it will probably be.
    Pieces(Words &data, size_t room, const ChainWay &way) : m_data(data), m_to(way.to)
    {
        data.resize(std::max(room, data.capacity()));
    }
    size_t size() const { return m_size; }
    const uint32_t *end()                   // all that is there so far
    {
        settle();
        return m_data.data() + m_size;
    }
    void add(uint32_t a, uint32_t b)
    {
        uint32_t *const to = place(2);
        to[0] = a;
        to[1] = b;
    }
    void add(const uint32_t *from, uint32_t words)
    {
        if (m_in - m_out == MOST)
            copy_one();
        uint32_t *const to = place(words);
        for (uint32_t k = 0; k < std::min<uint32_t>(words, FAR); k += LINE)
            __builtin_prefetch(from + k);
        m_piece[m_in++ % MOST] = Piece{from, to, words};
    }
    // The next tag has been asked for: something to do until it is there.
    void meanwhile()
    {
        if (m_in - m_out > KEPT)
            copy_one();
    }
    // Of the tags from `t` on, those that need no look: none here.
    uint32_t run(const uint32_t *, int &, uint32_t &, std::vector<Packet> *) { return 0; }
    void finish()
    {
        settle();
        m_data.resize(m_size);
    }

private:
    enum { MOST = 8, KEPT = 3, LINE = 8, FAR = 64 };        // words of a line of the cache; so far ahead
    struct Piece { const uint32_t *from; uint32_t *to; uint32_t words; };
    void settle()
    {
        while (m_in != m_out)
            copy_one();
    }
    void copy_one()
    {
        const Piece &p = m_piece[m_out++ % MOST];
        m_to ? copy<true>(p) : copy<false>(p);
    }
    template <bool TO> static void copy(const Piece &p)
    {
#ifdef __ARM_NEON
        const uint32_t *from = p.from;
        uint32_t *to = p.to, left = p.words;                // whole quadwords
        for (; left >= LINE; left -= LINE, from += LINE, to += LINE) {
            if (left > FAR)
                __builtin_prefetch(from + FAR);
            if (TO)
                __builtin_prefetch(to + FAR / 2, 1);        // the next pieces go there, too
            const uint32x4_t a = vld1q_u32(from), b = vld1q_u32(from + 4);
            vst1q_u32(to, a);
            vst1q_u32(to + 4, b);
        }
        if (left)
            vst1q_u32(to, vld1q_u32(from));
#else
        memcpy(p.to, p.from, 4 * (size_t)p.words);
#endif
    }
    uint32_t *place(uint32_t words)
    {
        if (m_size + words > m_data.size()) {
            settle();                       // it moves
            m_data.resize(std::max(m_size + words, m_data.size() * 2));
        }
        uint32_t *const to = m_data.data() + m_size;
        m_size += words;
        return to;
    }
    Words &m_data;
    const bool m_to;                        // the place is asked for, too
    size_t m_size = 0;
    Piece m_piece[MOST];
    unsigned m_in = 0, m_out = 0;
};

// The game's memory, or all of the program's data with it: where nearly every address of a chain is.
static Block home()
{
    const uint32_t ram = PS2_RAM + guest_distance();
#ifdef ROR_GUEST_IN_PROGRAM
    for (const Block &b : g_own_blocks)
        if (ram - b.first < b.size)
            return b;
#endif
    return Block{ram, PS2_RAM_SIZE};
}

// The same with less to do for each piece (--chain 2 and more): a PS Vita takes as long over the instructions as over the memory.
// Of the tags nearly all are `ref` or `cnt`, one after the other, and send no picture: run() goes through those in one short loop.
// How far ahead it asks is counted in lines of the cache, not in pieces, for these have 48 bytes or 600; and each tag's own two
// words are written in their turn, so the writing goes straight on.
class Quick {
public:
    Quick(Words &data, size_t room, const ChainWay &way) : m_data(data), m_lines(way.lines), m_to(way.to)
    {
        data.resize(std::max(room, data.capacity()));
    }
    size_t size() const { return m_size; }
    const uint32_t *end() const { return m_data.data() + m_size; }
    void add(uint32_t a, uint32_t b)
    {
        uint32_t *const to = place(2);
        to[0] = a;
        to[1] = b;
    }
    void add(const uint32_t *from, uint32_t words)
    {
        uint32_t *const to = place(words);
        ask(from, words);
        copy<false>(to, from, words);
    }
    void meanwhile() {}
    void finish() { m_data.resize(m_size); }
    // From the tag at `t` on: how many words they take. `n` counts the tags, `count` the pieces; `refs`: where those by reference
    // come from, or null if nobody asks. When it returns, all of them are copied.
    uint32_t run(const uint32_t *t, int &n, uint32_t &count, std::vector<Packet> *refs)
    {
        return m_to ? go<true>(t, n, count, refs) : go<false>(t, n, count, refs);
    }

private:
    enum { RING = 32, LINE = 8, FAR = 8 };                  // pieces that wait at most, more than any way's lines; words of a line; lines of one piece asked for at once
    struct alignas(32) Piece { const uint32_t *from; uint32_t *to; uint32_t words, a, b, line; };
    template <bool TO> uint32_t go(const uint32_t *const first, int &tags, uint32_t &count, std::vector<Packet> *refs)
    {
        // As guest() has it, for the places where an address nearly always is.
        const Block ram = home();
        const uint32_t ahead = m_lines;
        const uint32_t low = ram.first & 0x0FFFFFFF, size = low < PS2_SCRATCHPAD_SIZE ? 0 : ram.size, views = 0xD | 1u << (ram.first >> 28);
        const uint32_t *t = first;
        uint32_t *const begin = m_data.data(), *const limit = begin + m_data.size(), *to = begin + m_size;
        Piece piece[RING];
        // Each piece counts for one line at least, so that there are never more of them than lines.
        uint32_t line = 0, in = 0, out = 0, none = 0;
        int n = tags;
        for (; n < 1000000; n++) {
            const uint32_t tag = t[0], address = t[1], a = t[2], b = t[3], qwc = tag & 0xFFFF, id = tag >> 28 & 7, words = 4 * qwc;
            const uint32_t *from = t + 4, *next = from;
            if (to + 2 + words > limit)
                break;
            if (id == 3) {
                if ((!a && b == (0x50000000 | qwc)) || address & 15)
                    break;                  // perhaps a picture, or something to tell
                const uint32_t inside = (address & 0x0FFFFFFF) - low;
                from = inside < size && views >> (address >> 28) & 1 ? (const uint32_t *)(uintptr_t)(ram.first + inside) : guest(address);
                if (!from)
                    break;
                if (refs && qwc)
                    refs->push_back(Packet{0, (uint32_t)(to + 2 - begin), qwc, address});
            } else if (id == 1) {
                next += words;
            } else {
                break;
            }
            __builtin_prefetch(next + LINE);
            line += ask(from, words);
            none += !words;
            piece[in++ % RING] = Piece{from, to, words, a, b, line};
            to += 2 + words;
            t = next;
            for (const Piece *p; line - (p = &piece[out % RING])->line >= ahead; out++)
                put<TO>(*p);
        }
        for (; out != in; out++)
            put<TO>(piece[out % RING]);
        tags = n;
        count += in - none;
        m_size = (size_t)(to - begin);
        return (uint32_t)(t - first);
    }
    // Its first lines; how many.
    static uint32_t ask(const uint32_t *from, uint32_t words)
    {
        const uint32_t lines = std::min((words + LINE - 1) / LINE, (uint32_t)FAR);
        switch (lines) {
        case 8: __builtin_prefetch(from + 7 * LINE); __attribute__((fallthrough));
        case 7: __builtin_prefetch(from + 6 * LINE); __attribute__((fallthrough));
        case 6: __builtin_prefetch(from + 5 * LINE); __attribute__((fallthrough));
        case 5: __builtin_prefetch(from + 4 * LINE); __attribute__((fallthrough));
        case 4: __builtin_prefetch(from + 3 * LINE); __attribute__((fallthrough));
        case 3: __builtin_prefetch(from + 2 * LINE); __attribute__((fallthrough));
        case 2: __builtin_prefetch(from + LINE); __attribute__((fallthrough));
        case 1: __builtin_prefetch(from); __builtin_prefetch(from + words - 1);     // it may begin in the middle of a line, and end in one more
        }
        return std::max(lines, 1u);
    }
    template <bool TO> static void put(const Piece &p)
    {
        p.to[0] = p.a;
        p.to[1] = p.b;
        copy<TO>(p.to + 2, p.from, p.words);
    }
    template <bool TO> static void copy(uint32_t *to, const uint32_t *from, uint32_t words)     // whole quadwords
    {
#if defined __ARM_NEON && defined __arm__
        uint32_t lines = words / LINE;
        const auto line = [&] {
            if (TO)
                __builtin_prefetch(to + 4 * LINE, 1);
            __asm__("vld1.32 {d16-d19}, [%1]!\n\tvst1.32 {d16-d19}, [%0]!" : "+r"(to), "+r"(from) : : "d16", "d17", "d18", "d19", "memory");
        };
        for (; lines > FAR; lines--) {
            __builtin_prefetch(from + LINE * FAR);
            line();
        }
        for (; lines; lines--)
            line();
        if (words & 4)
            vst1q_u32(to, vld1q_u32(from));
#else
        memcpy(to, from, 4 * (size_t)words);
#endif
    }
    uint32_t *place(uint32_t words)
    {
        if (m_size + words > m_data.size())
            m_data.resize(std::max(m_size + words, m_data.size() * 2));
        uint32_t *const to = m_data.data() + m_size;
        m_size += words;
        return to;
    }
    Words &m_data;
    const uint32_t m_lines;
    const bool m_to;
    size_t m_size = 0;
};

// With ROR_DMA_CHECK in the environment: what does the game write over, of a chain that it has sent, and when? The PS2
// reads a chain where it lies, so the game must leave it alone until it has waited for the channel. Read in place here
// too it would have to stay longer: until our thread has come to it.
static struct {
    struct Piece { uint32_t from, words; size_t at; int kind; };         // 0 tags, 1 data in the chain, 2 by reference, 3 pictures
    std::vector<Piece> piece;
    std::vector<uint32_t> was;
    bool waited;                            // the game has, since the chain was sent
    uint32_t chains, touched[2][4];         // quadwords: before it waited, before the next chain
    uint64_t all[4];
    void add(uint32_t from, const uint32_t *p, uint32_t words, int kind)
    {
        piece.push_back(Piece{from, words, was.size(), kind});
        was.insert(was.end(), p, p + words);
        all[kind] += words / 4;
    }
    void look(int when)
    {
        for (const Piece &p : piece) {
            const uint32_t *const now = guest(p.from);
            for (uint32_t k = 0; k + 4 <= p.words; k += 4)
                if (memcmp(now + k, was.data() + p.at + k, 16)) {
                    static int told;
                    if (told++ < 20)
                        log("DMA check: %08X written %s", p.from + 4 * k, when ? "after the wait, before the next chain" : "before any wait");
                    touched[when][p.kind]++;
                }
        }
    }
    void next()                             // the game sends another
    {
        look(1);
        piece.clear();
        was.clear();
        waited = false;
        if (++chains % 600)
            return;
        log("DMA check: %u chains; quadwords of tags, of data in the chain, by reference, of pictures: sent %llu, %llu, %llu, %llu; written again before any wait %u, %u, %u, %u; "
            "before the next chain %u, %u, %u, %u", chains, (unsigned long long)all[0], (unsigned long long)all[1], (unsigned long long)all[2], (unsigned long long)all[3],
            touched[0][0], touched[0][1], touched[0][2], touched[0][3], touched[1][0], touched[1][1], touched[1][2], touched[1][3]);
    }
} g_check;
static bool checking()
{
    static const bool on = getenv("ROR_DMA_CHECK") != nullptr;
    return on;
}
void dma_waited()
{
    if (g_check.waited || !checking())
        return;
    g_check.waited = true;
    g_check.look(0);
}

// The look at a picture, whose time is not the copy's.
static uint32_t g_looked;                   // microseconds, with --chain try
struct Looking {
    const Spend time{SPENT_LOOK};
    const uint32_t from = g_opt.chain == CHAIN_TRY ? spent_now() : 0;
    ~Looking()
    {
        if (g_opt.chain == CHAIN_TRY)
            g_looked += spent_now() - from;
    }
};

// A source chain on VIF1's channel (1) or the GIF's (2), from its first tag: all that it sends, into `job`.
// `refs`: also where the pieces by reference come from, which smooth.cpp alone asks.
template <class Kind> static void read_chain(Job &job, int channel, uint32_t tag, bool tte, const ChainWay &way, bool refs)
{
    // As large as the last one from the start: or it grows by doubling, and copies itself each time.
    static size_t usual[3];
    Kind pieces(job.data, usual[channel] + usual[channel] / 8 + 64, way);
    uint32_t stack[2], count = 0;
    const bool check = channel == 1 && checking();
    if (check)
        g_check.next();
    int depth = 0;
    for (int n = 0; n < 1000000; n++) {
        const uint32_t *t = guest(tag);
        if (!t) {
            log("DMA %d: tag at %08X is not in memory", channel, tag);
            break;
        }
        if (tte && !check) {
            const uint32_t words = pieces.run(t, n, count, refs ? &job.packets : nullptr);
            tag += 4 * words;
            t += words;
        }
        const uint32_t qwc = t[0] & 0xFFFF, id = t[0] >> 28 & 7, addr = t[1];
        // Data of ours that needs aligned(16) and does not ask for it: the
        // compiler may place it well on one system and not on another.
        static uint32_t told;
        if (addr & 15 && id != 1 && id < 6 && addr != told) {
            told = addr;
            log("DMA %d: %08X is not a multiple of 16 (tag %u at %08X)", channel, addr, n, tag);
        }
        uint32_t from = tag + 16, next = 0;
        bool last = false;
        switch (id) {
        case 0: from = addr; last = true; break;                        // refe
        case 1: next = from + 16 * qwc; break;                          // cnt
        case 2: next = addr; break;                                     // next
        case 3: case 4: from = addr; next = tag + 16; break;            // ref, refs
        case 5:                                                         // call
            next = addr;
            if (depth < 2)
                stack[depth++] = from + 16 * qwc;
            break;
        case 6:                                                         // ret
            if (depth)
                next = stack[--depth];
            else
                last = true;
            break;
        case 7: last = true; break;                                     // end
        }
        if (check)
            g_check.add(tag, t, 4, 0);
        if (tte)
            pieces.add(t[2], t[3]);
        if (qwc) {
            const uint32_t *p = guest(from);
            if (!p) {
                log("DMA %d: %u quadwords at %08X are not in memory (tag %u at %08X)", channel, qwc, from, n, tag);
                break;
            }
            // Its own tag has the end of what sends_image looks for: only then is it worth to have all before it.
            if (id == 3 && channel == 1 && tte && !t[2] && t[3] == (0x50000000 | qwc) && sends_image(pieces.end(), pieces.size(), qwc)) {
                const Looking time;
                if (check)
                    g_check.add(from, p, 4 * qwc, 3);
                bool made;
                job.packets.push_back(Packet{0, (uint32_t)pieces.size(), qwc, from, (int32_t)job.pictures.size()});
                job.pictures.push_back(g_pictures.of(p, qwc, 4 * Stage::limit, made));
                job.more += made ? 16 * qwc : 0;
                sent(SENT_PICTURES, 1);
                sent(SENT_TEXELS, qwc);
                sent(SENT_NEW, made);
                sent(SENT_NEW_TEXELS, made ? qwc : 0);
                if (last)
                    break;
                tag = next;
                continue;
            }
            // Only with a graphics card: the GS's memory gets a film's picture when somebody wants it there.
            if (id == 3 && channel == 1 && tte && !t[2] && t[3] == (0x50000000 | qwc) && g_card_draws.load(std::memory_order_relaxed)) {
                PictureRef column;
                if (sends_film(pieces.end(), pieces.size(), qwc)) {
                    const Looking time;
                    bool changed = false;
                    column = g_films_there.of(p, qwc, changed);
                    static bool said;
                    if (changed && !said) {
                        said = true;
                        log("movie: something else has written where a film's picture was: it is copied");
                    }
                }
                if (column) {
                    if (check)
                        g_check.add(from, p, 4 * qwc, 3);
                    job.packets.push_back(Packet{0, (uint32_t)pieces.size(), qwc, from, (int32_t)job.pictures.size()});
                    job.pictures.push_back(std::move(column));
                    job.more += 16 * qwc;           // as if it were copied: so many may wait
                    sent(SENT_PICTURES, 1);
                    sent(SENT_TEXELS, qwc);
                    tag = next;
                    continue;
                }
            }
            if (refs && (id == 3 || id == 4))
                job.packets.push_back(Packet{0, (uint32_t)pieces.size(), qwc, from});
            pieces.add(p, 4 * qwc);
            if (check)
                g_check.add(from, p, 4 * qwc, id == 0 || id == 3 || id == 4 ? 2 : 1);
            count++;
        }
        if (last)
            break;
        tag = next;
#ifdef __arm__
        __builtin_prefetch(guest(tag));
        pieces.meanwhile();
#endif
    }
    pieces.finish();
    usual[channel] = job.data.size();
    sent(SENT_COPIED, (uint32_t)job.data.size() / 4);
    sent(SENT_PIECES, count);
}

void read_chain(Job &job, int channel, uint32_t tag, bool tte, int way, bool refs)
{
    const ChainWay &w = g_chain_ways[way];
    if (w.lines)
        read_chain<Quick>(job, channel, tag, tte, w, refs);
    else
        read_chain<Pieces>(job, channel, tag, tte, w, refs);
}

// --chain try: the ways take turns with the game's own chains, and now and then the log says how long each took.
static struct {
    enum { SMALL = 500, EVERY = 600 };      // pieces: a menu's says little; chains
    struct { uint64_t us, pieces, words; } of[CHAIN_WAYS];
    uint32_t turn, chains;
    // Not always the same one for the same of the game's two buffers.
    int next()
    {
        const int way = (int)((turn + turn / CHAIN_WAYS) % CHAIN_WAYS);
        turn++;
        return way;
    }
    void took(int way, uint32_t us, uint32_t pieces, size_t words)
    {
        if (pieces < SMALL)
            return;
        of[way].us += us;
        of[way].pieces += pieces;
        of[way].words += words;
        if (++chains % EVERY)
            return;
        std::string line;
        for (int k = 0; k < CHAIN_WAYS; k++) {
            char part[128];
            if (of[k].pieces && of[k].us)
                snprintf(part, sizeof part, "; %d, %s: %.3f us a piece, %.0f KB a ms", k, g_chain_ways[k].name, (double)of[k].us / (double)of[k].pieces,
                    (double)of[k].words * 4000 / 1024 / (double)of[k].us);
            else
                snprintf(part, sizeof part, "; %d, %s: too short to say", k, g_chain_ways[k].name);
            line += part;
            of[k] = {};
        }
        log("chain: the last %d, copied by turns%s", (int)EVERY, line.c_str());
    }
} g_turns;

void dma_chain(int channel, uint32_t tag, bool tte)
{
    Job job = chain_job();
    const bool turns = channel == 1 && g_opt.chain == CHAIN_TRY;
    const int way = turns ? g_turns.next() : channel == 1 ? g_opt.chain : 0;
    const bool refs = way < 2 || g_enhance.smooth != 0.0f;
    const uint32_t pieces = g_sent[SENT_PIECES], from = turns ? spent_now() : 0;
    g_looked = 0;
    read_chain(job, channel, tag, tte, way, refs);
    if (turns)
        g_turns.took(way, spent_now() - from - g_looked, g_sent[SENT_PIECES] - pieces, job.data.size());
    chain_send(channel, std::move(job), refs);
}

}  // namespace ror
