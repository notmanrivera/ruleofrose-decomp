# Faults of the original game

Found while decompiling and while playing the PC port. The matching source
keeps them all; the port keeps them too, unless one crashes it. This is the
list to start from when the game fixes begin.

| Where | What happens | In the port |
|---|---|---|
| `src/unk/001D3B44.cpp`, `gamAfterEvent` | An item without a pick-up flag has flag -1, and picking it up writes outside the flag table (the group photo in the Filth Room). Harmless on the PS2, where the address exists. | Fixed under `AVOID_UB`; it crashed. |
| `src/mag/magscenecamera.cpp`, `sceneUpdateCameraPath` | The score of a camera whose view is blocked is changed by `score -= -1000000.0f`: it goes up, where the lines above it take points away. Probably a sign error, but it never runs: the four calls in the game pass 0 for the flag that asks for this test. | Kept, harmless |
| `src/snd/rxmpeg.cpp`, the stream of a movie | The status of the sound is compared with `== 8` and `!= 8` in two places and tested as bits (`& 4`) in a third. Suspicious, not proven wrong. | Kept |
| Glow of the candles and lamps | Each glow writes depth over its whole square wherever its texture's alpha is not zero after fading. A glow behind it, drawn later, is then cut along a straight line. Seen at the altar in the attic, with the camera over Jennifer. Read from the list of what the GS draws; not compared with a real PS2. | Kept; `--improve glows` cures it |
| Inventory, the box with the actions | The cursor starts on "Find" even when that is greyed out, and the highlight is hard to see. | Kept |
| `src/unk/001BE2CC.cpp`, `FntCanvas::getGlyphWidth` | The offset into the width table is cut to 8 bits, so every glyph from number 128 on (all the two-byte ones) gets the width of another letter: the text after a ○ or □ of the button hints starts too close to it. | Kept in English; right in the other languages |

## Hard or tiresome by design

Not faults: things that made playing it harder than it needs to be, noted
while playing the port from start to end. Raw material for the talk about
improvements; each would be an option that can be switched off.

| Where | What it is like |
|---|---|
| Combat, all of it | A swing takes about a second and cannot be broken off; short weapons barely reach; there is no dodge, so the only defence is to walk away. |
| Falls | Jennifer takes very long to get up and can be struck again at once, or pinned between foes and a railing. |
| The Goat Sisters' room (two foes with long lunges) | Lunges reach farther than any weapon of the chapter; hitting one leaves her open to the other. |
| The Mermaid Princess (`src/unk/ClrMain.cpp`) | 12000 life at about 340 a hit with the chapter's best weapon. She hangs out of reach for most of the fight, comes down on Jennifer for 345, and is open for some seconds only; about 35 hits and 20 minutes. Half of her places are drawn at random over the whole room, others behind the bed where nobody can reach her. |
| Brown in the boss rooms | He is knocked out early and does nothing for the rest of the fight. |
| Inventory | 12 places, and the notes of each quest take some of them for the whole chapter; "Inventory full" at a quest item forces a drop. |
| Weapons | Put away at the start of every chapter without a word. |
| Areas | Long walks through the same corridors, with a door's loading each time. |
| Rooms | Going out and in again puts every foe back, the dead ones too, at full life and at their first places. |
| Sector 12 and Passenger Hallway 2 (blackout) | Three pigs of 1800 life in corridors 110-135 units wide; there is no room to pass, and nothing tells which doors are locked from the other side. |
| Central Stairways (three fights) | The way out is fenced off with 3, 4 and 5 foes inside; one hugs her legs while the others strike (up to 290 a blow), and the fight starts with her already held. |
| Boys' dormitory of the Funeral chapter | Eight rabbits and a rat at once, though only the rat has to be beaten; nothing in the game says so. |
| Things the story hands over | Gregory's Gun, the October Ticket and even the Four-Leaf Key after the credits stop at "inventory is full" and ask to drop something. |
| "Drop" | Four presses down to reach it, and then its question starts on "No". |
| The path outside the gate (last chapter) | The way to the shed starts behind a fence that hides the gap; it is easy to run past it to the end of the road. |

- **A chapter that ends while armed foes live.** `~EmyMain`
  (`src/emy/emy_main.cpp`) takes the foe's weapon off by its number, but the
  weapon may have been deleted just before it; the number is then -1, its
  ASSERT fails and `attachActor` writes to the actor before the first. It
  can happen when she dies in a fight. The port leaves the call out
  (`AVOID_UB`).
- **The revolver looks random.** Read from `maglifepcbtl.cpp` and
  `TskDamage.cpp`: each shot turns up to 10 degrees to either side at
  random, whatever the aim. Everyone on the line within 800 units is
  taken nearest first; the first is always hit, and
  `multiplier[enemy class] * (800 - distance) / 800` is the chance that
  the bullet goes on to the next one (it is not a chance to hit).
  Multipliers, classes 0-11: 0.3 0.7 0.5 0.2 0.5 0.7 1 1 1 1 1 0.5.
  Damage: power * factor[attack] / 100 * weapon multiplier + weapon
  bonus - defence, the defence taken at 90-110 % at random. Measured on a
  pig: 412 from 430 units, 416 from 220, so distance does not change it.
