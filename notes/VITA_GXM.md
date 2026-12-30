# Drawing with the PS Vita's graphics chip

What `port/src/host/gsgl.h` needs to be done by the Vita's own library, GXM. Read from `gsgl.cpp`, `gs.cpp`,
`video.cpp`, SDL 3.4.22, vitasdk's headers and VitaGX (below). **Nothing here was run on a Vita**; **G** marks a
guess. It is written now: `port/src/host/gsgxm.cpp`, with its shaders in `port/src/host/gxm/`. Chapter 8 says how close it comes
in an emulator.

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

1. `vcg --eval`: the compiled program against its own source, 4000 random inputs, on the PC. Its inputs go from -0.5 to 1.5, which
   for numbers of 0 to 255 tries next to nothing (the first version of this page said "agrees in 1000 of 1000": it was that weak
   test). So `gs_f.cg` multiplies them up to the GS's sizes when it is compiled with `TRY`. All 64 agree, with a largest difference of 0.
2. In Vita3K, our own test package draws lists of GS commands twice, by `gs.cpp`'s software and by the chip's path, and
   counts the pixels that differ and by how much. No game data in it (`port/tests/card.cpp`; chapter 8).
3. **The same package on a console.** It writes a table of numbers, so whoever has the Vita copies one file. This is the only proof
   for the chip, and it needs no disc.

The sources (`.cg`), the compiled bytes, a list of their checksums and a script to make them again lie together, with vcg's
address, commit and licence.

## 3. `kFragment`

Sixty variants of one source (`gxm/gs_f.cg`), chosen for each draw: fog, alpha test, five ways to read the texture, three to blend.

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
| `Cd - Cs * F` | the chip can subtract that way round: one draw. OpenGL's side does so too since task 40 |
| `(Cd - Cs) * F + Cd`, F a number: half of the film grain | two draws since task 43: less Cs * F / (1 + F), then times 1 + F. For one sprite that writes no depth; else it reads the picture |
| the picture's alpha as F, `date`, `pabe`, F over 1 for the picture | `reads_picture()` |

**The pass for the alpha** is nearly half of the game's passes (road: 1035 for 570 draws), and nearly always for nothing: the film grain writes all of the picture's alpha
again before anybody reads it (G: seen from the grain that the test has as the game does it; the count in the game is to come). So `gsgxm.cpp` keeps its draws, worked out and with their vertices in the ring, until something looks
at a picture: `gl_show`, `gl_read`, `gl_store`, `gl_load`, `gl_free` of an image they use, or half of the ring full. Then it goes through them from the last to the first (`gsgl_alpha.h`) and leaves out the pass
where all of its alpha is written again before a draw has it as a factor, tests it (`date`) or reads the target as a texture with alpha. What is written again has to be one rectangle
and certain: sprites, no test, no depth that could be in front. **What the end of a picture leaves is never left out**, for the next picture is not known.
The chip gets its orders later for it, at the end of a picture instead of at each change of target.

**Reading the picture.** The chip can hand a shader the colour that is under it, in the tile: that would do every GS mode at once,
exactly, for almost nothing. vcg cannot write that yet, none of the open shaders we may look at does it, and VitaGX's runs show that a wrong header
stops the console. So not now: a scene ends, the target is copied, and the copy is a texture. It is the first thing to try when a console is at hand.

**What it costs**, in instructions for each pixel (vcg):

| | Plain | With fog and alpha test |
|---|---|---|
| No texture | 20 | 43 |
| **Texture, the chip's filter** (`gs_fast.cg`: the usual one) | **22** | **38** |
| Texture, one texel | 51 | 73 |
| Texture, the GS's filter | 125 | 147 |
| The same, reading the picture | 151 | 177 |

`gs_fast.cg` has no whole numbers: a texture times a colour, fog, test and blending as parts of one, and at the end half a step less for each time that the GS
rounds down. That is on the average right, and 1 to 3 of 255 off here and there.

**What the game draws most** has shaders of its own since task 42 (`gs_lean.cg`): the texture times the colour, FBA off, and an alpha test that only asks "not less" or
"less". Since task 43 also what fails such a test (AFAIL: the same test the other way round), a texture without an alpha of its own (read as 1), a region of it, one texel by the chip's own
filter, and wrapping on a picture that was drawn. Without a texture: only what has one colour all over, which is then worked out before.

| Instructions for a pixel | `gs_fast.cg` | `gs_lean.cg` | s and t divided before (one q for a triangle: sprites) | a region: more |
|---|---|---|---|---|
| plain | 22 | 9 | 6 | 2, 3 |
| fog | 25 | 12 | 9 | 2, 3 |
| alpha test | 35 | 19 | 16 | 2, 3 |
| fog and alpha test | 38 | 22 | 19 | 2, 3 |
| mixed by a number, or by our own alpha: `(Cs - Cd) * F + Cd` | 22 to 39 | as above | as above | |
| mixed otherwise (`Cs * As + Cd`, alphas over 128) | 22 to 39 | 14, 15, 25, 26 | 11, 12, 22, 23 | 2, 3 |
| one colour, no texture | 20 | 5 | | |

**What a draw can do without** (`gl_less` in `gsgl_alpha.h`, for the chip and for OpenGL): which alphas a texture has is looked up once, when it is made. With the corners' that says before the draw
whether an alpha test lets all of it pass or nothing, whether what fails it could be seen (it is not where it is blended with an alpha of 0), and whether blending only covers. A test is ten instructions and a second half a
whole draw, and a chip that draws in tiles can skip what is hidden only where nothing is tested or mixed (G). The picture is the same to the bit: list `tests`, with and without (`--without 64`).

VitaGX measured, on a Vita, 18 frames a second for a scene of 960 x 544 where every lit pixel took some 150 instructions. By that
chapter 4's 480,000 pixels a frame would take some 45 ms with the exact filter and 10 with the chip's (G). Hence the fast one by default.
**Next, if a console says that pixels are the limit:** the perspective is a division in the shader, and a texture read whose place is worked out there cannot
start early. vcg cannot ask the chip for the division; when it can, that is two instructions less and a read that is ready when the shader starts.

## 4. Memory

Beside the 128 MB heap in main memory (256 for a program). The chip has 112 MB of its own (G), and nothing of ours is in it today but SDL's three
screens.

| | MB | Where |
|---|---|---|
| Colour targets: 512 x 512 for a frame, some five (two frames, focus, shadow, last picture) | 5 | the chip's |
| Depth, 32-bit floats: one for each depth buffer, two or three | 3 | the chip's |
| Copy of a target, for what reads the picture | 1 | the chip's |
| Pictures for the screen, 960 x 544, six (`gl_show`'s slots) | 12 | the chip's |
| Textures: 8 bits a texel and a palette of 1 KB, as the GS's own have them (4-bit ones take 8 here); the few without a palette 32. Kept for 300 pictures | up to 16 (G), then the oldest go | the chip's |
| GXM's own: parameter buffer 16, rings 2.7, a driver's block for each target (G) | 20 | main |
| Vertices and uniforms of three pictures on their way, 48 bytes a vertex | 6 | main |

So about 40 of 112 and 26 of the main memory that is left (task 38 saw 172 free in Vita3K, before the heap grows). When textures do
not fit, they go to main memory.

What the software GS keeps (8 MB) stays, for transfers go there.

## 5. Scenes

GXM draws between "begin" and "end" of a scene, on one target. Then every tile is loaded, drawn and stored once. A new target, a target
used as a texture, a copy, and a read by the processor each end the scene.
VitaGX: 24 tiny scenes and the screen took 17 to 20 ms. **So the number of scenes a picture is what to count**, and the line of
each minute says it: scenes, and why each ended.

Counted in the game on a PC with `--improve card` (2026-12-28, averages of 600 vsyncs): the airship 6.0 a picture, 289 draws and 25,700 vertices; chapter 4
6.0, 410 to 459 and 33,600 to 40,600; the stairs 8.0, 511 and 45,600. Half of them because the picture is read (OpenGL's side read it for `Cd - Cs * F` then; the chip does not, and since task 40 neither does OpenGL's). No `gl_load` and no
`gl_store` in any of the three; about one new texture. So few scenes are not the problem: pixels are.

`gl_load` and `gl_store`: the memory is one, so the chip's picture is only copied, after waiting for the chip.
The wait is the cost: it makes the two work in turns. A film, which is a picture from the processor each frame, needs one load and no store.

### A film's picture

**How the game sends it** (`movieDraw`, `src/snd/rxmpeg.cpp`). The decoder's picture, 512 x 336 in 32 bits, lies in one of two places in the game's memory, as the IPU leaves it: 32 columns of 16
pixels, one after the other. `movieDraw` puts it straight into the frame that the game draws in (bp 0 or 0xE00, by turns), 64 rows down (`base + 512` blocks), not into a texture. It goes in the stage's own packet,
so through VIF1 and the GIF's path 2: BITBLTBUF and TRXREG once, then for each column a DIRECT of four quadwords (TRXPOS, TRXDIR, the image's tag) and a `ref` of 1344 quadwords with a DIRECT of its own. 672 KB, each vsync, and
the picture changes every second vsync (`movieDemux` counts by `s_movieTopFieldFirst`): each one is sent twice, once into each frame.

**What the port did with it:** copied it into the chain, wrote it into the GS's memory by blocks, read it out again by blocks, and copied it into a texture that the chip lays over the frame.
On the GS's thread each pixel was read three times and written three times, each vsync.

**What it does now** (task 45), only while the card draws. `Film` keeps each picture as an object that never changes while anybody has it (`FilmPicture`, `host/picture.h`), and the game's thread
remembers which one it put in which of the two places. `read_chain` knows a column by its place and by the two codes before it, and sends a reference. In `gs.cpp` each column waits as the
textures do (`Later`, `film_put`): its blocks are its own, and whoever wants them in memory, or writes a part of one, has them written first. When the next draw wants the frame and all that is newer in memory is one whole
picture (`film_load`), it goes from the decoder's object into the chip's texture, its columns turned into rows on the way (`gl_load_film`). That texture stays until another picture comes, so the
second time only the chip has something to do. If anything is not as `movieDraw` does it, all goes the old way.

How the processor best writes that texture is not known: `film_rows` goes column by column, each write two whole lines of 32 bytes. `rorcard.vpk` measures it and four other ways first of all (`card ways`): row by
row, eight rows at a time through a small buffer, and rows made elsewhere that `sceDmacMemcpy` then brings, into both kinds of memory that the chip reads.

In the line `time: sent each vsync` a film now has some 32 pictures of 672 KB by reference and next to nothing copied. If "put into the GS's memory" is not 0 there, somebody still wants the film in memory.

## 6. Who owns the chip

GXM can be started once in a program, and has one context for drawing at once. **SDL's renderer takes both today**, on the main thread, while `gsgl.h` is
called on the GS's. Two do not fit, and SDL gives its context to nobody. So when the chip draws the game:

- `gsgxm.cpp` starts GXM, and SDL's gxm renderer is not made.
- `gl_show` draws the finished picture, scaled to the screen, into one of the slots. The window then only says "show slot n"
  (`sceDisplaySetFrameBuf`): no copy.
- What SDL draws over the picture (options, notices, captions) is drawn by SDL's software renderer, as `--no-gl` does today, and laid over it. Only
  while there is something to show.

With `card` off all is as it is today. It should stay off until a console has shown a picture with it; `--improve card` turns it on.

### From a packet to the card

Most of what VU1 sends is a strip with a texture: ST, RGBAQ and XYZ2 or XYZF2 for each vertex, sometimes FOG or an unused register before them. `gs_corners` (`gs.cpp`)
takes all of such a packet at once and writes its triangles into the draw's list, four numbers at a time on ARM; everything else goes register by register as before. By
llvm-mca's Cortex-A9, over 40 vertices as they ran in qemu: 485 cycles for a vertex before, 109 now (174 in a strip of 8), both without waiting for memory (G). `arith gif` compares the triangles.

**A corner goes to the chip once** (since task 44): a strip's triangles share two corners each, and `GlTriangles` (`gsgl.h`) has every
corner once and three indices of 16 bits for each triangle. Corners that no triangle has (the backs of a strip) are not made at all. Of a strip
of 9 that is 9 x 44 + 7 x 6 = 438 bytes, where it was 7 x 3 x 44 = 924, and that much was written, looked through twice and copied to the
ring. Triangles of one colour (IIP off) and those that the scissor or a depth beyond the largest cuts have corners of their own as before. OpenGL's side
still gets them one after the other. `card`'s list `strips` compares.

**Task 48, the corners.** `strip_made` does nearly every strip: a corner comes into registers once, and its place, depth, fog, colour, texture and what the draw's bounds
need of it are done there. What a strip leaves behind for the next one is kept as it came and worked out only if somebody goes on from it (`left_made`), for nearly every strip begins anew. Counted under qemu in `batch`'s
room: 8.2 million instructions a picture before, 5.0 after. Fans, triangles of one colour, a depth of more than 24 bits and `--improve corners` go the way before it (`hw_corners`).
`batch`'s last shape has all of those mixed.

A register that is written with the value it has does not end the draw any more (`gs_write`), so what the game draws in pieces with the same state is one draw for the chip. It
does end it when the draw reads what is being drawn, and when another palette was loaded in between. `card again` is the test. Since task 48 a draw
whose registers are all as the last draw had them, after others in between, is a draw of its own as before, but not worked out again (`hw_begin_if_new`). `batch`'s last shape does that.

### Waiting for the chip

**Task 48.** `wait_for` looks whether the chip has written the scene's number, and sleeps in between: 50 us four times, then 250 us, where it was 50 us each time. A look wakes the thread and takes a processor from another
one; some 200 of them for 11.5 ms a vsync cost 1 to 2 ms of a processor by my guess (G). The log counts them: `card: 2.5 waits for the chip in each, with 60 looks at it` (made-up numbers). `orders` tries it with a chip that takes its time.

**The game's thread waits longer than it must.** Each vsync `video_frame` takes the oldest picture whose orders have been given to the chip (`GsPicture::ready`, set by the GS's thread right after `gl_show`), waits until the chip has drawn it
(`gl_wait_shown`) and puts it on the display. The chip begins with a scene's pixels when the scene ends, so with the largest scene last it is behind by all of that. The game's thread has no need to know: something else could
wait and put the picture there (GXM's display queue, or a small thread of ours). It would need one more screen of 2 MB, for the picture before is still on the display while three others are on their way, and the wait must stay where
something is drawn over the picture, for the processor does that. It makes the game faster only where a processor is free, and the game's thread is the last to end. To look again at the next vsync
instead would show pictures up to a vsync late.

### What the chip is told

**Task 48.** An order (`Order` in `gsgxm.cpp`) waits until something looks at the picture, and there are hundreds. It has what the chip gets and no more: the texture as the library
packs it, the corners' place, and for each pass (`Ready`) its two programs, the depth's test, and the programs' numbers as they lie in the buffers that the library gives for them.
Where each number lies is its resource index, in words; `place_of` asks `sceGxmSetUniformDataF` once whether that is so, and if not, all numbers go through it one by one.

**The chip is told only what is new** (`news`). GXM keeps a setting until another comes or the scene ends, and a program's numbers as long as no other program is set: SDL's renderer
for this console, which has run on many, goes by that for the programs, the texture, the viewport, the clip and the vertices' numbers. That the depth's test, the sides and a fragment program's
numbers stay too is how the library is made, but it has not been seen on a console **(G)**. `rorcard.vpk` asks: it draws each list a second time with everything told again (`g_chip_all_again`), and any pixel that is another is
wrong. In `batch`'s room a draw takes 4 calls of the library, where it took 23. A line of each minute says it for the game: `card: 900 settings in each for the chip, and 5000 that it had already; 20 draws were as the one before but for their triangles` (made-up numbers).
The last could be one draw with those before them, for the triangles would stay in their order. They are only counted: joined, their corners and indices would have to lie together in the ring.

## 7. What I trust least

1. The depth without whole steps, on the real chip: Vita3K computes it like a PC.
2. How much less than a whole number the chip makes of a texel coordinate (chapter 8): more than 1 / 32 of a texel would show as columns again.
3. vcg's code for what its author has not run on a console: our mix of `discard`, several reads and long programs.
4. All times. And the driver's memory, which Vita3K does not have.
5. Anything about waiting: Vita3K forgives a missing wait.
6. That each setting of the chip stays until the scene ends (above).

## 8. How close it comes, in Vita3K

`port/tests/card.cpp`: 42 lists of made-up GS commands, drawn by `gs.cpp`'s software and by the chip's path, 512 x 448. Pixels that differ
by more than 2 of 255, of 229,376; beside them what OpenGL gives on a PC (Mesa's llvmpipe) for the same lists.

| | Exact filter (`card=2`) | The chip's filter (`card=1`) | OpenGL |
|---|---|---|---|
| Triangles, sprites, lines, masks, scissor, depth | 0 to 3 | the same | 0 to 319 |
| One texel, functions, wrapping | 79 to 268 | the same | 3269 to 7383 |
| Filter over noise | 2433 | 31685 | 32025 |
| Fog, alpha test | 287, 460 | 3602, 2346 | 4109, 5418 |
| Blending: glass, glow, dark | 0, 1, 334 | 408, 1, 1294 | 1216, 671, 2309 |
| Factors over 128 | 5956 | 22851 | 8346 |
| The picture's alpha, its tests | 1, 0 | 35, 0 | 504, 121 |
| Small targets and back | 402 | 10005 | 9521 |
| A room, with everything | 693 | 8139 | 7418 |
| The film grain, four times | 7066 | 11828 | 8216 |
| A film with its fade; depths beyond the largest | 512, 979 | 512, 20393 | 512, 19671 |
| The same wall twice, cut otherwise | 319 | 319 | 109 |

**Half a pixel, and texels that are whole numbers** (task 41). The GS puts a pixel's point at its corner, the chip in its middle. The offset between them was OpenGL's 0.47. The first run on
a console showed copies one pixel to the side: PowerVR's chips place a corner to a 16th of a pixel, so 0.47 became 0.5 there, and every pixel's point fell on the very edge of a texel.
With 0.5 in Vita3K the same lists differ by the same number of pixels as on the console (`over-one`: 4859 off by more than 8 in both). So the offset is 0.5 now, which is what the GS does: the edges come
out right to a few pixels. What the chip makes of a whole texel coordinate may still be a hair less, so where a picture is laid on 16ths of a texel (`on_steps`) half a 16th is
added, and elsewhere 1 / 512. OpenGL's side has 0.5 too since task 42, with 1 / 16384 elsewhere, for a PC's card is more exact.

**Factors over 128.** The chip's blender, like OpenGL's, holds a product at 1 before it adds, so a colour times more than 1 loses what goes over and comes out lighter or darker over whole areas. The
bound for that list was set to let it pass: a limit chosen, not a fault found. Right would be to read the picture for such draws, which costs a scene each.

**Depths beyond the largest.** The game draws its fades, its captions, the black bars and the last pass over the picture at a depth of 524288 into
a buffer of 16 bits. The GS holds each pixel at 65535, and so does OpenGL's side; the chip leaves out what is beyond its range. The first run of the
game in Vita3K showed it: none of those was there. `hold_depths` cuts such triangles at the largest depth and lays the rest flat (list `beyond`).

**Alpha that somebody reads** (lists `alpha-*`): one for each way, and the colours tell. `card ... --without N` leaves out one of the rules of `gsgl_alpha.h`; on a
Vita the words go in `ux0:data/ruleofrose/card-options.txt`. In Vita3K:

| Without | Lists that fail |
|---|---|
| 1, the picture's alpha as a factor | `alpha-factor` |
| 2, `date` | `alpha-date` |
| 4, a target as a texture | `alpha-texture`, `alpha-itself` |
| 8, all of it written again | `alpha-part`, `glass` |
| 16, for certain | `alpha-behind`, `alpha-tested` |
| 32, what is left at the end or for the processor | `alpha-memory`, `glass` and most others |
| 64, what a draw can do without | none: it must be the same picture |

`alpha-nobody` ends as the game does, and must lose every such pass but the last.

**What each blending rounds.** The film grain is laid over the picture four times with a factor of 15 / 128, so half a step each time shows: the game's picture was
1.5 of 255 too dark with the chip's filter. What the GS loses before the blending is now multiplied by the factor too, and what the blending itself loses goes by the factor: half a
step for 15 / 128, a quarter for 64 / 128, nothing for 1. OpenGL's side does it for each pixel
since task 40 (it was 1 too bright): the GS cuts `(Cs - Cd) * F / 128 + Cd` to a whole number, the card takes the nearest, and that sum goes by steps of F's last bit; so half a step less that bit's half is
taken off first. Worked out for every Cs, Cd and F to 128: 50.8 % right before, 99.6 % after. What remains is what would go below black.

This says that the arithmetic is right **if the chip does what Vita3K does**. It says nothing about speed, about waiting, or about chapter 7.

**What is left on a console, and why** (task 42). Two tests differed more there with the exact filter than in Vita3K.
- `filter`, 4152 pixels (2211 by more than 2, 760 by more than 8): that is the 1 / 512 of a texel that is added on purpose, so that a whole number stays whole.
  Vita3K gives 5060, 2433, 719 with it and 168, 99, 37 without.
- `beyond`, 17090, 5198, 2864: **the chip cuts a corner's place down to a 16th of a pixel**, and draws as if its colour, depth and texture were of that place. The game's corners are
  on 16ths, but not those that `gsgxm.cpp` makes itself where a triangle goes beyond the largest depth or the scissor. With that done to them on purpose Vita3K gives 17551, 5442, 2976 (rounded to the
  nearest: 11197, 3293, 1809). Now such a corner is put on a 16th here, with the numbers that its triangle has there: 3350, 1071, 571.

## 9. What `messages.txt` says

With `--folder`, as on a Vita, each minute has these beside `pulse:` (`card_report` in `start.cpp`; on a PC too, without the last two; the third says there what a Vita would do):

```
card: 1800 pictures drawn, shown 3600 times; in each drawn one 300 draws in 320 passes, 40000 vertices, 480 thousand pixels; 0.50 new textures of 2 thousand texels in all; 0.00 loads, 0.00 stores, 0.00 reads
card: 6.00 scenes, 3.00 another target, 2.00 reading the picture, 1.00 the end; draws that read the picture (A B C D), 2.00 with 1001
card: 250 passes in each are for the alpha alone, 240 of them for nothing: left out
card: alpha tests, thousands of pixels in each and in how many draws; failing keeps nothing: need no test 300 in 200.0, stay 20 in 10.0; failing keeps colour and alpha: what fails is not seen 90 in 40.0, stay 100 in 50.0
card: 12.0 million instructions for the pixels in each; of these, and for how many thousand pixels; 7.0 for 250: short, fog, alpha test; 3.0 for 45: usual, fog (FBA); 2.0 for 80: quick (TFX)
card: ms in each: orders 4.0, textures and loads 0.1, stores and reads 0.0, of these 0.0 waiting; the window waited 0.0; the chip ended 9.0 after its last order; memory 39 of 92 MB
```

Above them are the lines `time:` (`spent_report`, `host/spent.h`), on every machine and with or without `card`:

```
time: game, 58.8 ms each vsync: showing the picture 41.8, the game's own code 10.8, decoding films 4.0, waiting for another thread 1.2, ...
time: VU1, 58.8 ms each vsync: nothing to do 57.0, VIF1 and VU1 1.0
time: GS, 58.8 ms each vsync: nothing to do 29.3, GS memory to and from the card's 14.8, waiting for the chip 9.6, ...
time: a processor's ms each vsync: game 57.1, VU1 1.0, GS 19.9; 300 calls of i3d; 200 looks at the clock, 0.03 ms
time: sent each vsync: 600 KB copied, in 3000 pieces; 50.0 pictures of 1500 KB by reference, 0.10 of 2.0 KB new; put into the GS's memory 4 KB, moved in it 300
time: GS each vsync: 30000 corners of strips, 29500 of them the quick way; 400 draws worked out, and 20 that had the last one's registers
```

One for each thread that works, all for each **vsync** (not for each picture, as below); the threads run side by side, so each line adds up to the vsync's whole time and the slowest thread is the one without "waiting" and "nothing to do".
The line before the last is what the system says that each thread got of a processor: where a thread's work is much more than that, the threads were in each other's way. "The game's own code" is what has no other name. The time in `mw/i3d` is looked at
in one vsync of seven and counted for all (there may be thousands of calls), so it can be some tenths off.

The last line is how much there was: what is copied out of the DMA's chains; the textures that they refer to, which are read each time but copied only when they are new
(`host/picture.h`); how much of them went into the GS's memory after all, because something read there; and what the game moved in that memory to make room. The line `GS each vsync` says how often the GS's thread could go the quick ways (`strip_made`, `hw_begin_if_new`): if nearly
all corners don't, the game sends something else than they are made for.

The line of instructions (`gsgl_chip.h`) says at what the chip works: its programs with the most of them, whose family is `short` (`gs_lean.cg`), `quick` (`gs_fast.cg`) or `usual` (`gs_f.cg`), and in
brackets every reason why it is not a shorter one. The line before it is about the alpha tests, by what each keeps when it fails (AFAIL), before anything was left out: how many draw nothing, need no test after all,
have a second half that nobody sees, or stay as they are. A PC with `card=1` says what a Vita would take, but for the passes for the alpha alone. All these lines come with `--folder`, or with `ROR_PULSE=1` in the environment.

(Made-up numbers.) **How to read them.** All the numbers are for a picture that was drawn; the game shows most of them for two vsyncs. "The chip ended 9.0 after its last order" is measured every 64th picture. Near 0: the processor is what is slow. Several ms: the chip is, and dividing
the fourth line's number by that time says how many instructions a second it does. "Orders" is what our own code takes on the thread that draws. The pixels are the triangles' areas, once
for each pass: those hidden behind others count, though the chip may skip them. Since task 48 the area of one draw in eight, by chance, counts for all but the smallest (4 triangles
and fewer count each): over a minute the sums are the same but for a few in a hundred, and one picture's are not to be trusted.

If GXM does not start, or a first small picture does not come out of it as it went in, `messages.txt` says so (`graphics chip: ...; the processor goes on drawing`) and the software GS
draws, as with `card` off. If it stops answering later, nobody waits more than five seconds for it: the picture stays wrong, and the program goes on.

## Read, and under which licence

VitaGX (zlib), SDL (zlib), vitasdk's headers (MIT). For facts only, nothing copied: Vita3K (GPL-2.0), the pages of vitaGL (LGPL-3.0) and
open-shacc (GPL-2.0).
