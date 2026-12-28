# 60 steps or 60 pictures: a design for the port

Read from the code at 4055ce4f; nothing here was run. A guess says so. The
places are in [FRAME_STEPS.tsv](FRAME_STEPS.tsv).

**Recommendation: B.** The game goes on thinking 30 times a second and the port
draws one more picture from matrices half way between two steps. About 20
places, and a test can show that nothing else changed. A needs 340 and has no
such test.

## A: every place converted (`m_v_rate` = 1)

- 340 of 530 rows change, in 268 functions of 70 files: 201 limits doubled, 66
  steps halved, 30 new factors, 23 held to every second step, 16 doubled by the
  caller, 4 unknown. 146 of all rows are not "sure".
- Order: scripts and `m_vcount` every second step (keeping pad triggers until a
  script reads them), `m_speedRatio` 0.5 for all motions, the seven functions
  that put `m_v_rate` back to 2, then characters, dialogue, menus, camera,
  effects. It plays wrongly until the characters are complete.
- Gain: the pad answers in 1/60 s. Risk: one wrong row is a gameplay bug (a
  dodge window, a boss phase, a line cut short), and random numbers are drawn
  about twice as often, so foes choose otherwise.

## B: one step, two pictures

`MagSystem::update` runs the logic (`func_001327DC`) and then the draw
(`func_0013BCC0`). After the draw, hold its packet, draw once more with the
*half* data, show the half for one vsync and the full picture for the next.
The full picture comes 1/60 s later than today.

**Data of the half picture (4 places)**

1. Models: all go through `i3dCallLocked` (unk/00106658.cpp) with a world matrix
   and node matrices. Keep last step's copy per model; the half picture takes
   the mean, without writing to the actor (the logic reads bones from
   `m_mat_model`). Skinning is linear in the matrices, so each vertex lands half
   way in the room, before perspective and clipping. A limb that turns 20
   degrees in a step is 1.5 % short in between, 40 degrees 6 %; if a blow shows
   it, mix the two poses with the game's own `func_0022F610`.
2. Camera: position, rotation and `m_fov` half way, put back afterwards. This
   moves the whole room: do it first.
3. Effects: 42 classes with their own fields. At first drawn where they are,
   with the half camera; later `m_pos` half way around the `render` call in
   `func_00177830`, class by class.
4. Cuts: no mean across a camera cut, nor for a model that is new, was hidden
   or was put elsewhere. Limits on distance and angle per step; the values are
   a guess to be tuned.

Menus, texts and films stay as they are.

**State the draw changes, to be frozen in the half picture (one flag, 12 functions)**

| Function | What it moves |
|---|---|
| `DogActor::vfunc12` | `m_unk460`, the turn `m_rot_y_aar`, the pose (`func_0010DF54`, with `m_time` in `func_00116130`), `nextStep()` |
| `func_00139B4C` | `stepShadowCount()` |
| `sceneDrawStrips` | life of the strips |
| `func_0018D1E8`, `func_0018D640`, `func_0018DAFC`, `func_0018E05C` | sprites of menus and bars: place, picture, colour, show and hide |
| `render__13MagLifeWindow…` | fade of text windows |
| `EffFog1__vfunc_08` | drift of fog |
| `func_00130A2C` | film grain: calls `rand()`, which also picks where foes walk (`TskMoveTypeGen.cpp`) |
| `render__18MagLifeMenuSpecial…`, `render__19MagLifeMenuSpecial2…` | test menus; the second also draws from the fights' numbers (`sSeed`) |

Found by following names; calls through vtables may hide more. Test 1 finds them.

**The loop (about 5 places):** draw, wait and send twice in `update`, with a
rate of 1 for each picture; and the readers of the low bit of `m_frame`, which
picks a buffer (`func_00181204`, `sceGsSwapDBuff`, `func_0018BEF8`, `theFrame`
of `func_0013BCC0`), need the picture's number. `m_frame` still counts steps.
i3d needs one more packet buffer.

**When a step is late, leave the half picture out:** the game keeps its speed.
In A a late step is slow motion.

**Against today's `smooth`:** that one pairs triangles of two finished pictures;
what it cannot pair or went too far does not move, and it needs OpenGL 3.3. B
has nothing to pair. On the PC that is the whole gain, so `smooth` can stay
until B looks better. B matters more on the Vita, where a native renderer has
no GS packets to pair.

**Order of work** (all under `ROR_ENHANCE`, matched code untouched): the log
below; the flag and its guards, drawing twice with the same data; camera and
cuts; world matrices; node matrices; leaving out late pictures; effects.

## What shows that nothing else changed

One log line per step: step, `m_vcount`, scene mode, camera; for each actor
position, rotation, motion and its time, blend step, life; the script's place;
`GamMan`'s timers; the three random states (`sSeed` of utlbtl.cpp, `rand()`,
`effRand()`). Floats as hex. Play one `--press @FILE`
with `--headless --fast` in both builds: a walk, a room change, a fight, a
dialogue, a cut scene, the item menu, a save.

- **Test 1:** drawing twice with the same data gives the same log, byte for
  byte. If not, the first line that differs names the step of a missing guard.
- **Test 2:** with half data the log is still the same, and each full picture is
  the old build's picture of that step (`--screenshots`).
- A can pass neither: step 2n against step n within a tolerance, and only until
  the first random number that matters; after that, by eye.

## PS Vita (after the PC)

Counts of work, not measured times.

| Per 1/30 s | Today | A | B, draw code twice | B, from a list |
|---|---|---|---|---|
| Tasks, AI, collision, poses | 1 | 2 | 1 | 1 |
| Mean of matrices | 0 | 0 | 1 | 1 |
| Draw code on the CPU | 1 | 2 | 2 | 1, and the list sent twice |
| Graphics chip | 1 | 2 | 2 | 2 |

A native renderer replaces `func_0021FE68` and can keep a list of what was drawn
(mesh, matrices, state). The half picture is that list with other matrices: the
draw code runs once and needs no guards. So keep B's matrices at that one door
from the start. Extra memory: 64 bytes per node.

Measure logic, draw code and chip per step there first. A needs all three to
fit in 1/60 s; B needs one logic and two pictures in 1/30 s. If two pictures do
not fit, the Vita stays at 30, and B does that by itself.

## Not known

- The mirror (`func_0013B870`) draws a model twice in one picture, so the kept
  copy needs the call's number. It also counts the blend twice per step there;
  that is the original's, leave it.
- Whether a held packet still points at data that the half picture changes.
