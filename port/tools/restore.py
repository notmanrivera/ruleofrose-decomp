#!/usr/bin/env python3
"""Makes larger textures for --improve textures out of the game's own.

    python port/tools/restore.py --esrgan realesrgan-ncnn-vulkan --in DIR --out DIR

--in is what textures.py or --dump-textures wrote. Each picture is made 4
times larger by Real-ESRGAN (its realesrgan-x4plus model; a separate program,
github.com/xinntao/Real-ESRGAN), and then held to the original: some of the
plain enlargement is mixed in (--keep), and it is corrected until, made small
again, it has the original's colours and shapes. What is finer than some two
pixels is not held: there the original has the dots of its few colours (16 or
256), which are what has to go. Before it is enlarged those dots are smoothed,
where neighbours differ by little; cloth and carpet
get a fine grain as strong as what was lost there. Small letters, which the
enlarger draws wrong, stay nearer the plain enlargement. The mean difference in colours that is left
(of 255) is printed for each, and how far its shapes are from the original's; too far,
and the plain enlargement is what is written. --more goes on with what is left of a long list. The results are the game's too: do not commit or publish them.
"""
import argparse
import glob
import os
import shutil
import subprocess
import tempfile
from concurrent.futures import ProcessPoolExecutor

import numpy as np
from PIL import Image

N, PAD = 4, 16


def resize(a, w, h, how):
    return np.stack([np.asarray(Image.fromarray(a[..., k].astype(np.float32), "F").resize((w, h), how))
                     for k in range(a.shape[2])], 2)


def soft(a, radius):
    return np.stack([np.asarray(Image.fromarray(a[..., k].astype(np.float32), "F").resize(
        (max(1, round(a.shape[1] / radius)), max(1, round(a.shape[0] / radius))), Image.BOX).resize(
        (a.shape[1], a.shape[0]), Image.BICUBIC)) for k in range(a.shape[2])], 2)


def undotted(a, limit):
    """Each pixel, the mean of the 5x5 around it that are like it (a bilateral filter)."""
    a = a[..., :3].astype(np.float32)
    h, w = a.shape[:2]
    p = np.pad(a, ((2, 2), (2, 2), (0, 0)), "edge")
    # Like it: judged on the mean of 3x3, where the dots are gone already.
    m = sum(p[1 + y:h + 3 + y, 1 + x:w + 3 + x] for y in (-1, 0, 1) for x in (-1, 0, 1)) / 9.0
    m = np.pad(m, ((1, 1), (1, 1), (0, 0)), "edge")
    total, weight = np.zeros_like(a), np.zeros((h, w, 1), np.float32)
    for y in range(-2, 3):
        for x in range(-2, 3):
            q, n = p[2 + y:h + 2 + y, 2 + x:w + 2 + x], m[2 + y:h + 2 + y, 2 + x:w + 2 + x]
            far = np.abs(n - m[2:h + 2, 2:w + 2]).max(2, keepdims=True) + 0.5 * np.abs(q - a).max(2, keepdims=True)
            k = np.exp(-(far / limit) ** 2 - (x * x + y * y) / 4.0)
            total += q * k
            weight += k
    return total / weight


def near(a, n):
    """The mean of the n x n around each pixel, of one plane."""
    k = np.ones(n) / n
    p = np.pad(a, n // 2, "edge")
    p = np.apply_along_axis(np.convolve, 0, p, k, "valid")
    return np.apply_along_axis(np.convolve, 1, p, k, "valid").astype(np.float32)


def cut_out(alpha):
    """Whether what is clear ends at an edge, as a leaf's does, and not little by little,
    as a shadow or a ray of light."""
    top = float(alpha.max())
    p = np.pad(alpha, 1, "edge")
    step = np.max([np.abs(p[1 + y:p.shape[0] - 1 + y, 1 + x:p.shape[1] - 1 + x] - alpha)
                   for y, x in ((0, 1), (1, 0), (0, -1), (-1, 0))], 0)
    between = (alpha > top * 0.1) & (alpha < top * 0.9)
    return top - alpha.min() > 8 and ((alpha < 8) | (alpha > top - 8)).mean() > 0.85 and \
        (not between.any() or step[between].mean() > top * 0.33)


def moved(old, new, alpha):
    """How far the shapes are from the original's where they are most (of 255): both
    are blurred, so that grain does not count, nor does what is clear."""
    n = max(3, round(min(old.shape[:2]) / 25)) | 1
    d = (new - old) * (alpha / max(1.0, float(alpha.max())))[..., None]
    d = np.abs(np.stack([near(near(d[..., k], n), n) for k in range(3)], 2)).mean(2)
    return float(np.percentile(d, 99.5))


def tiles(a):
    """Whether the picture goes on at its other side, across and down."""
    a = a[..., :3].astype(float)
    def one(a):
        inside = np.abs(np.diff(a, axis=1)).mean() + 1.0
        return np.abs(a[:, 0] - a[:, -1]).mean() < 2.0 * inside
    return one(a), one(a.swapaxes(0, 1))


def padded(a, across, down):
    a = np.pad(a, ((0, 0), (PAD, PAD), (0, 0)), "wrap" if across else "edge")
    return np.pad(a, ((PAD, PAD), (0, 0), (0, 0)), "wrap" if down else "edge")


def ready(f, small, dots):
    """The picture with a border, and in `small` the one to enlarge."""
    p = np.array(Image.open(f).convert("RGBA"))
    q = padded(p, *tiles(p))
    Image.fromarray((undotted(q, dots) + 0.5).astype(np.uint8)).save(os.path.join(small, os.path.basename(f)))
    return q


def finish(f, pad, large, a):
    """Holds the enlarged picture to the original, and writes it."""
    q = pad.astype(np.float32)
    h, w = q.shape[:2]
    new = np.array(Image.open(os.path.join(large, os.path.basename(f))).convert("RGB")).astype(np.float32)
    assert new.shape[:2] == (h * N, w * N), f
    plain = resize(q, w * N, h * N, Image.BICUBIC)
    grey, clean = q[..., :3].mean(2), undotted(q, a.dots)
    # Strokes a pixel or two wide, many together: small letters.
    thin = near(np.abs(grey - near(grey, 5)), 7)
    keep = np.clip((thin - 12) / 14, 0, 0.85)
    keep = resize(np.maximum(keep, a.keep)[..., None], w * N, h * N, Image.BICUBIC)
    rgb = new * (1 - keep) + plain[..., :3] * keep
    lost = near(np.abs(grey - clean.mean(2)), 5) * a.grain
    seed = np.random.default_rng(int(os.path.basename(f)[:8], 16))
    noise = seed.normal(size=(h * N, w * N)).astype(np.float32)
    noise = near(noise, 3) * 2.2
    rgb = rgb + noise[..., None] * resize(lost[..., None], w * N, h * N, Image.BICUBIC)
    for _ in range(3):
        rgb = np.clip(rgb + resize(soft(q[..., :3] - resize(rgb, w, h, Image.BOX), 3), w * N, h * N, Image.BICUBIC), 0, 255)
    # Out of brushed metal or a blur the enlarger can make things that are not there.
    far = moved(q[..., :3], resize(rgb, w, h, Image.BOX), q[..., 3])
    if far > a.moved:
        rgb = np.clip(plain[..., :3], 0, 255)
    left = np.abs(soft(resize(rgb, w, h, Image.BOX) - q[..., :3], 3)).mean()
    top = float(q[..., 3].max())
    alpha = plain[..., 3:]
    if cut_out(q[..., 3]):                          # its edge as sharp as the picture
        alpha = np.clip((alpha - top / 2) * 1.6 + top / 2, 0, top)
    out = np.concatenate([rgb, np.clip(alpha, 0, top)], 2)
    out = out[PAD * N:-PAD * N, PAD * N:-PAD * N]
    part = os.path.join(a.out, os.path.basename(f)) + ".part"
    Image.fromarray((out + 0.5).astype(np.uint8), "RGBA").save(part, "PNG")
    os.replace(part, part[:-5])
    return f"{os.path.basename(f)} {w - 2 * PAD}x{h - 2 * PAD} -> {out.shape[1]}x{out.shape[0]}  differs {left:.2f}  moved {far:.1f}{' (plain)' * (far > a.moved)}"


def flat(f):
    return max(high - low for low, high in Image.open(f).convert("RGB").getextrema()) < 4


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--esrgan", required=True)
    ap.add_argument("--in", dest="src", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--keep", type=float, default=0.1, help="how much of the plain enlargement stays, 0 to 1")
    ap.add_argument("--dots", type=float, default=10, help="differences between neighbours up to about this are dots")
    ap.add_argument("--grain", type=float, default=1.0, help="how much of the lost grain comes back")
    ap.add_argument("--moved", type=float, default=4, help="shapes that change by more than this: the plain enlargement")
    ap.add_argument("--more", action="store_true", help="only what is not in --out yet, and nothing of one colour")
    ap.add_argument("--jobs", type=int, default=6)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    files = sorted(glob.glob(os.path.join(a.src, "*.png")))
    if a.more:
        files = [f for f in files if not os.path.exists(os.path.join(a.out, os.path.basename(f))) and not flat(f)]
    done = 0
    # The card enlarges some while the processor finishes the ones before.
    with tempfile.TemporaryDirectory() as t, ProcessPoolExecutor(a.jobs) as pool:
        def report(waiting):
            nonlocal done
            for x in waiting:
                done += 1
                print(f"{done}/{len(files)} {x.result()}", flush=True)
        waiting = []
        for i in range(0, len(files), 48):
            some = files[i:i + 48]
            small, large = os.path.join(t, f"s{i}"), os.path.join(t, f"l{i}")
            os.mkdir(small)
            os.mkdir(large)
            pads = list(pool.map(ready, some, [small] * len(some), [a.dots] * len(some)))
            subprocess.run([a.esrgan, "-i", small, "-o", large, "-n", "realesrgan-x4plus", "-s", "4"], check=True,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            shutil.rmtree(small)
            report(waiting)
            waiting = [pool.submit(finish, f, p, large, a) for f, p in zip(some, pads)]
            if i >= 48:
                shutil.rmtree(os.path.join(t, f"l{i - 48}"))
        report(waiting)


if __name__ == "__main__":
    main()
