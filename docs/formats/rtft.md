# Bitmap fonts (`RTFT`: `fnt16US.bin`, `fnt20US.bin`)

The menu fonts live inside the menu packs (`DATA/MNURPK/*.RPK`, each carries
`fnt16US.bin` and `fnt20US.bin`; `docs/formats/rpk.md`). The client is
`FntCanvas` (`src/utl/fntcanvas.h`, code in `src/unk/001BE2CC.cpp`): its
init `fntSetFont` reads the header, `fntFindGlyph` maps a character to a
glyph, `FntCanvas::getGlyphWidth` and `fntGetGlyphLeft` read the metrics.
Field names are `FntDataHdr`'s.

    tools/.venv/Scripts/python.exe tools/rpk.py build/disc_files/DATA/MNURPK/MNUSVLD.RPK --find fnt --out build/disc_files/fnt
    tools/.venv/Scripts/python.exe tools/rtft.py build/disc_files/fnt/fnt16US.bin --show "Rose あ"
    tools/.venv/Scripts/python.exe tools/rtft.py build/disc_files/fnt/fnt16US.bin --png build/fnt16.png

(`tools/disc_extract.py <iso> '*.RPK'` extracts the packs first; `tools/rtft.py`
reads the Shift-JIS ranges from `disc/SLUS_214.48`.)

Little-endian. Only `fnt16US.bin` is loaded by the US executable
(`"fnt16US.bin"` is its only font name: `mnu/mnusvld`, `unk/MnuDiary`,
`unk/001A6830`); everything below is checked on it.

## Header (0x24 bytes, `FntDataHdr`)

| Offset | Type | Field | `fnt16US.bin` |
|---|---|---|---|
| 0x00 | 4 | magic `RTFT` | |
| 0x04 | u32 | file size | 0x25F2C |
| 0x08 | u32 | `m_flags` | 0x03003031 |
| 0x0C | u16 | `m_glyphCount`: all glyphs | 4,560 |
| 0x0E | u8 | `m_cellW` | 16 |
| 0x0F | u8 | `m_cellH` | 16 |
| 0x10 | u8 | `m_bpp` | 1 |
| 0x11 | 3 | padding | |
| 0x14 | s32 | `m_codeTblOff` | 0x40 |
| 0x18 | s32 | `m_unk18` | 0 |
| 0x1C | s32 | `m_metricTblOff` (0 = no metrics, fixed width) | 0x23B88 |
| 0x20 | s32 | `m_bmpTblOff` | 0x184 |

The three table offsets count from file offset 4 (the init adds `fnt + 4`).

## Glyph numbering

`m_flags`' top byte selects full-width blocks that are not in the code table:
bit 1 (0x02) a block of 0x1130 glyphs, bit 2 (0x04) one of 0xDE0 more; the
init subtracts them from `m_glyphCount`, leaving the code-table glyphs (160
in `fnt16US.bin`: bit 1 is set, bit 2 is not).

- A code ≤ 0x813F (or any code when neither bit is set) is looked up in the
  code table: `m_glyphCount` sorted u16 character codes (`bsearch`); the
  glyph is its position. `fnt16US.bin` covers 0x20..0xDF: ASCII and the
  half-width katakana range.
- A larger code is Shift-JIS and goes through a table in the executable, not
  the font: `D_002B8DE8` (`fntSjisToGlyph`), 8-byte entries `u16 start`,
  `u16 ?`, `u16 count`, `u16 ?`, from entry 1 to a zero start. The glyph is
  the code-table count + the glyphs of the earlier ranges + (code − start).
  The US table has 43 ranges, 0x1F10 codes in all: exactly the 0x1130 +
  0xDE0 of the two blocks. So `fnt16US.bin` draws the first 0x1130 of them
  (kana and the first kanji); a code past that has no glyph (e.g. 薔, 0xE70C).

## Tables

- Code table (`m_codeTblOff`): u16 per code-table glyph, sorted.
- Bitmaps (`m_bmpTblOff`): `m_glyphCount` glyphs, each `m_cellH` rows of
  ⌈`m_cellW` × `m_bpp` / 8⌉ bytes (the init's `m_rowBytes`, `m_glyphBytes`),
  most significant bit = leftmost pixel. 32 bytes per glyph here.
- Metrics (`m_metricTblOff`): 2 bytes per glyph, `u8` left offset and `u8`
  width (`fntGetGlyphLeft` reads the first, `getGlyphWidth` the second):
  'I' 5, 'W' 15, space 8. `getGlyphWidth` as matched indexes it with
  `(n * 2 + 1) & 0xFF`, i.e. only the first 128 glyphs' widths are reached
  through it.

In `fnt16US.bin` the tables lie back to back: header, code table, bitmaps,
metrics, end of file.

## `fnt20US.bin` (unused)

Same header layout and flags, 20×20, 4,560 glyphs, but the US executable
never names it, and it does not read like `fnt16US.bin`: its bitmaps draw
correctly from one byte after `m_bmpTblOff` (`tools/rtft.py --skew 1`), its
`m_metricTblOff` is odd (0x43105) and no nearby offset yields sensible
widths. Left open.

## Open

- `m_flags`' low bytes (0x003031) and `m_unk18`.
- The two unknown halves of the Shift-JIS range entries.
- `fnt20US.bin`'s layout (above).
