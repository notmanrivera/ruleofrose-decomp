#!/usr/bin/env python3
"""Lets a generative model on this computer draw finer matter on restored textures.

    python port/tools/generate.py --in restored --originals room --out generated \\
        --ask 965cd445861643c2="worn antique persian carpet, woven wool pile"

    ... --weave 88b0ceb7a74309bc:0.38="grey herringbone wool tweed cloth, macro"

An experiment, apart from restore.py: what it adds is invented, so only for plain
matter (wood, wool, cloth, walls), never for letters, drawings or faces; only the
pictures named are made. It needs sd-server of stable-diffusion.cpp
(github.com/leejet/stable-diffusion.cpp) running here with a Stable Diffusion 1.5
model and its ControlNet "tile", which keeps the shapes, or SDXL and its ControlNet
"union promax" (--piece 1024); nothing leaves the
computer, and a server elsewhere is refused. The restored picture goes in pieces that
overlap, lit up if it is dark; the result is held to the original's colours and shapes as
restore.py does. Prints how far it is from the original made small (of 255) and
how much of the restored picture's fine detail it still follows (1: all).

--weave is for clothes, whose folds and seams the model takes for something else: it
draws a sample of the cloth only, and its threads are laid over the restored
picture. The number is how many centimetres a pixel of the original covers.
"""
import argparse
import base64
import io
import json
import os
import time
import urllib.parse
import urllib.request

import numpy as np
from PIL import Image

from restore import resize, soft, tiles

TILE, STEP, PAD = 512, 384, 64      # --piece changes the first two


def call(url, body=None):
    data = None if body is None else json.dumps(body).encode()
    r = urllib.request.Request(url, data, {"Content-Type": "application/json"})
    with urllib.request.urlopen(r, timeout=60) as f:
        return json.load(f)


def png(a):
    f = io.BytesIO()
    Image.fromarray(np.clip(a + 0.5, 0, 255).astype(np.uint8)).save(f, "PNG")
    return base64.b64encode(f.getvalue()).decode()


def draw(a, piece, text, seed):
    given = {} if piece is None else {
        "strength": a.strength, "init_image": png(piece), "control_image": png(piece), "control_type": "tile",
        "control_strength": a.hold}
    job = call(a.server + "/sdcpp/v1/img_gen", {
        "prompt": text + ", seamless material texture, flat even light, sharp fine detail, photograph",
        "negative_prompt": a.never,
        "width": TILE, "height": TILE, "seed": seed, **given,
        "sample_params": {"sample_steps": a.steps, "sample_method": "euler_a", "guidance": {"txt_cfg": a.guide}}})
    while job["status"] in ("queued", "generating"):
        time.sleep(0.3)
        job = call(a.server + "/sdcpp/v1/jobs/" + job["id"])
    if job["status"] != "completed":
        raise SystemExit(f"the server: {job['error']}")
    raw = base64.b64decode(job["result"]["images"][0]["b64_json"])
    return np.array(Image.open(io.BytesIO(raw)).convert("RGB")).astype(np.float32)


def starts(n):
    s = list(range(0, max(n - TILE, 0) + 1, STEP))
    return s if s[-1] + TILE >= n else s + [n - TILE]


def cloth(a, text, cm):
    """The threads of a drawn sample --sample cm wide, for pixels of cm: no mean, goes
    on at its other side, as strong as 1."""
    s = draw(a, None, text, a.seed)
    s = s - soft(s, 40)
    grey = s.mean(2, keepdims=True)
    s = grey + 0.5 * (s - grey)
    s = s - s.mean(0) - s.mean(1, keepdims=True)                           # stripes from side to side
    far = np.abs(np.arange(TILE) + 0.5 - TILE / 2) / (TILE / 2)             # 1 at the edges
    side = np.clip((far - 0.6) / 0.3, 0, 1)
    for axis in (0, 1):
        k = side.reshape((-1, 1, 1) if axis == 0 else (1, -1, 1))
        s = (s * (1 - k) + np.roll(s, TILE // 2, axis) * k) / np.sqrt(k * k + (1 - k) ** 2)
    n = max(8, round(a.sample / cm))
    s = resize(s, n, n, Image.LANCZOS if n > TILE else Image.BOX)
    return s / s.std()


def fine(a):
    g = a.mean(2, keepdims=True)
    return (g - soft(g, 12))[..., 0]


def redrawn(a, rgb, goes_on, text):
    """The whole picture drawn anew, piece by piece."""
    across, down = goes_on
    v, u = (max(PAD, (TILE - n + 1) // 2) for n in rgb.shape[:2])          # never less than a piece
    p = np.pad(rgb, ((0, 0), (u, u), (0, 0)), "wrap" if across else "reflect")
    p = np.pad(p, ((v, v), (0, 0), (0, 0)), "wrap" if down else "reflect")
    gain = float(np.clip(225 / np.percentile(p, 99), 1, 4))
    h, w = p.shape[:2]
    ramp = np.minimum(np.arange(TILE) + 1, TILE - np.arange(TILE)).clip(max=TILE - STEP) / (TILE - STEP)
    weight = (ramp[:, None] * ramp)[..., None]
    total, sums = np.zeros_like(p), np.zeros((h, w, 1), np.float32) + 1e-6
    places = [(y, x) for y in starts(h) for x in starts(w)]
    for i, (y, x) in enumerate(places[:a.first or None]):
        new = draw(a, np.clip(p[y:y + TILE, x:x + TILE] * gain, 0, 255), text, 1000 * (a.seed - 6) + i) / gain
        total[y:y + TILE, x:x + TILE] += new * weight
        sums[y:y + TILE, x:x + TILE] += weight
    return places, np.where(sums > 1e-3, total / sums, p)[v:-v, u:-u]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--in", dest="src", required=True)
    ap.add_argument("--originals", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--ask", action="append", default=[], metavar="NAME=WORDS")
    ap.add_argument("--weave", action="append", default=[], metavar="NAME:CM=WORDS")
    ap.add_argument("--sample", type=float, default=25, help="--weave: how many cm the drawn sample stands for")
    ap.add_argument("--threads", type=float, default=0.08, help="--weave: how strong, of the light there")
    ap.add_argument("--seed", type=int, default=7, help="another drawing with each")
    ap.add_argument("--server", default="http://127.0.0.1:8368")
    ap.add_argument("--strength", type=float, default=0.5, help="how much is drawn anew, 0 to 1")
    ap.add_argument("--hold", type=float, default=0.8, help="how firmly the shapes are kept")
    ap.add_argument("--never", default="text, letters, people, face, objects, shiny, plastic, blurry, cartoon, painting, bright spots", help="what must not be drawn")
    ap.add_argument("--guide", type=float, default=6)
    ap.add_argument("--steps", type=int, default=24)
    ap.add_argument("--first", type=int, default=0, help="only this many pieces, a quick look")
    ap.add_argument("--piece", type=int, default=512, help="what the model draws at once: 512, or 1024 for SDXL")
    a = ap.parse_args()
    global TILE, STEP
    TILE, STEP = a.piece, a.piece * 3 // 4
    if urllib.parse.urlparse(a.server).hostname not in ("127.0.0.1", "localhost"):
        raise SystemExit("--server: only one on this computer; the textures are the game's")
    os.makedirs(a.out, exist_ok=True)
    for ask in a.ask + a.weave:
        name, text = ask.split("=", 1)
        name, _, cm = name.partition(":")
        whole = np.array(Image.open(os.path.join(a.src, name + ".png")).convert("RGBA")).astype(np.float32)
        old = np.array(Image.open(os.path.join(a.originals, name + ".png")).convert("RGB")).astype(np.float32)
        places, t0 = [0], time.time()
        if cm:
            s = cloth(a, text, float(cm) * old.shape[1] / whole.shape[1])
            y, x = (np.arange(n)[:, None] % s.shape[0] if i == 0 else np.arange(n)[None] % s.shape[1]
                    for i, n in enumerate(whole.shape[:2]))
            rgb = whole[..., :3] * (1 + a.threads * s[y, x])
        else:
            places, rgb = redrawn(a, whole[..., :3], tiles(old), text)
        h, w = old.shape[:2]
        for _ in range(4):
            rgb = np.clip(rgb + resize(soft(old - resize(rgb, w, h, Image.BOX), 3), rgb.shape[1], rgb.shape[0], Image.BICUBIC), 0, 255)
        left = np.abs(soft(resize(rgb, w, h, Image.BOX) - old, 3)).mean()
        like = np.corrcoef(fine(rgb).ravel(), fine(whole[..., :3]).ravel())[0, 1]
        out = np.concatenate([rgb, whole[..., 3:]], 2)
        Image.fromarray((out + 0.5).astype(np.uint8), "RGBA").save(os.path.join(a.out, name + ".png"))
        print(f"{name}: {len(places)} pieces in {time.time() - t0:.0f} s, differs {left:.2f}, follows {like:.2f}", flush=True)


if __name__ == "__main__":
    main()
