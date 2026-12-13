# libvu0 on the port: coverage

What `src/port/libvu0.cpp` (Task 11, R34) covers, and which VU0 functions
of the game still need a portable version of their own. Sources: the
function lists of `config/impossible.tsv` (157 vu0 functions; mnemonic
profiles), `symbols/symbol_addrs.txt` (names, sizes), the decompiled C
under `src/`, and the `NON_MATCHING` bodies in `src/mw/i3d.cpp`. Nothing
here was read instruction by instruction from the game's asm: rows marked
*verify* rest on a profile, a size or the SDK's documented behaviour, and
are listed again at the end for a check against the ELF.

A note on the profiles: `tools/impossible.py` lists the mnemonics the
disassembler decoded. Some VU instructions of the library come out as
`.word` (sceVu0DivVector and sceVu0RotTransPers must multiply by Q, yet
no `vmulq` is listed; sceVu0Normalize lists no `vsqrt`), so a profile is
a lower bound, not the whole function.

## 1. libvu0 itself (sdk/libvu0/libvu0, 0x0025B658-0x0025C39B)

"C calls" counts call sites in the decompiled C on main (afee9030),
aliases included (`asm("sceVu0...")` declarations in sysnowloading,
001693A4, 00166AD0). The port needs those first.

| routine | size | port | w lane / notes | C calls |
|---|---:|---|---|---|
| sceVu0ApplyMatrix | 0x2C | yes | v1.w * m[3] included (xyzw) | tsk_scene, 00106658 |
| sceVu0MulMatrix | 0x44 | yes | m0 = m2 * m1 (m2 applied first) | - |
| sceVu0InnerProduct | 0x24 | yes | xyz only, (x+y)+z | 00106658, utlbtl, sysnowloading |
| sceVu0Normalize | 0x3C | yes | w = 0; zero vector -> zero | 00106658, utlbtl, sysnowloading |
| sceVu0TransposeMatrix | 0x44 | yes | 4x4, in place allowed (MMI, not VU) | - |
| sceVu0InversMatrix | 0x6C | yes | rigid only (rotation + translation); w lanes rows 0-2 = 0, m0[3].w = m1[3].w | - |
| sceVu0DivVector | 0x20 | yes | xyzw * (1/q); q = 0 -> +-FLT_MAX | - |
| sceVu0DivVectorXYZ | 0x20 | yes | w = v1.w | - |
| sceVu0InterVector | 0x28 | yes | v1*t + v2*(1-t), xyzw | - |
| sceVu0InterVectorXYZ | 0x2C | yes | w = v1.w *verify* (profile has `vmove.w`) | - |
| sceVu0AddVector | 0x14 | yes | xyzw | gamman, DisplayMessage, TskMsgMan, sysnowloading |
| sceVu0SubVector | 0x14 | yes | xyzw | maglife, utlbtl, 001693A4, 00166AD0, sysnowloading |
| sceVu0MulVector | 0x14 | yes | xyzw | - |
| sceVu0ScaleVector | 0x18 | yes | xyzw | - |
| sceVu0TransMatrix | 0x2C | yes | m0[3].xyz += tv.xyz, w kept | - |
| sceVu0CopyVector | 0xC | yes | xyzw | - |
| sceVu0CopyMatrix | 0x24 | yes | | - |
| sceVu0FTOI4Vector | 0x10 | yes | x*16 toward zero, saturating | - (001056E8 has its own, 12.4 style) |
| sceVu0FTOI0Vector | 0x10 | yes | toward zero, saturating | - |
| sceVu0ITOF4Vector | 0x10 | yes | /16, toward zero above 2^24 | - |
| sceVu0ITOF0Vector | 0x10 | yes | toward zero above 2^24 | - |
| sceVu0UnitMatrix | 0x28 | yes | | tsk_scene, 00106658 |
| _sceVu0ecossin | 0x74 | no (internal) | replaced by sinf/cosf in the Rot* routines | - |
| sceVu0RotMatrixZ | 0xA4 | yes | m1 * Rz; +sin at [0][1], -sin at [1][0] (profile: `vsubx.x`) | i3d, 00106658 |
| sceVu0RotMatrixX | 0xA8 | yes | m1 * Rx; +sin at [1][2], -sin at [2][1] (`vsubx.y`) | i3d, 00106658 |
| sceVu0RotMatrixY | 0xA8 | yes | m1 * Ry; +sin at [2][0], -sin at [0][2] (`vsubx.z`) | i3d, tsk_scene, 00106658 |
| sceVu0RotMatrix | 0x50 | yes | Z, then Y, then X (as i3d's matched func_00237860..002379F0 call them) | - |
| sceVu0ClampVector | 0x24 | yes | max(min) then min(max), xyzw | - |
| sceVu0CameraMatrix | 0xB0 | yes | sequence as i3d's matched func_00237BA0 | - |
| sceVu0NormalLightMatrix | 0xC0 | yes | rows -l normalized, row 3 (0,0,0,1), transposed | - |
| sceVu0LightColorMatrix | 0x68 | yes | rows c0, c1, c2, a; no transpose *verify* | - |
| sceVu0ViewScreenMatrix | 0x104 | yes | m = proj * screen (MulMatrix(m, mt, m)) | - |
| sceVu0DropShadowMatrix | 0x190 | **no** | formula unknown: link error if a port calls it | - |
| sceVu0RotTransPersN | 0x58 | yes | loop of RotTransPers | - |
| sceVu0RotTransPers | 0x44 | yes | 12.4 xyzw; mode != 0: z, w plain ints | - |
| sceVu0CopyVectorXYZ | 0x1C | yes | v0.w kept | - |
| sceVu0ScaleVectorXYZ | 0x18 | yes | w = v1.w | sysnowloading |
| sceVu0ClipScreen | 0x48 | yes *verify* | returns sticky sign/zero flags & 0xC0 of (x, y, w) and (4096 - x, 4096 - y) | - |
| sceVu0ClipScreen3 | 0x60 | yes *verify* | the same over three points, or-ed | - |
| sceVu0ClipAll | 0x8C | **no** | profile: transform by ms, compare with minv/maxv * w; the return value's meaning is unknown | - |
| sceVpu0Reset | 0x5C | yes (no-op) | resets VU0 on PS2 | magsystem |

36 of 39 routines have a body; with ecossin internal, 2 public ones are
missing. `include/sdk/libvu0.h` declares all of them.

## 2. Middleware copies in mw/i3d (covered by the same routines)

`mw/i3d` carries two copies of a vector library that does what libvu0
does (0x002369B8-0x00236F98 and 0x00237340-0x00237A78; same sizes and
profiles pair by pair). Where an equivalent exists, the port can call the
libvu0 routine or reuse the i3d `NON_MATCHING` body (already portable C;
host_check compiles it). The bodies agree with the libvu0 semantics above
(w lanes included), which is independent evidence for them.

| i3d function(s) | does | libvu0 equivalent | portable C today |
|---|---|---|---|
| func_002369B8, func_00237340 | unit matrix | UnitMatrix | 002369B8 |
| func_002369D8, func_00237360, func_00237378 | v * s (xyzw) | ScaleVector | 002369D8 |
| func_002369F0, func_00237390 | v.xyz * s, w kept | ScaleVectorXYZ | 002369F0 |
| func_00236A08, func_002373A8 | v * m | ApplyMatrix | 00236A08 |
| func_00236A38, func_002373D8, func_002373F0 | add | AddVector | 00236A38 |
| func_00236A50, func_00237408, func_00237420, func_00237468 | sub (one of the three copies may be negate; same profile) | SubVector | 00236A50 |
| func_00236A68 | 0 - v (negate) | ScaleVector(v, -1) up to the sign of zero (0 - 0 = +0, -1 * 0 = -0) | 00236A68 |
| func_00236A80, func_00237438, func_00237450 | mul per lane | MulVector | 00236A80 |
| func_00236A98, func_00237480, func_002374B0 | l*t + r*(1-t) | InterVector | 00236A98 |
| func_00236AC8, func_002374E0, func_00237508 | clamp | ClampVector | 00236AC8 |
| func_00236AF0, func_00237560 | cross, w = 0 | OuterProduct | 00236AF0 |
| func_00236B10, func_00237580 | dot xyz | InnerProduct | 00236B10 |
| func_002375A8 | dot xyz (+ vwaitq) | InnerProduct | - |
| func_00236B38, func_002375D8 | normalize, w = 0 | Normalize (i3d uses `vrsqrt`: one rounding less, results can differ by an ulp) | 00236B38 |
| func_00236B60, func_00237600 | vftoi0 | FTOI0Vector | - |
| func_00236B70, func_00237610 | vftoi4 | FTOI4Vector | - |
| func_00236B80, func_00237620 | vitof0 | ITOF0Vector | - |
| func_00236B90, func_00237630 | vitof4 | ITOF4Vector | - |
| func_00236BA0, func_00237640 | translate | TransMatrix | 00236BA0 |
| func_00236C78, func_00237718 | rigid inverse (profile = InversMatrix's) | InversMatrix | - |
| func_00236CE8, func_00237788 (mmi) | transpose | TransposeMatrix | 00236CE8, 00237788 |

## 3. Game- or middleware-specific: need their own portable version

No libvu0 routine does what these do. Grouped by what the profile shows;
"?" is not known yet.

- **VU0 microprograms** (`vcallms`: they run code in VU0 micro memory,
  which the game uploads; a port needs that microcode rewritten in C):
  i3d func_00236D30 and func_002377D0 (matrix product used by i3d's own
  rotations func_00236D78/E00/E88, which put -sin on the other side from
  libvu0, so the operand order differs), func_0021A760, func_00220290,
  func_002268B0, func_00225670 and func_00225AF0 (also `vlqi`/`vsqi`
  streaming and `bc0f` waits).
- **General 4x4 inverse** (`vdiv`, cofactors via `vopmula`/`vopmsub`):
  i3d func_00236BD8, func_00237678 (DogCamera's view matrix). InversMatrix
  is rigid only, so it does not replace them.
- **Matrix scaled row by row** by a vector's lanes: i3d func_00236F60,
  func_00237A40 (x, y, z, w) and func_00236F98, func_00237A78 (x, y, z).
  Trivial in C; not in libvu0.
- **Colour packing** (`vmaxx`/`vminiw` clamp, `vftoi0`, `ppacb`/`ppach`):
  i3d func_00237530, func_0021A158; func_0021DD10 (307 instructions) with
  the same clamp and convert.
- **Quaternions and skeleton poses** (`vrsqrt`, products with `vopmula`,
  `vaddw.x` sums of four): func_0022F610, func_0022FC38, func_0022FD58,
  func_00230258, func_00230610 and func_00230638 (4-lane dot products),
  func_00230660 (normalized quaternion), func_00230688, func_00230AE8,
  func_0022F7A0 and func_00230D70 (matrix from quaternion: the
  `vadda`/`vmsub` lane pattern), func_0022F870.
- **Compressed vertices/keys** (`vitof15` on halfwords unpacked with
  `pextlh`/`psraw`): func_0022F8D0, func_0022F9D8.
- **Transforms and lighting loops** (ACC chains, `vrsqrt`, clamps):
  func_00225148, func_00225EC8, func_00225FD8, func_00226920,
  func_00226AD8, func_00226C18, func_002304E8, func_00230570,
  func_00230DF8, func_002312A0 (3x4 apply), func_002312E0 (`vdiv`, clip
  flags), func_00231528 and func_002325D0 (596 and 774 instructions:
  collision or skinning, ?), func_00233628 (distance), func_00234390.
- **Collision tests** (`vabs`, cross products, status flags read with
  `cfc2`): func_00234A50, func_00234AE8, func_00234B38, func_00234C30,
  func_00234CE8.
- **Other**: func_0021DB60 (9 instructions, `vnop`: clip flags of two
  points, used by the matched func_0021DB90), func_00229380 and
  func_00229B70 (only `sqc2`/`pcpyld`: stores of VU registers, they read
  state a previous function left in VU0), func_00237190 (2 instructions:
  stores a VU register; same).
- **game/gamman** func_001CFCA8 (63 instructions, `vsub.xyzw` only besides
  loads and stores): ?.
- **Not math**: sdk/libdev devvu0 (12) and devvu1 (11, with
  sceVu0MemReadQ/WriteQ and sceVuCheckBusy) start, stop and poll the VUs;
  sdk/libgraph sceGsResetPath and sceGsSyncPath reset and wait for the
  GS paths. On a PC these become stubs or the renderer's own reset/flush,
  not libvu0.

## 4. To verify against the ELF

Each is a short read of the library's asm (`asm/nonmatchings/sdk/libvu0/`
once the file is split, or the whole-file asm):

1. sceVu0InterVectorXYZ: does `vmove.w` copy v1's w (as the port does) or
   v2's?
2. sceVu0LightColorMatrix: four sceVu0CopyVector calls only, or also
   sceVu0TransposeMatrix? (The port does no transpose.)
3. sceVu0ClipScreen / ClipScreen3: is the return `cfc2 $vi16` (status)
   `& 0xC0`, and which lanes do the two `vsub` cover? ClipScreen3: or of
   three tests, or something else?
4. sceVu0Normalize and sceVu0DivVector: the `.word`s around `vdiv` are
   `vsqrt`/`vaddq`/`vmulq` (port: sqrt(|len^2|), 1/len, multiply)?
5. sceVu0RotMatrix: jal order Z, Y, X with (m0, m1), then (m0, m0) twice?
6. sceVu0MulMatrix: m1's rows loaded into the ACC chain, m2's rows as the
   multipliers (m0 = m2 * m1)?
7. sceVu0RotTransPers: the `vftoi0.zw` is skipped when mode == 0 (the port
   does so)?
8. sceVu0DropShadowMatrix and sceVu0ClipAll: their code, if the port ever
   needs them (no decompiled caller on main).
