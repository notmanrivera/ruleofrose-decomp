# Drawing with the PS Vita's graphics chip

What `port/src/host/gsgl.h` needs to be done by the Vita's own library, GXM. Read from `gsgl.cpp`, `gs.cpp`,
`video.cpp`, SDL 3.4.22, vitasdk's headers and VitaGX (below). **Nothing here was run on a Vita**; **G** marks a
guess.

**In short:** GXM directly, no vitaGL. Shaders of our own in Cg, compiled on a PC with **vcg**, kept compiled in this
repository: neither the console nor a build needs a compiler. Whole numbers in floats, as `kFragment` has them.
Most blending by the chip, what the chip cannot blend by reading a copy. The chip's own texture filter by default, for
speed; the GS's exact filter as a second set of shaders, for comparing.

## 1. GXM or vitaGL

| | |
|---|---|
| **GXM** (chosen) | in vitasdk (its stubs), and on every console. We say when a scene ends, which is what costs on a chip that draws in tiles. About a thousand lines (G) |
| vitaGL (LGPL-3.0) | OpenGL ES 2 with some of 3: no `texelFetch`, no whole numbers, no second output for blending, so `kFragment` has to be written anew there too. It compiles shaders on the console with **Sony's compiler, `libshacccg.suprx`, which every owner has to take from their own console**. It hides the scenes |

## 2. How the shaders get compiled

| Way | |
|---|---|
| Sony's compiler, on a PC or on the console | not licensed for this, or to be installed by each owner. No |
| **vcg**, of VitaGX (chosen) | a compiler from Cg to the chip's `.gxp`, in C99, zlib licence, runs on a PC. github.com/Code-Grub/VitaGX, commit `cbe4b9f2bf83d37c40e42af05128c7e86743031b`, built from source; read before. Its page reports some 110 runs on a real Vita |
| open-shacc (GPL-2.0), psp2spvc (names no licence, stopped in 2020) | not used |
| SDL's ready-made shaders (zlib) | a colour, or a texture times a colour. No alpha test, no fog, no GS arithmetic |

**What is weak about vcg: it is days old** (first commit 2026-12-23), so its output is trusted for nothing without a
comparison. It was written by looking at what Sony's compiler makes of other people's shaders; it holds no file of
Sony's but, in its test folder, small shaders that other projects had compiled with it. We take neither that folder nor
its library: only our own shaders go in, and only what comes out of them goes in the package.

**How each shader is checked**, in this order:

1. `vcg --eval`: the compiled program against its own source, 1000 random inputs, on the PC.
2. In Vita3K, our own test package draws lists of GS commands twice, by `gs.cpp`'s software and by the chip's path, and
   counts the pixels that differ and by how much. No game data in it.
3. **The same package on a console.** It writes a table of numbers, so whoever has the Vita copies one file. This is the only proof
   for the chip, and it needs no disc.

The sources (`.cg`), the compiled bytes, a list of their checksums and a script to make them again lie together, with vcg's
address, commit and licence.

## 3. `kFragment`

Tried: a shader with the texture function, fog, alpha test and blend factor compiles, and agrees with its source in 1000 of 1000.

| `kFragment` | On the Vita |
|---|---|
| whole numbers, `>> 7`, `>> 8` | floats: `floor(x / 128)`. The largest product is 255 x 255 x 2, exact in 24 bits |
| texture function (`tfx`, `tcc`) | six numbers in place of a choice: `t * (c * u0 + u1) / 128 + a * u2`, one set for the colour, one for alpha |
| fog | the same sum with 256 for "off" |
| alpha test | a range: `(a - lo) * (a - hi)` with a sign, then `discard`. Its other half is a second draw, as in OpenGL. Only draws that test pay for it: `discard` takes away the chip's early depth test |
| `texelFetch`, wrapping | nearest and clamp or repeat: the chip's. Region clamp and region repeat: worked out in the shader, before a read of the nearest texel |
| the GS's filter: four texels, weights in 16ths | **exact:** four reads and the sum. **Fast:** the chip's own filter, whose weights are finer and, at sizes that are not powers of two, off (VitaGX: up to 6 of 255 there) |
| depth in whole steps (`gl_FragDepth`) | vcg cannot write the depth from a shader. First the plain depth, in 32-bit floats, scaled so that a step of the GS's is a step: what lies in one plane and is drawn with other triangles may win or lose otherwise than on the GS |
| `noperspective` | nothing to do: every vertex has w = 1, and the perspective is in s, t and q |
| the picture `resolution` times larger | the same places in the code; not a goal |

**Blending.** The GS does `(A - B) * C + D` with 128 as one. OpenGL has a second output for the picture's factor. GXM has not:
the factor is the alpha that is written, or one.

| GS | On the Vita |
|---|---|
| the picture's factor is 0 or 1 (`Cs * F + Cd`, the usual glow) | one draw; our own factor is in the shader |
| it is F or 1 - F (`(Cs - Cd) * As + Cd`, the usual glass) | the shader puts F, not the GS's alpha, in alpha. When the frame's alpha is written too, a second draw with only alpha, and depth equal to what is there |
| `Cd - Cs * F` | the chip can subtract that way round: one draw, where OpenGL reads the picture |
| the picture's alpha as F, `date`, `pabe`, F over 1 for the picture | `reads_picture()` |

**Reading the picture.** The chip can hand a shader the colour that is under it, in the tile: that would do every GS mode at once,
exactly, for almost nothing. vcg cannot write that yet, none of the open shaders we may look at does it, and VitaGX's runs show that a wrong header
stops the console. So not now: a scene ends, the target is copied, and the copy is a texture. It is the first thing to try when a console is at hand.

**What it costs**, in instructions for each pixel (vcg, no blending):

| | Without alpha test | With |
|---|---|---|
| No texture | 26 | 42 |
| Texture, the chip's filter | 48 | 62 |
| Texture, the GS's filter | 96 | 108 |

VitaGX measured, on a Vita, 18 frames a second for a scene of 960 x 544 where every lit pixel took some 150 instructions. By that
chapter 4's 480,000 pixels a frame would take some 30 ms with the exact filter and 15 with the chip's (G). Hence the fast one by default.
Without fog, without a depth or alpha that matters, shorter ones can follow once a console says where the time goes.

## 4. Memory

Beside the 128 MB heap in main memory (256 for a program). The chip has 112 MB of its own (G), and nothing of ours is in it today but SDL's three
screens.

| | MB | Where |
|---|---|---|
| Colour targets: 512 x 512 for a frame, some five (two frames, focus, shadow, last picture) | 5 | the chip's |
| Depth, 32-bit floats: one for each depth buffer, two or three | 3 | the chip's |
| Copy of a target, for what reads the picture | 1 | the chip's |
| Pictures for the screen, 960 x 544, six (`gl_show`'s slots) | 12 | the chip's |
| Textures, 32 bits a texel. All of the GS's 4 MB as 8-bit textures is 16, as 4-bit 32; kept for 300 pictures | up to 64, then the oldest go | the chip's |
| GXM's own: parameter buffer 16, rings 2.7, a driver's block for each target (G) | 20 | main |
| Vertices and uniforms of three pictures on their way, 48 bytes a vertex | 6 | main |

So about 85 of 112 and 26 of the main memory that is left (task 38 saw 172 free in Vita3K, before the heap grows). When textures do
not fit, they go to main memory. They could stay in 8 and 4 bits with their palette (the chip does that, and VitaGX drew them on a
console): a quarter or an eighth of the room, and no unpacking. That needs `gl_texture` to be given the indices, a small change in `gs.cpp`: not
asked for yet.

What the software GS keeps (8 MB) stays, for transfers go there.

## 5. Scenes

GXM draws between "begin" and "end" of a scene, on one target. Then every tile is loaded, drawn and stored once. A new target, a target
used as a texture, a copy, and a read by the processor each end the scene.
VitaGX: 24 tiny scenes and the screen took 17 to 20 ms. **So the number of scenes a picture is what to count**, and the line of
each minute will say it: scenes, and why each ended.
In the game: the frame; the shadows, up to ten, each a target and then the ground; the focus, up to three passes; the window. Perhaps 15 to 30 (G). Shadows first and
then the ground ten times would save ten, but the order is the game's.

`gl_load` and `gl_store`: the memory is one, so the chip's picture is only copied, after waiting for the chip.
The wait is the cost: it makes the two work in turns. A film, which is a picture from the processor each frame, needs one load and no store.

## 6. Who owns the chip

GXM can be started once in a program, and has one context for drawing at once. **SDL's renderer takes both today**, on the main thread, while `gsgl.h` is
called on the GS's. Two do not fit, and SDL gives its context to nobody. So when the chip draws the game:

- `gsgxm.cpp` starts GXM, and SDL's gxm renderer is not made.
- `gl_show` draws the finished picture, scaled to the screen, into one of the slots. The window then only says "show slot n"
  (`sceDisplaySetFrameBuf`): no copy.
- What SDL draws over the picture (options, notices, captions) is drawn by SDL's software renderer, as `--no-gl` does today, and laid over it. Only
  while there is something to show.

With `card` off all is as it is today. It should stay off until a console has shown a picture with it; `--improve card` turns it on.

## 7. What I trust least

1. The depth without whole steps, on the real chip: Vita3K computes it like a PC.
2. Edges: the GS puts a pixel's point at its corner, on 16ths. The offset of 0.47 is OpenGL's; how finely the chip places its corners is not known here.
3. vcg's code for what its author has not run on a console: our mix of `discard`, several reads and long programs.
4. All times. And the driver's memory, which Vita3K does not have.
5. Anything about waiting: Vita3K forgives a missing wait.

## Read, and under which licence

VitaGX (zlib), SDL (zlib), vitasdk's headers (MIT). For facts only, nothing copied: Vita3K (GPL-2.0), the pages of vitaGL (LGPL-3.0) and
open-shacc (GPL-2.0).
