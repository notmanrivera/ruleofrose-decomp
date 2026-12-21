# External research: Rule of Rose file formats (Gemini Deep Research, 2026-12-21)

Owner-run Gemini Deep Research on the game's file formats and community
tools, checked by Claude Code against this repo the same day. Almost all of
it is already known here, usually in more detail (docs/formats/*.md come
from the code); this note keeps what is new and corrects what is wrong.

## Already here (no action)

- RTPK containers (.RPK, .MDL, .ARA): docs/formats/rpk.md and ara.md, from
  BedPfh's own reader, are more exact than the XeNTaX wiki the research cites
  (flags 0x8003 / 0xC013, the 0x20 alignment of CMNTEX.RPK).
- .STR raw PS2 ADPCM: docs/formats/str.md. I3D_BIN / I3D_I3M, TIM2,
  Murugo's mdl2obj.py: notes/I3D.md. ELFR event scripts and the VM:
  notes/research/R32-sequence-vm.md. XVAB sound banks: PROJECT_STATE.md.
  ptfpinho23/rule-of-rose-recomp and RaikoDenpa/RoR-Port: R29-recomp.md and
  the native-port note.

## New or worth recording

- Community tools: QuickBMS script `rule_of_rose_rtpk.bms` v0.2.1 (aluigi,
  ZenHAX), Game Extractor reads .rpk, Noesis plugins `fmt_i3dg.py`
  (Durik256) and Bigchillghost's `fmt_RuleOfRose_PS2__i3d` (meshes and
  bones). No public reader exists for I3D_I3M animations, XVAB banks, ELFR
  scripts or the game's font: our decomp is the only route to those, and
  documenting them (docs/formats/) would be a first.
- .STR playback parameters from HCS64 (2014): 48,000 Hz, 2 channels,
  interleave 0x10; music dumps list 53 tracks S100000..S100957.
- `moonlessformless/ps2_cam_acolyte` (BSD-3): a free camera for SLUS-21448
  over PCSX2 PINE; possibly useful to inspect scenes while testing NM drafts.
- PCSX2 60 FPS patches run dialogue at double speed and cut voices: event
  timing is tied to MagSystem's vsync wait (25 Hz PAL / 30 Hz NTSC). The
  port must keep a fixed logic rate.
- Credits: no Shade, Inc. involvement; CG by Shirogumi, sound design
  WAVEMASTER, support programmers credited "(runtime)" (Kazunari Mimura,
  Shigeru Terai, Kazuhiro Tanaka).
- RoseRule / RosePan have no public tools; their work is in closed spaces.

## Corrections to the research

- Its figures for this repo are stale (58.06 %, 495 raw offsets): on
  2026-12-21 it is 63.33 % and 49 raw offsets.
- Chulip shares neither engine nor formats with Rule of Rose (agreed; see
  RESEARCH_QUEUE.md on chulip-decomp).
