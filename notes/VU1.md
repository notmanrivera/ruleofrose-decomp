# What VU1's program computes

i3d has one VU1 program (1,729 pairs), and it does the transformation, the lights
and the fog of every model. Read from its listing, which `port/tools/vu_dis.py`
makes from your own ELF (never commit the listing). **The lights, the positions, the texture places, the colour, the fog and the strip are checked by numbers (`port/tests/vu1_lights.cpp`); cutting, shadow volumes and quads are read only.** "?" marks what is a guess. For a renderer of our own (VITA.md, step 6).

It is a list of small routines. Each packet in VU1's memory starts with the
address of a routine, its arguments follow, and the routine jumps to the next.
So what a renderer needs is which routines `func_00228CE8` and the functions it
calls put in the list, with their arguments.

**In the port these routines are C++ now** (`port/src/host/vu1.cpp`): the 15 the game was seen to
ask for, cutting included. For any other (shadow volumes, quads) the list goes on in the
interpreter from that routine. They give the same bits. A build with `-DROR_VU_CHECK=ON` runs both
for every program and compares all of VU1's memory and each packet: 1.1 million programs from three
saved games, none different. VIF1's thread takes half the time (1.55 to 0.80 s for 330,000 programs
on a PC).

**On a processor that does floats one by one** (ARM, see `host/simd.h`) most of them have a loop of
their own in the same file, for batches whose numbers are all finite and whose packet lies apart
from what it is made of; other batches take the loops above. First all the floats, then the whole
numbers four at a time. The test `arith` runs every routine on made-up models (`arith_vu1.cpp`) and
must give the same everywhere. To compare these loops with the program itself, on a PC and with the
game: `-DCMAKE_CXX_FLAGS="-m32 -DROR_PLAIN_SIMD" -DROR_VU_CHECK=ON`. The log names the routines that
the interpreter still does.

At a kick, memory may differ from the program's in one way. A strip that needs cutting (3DC and 3DE
with 1011.y's flag) is made in two steps by these loops, all of its floats first. The fans of its cut
triangles go out in between, so they find the strip's own packet half made where the program has made
it up to that corner and no further. Nobody sees that: `xgkick` copies the packet that it is given and
nothing else, and the strip is sent when it is whole. So the check compares each packet when it is
sent and all the memory at the end, and asks of every word that differs at a kick that it is part of a
packet sent later in the same program. It counts those kicks apart.

| Cortex-A9 cycles for a vertex, on paper (`llvm-mca`, a trace under qemu, everything in the cache) | before | now |
|---|---|---|
| VIF1's UNPACK, a quadword: words / four bytes / two halves / words with a mask | 94 / 102 / 104 / 115 | 13 / 25 / 23 / 36 |
| 015 positions | 87 | 60 |
| 039 four directional, 066 shine | 189, 213 | 132, 168 |
| 0C8 point, 19A spot | 192, 205 | 133, 185 |
| 389 texture by a matrix, 168 back sides | 82, 72 | 61, 53 |
| 3DC, 3DE strip | 424, 415 | 128, 121 |
| 3DC in a strip with 1 corner in 12 outside | 2093 | 773 |

## Two processors for one unit (`--ahead on`, off by default)

VU1's programs come one after the other, and each finds in VU1's memory what those before it left. On a PS Vita they are the
longest work of a vsync, and one thread's. With `--ahead on` a second thread, of the lowest priority, looks for a place some
6000 words further in the chain where new vertices begin (an UNPACK to 476), and goes on from there with a memory of its own
(`gif.cpp`: `Ahead`). That memory is VU1's when it was asked, with what the lists in between copy to its places
(`vu1_replay`): mostly the matrices and the material. Nobody knows yet that it is the right one. So each routine says what it
reads and writes (`VuTrack`), and when VU1's thread comes to that place, all that the other one read and had not written has to
be in the true memory bit for bit. Then its packets and its writes are taken over; if not, VU1's thread does the programs itself.
A routine that is not in `vu1.cpp`, or new program code, ends it.

`arith` runs each routine again with all that it does not name made anything else. `--target ahead` sends made-up chains with
and without, and `rorahead.vpk` does it on a Vita, with times. With the game, `--ahead check` does everything twice and says
`ahead: compared N times, M not the same`: M has to be 0; the line after it says which places spoiled most guesses, in quadwords. In the log: `time: ahead of VU1 each vsync: ...`, and once for each place,
`ahead: VU1's memory at Q was not as thought`, which costs time and nothing else.

## Its memory (addresses in quadwords)

| Place | What |
|---|---|
| 476 + i | positions, in the model's space, 80 at most |
| 556 + i | normals |
| 636 + i | the position transformed, before the division |
| 716 + i | the light of the vertex, summed by the routines |
| 796 + i | texture places made by a routine |
| 978-981 | the model's matrix (to the world) |
| 982-984, 985 | world to model, and its translation |
| 986-988 | the normals' matrix (to the world) |
| 989-991 | world to model for directions, and for the lights with a specular part or a cone |
| 994-997 | view and projection up to the screen |
| 998-1001 | the same up to the clipping space; 1002, 1003: scale and offset from there to the screen |
| 1010 | the model's bounding sphere, radius in w |
| 1011 | x: first vertex; y: below zero, draw with clipping; w: how many |
| 1012 | the GIF tag of the strip |
| 1013, 1014 | colour's factor and the light added to all |
| 1015 | the four numbers of the shine, `p` below |
| 1016 | z, w: fog |
| 1017 | direction to the eye, one for the whole model |
| 1018 | where the texture places (x), colours (y) and indices (z) of the strip lie; w: how many |

## The lights

`N` the normal, `P` the vertex, `L` the unit vector from it to the light, `d` its
distance, `V` 1017, `H = normalize(L + V)`, `C` the light's colour. All sum into
`light`, which 15E sets to zero.

    p(s) = max(0, a s + b s^2 + c s^4 + e s^8)      (a, b, c, e) = 1015

| Entry | Light | Adds |
|---|---|---|
| 039 | four directional at once (their directions as columns) | the sum of `C max(0, N.L)` |
| 066 | the same, shine | the sum of `C p(N.H)`; the CPU gives the four `H` |
| 0C8 | point | `C max(0, N.L) / d` |
| 108 | point, shine | `C p(N.H) / d` |
| 19A | spot; does nothing if the bounding sphere is out of the cone | `C max(0, N.L) k / d`, with `k = clamp((L.D - x) y, 0, 1)` |
| 212 | spot, shine | `C p(k N.H) / d`: the cone goes into the polynomial |
| 2BC | hemisphere: two colours and a direction | `C1 t + C2 (1 - t)`, `t = 0.5 + 0.5 N.D` |
| 2E4 | by distance only | `C clamp(x d^2 + y d + z, 0, w)` |

`port/tests/vu1_lights.cpp` runs the program itself on made-up vertices, and the
largest difference is in the seventh digit. The spot light (19A) reads Q twelve
cycles after its RSQRT, one before the new one comes: it wants the vertex
before's. So the unit's stalls have to be counted by element, as the PS2 does;
by whole registers each vertex got the distance of the next.

The fall with distance is `1/d`, not its square, and there is no limit in range
in the program: the CPU decides which lights a model gets.

## The colour and the fog

    colour = clamp(vertexColour * 1013 * (light + 1014), 0, 255)       all four; light.w is 0
    fog    = clamp(1016.z + 1016.w / w, 0, 255)       w: of the position in 636
    place  = position.xyz / w
    texture = (s, t, q) / w       q: the third number of the texture place, 1 as a rule

`vertexColour` is the strip's, first changed by 0B6 (`colour * A + B`) when the
material asks. The GS mixes the fog with its fog colour. The
light is by vertex, and the GS interpolates the colour after the clamp: a shader
that does the same by vertex gives the same picture, one by pixel does not.

## The strip that goes to the GS (3DC, 3DE)

A tag, then four quadwords for each vertex: FOG, ST (with Q), RGBAQ, XYZ2. Place and fog
have four bits of fraction, the colour none; all are cut, not rounded. The tag is the
number of vertices and EOP, the word of the entry's argument (y), and 1012.zw. For
vertex `j` of the strip the texture place and the colour are the `j`th; the position,
the light and 796's texture place are those of the index `j`. Bit 15 of the index is
the GS's "do not draw", and goes with it. 1023.z and .w are the two packets, in turns.

With 1011.y below zero 636 holds the clipping space's position, and the place is
`(1002 * position + 1003 * w) / w`: the same when nothing is cut.

## The rest

| Entry | What |
|---|---|
| 015 | positions: 476 to 636 through the model's and the view's matrices; also sets the light to zero |
| 3DC, 3DE | draws a strip, with the strip's texture places or with those at 796. With clipping: 488 and 4CE, and 514 cuts a triangle by the six planes into a fan |
| 389 | the strip's texture places times a matrix, in their place |
| 0B6 | the strip's colours, `colour * A + B`, in their place |
| 320, 321 | texture places `M a` from the normal (320) or the position (321), both in the world; `M` lies at the entry's second number |
| 398, 39B | the same **added** to 796's, both with their divisor: `(a.x t.z + t.x a.z, a.y t.z + t.y a.z, a.z t.z)`, `a` the new one, `t` 796's |
| 34D | texture places `(0.5 + 0.5 N.D, 0.5 + 0.5 N.L)`, `L` to a point |
| 3CA | moves positions along the normal, scaled per axis |
| 62C, 654 | shadow volumes: pushes the vertices that face away from a direction (62C) or a point (654) |
| 168 | marks the strip's triangles that face away, not to be drawn. It also reads the two quadwords after the corners, whatever they hold, and nothing comes of it |
| 690 | the same on the screen, and writes the result in the strip's colours (?: shadow volumes, front and back) |
| 712, 780 | one quad with its corners from a matrix (712: effects) or given (780) |
| 190 | copies values to VU1's memory: how the CPU sets the places above |
| 009, 00A, 010 | ends of a list; send a packet that is ready |

There is no skinning here: the CPU does it (`func_00225670`, `func_00225AF0`) and
the positions arrive already moved. A renderer can start from those.

## What the game really asks for

Counted while the port played five places from saved games (2.6 million programs), by the
routines each list went through:

| Share of the programs | List | What |
|---|---|---|
| 43.7 % | 190, 00E, then 168, 389 or both, 3DC (or 3DE) | draw a strip; 1.5 % of all programs cut triangles on the way |
| 25.9 % | 011, 00A, some with 190 or 15E between | send a packet that is ready, set places |
| 12.2 % | 190, 015 | the positions of a group of vertices |
| 8.8 % | 190 | set places |
| 8.8 % | 0C8, 039, 19A, 066 | lights: point 4.7, directional 3.8, spot 0.3, directional with shine 0.02 |
| 0.4 % | 321 | texture places from the position |
| 0.3 % | 712 | a quad of an effect |

Never seen there: 108, 212, 2BC, 2E4, 0B6, 320, 34D, 398, 39B, 3CA, 780 and the shadow volumes. So a
renderer can start with positions, four lights, the strip with its texture matrix, fog and the quad;
the rest can stop with a message until a place asks for it. Not covered: menus, films, fights
with every enemy, and most rooms.
