#!/usr/bin/env python3
"""Where in the source the places are that `--sample=vu1,gs` finds (src/host/sampler.cpp).

    sampled_lines.py ADDR2LINE PROGRAM MESSAGES [MINUTE]

ADDR2LINE is arm-vita-eabi-addr2line, PROGRAM the linked program (rorpc, not
the package) of the very build that wrote MESSAGES (messages.txt). Of each
thread, for the MINUTE-th time that it was told (the last if not given; 0 adds
all up), it writes the functions with the inlined ones counted for
themselves, then the lines of the source.
"""
import collections
import re
import subprocess
import sys


def main():
    addr2line, program, messages = sys.argv[1:4]
    which = int(sys.argv[4]) if len(sys.argv) > 4 else None
    minutes = collections.defaultdict(list)         # of each thread: {address: percent}
    with open(messages, encoding="utf-8", errors="replace") as f:
        for text in f:
            m = re.search(r"sampler: (\S+): (\d+) looks", text)
            if m:
                minutes[m[1]].append({})
            m = re.search(r"sampler: (\S+): places, %:(.*)", text)
            if m and minutes[m[1]]:
                words = m[2].split()
                for at, part in zip(words[::2], words[1::2]):
                    minutes[m[1]][-1][int(at, 16)] = float(part)
    for thread, told in minutes.items():
        told = [t for t in told if t]
        if not told:
            continue
        if which == 0:
            places = collections.Counter()
            for t in told:
                for at, part in t.items():
                    places[at] += part / len(told)
        else:
            places = told[-1 if which is None else which - 1]
        # Each place has eight instructions: a share to each.
        asked = [at + k for at in places for k in range(0, 32, 4)]
        out = subprocess.run([addr2line, "-a", "-i", "-f", "-C", "-e", program], input="\n".join("%x" % a for a in asked), check=True, capture_output=True, text=True).stdout
        functions, lines = collections.Counter(), collections.Counter()
        part, first = 0.0, None
        answer = out.splitlines()
        k = 0
        while k < len(answer):
            if re.fullmatch(r"0x[0-9a-f]+", answer[k]):
                part = places[int(answer[k], 16) & ~31] / 8
                first = True
                k += 1
                continue
            name, where = answer[k], answer[k + 1]
            k += 2
            if first:
                name = re.sub(r"\(.*", "", name.replace("(anonymous namespace)::", "").replace("ror::", ""))
                where = re.sub(r" \(discriminator \d+\)", "", where)
                where = re.sub(r".*/(src|include)/", "", where)
                functions[name] += part
                lines[where, name] += part
                first = False
        print("%s: %.1f%% of its looks in %d places" % (thread, sum(places.values()), len(places)))
        for name, part in functions.most_common(30):
            print("  %5.1f%%  %s" % (part, name))
        print("  by lines:")
        for (where, name), part in lines.most_common(50):
            print("  %5.1f%%  %s  %s" % (part, where, name))


if __name__ == "__main__":
    main()
