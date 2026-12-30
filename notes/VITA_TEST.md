# Trying the game on a PS Vita

For whoever has the console. No programming is needed. Allow half an hour, most of it
for copying the disc.

**Nobody has seen this run on a real PS Vita yet.** It runs in an emulator (Vita3K) up to the
game's first films. So the first try may well fail, and that is useful: the program
writes down how far it got. What this page says about the console itself and was not seen by us has a **(G)**,
for "guess".

It will be **slow**, much slower than the real game, and the sound will break up. Speed is not
what this try is about. The question is only: does a picture of the game appear?

## What you need

- A PS Vita that already runs homebrew, with the program **VitaShell** on it. If yours does not, stop here and
  say so: that comes first and this page does not cover it.
- **3.5 GB** free on its memory card.
- **`rorpc.vpk`**: the program, some 3 MB. It holds nothing of the game.
- **Your own disc's image**: the `.iso` of the American Rule of Rose (SLUS-21448). It is the same file that
  the PC version uses. Do not send it to anyone, and do not take it from anyone.
- The cable to a computer, or Wi-Fi.

## Copy two files

1. On the Vita, open VitaShell. Press **SELECT**. It joins the computer by cable, or shows an address for an
   FTP program, as its settings say **(G)**.
2. On the computer, open the Vita's memory card (`ux0:`). Go into the folder **`data`** and make a folder in it
   called **`ruleofrose`**, all in small letters.
3. Copy your **`.iso`** into `ruleofrose`. Its name does not matter. It takes a while: 3.4 GB.
4. Copy **`rorpc.vpk`** to `data`, beside that folder.
5. Leave the USB or FTP screen on the Vita. In VitaShell go to `ux0:`, `data`, put the mark on
   `rorpc.vpk` and press **X** to install it. Say yes.

You should now have:

```
ux0:data/rorpc.vpk
ux0:data/ruleofrose/anything.iso
```

On the Vita's home screen there is a new bubble, **Rule of Rose (port)**, with a rose.

## Start it

Close other games first. Open the bubble and press nothing. This should happen, in this order:

| | What you see | How long |
|---|---|---|
| 1 | A dark green screen with the title "Rule of Rose" and lines that say `step 1 of 13`, `step 2 of 13`... up to 10 | seconds, maybe a minute (G) |
| 2 | Black, then "Now Loading" with a small figure, bottom right | up to some minutes (G) |
| 3 | The first films and names of companies, slow | minutes |
| 4 | The title | **START** skips a film |

If you get to 2, **it works**: that is what this try was for. Take a photo of the screen. Go on if you like.

**How long to wait.** Give it **ten minutes** before you decide that it has stopped. The console stays awake by itself.
To leave, press the **PS** button and close the bubble's page. Nothing on the console can be harmed by closing it.

## The buttons

As on the PS2. The Vita lacks four of them, and they are places to touch:

| | On the screen, in a corner | On the panel behind, with `both` |
|---|---|---|
| **L2**, **R2** (the camera) | above, left and right | upper half, left and right |
| **L3**, **R3** (not used unless you turn on improvements) | below, left and right | lower half, left and right |

Hold the finger there as you would hold the button. The panel behind has them only with `--touch-buttons both` in `options.txt`
(see below): the hands that hold the console touch it all the time, and the camera then changes by itself.
Both lower corners of the screen, touched at the same moment, open the menu of the improvements.

## If something else happens

| What you see | What it means | What to do |
|---|---|---|
| "There is no disc image..." | The `.iso` is not in `ux0:data/ruleofrose`, or its name does not end in `.iso` | Copy it there. **X** looks again |
| "The disc image cannot be used" | It says why: another edition, compressed, or the copy was cut short | Copy it again, or use the right disc's |
| "There are several images" | More than one good `.iso` | Choose with up and down, then **X** |
| "Rule of Rose stopped" | The program met a problem, and the screen says which | Take a photo. Send `messages.txt` |
| The green screen stays at a step | It stopped there | Take a photo: the last number matters. After ten minutes close it. Send `messages.txt` |
| An error of the console's own, such as `C2-12828-1` **(G)** | The program broke | Send `messages.txt` **and** the dump (below) |
| Black for more than ten minutes | Not known yet; the file knows | Send `messages.txt` |
| The bubble closes at once, and there is no `messages.txt` | It never began | Say so, and send the dump if there is one |
| VitaShell does not install the `.vpk` | The package is at fault | Send the error's number |

## What to send back

1. **`ux0:data/ruleofrose/messages.txt`**. Always, also when it worked. It is a text of a few pages. Copy it with VitaShell,
   the same way as before. The program keeps the last five: `messages.txt` is the newest try, `messages-1.txt` the one
   before, up to `messages-4.txt`.
2. A **photo** of the screen where it stopped.
3. After a console error: the newest file in **`ux0:data`** whose name ends in **`.psp2dmp`**. It is a copy of the program's memory. As
   the game's data is in that memory, send it **only to the person who builds the program**, never to a public place.
4. Which Vita it is (the first, the Slim, or a PS TV) and its system version (Settings, System, System Information).

`messages.txt` holds nothing of yours: the names of the `.iso` files in that folder, what the program did, and when
it was built.

## More tries, if you feel like it

Make a text file called **`options.txt`** in `ruleofrose`, with one of these in it. Send `messages.txt` after each.

| In `options.txt` | When |
|---|---|
| `--no-gl` | The steps go by and then the screen stays black. It shows the picture another way, even slower |
| `--touch-buttons both` | You want L2, R2, L3 and R3 on the panel behind, too |
| `--draw-threads 1` | It breaks after the first pictures. It uses less of the console at once |
| `--tour` | You want the console to go through the rooms alone and measure each (`tour.txt`). It does not touch your saves. Take the line out to play |
| `--sample`, or `--sample=vu1,gs` | Never by itself, only to help: every minute `messages.txt` says which 30 of the game's functions took the most time (`sampler:`) |

Delete `options.txt` afterwards.

## Taking it away

Hold a finger on the bubble and delete it. In VitaShell delete the folder `ux0:data/ruleofrose` and `ux0:data/rorpc.vpk`.

---

## For the person who builds it

**Keep the file `rorpc` that the build leaves beside each `rorpc.vpk` you give away.** It holds the names and lines; without it
the addresses below mean nothing. `messages.txt` begins with the build's date and time, and `vita_where.py` refuses
the wrong one.

The steps in `messages.txt`, each on the card before the next begins (`kSteps`, `port/src/host/start.cpp`):

| Last step | What did not finish |
|---|---|
| none, no file | the package or its start: heap, a constructor, or the folder could not be made |
| 1 | `options.txt`, or looking for the disc |
| 2 | the PS2's memory: is it where the program can use it? |
| 3 | reading `SLUS_214.48` from the image |
| 4 | correcting its pointers |
| 5 | opening the disc |
| 6 | SDL's window: the graphics library |
| 7 | SDL's sound |
| 8 | the stack for the game, or the improvements |
| 9 | the game's own constructors |
| 10 | the game's `main` before its first vsync |
| 11 | the first picture: the software GS and its threads |
| 12 | the game shows one flat colour |
| 13 | nothing: it works. What follows is the game |

After step 8 a line `pulse:` comes at 10, 20 and 30 seconds and then each minute, with the speed; when no vsync came it names the last stubs called
instead, up to three times. `room:` gives the memory in use and the depth of each stack against its size. The most that
the heap and the large blocks ever took should stand still after some minutes.

**An address in the messages:**

```sh
port/tools/vita_where.py build/port-vita/rorpc messages.txt
```

**A dump** (`.psp2dmp`), with [vita-parse-core](https://github.com/xyzz/vita-parse-core), which is not part of this
project (it names no licence):

```sh
python3 main.py FILE.psp2dmp build/port-vita/rorpc
```

It wants the same file `rorpc`, neither the `.velf` nor `eboot.bin`, and names the thread that broke, where, and its stack. For
an address that it writes as `NAME@1 + 0x1ABCD` and does not explain:

```sh
port/tools/vita_where.py build/port-vita/rorpc NAME@1+0x1ABCD
```

It was read, not tried: there is no dump yet (G).

## The drawing test

Another package, **`rorcard.vpk`**, asks one thing: does the console's graphics chip draw as we think it does? It needs no disc and holds
nothing of the game.

1. Install it like the other one. Its bubble is **Rule of Rose (port): drawing test**.
2. Open it and wait. Coloured triangles, then a room of bricks, appear one after the other for a minute or two **(G)**. It closes by itself.
3. Copy from the Vita to the computer: `ux0:data/ruleofrose/card.txt` and the folder `ux0:data/ruleofrose/card`. The first is a table of
   numbers and is what matters; the folder has the pictures behind them. Send both.

If the screen stays still for more than five minutes, or the console says that an error happened: that is an answer too. Say which picture was
on the screen, and send `card.txt` as it is, for it is written line by line. If the console does not answer, hold its power button until it turns off.

**If the last line of `card.txt` says "all: right"**, the game itself can try the chip: put `--improve card` in `options.txt`, or
"Lighter drawing" in the options, and start it again. Play for three minutes at least, then send `messages.txt`: its lines that begin with `card:` say how fast
the chip is and what slows it.

## The arithmetic test

A third package, **`rorarith.vpk`** (`cmake --build build/port-vita --target rorarith.vpk`), asks: does the console calculate as the PC does?
It needs no disc, holds nothing of the game and shows only colours.

1. Install it like the others. Its bubble is **Rule of Rose (port): arithmetic test**.
2. Open it and wait. The screen is blue, and a white bar at the bottom grows. A few minutes at most **(G)**.
3. **Green: all is right. Red: something is not.** Press any button, and it closes.
4. Copy from the Vita to the computer: `ux0:data/ruleofrose/arith.txt`, and send it, green or red.

If the bar stands still for more than five minutes, or the console says that an error happened: send `arith.txt` as it is, for its last line
says where it stopped.

**For who reads `arith.txt`.** The third line matters even if the rest is green: "towards zero: yes, after a call of the system: yes" is what a console
should say. Vita3K 0.2.1 says NO to the second: it forgets how to round, and to flush denormals, in any call of the system, although the register still says it. The test
writes the register again after its own calls, so that it says something in Vita3K too; the game's program does not. If a console says NO there, `FloatMode` in
`port/src/host/vu.cpp` has to hold across `malloc`, large `memcpy` and `errno`. The second line has the register as the system gives it to a thread.

## The chain test

A fourth package, **`rorchain.vpk`** (`cmake --build build/port-vita --target rorchain.vpk`), asks what it costs to copy what the game sends to be drawn, and with what:
the walk from one piece to the next, the reading or the writing. It needs no disc, holds nothing of the game and draws nothing: the screen stays black for some
ten seconds **(G)**, and it closes by itself. Send `ux0:data/ruleofrose/chain.txt`. Each line of it is one way over the same made-up chain, first with nobody else and then with two other
threads that copy all the time. The last line should say `chain: OK`.

## The batch test

A fifth package, **`rorbatch.vpk`** (`cmake --build build/port-vita --target rorbatch.vpk`), asks what a picture costs the GS's own thread: a made-up room with the proportions of the game's
slowest one (840 draws, 63316 corners) goes through the port's own code, from the packets to the console's chip. It needs no disc and holds nothing of the game. The screen stays black for
one or two minutes **(G)**, and it closes by itself. Send `ux0:data/ruleofrose/batch.txt`. The last line should say `batch: OK`; if it closed before that, send the file as it is.

**For who reads `batch.txt`.** Four numbers a line, in ms for a picture: `GIF and GS`, `orders to the card`, the pictures into the GS's memory, and the wait for the chip. Each shape has two lines: as it
is, and with the system's own functions for a draw left out, so that what is left is the port's; the difference between the two is the system's. The shapes after the first take the room apart: its corners in
one draw, the same from one place that is near (the difference is the memory), strips of 3, and draws of one triangle. All of it again with two other threads that copy all the time, as the game's and
VU1's do. On a console it doesn't say whether the triangles are right: on a PC it does.
