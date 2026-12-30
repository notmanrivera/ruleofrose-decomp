// The lists of tests/card.cpp, and nothing compared: a number for each list, which is all that the PS Vita's chip would be given for
// it (chip_apart.cpp). After a change of host/gs.cpp or host/gsgxm.cpp that is to change no picture, all numbers are as before.
//   orders [NAME ...] [--list FILE]      FILE: a line for each state that is drawn with, to find the first that is another
#define main card_main
#include "card.cpp"
#undef main

#include "chip_apart.h"

int main(int argc, char **argv)
{
    std::vector<std::string> only;
    FILE *list = nullptr;
    for (int k = 1; k < argc; k++)
        if (!strcmp(argv[k], "--list") && k + 1 < argc)
            list = fopen(argv[++k], "w");
        else
            only.push_back(argv[k]);
    g_enhance.bright = 1;
    gl_prepare();
    for (const float card : {1.0f, 2.0f}) {
        g_enhance.card = card;
        for (const List &l : kLists) {
            if (!only.empty() && std::find(only.begin(), only.end(), l.name) == only.end())
                continue;
            static Result out;
            const ChipSeen before = chip_seen();
            if (list)
                fprintf(list, "%s card=%.0f\n", l.name, card);
            chip_list(list);
            run(l, out);
            const ChipSeen after = chip_seen();
            uint64_t back = 0;                  // what came back from the targets
            for (size_t k = 0; k < out.frame.size(); k++)
                back = (back ^ out.frame[k] ^ (uint64_t)out.depth[k] << 32) * 0x100000001B3ull;
            // The sum goes on from list to list: the first that is another is where to look.
            tell("%-16s card=%.0f %016llx %016llx  %u draws of %u states, %u scenes%s", l.name, card, (unsigned long long)after.sum, (unsigned long long)back, after.draws - before.draws,
                 after.states - before.states, after.scenes - before.scenes, after.missing != before.missing ? "  <- something was not set" : "");
        }
    }
    const ChipSeen all = chip_seen();
    const GlCounts n = gl_counts();
    tell("%u calls of the chip's library; it was told %u settings, and had %u already", all.calls, n.told, n.known);
    if (only.empty() && n.known < n.told) {
        tell("orders: that is less than it should have");
        return 1;
    }
    // The same from a chip that takes its time: is it waited for, long enough, and without looking all the time?
    if (only.empty()) {
        static Result out, slow;
        const List &l = kLists[0];
        run(l, out);
        chip_slow(4000);
        const GlCounts before = gl_counts();
        run(l, slow);
        const GlCounts now = gl_counts();
        const ChipWaited w = chip_waited();
        chip_slow(0);
        const unsigned waits = now.waits - before.waits, looks = now.looks - before.looks;
        const bool good = w.us >= 4000 && waits && looks == w.looks && looks <= w.us / 250 + 4 * waits && w.late <= 250 && out.frame == slow.frame && out.depth == slow.depth;
        tell("%s  a slow chip: waited for %u times, %u us in all, with %u looks; seen %u us late at most", good ? "ok   " : "WRONG", waits, w.us, looks, w.late);
        if (!good)
            return 1;
    }
    tell(all.missing ? "orders: %u draws lacked something" : "orders: OK", all.missing);
    return all.missing != 0;
}
