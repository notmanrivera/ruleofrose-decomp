#!/usr/bin/env python3
"""The functions of a linked program, for `--sample` (src/host/sampler.cpp).

    function_names.py NM PROGRAM OUT

OUT has a line for each: its address in hexadecimal, a space and its name
without its parameters, in the order of their addresses. Several at one
address (templates that came out the same, constructors) keep the first name.
"""
import re
import subprocess
import sys


def short(name):
    name = name.replace("(anonymous namespace)::", "").replace("ror::", "")
    # The parameters: from the first parenthesis that does not belong to `operator()`.
    at = name.find("(", name.find("operator()") + 10 if "operator()" in name else 0)
    if at > 0:
        name = name[:at]
    while re.search(r"<[^<>]*>", name) and len(name) > 80:
        name = re.sub(r"<[^<>]*>", "", name)
    return name.strip()[:120]


def main():
    nm, program, out = sys.argv[1:]
    text = subprocess.run([nm, "-C", "--defined-only", program], check=True, capture_output=True, text=True).stdout
    found = {}
    for line in text.splitlines():
        m = re.match(r"([0-9a-fA-F]+) ([tTwW]) (.+)", line)
        if m and not m[3].startswith(("$", ".L")):
            at = int(m[1], 16)
            # A name of the program's own before a local one of the compiler's.
            if at not in found or found[at][0] in "tw" and m[2] in "TW":
                found[at] = (m[2], short(m[3]))
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        for at in sorted(found):
            f.write("%08X %s\n" % (at, found[at][1]))


if __name__ == "__main__":
    main()
