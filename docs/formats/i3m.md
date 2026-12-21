# i3d animations (`I3D_I3M`)

Skeletal animations of the i3d middleware (`src/mw/i3d.cpp`; also in Ape
Escape 3). On the US disc there are 14,295 of them, all inside RPK packs:
13,793 in `DATA/CH/CHARA.RPK` (`<kind>/<char>/<char>.MOT/<motion>`), 226 in
`DATA/CH/PC/PC/MOTIONPK.RPK`, and the rest in the picture-book menu packs
`DATA/MNURPK/MNUPBOOK/*.RPK` (`*.i3s`). No public description existed.

The engine code that reads them is decompiled in `src/mw/i3d.cpp`, and is the
evidence for every field below:

- `func_0022B4B8`: magic;
- `func_0022B500`: version;
- `func_0022B518` / `func_0022B5F8`: offsets to pointers and back;
- `func_00230380`: binary search for the key;
- `func_00230160`: blend weight;
- `func_0022F8D0` (asm): one key to translation, rotation and scale;
- `func_0022E958`: the length.

`I3mRoot` and `I3mNode` are in `src/mw/i3ditem.h`. `tools/i3m.py` asserts all
of it on every animation of the disc (4.27 million keys):

    tools/.venv/Scripts/python.exe tools/i3m.py build/disc_files/DATA/CH/CHARA.RPK
    tools/.venv/Scripts/python.exe tools/i3m.py build/disc_files/DATA/CH/PC/PC/MOTIONPK.RPK --dump pc_sude_atk

Little-endian. Offsets are from the start of the file; `func_0022B518`
turns them into pointers in place and sets +0x16 to 0.

## Header (0x70 bytes)

| Offset | Type | Field (`I3mRoot`) | Meaning |
|---|---|---|---|
| 0x00 | char[8] | | `"I3D_I3M\0"` |
| 0x08 | u32 | `m_version` | 0x20001 (the loader refuses anything else) |
| 0x0C | u32 | | size; the pack may pad the member past it |
| 0x10 | u16 | `m_unk10` | encoding flags (below); 0x1F in every file |
| 0x12 | u16 | `m_unk12` | 4 in every file (the key stride) |
| 0x14 | u16 | `m_nodeCount` | number of tracks |
| 0x16 | u16 | `m_unk16` | 1 = offsets, 0 = fixed up to pointers |
| 0x18 | f32 | `m_unk18` | length in seconds: the time of the last key (1/60 for a one-key pose) |
| 0x1C | u32 | `m_nodes` | offset of the track table, always 0x70 |
| 0x20 | u32 | `m_unk20` | offset of the float vector table (16 bytes per entry) |
| 0x24 | u32 | `m_unk24` | offset of the time table (f32), to the end of the file |
| 0x28 | u32 | `m_unk28` | offset of the packed vector table (8 bytes per entry) |
| 0x2C | u32 | | 0 |
| 0x30 | f32[4] | | translation scale |
| 0x40 | f32[4] | | translation centre |
| 0x50 | f32[4] | | scale scale |
| 0x60 | f32[4] | | scale centre |

On the disc +0x20 and +0x28 are always equal: with flags 0x1F only the packed
table is used. An empty animation (no tracks) has -1e38 in the scales.

## Tracks (`I3mNode`, 12 bytes each, `m_nodeCount` of them)

| Offset | Type | Meaning |
|---|---|---|
| +0x00 | u32 | offset of the bone name (NUL-terminated; 3ds Max Biped names such as `Bip01 L Thigh`) |
| +0x04 | u16 | key stride in u16 (the low byte is used): 4 |
| +0x06 | u16 | number of keys |
| +0x08 | u32 | offset of the first key |

Then come the names, then the keys of every track, then the packed vectors,
then the times.

## Keys (4 × u16)

| Word | Meaning |
|---|---|
| 0 | index of the key's time in the time table |
| 1 | index of 1 / (next key's time − this key's time) in the time table; 0.0 for the last key |
| 2 | index of the translation |
| 3 | index of the rotation |
| (4) | index of the scale (only when flag 0x02 is clear and the stride allows it; never on the disc) |

A track's keys are in time order. `func_00230380` binary-searches the key
whose time span holds *t*. `func_00230160` takes the weight
`w = 1 − (t − time) × rate`, clamped at 0. At `w = 1` it uses the key as
is; otherwise it blends with the next key (`func_0022FD58`).

## Values (`func_0022F8D0`)

A packed vector is four s16, read as v / 32768 (`vitof15`). The flags in
+0x10 select:

| Flag | Set | Clear |
|---|---|---|
| 0x08 translation | centre(+0x40) + packed × scale(+0x30) | float vector |
| 0x01 rotation | packed (a quaternion x, y, z, w) | float vector |
| 0x02 scale | (1, 1, 1, 1), no index | flag 0x10: centre(+0x60) + packed × scale(+0x50); else float vector |

On the disc, every quaternion decodes to length 1 within 0.0001. Times are
seconds, at multiples of 1/60.

## Open

- Flags 0x04 (`func_00230160` checks it when blending channels `0x222`) and the blend itself (`func_0022FD58`, asm).
- The `.i3s` members of the picture-book packs are the same format; why they have their own extension is not known.
