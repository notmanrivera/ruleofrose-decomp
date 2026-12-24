# Sound effect banks (`XVAB`, `DATA/SND/XV/*.SE`)

`DATA/SND/XV` holds 36 sound effect banks (`0000.SE` .. `6408.SE`) and
`G000_TBL.BIN`; each area pack carries more of them (`docs/formats/ara.md`,
its sound pack). The client is the RX library's `rxSndXVabOpen`
(`rx/sndformat`, still asm). No public reader existed before this note:
vgmstream lists XVAB as unsupported.

What the volumes, the tuning and the events mean was read from the disc's
sound module (`RXSNDDRV.IRX`), which plays them.

Everything below holds on all 36 banks of the US disc (SLUS-21448), checked by
`tools/xvab.py` (each statement is an assertion there). Field names in
*italics* are ours, inferred from the values; the rest is structure.

    tools/.venv/Scripts/python.exe tools/xvab.py build/disc_files/DATA/SND/XV/*.SE        # check
    tools/.venv/Scripts/python.exe tools/xvab.py <bank> --dump                           # tables
    tools/.venv/Scripts/python.exe tools/xvab.py <bank> --wav <dir>                      # samples
    (tools/disc_extract.py <iso> 'DATA/SND/XV/*' extracts them first)

Little-endian. All offsets are absolute (from the start of the file).

## Layout

| Offset | Size | Field |
|---|---|---|
| 0x00 | 4 | magic `XVAB` |
| 0x04 | u16 | version, 0x0101 on every bank |
| 0x06 | u16 | 0 |
| 0x08 | u32 | header size: the chunks end here |
| 0x0C | ... | 11 chunks, always in this order, each `tag[4]`, `u32 size`, `size` bytes |
| header size, rounded up to 16 | ... | the sample body: SPU2-ADPCM, to the end of the file |

Chunk order: `HEAD TGIF TGPG TGSP SEIF SEGP SERQ SESQ VELT PANT LFOT`.
The `TG*` chunks are the instrument side (tones and their samples), the
`SE*` chunks the sound effects that play them, and the three tables at the
end the shared curves.

## `HEAD` (0x1C bytes)

| Offset | Field |
|---|---|
| +0x00 | *unknown*: 0x100 on every bank |
| +0x04 | body size: exactly the bytes from the rounded-up header to the end of the file |
| +0x08 | offset of `TGIF`'s data |
| +0x0C | offset of `SEIF`'s data |
| +0x10 | offset of `VELT`'s data |
| +0x14 | offset of `PANT`'s data |
| +0x18 | offset of `LFOT`'s data |

## Tones: `TGIF`, `TGPG`, `TGSP`

- `TGIF`: `u32 count`, then `count` offsets of tone groups (in `TGPG`).
- `TGPG`, one 8-byte record per group: `u8 1`, `u8 0x20` (both constant),
  `u16 count`, `u32 offset` of the group's first tone (in `TGSP`).
- `TGSP`: the tones, 36 bytes each, the groups back to back; the chunk holds
  exactly the tones the groups name.

A tone (36 bytes):

| Offset | Size | Field |
|---|---|---|
| +0x00 | u8, u8, u16 | 1, 0x0A, 0 on every tone |
| +0x04 | u8 | *lowest key* |
| +0x05 | u8 | *highest key* (≥ the lowest) |
| +0x06 | u8 | *root key* |
| +0x07 | u8 | *fine tune*, in 1/128 of a semitone, added to the note |
| +0x08 | u16 | 0 |
| +0x0A | s8 | *left volume* (0x64 typical) |
| +0x0B | s8 | *right volume* (0x64 typical) |
| +0x0C | u16 | SPU pitch at the root key: 0x1000 = 48,000 Hz; 0x0EB3 = 44,100 Hz on bank 0000 |
| +0x0E | u16 | 0 |
| +0x10 | u16, u16 | SPU2 ADSR1 / ADSR2 (e.g. 0x80FF / 0x5FC0) |
| +0x14 | u32 | sample offset in the body, a multiple of 16 (an ADPCM frame) |
| +0x18 | 12 | *unknown*: `7F 7F 7F 00 00 0C 80 80 80 0C 0C 00` on bank 0000 |

Several tones may share one sample. A sample runs from its offset to the
first frame whose flag byte (second byte of the 16-byte frame) has bit 0
(end) set; the frames are standard SPU2-ADPCM (`tools/xvab.py --wav`
decodes them).

## Sound effects: `SEIF`, `SEGP`, `SERQ`, `SESQ`

- `SEIF`: `u32 count`, then `count` offsets of effect groups (in `SEGP`).
  The count is the bank number / 100 + 1 and only the last group has
  effects: bank `64xx` has 65 groups, the 65th (index 64) holds its effects,
  so an effect is addressed by (bank number / 100, index).
- `SEGP`, per group: `u32 count`, then `count` offsets of requests (in `SERQ`).
- `SERQ`, 8 bytes per effect: `u8` *left volume*, `u8` *right volume*
  (0x80 = full), `u16` *flags* (0 on the disc; the low 10 bits are the tempo in
  ticks per second, 0 meaning 60; 0x1000 / 0x2000 negate the left / right
  side), `u32` offset of its sequence (in `SESQ`).
- `SESQ`: the sequences, back to back. A sequence is a list of events, each
  an opcode, its arguments and a *delta time* (the ticks to wait before the
  next event), ended by a `0x00` byte. Note ids, tracks and delta times are
  variable-length numbers (one byte below 0x80). The low 6 bits of the opcode
  say what to do; bit 0x40 makes it act on every playing effect, not only on
  its own. The module knows 0 (end), 1 / 2 (loop start / end), 4, 5 and 6;
  three opcodes occur on the disc:

| Opcode | Length | Arguments |
|---|---|---|
| 0x04 | 7 | note on: *note id*, *track*, *tone group*, *key*, *velocity*, *delta time* |
| 0x44 | 7 | the same, with bit 0x40 |
| 0x45 | 3 | note off (release) in every effect: *note id*, *delta time* |

(0x06 would be the note off that cuts the sound at once.)

Example (bank 1100, effect 11.0): `04 2F 2F 00 2F 65 00 | 44 2D 2D 00 2D 65 00 | 00`
plays tone 0x2F and tone 0x2D together.

## Tables: `VELT`, `PANT`, `LFOT`

- `VELT`: `u32 count` (1), then 128 bytes per table: the velocity curve
  (identity, 0..127, on bank 0000).
- `PANT`: `u32 count` (1), then 256 bytes: the pan curve (0x80 throughout on
  bank 0000).
- `LFOT`: `u32 count` (0 on bank 0000): LFO tables.

## Open

- The 12 *unknown* bytes at the end of a tone, `HEAD`'s first word and
  `TGPG`'s two constant bytes: they will read off once `rx/sndformat`
  (`rxSndXVabOpen`) and the voice code that uses the tones are decompiled.
- `G000_TBL.BIN` (next to the banks) is not covered here.
