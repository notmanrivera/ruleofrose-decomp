#!/usr/bin/env python3
"""Copy files out of the owner's disc image, for format research.

    tools/.venv/Scripts/python.exe tools/disc_extract.py <image> <glob> [--out build/disc_files]

<glob> matches the path on the disc, case-insensitively (e.g. 'DATA/SND/XV/*').
The files land under --out (build/, git-ignored): game data stays local.
"""
import argparse
import fnmatch
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from disc_scan import open_image  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("image")
    ap.add_argument("glob")
    ap.add_argument("--out", default="build/disc_files")
    a = ap.parse_args()
    pat = "/" + a.glob.lstrip("/").upper()
    n = 0
    with open(a.image, "rb") as f:
        vol = open_image(f)
        for path, lba, length in vol.walk():
            clean = path.split(";")[0]
            if not fnmatch.fnmatch(clean.upper(), pat):
                continue
            dst = os.path.join(a.out, clean.lstrip("/"))
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            with open(dst, "wb") as o:
                o.write(vol.read(lba, length))
            n += 1
    print(f"{n} files to {a.out}")


if __name__ == "__main__":
    main()
