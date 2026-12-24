# Faults of the original game

Found while decompiling and while playing the PC port. The matching source
keeps them all; the port keeps them too, unless one crashes it. This is the
list to start from when the game fixes begin.

| Where | What happens | In the port |
|---|---|---|
| `src/unk/001D3B44.cpp`, `func_001D4540` | An item without a pick-up flag has flag -1, and picking it up writes outside the flag table (the group photo in the Filth Room). Harmless on the PS2, where the address exists. | Fixed under `AVOID_UB`; it crashed. |
| `src/mag/magscenecamera.cpp`, `func_0013D8F8` | The score of a camera whose view is blocked is changed by `score -= -1000000.0f`: it goes up, where the lines above it take points away. Probably a sign error: blocked cameras would be preferred. | Kept |
| `src/snd/rxmpeg.cpp`, the stream of a movie | The status of the sound is compared with `== 8` and `!= 8` in two places and tested as bits (`& 4`) in a third. Suspicious, not proven wrong. | Kept |
| Glow of the candles and lamps | Each glow writes depth over its whole square wherever its texture's alpha is not zero after fading. A glow behind it, drawn later, is then cut along a straight line. Seen at the altar in the attic, with the camera over Jennifer. Read from the list of what the GS draws; not compared with a real PS2. | Kept |
| Inventory, the box with the actions | The cursor starts on "Find" even when that is greyed out, and the highlight is hard to see. | Kept |
| `src/unk/001BE2CC.cpp`, `FntCanvas::getGlyphWidth` | The offset into the width table is cut to 8 bits, so every glyph from number 128 on (all the two-byte ones) gets the width of another letter. The ○ and □ of the button hints are taken as 3 to 8 dots wide, and the space after them erases their right half ("Press the ○ button" in Brown's tutorial). | Kept |
