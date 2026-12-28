// S2dMes: the icons, buttons and map names drawn over the game's messages
// ("data/mnurpk/s2dman.rpk").
#include "spr/sprtexture.h"
#include "mag/magsystem.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "dog/dogtexinfo.h"
#include "sdk/string.h"
#include "unk/mnuBase.h"
#include "dog/dogcamera.h"
#include "sdk/stdlib.h"
#include "sdk/stddef.h"
#include "game/gamman.h"
#include "game/gamstat.h"
#include "unk/0018BD94.h"
#include "snd/rxmpeg.h"
#include "game/gamtrg.h"
#include "unk/00106658.h"
#include "unk/WrdSrv.h"
#include "mw/i3d.h"
#include "mw/i3dbuild.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#define SHOWN(text) ror_text(text)
#else
#define SHOWN(text) text
#endif
extern "C" {
int mnuRpkInit(MnuRpk *, int);
int mnuRpkDraw(MnuRpk *);
int mnuRpkStep(MnuRpk *);
int mnuRpkTerm(MnuRpk *);
void mnuRpkInitSprites(MnuRpk *, MnuRpkInitEnt *);
void sprSetColorFade(MnuRpk *, int, int, int, int *, int *);
int s2dMesStart(S2dMes *);
int s2dMesStop(S2dMes *);
int s2dMesStep(S2dMes *);
int func_0019183C(S2dMes *);
int s2dMesOpen(S2dMes *arg0, DogTexInfo *arg1);
void s2dMesClose(S2dMes *arg0);
int s2dMesIsOpen(S2dMes *arg0);
void s2dMesLoad(S2dMes *arg0);
}
extern int g_sprOpaqueWhiteRgba[];
extern int g_sprClearWhiteRgba[];

inline void *operator new(size_t, void *p) { return p; }

struct S2dMesBuf : public S2dMes {
    char m_text[0x200];
};
STATIC_ASSERT(sizeof(S2dMesBuf) == 0xB50, S2dMesBuf_size);

extern "C" int s2dMesStepRoomName(S2dMes *);
extern "C" int s2dMesStepIdle(S2dMes *);
extern "C" int s2dMesStepSprites(S2dMes *);
extern "C" void s2dMesSetup(S2dMes *);

// Sprite tables of the menu file: picture cells, key frames, tracks and the
// sprites they make up (mnu/mnucommon.h).
MnuRpkEntry D_0029A340[] = {
    { 1, "wait.tm2", "smic01_tcc", 0, 1, 0 },
    { 2, "wait2.tm2", "smic02_tcc", 0, 1, 0 },
    { -1, "", "", 0, 0, 0 },
};

MnuSprCell D_0029A388[] = {
    { -1, 0x0, 0x0, 0x100, 0x100 },
    { 1, 0x0, 0x0, 0x200, 0x200 },
    { 1, 0x200, 0x0, 0x200, 0x200 },
    { 1, 0x400, 0x0, 0x200, 0x200 },
    { 1, 0x600, 0x0, 0x200, 0x200 },
    { 1, 0x0, 0x200, 0x200, 0x200 },
    { 1, 0x200, 0x200, 0x200, 0x200 },
    { 1, 0x400, 0x200, 0x200, 0x200 },
    { 1, 0x600, 0x200, 0x200, 0x200 },
    { 1, 0x0, 0x0, 0x200, 0x200 },
    { 1, 0x200, 0x0, 0x200, 0x200 },
    { 1, 0x400, 0x0, 0x200, 0x200 },
    { 1, 0x600, 0x0, 0x200, 0x200 },
    { 1, 0x0, 0x200, 0x200, 0x200 },
    { 1, 0x200, 0x200, 0x200, 0x200 },
    { 1, 0x400, 0x200, 0x200, 0x200 },
    { 1, 0x600, 0x200, 0x200, 0x200 },
    { 1, 0x0, 0x0, 0x200, 0x200 },
    { 1, 0x200, 0x0, 0x200, 0x200 },
    { 1, 0x400, 0x0, 0x200, 0x200 },
    { 1, 0x600, 0x0, 0x200, 0x200 },
    { 1, 0x0, 0x200, 0x200, 0x200 },
    { 1, 0x200, 0x200, 0x200, 0x200 },
    { 1, 0x400, 0x200, 0x200, 0x200 },
    { 1, 0x600, 0x200, 0x200, 0x200 },
    { 1, 0xC80, 0x0, 0x1380, 0x1000 },
    { 1, 0xC80, 0x1000, 0x1380, 0x1000 },
    { 1, 0xC80, 0x0, 0xC80, 0xA00 },
    { 1, 0x0, 0x1E00, 0xC80, 0x200 },
    { 1, 0x0, 0x0, 0x200, 0x200 },
    { 1, 0x200, 0x0, 0x200, 0x200 },
    { 1, 0x400, 0x0, 0x200, 0x200 },
    { 1, 0x600, 0x0, 0x200, 0x200 },
    { 1, 0x0, 0x200, 0x200, 0x200 },
    { 1, 0x200, 0x200, 0x200, 0x200 },
    { 1, 0x400, 0x200, 0x200, 0x200 },
    { 1, 0x600, 0x200, 0x200, 0x200 },
    { 1, 0x0, 0x400, 0x200, 0x200 },
    { 1, 0x200, 0x400, 0x200, 0x200 },
    { 1, 0x400, 0x400, 0x200, 0x200 },
    { 1, 0x600, 0x400, 0x200, 0x200 },
    { 1, 0x0, 0x600, 0x200, 0x200 },
    { 1, 0x200, 0x600, 0x200, 0x200 },
    { 1, 0x400, 0x600, 0x200, 0x200 },
    { 1, 0x600, 0x600, 0x200, 0x200 },
    { 1, 0x0, 0x800, 0x200, 0x200 },
    { 1, 0x200, 0x800, 0x200, 0x200 },
    { 1, 0x400, 0x800, 0x200, 0x200 },
    { 1, 0x600, 0x800, 0x200, 0x200 },
    { 1, 0x0, 0xA00, 0x200, 0x200 },
    { 1, 0x200, 0xA00, 0x200, 0x200 },
    { 1, 0x400, 0xA00, 0x200, 0x200 },
    { 1, 0x600, 0xA00, 0x200, 0x200 },
    { 1, 0x0, 0xC00, 0x200, 0x200 },
    { 1, 0x200, 0xC00, 0x200, 0x200 },
    { 1, 0x400, 0xC00, 0x200, 0x200 },
    { 1, 0x600, 0xC00, 0x200, 0x200 },
    { 1, 0x0, 0xE00, 0x200, 0x200 },
    { 1, 0x200, 0xE00, 0x200, 0x200 },
    { 1, 0x400, 0xE00, 0x200, 0x200 },
    { 1, 0x600, 0xE00, 0x200, 0x200 },
    { 1, 0x0, 0x1000, 0x200, 0x200 },
    { 1, 0x200, 0x1000, 0x200, 0x200 },
    { 1, 0x400, 0x1000, 0x200, 0x200 },
    { 1, 0x600, 0x1000, 0x200, 0x200 },
    { 1, 0x0, 0x1220, 0x200, 0x200 },
    { 1, 0x200, 0x1220, 0x200, 0x200 },
    { 1, 0x400, 0x1220, 0x200, 0x200 },
    { 1, 0x600, 0x1220, 0x200, 0x200 },
    { 2, 0x180, 0x0, 0x180, 0x180 },
    { 2, 0x480, 0x0, 0x180, 0x180 },
    { 2, 0x300, 0x0, 0x180, 0x180 },
    { 2, 0x0, 0x0, 0x180, 0x180 },
    { 2, 0x2A0, 0x180, 0x200, 0x180 },
    { 2, 0x0, 0x180, 0x200, 0x180 },
    { 2, 0x0, 0x310, 0x1E0, 0x180 },
    { 2, 0x3B0, 0x310, 0x1E0, 0x180 },
    { 2, 0x1D0, 0x310, 0x1E0, 0x180 },
    { 2, 0x560, 0x310, 0x1E0, 0x180 },
};

MnuSpriteKey D_0029A9B8[] = {
    { { 0x5 }, { -1, 0, 0, 0, 0, 0 } },
    { { 0x1000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029A9F0[] = {
    { { 0x5 }, { -1, 0, 0, 0, 0, 0 } },
    { { 0x5 }, { -1, 0, 0, 0, 0, 0 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029AA48[] = {
    { { 0x3 }, { 1, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 2, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 3, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 4, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 5, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 6, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 7, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 8, -48, -128, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029AB48[] = {
    { { 0x3 }, { 9, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 10, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 11, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 12, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 13, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 14, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 15, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 16, -48, -128, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029AC48[] = {
    { { 0x3 }, { 17, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 18, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 19, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 20, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 21, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 22, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 23, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 24, -48, -128, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029AD48[] = {
    { { 0x6 }, { 25, 0, 0, 0, 0, 0 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029AD80[] = {
    { { 0x6 }, { 25, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029ADB8[] = {
    { { 0x6 }, { 26, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029ADF0[] = {
    { { 0x6 }, { 27, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029AE28[] = {
    { { 0x6 }, { 28, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey s_mesDigitKeysA[] = {
    { { 0x3 }, { 29, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 30, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 31, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 32, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 33, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 34, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 35, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 36, -48, -128, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey s_mesDigitKeysB[] = {
    { { 0x3 }, { 37, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 38, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 39, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 40, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 41, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 42, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 43, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 44, -48, -128, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey s_mesDigitKeysC[] = {
    { { 0x3 }, { 45, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 46, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 47, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 48, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 49, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 50, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 51, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 52, -48, -128, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey s_mesDigitKeysD[] = {
    { { 0x3 }, { 53, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 54, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 55, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 56, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 57, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 58, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 59, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 60, -48, -128, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey s_mesDigitKeysE[] = {
    { { 0x3 }, { 61, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 62, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 63, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 64, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 65, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 66, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 67, -48, -128, 0, -16, -16 } },
    { { 0x3 }, { 68, -48, -128, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029B360[] = {
    { { 0x5 }, { 69, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029B398[] = {
    { { 0x5 }, { 70, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029B3D0[] = {
    { { 0x5 }, { 71, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029B408[] = {
    { { 0x5 }, { 72, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029B440[] = {
    { { 0x5 }, { 73, 0, 0, 0, 0, 0 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029B478[] = {
    { { 0x5 }, { 74, 0, 0, 0, 0, 0 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029B4B0[] = {
    { { 0x5 }, { 75, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029B4E8[] = {
    { { 0x5 }, { 76, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029B520[] = {
    { { 0x5 }, { 77, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteKey D_0029B558[] = {
    { { 0x5 }, { 78, 0, 0, 0, -16, -16 } },
    { { 0x3000000 }, { 0, 0, 0, 0, 0, 0 } },
};
MnuSpriteTrack s_mesIconPrimaryTracks[] = {
    { 0, -1, D_0029A9B8 },
    { 0, -1, D_0029A9F0 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B5B8[] = {
    { 0, -1, s_mesDigitKeysA },
    { 0, -1, s_mesDigitKeysB },
    { 0, -1, s_mesDigitKeysC },
    { 0, -1, s_mesDigitKeysD },
    { 0, -1, s_mesDigitKeysE },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B600[] = {
    { 0, -1, s_mesDigitKeysA },
    { 0, -1, s_mesDigitKeysB },
    { 0, -1, s_mesDigitKeysC },
    { 0, -1, s_mesDigitKeysD },
    { 0, -1, s_mesDigitKeysE },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B648[] = {
    { 0, -1, s_mesDigitKeysA },
    { 0, -1, s_mesDigitKeysB },
    { 0, -1, s_mesDigitKeysC },
    { 0, -1, s_mesDigitKeysD },
    { 0, -1, s_mesDigitKeysE },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B690[] = {
    { 0, -1, D_0029AD48 },
    { 0, -1, D_0029AD80 },
    { 0, -1, D_0029ADB8 },
    { 0, -1, D_0029ADF0 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B6D0[] = {
    { 0, -1, D_0029AE28 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B6E8[] = {
    { 0, -1, D_0029B360 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B700[] = {
    { 0, -1, D_0029B398 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B718[] = {
    { 0, -1, D_0029B3D0 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B730[] = {
    { 0, -1, D_0029B408 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B748[] = {
    { 0, -1, D_0029B440 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B760[] = {
    { 0, -1, D_0029B478 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B778[] = {
    { 0, -1, D_0029B4B0 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B790[] = {
    { 0, -1, D_0029B4E8 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B7A8[] = {
    { 0, -1, D_0029B520 },
    { -1, -1, 0 },
};

MnuSpriteTrack D_0029B7C0[] = {
    { 0, -1, D_0029B558 },
    { -1, -1, 0 },
};

int D_0029B7D8[4] = { 255, 0, 0, 0 };
int D_0029B7E8[4] = { 255, 0, 0, 128 };
MnuRpkInitEnt D_0029B7F8[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, { 0, 0, 524288 }, s_mesIconPrimaryTracks },
    { 1, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B690 },
    { 2, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B6D0 },
    { 3, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B5B8 },
    { 4, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B600 },
    { 5, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B648 },
    { 6, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B6E8 },
    { 7, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B700 },
    { 8, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B718 },
    { 9, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B730 },
    { 10, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B748 },
    { 11, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B760 },
    { 12, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B778 },
    { 13, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B790 },
    { 14, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B7A8 },
    { 15, 0, 0, 0, 0, 1, 0, 0, 0, { 0, 0, 524288 }, D_0029B7C0 },
    { -1, 0, 0, 0, 0, 1, 0, 1, 0, { 0, 0, 0 }, s_mesIconPrimaryTracks },
};

int s_mesSprMap[14] = { 3, 4, 5, 1, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
int g_mesSavedFlipFlags[14] = { 0 };
int s_mesIconSavedShiftX[14] = { 0 };
int s_mesIconSavedShiftXAlt[14] = { 0 };
int s_mesIconSavedPosX[14] = { 0 };
int s_mesIconSavedPosY[14] = { 0 };
int g_mesSavedVis[14] = { 0 };

S2dMes::S2dMes()
{
    m_active = 0;
    func_0019183C(this);
    m_open = 0;
}

S2dMes::~S2dMes()
{
    s2dMesStop(this);
    if (m_open == 1) {
        s2dMesClose(this);
    }
}

extern "C" int s2dMesOpen(S2dMes *arg0, DogTexInfo *arg1)
{
    mnuRpkInit(&arg0->m_rpk, 0x10);
    ((SprTexture *)&arg0->m_rpk.m_loader)->m_texInfo = arg1;
    arg0->m_rpk.m_unk00 = 1;
    s2dMesStart(arg0);
    s2dMesLoad(arg0);
    arg0->m_open = 1;
    return 1;
}

extern "C" void s2dMesClose(S2dMes *arg0)
{
    if (arg0->m_open != 0) {
        mnuRpkTerm(&arg0->m_rpk);
        s2dMesStop(arg0);
        arg0->m_open = 0;
    }
}

extern "C" int s2dMesIsOpen(S2dMes *arg0)
{
    return arg0->m_open;
}

extern "C" void s2dMesLoad(S2dMes *arg0)
{
    SprTexture *temp_s0;

    temp_s0 = (SprTexture *)&arg0->m_rpk.m_loader;
    sprTexStartLoad(temp_s0, D_0029A340, "data/mnurpk/s2dman.rpk");
    do {

    } while (sprTexStep(temp_s0) == 0);
}

void S2dMes::live()
{
    s2dMesStep(this);
#ifdef ROR_ENHANCE
    ror_enhance_buttons(this);
#endif
}

void S2dMes::render(tag_I3dRenderStage_s *arg1)
{
    if (arg1) {
        MnuRpk *rpk = &this->m_rpk;
        rpk->m_renderCtx[0] = arg1;
        mnuRpkDraw(rpk);
    }
}

extern "C" int s2dMesStart(S2dMes *arg0)
{
    if (arg0->m_active == 1) {
        return -1;
    }
    arg0->m_active = 1;
    arg0->m_roomMode = 0;
    arg0->m_subState = 0;
    arg0->m_unk44 = 2;
    arg0->m_state = 0;
    return 0;
}

extern "C" int s2dMesStop(S2dMes *arg0)
{
    if (arg0->m_active == 0) {
        return -1;
    }
    arg0->m_active = 0;
    arg0->m_roomNo = 0;
    return 0;
}

extern "C" int s2dMesStep(S2dMes *arg0)
{
    int temp_s1;
    int temp_v0;
    int temp_v0_2;
    int var_s2 = 0;
    unsigned int temp_v1;

    if (arg0->m_active == 0) {
        return -1;
    }
    temp_v1 = arg0->m_state;
    switch (temp_v1) {
    case 0:
        arg0->m_state = 3U;
    case 3:
        arg0->m_state = 4U;
        s2dMesSetup(arg0);
        break;
    case 4:
        temp_s1 = arg0->m_roomMode;
        switch (temp_s1) {
        case 0:
            temp_v0 = s2dMesStepIdle(arg0);
            switch (temp_v0) {
            case 0:
                break;
            case 0x1:
                arg0->m_roomMode = temp_v0;
                break;
            case 0x3E7:
                arg0->m_state = 6U;
                break;
            }
            break;
        case 1:
            temp_v0_2 = s2dMesStepRoomName(arg0);
            if ((temp_v0_2 != 0) && (temp_v0_2 == temp_s1)) {
                arg0->m_roomMode = 0;
            }
            break;
        }
        s2dMesStepSprites(arg0);
        break;
    case 6:
        arg0->m_state = 7U;
    case 1:
    case 2:
    case 5:
    case 7:
    default:
        arg0->m_state = 0U;
        var_s2 = 1;
        arg0->m_subState = 0;
        break;
    }
    return var_s2;
}

extern "C" int func_0019183C(S2dMes *)
{
    return 0;
}

extern "C" void s2dMesSetup(S2dMes *arg0)
{
    MnuRpk *rpk;

    rpk = &arg0->m_rpk;
    arg0->m_system = MagSystem::m_current_system;
    rpk->m_tbl = D_0029A388;
    mnuRpkInitSprites(rpk, D_0029B7F8);
    rpk->m_active = 1;
    arg0->m_fadeFrames = 0x1E;
}

extern "C" int s2dMesStepSprites(S2dMes *arg0)
{
    mnuRpkStep(&arg0->m_rpk);
    return 0;
}

extern "C" int s2dMesStepIdle(S2dMes *arg0)
{
    int temp_v1;
    int var_a2;

    temp_v1 = arg0->m_subState;
    var_a2 = 0;
    switch (temp_v1) {
    case 0:
        arg0->m_subState = 6;
        arg0->m_showReq = 0;
    case 6:
        if (arg0->m_showReq == 1) {
            arg0->m_subState = 0xE;
        }
        break;
    case 0xE:
        arg0->m_subState = 0;
        var_a2 = 1;
        break;
    }
    return var_a2;
}

extern "C" int s2dMesStepRoomName(S2dMes *arg0)
{
    S2dMesBuf *mes = static_cast<S2dMesBuf *>(arg0);
    int ret = 0;

    switch (mes->m_subState) {
    case 0: {
        mes->m_subState = 6;
        mes->m_text[0] = 0;
        const char *name = 0;
        WrdRoom *info = wrdGetRoom(&g_wrdSrv, mes->m_roomNo);
        if (info != 0) {
            name = info->m_strings[2];
        }
        if (name != 0) {
            strcpy(mes->m_text, SHOWN(name));
        }
        int win = sceneOpenWindow(&mes->m_system->m_scene, 0x200, 0x100, 0, -1);
        mes->m_winId = win;
        int w = sceneGetTextWidth(&mes->m_system->m_scene, win, mes->m_text);
        int x = 0x100 - w / 2;
        sceneClearPage(&mes->m_system->m_scene, mes->m_winId);
        mes->m_system->setWindowRect(mes->m_winId, x, 0x168, 0xFFFF, 0x200, 0x100);
        sceneHideWindow(&mes->m_system->m_scene, mes->m_winId, 0);
        mes->m_system->drawWindowText(mes->m_winId, 0, 0, (int)mes->m_text, 0);
        sceneFadeInWindow(&mes->m_system->m_scene, mes->m_winId, mes->m_fadeFrames, 0, 0x80);
        MnuRpk *rpk = &mes->m_rpk;
        rpk->m_sprTbl[2].m_basePos[0] = 0x9C0;
        rpk->m_sprTbl[2].m_basePos[1] = 0x17C0;
        sprFadeInIfHidden(rpk, 2, mes->m_fadeFrames, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
        break;
    }
    case 6:
        if (mes->m_showReq != 1) {
            mes->m_subState = 0xF;
        }
        break;
    case 15:
        mes->m_fadeTimer = 0;
        sprFadeOutIfShown(&mes->m_rpk, 2, mes->m_fadeFrames, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
        sceneFadeOutWindow(&mes->m_system->m_scene, mes->m_winId, mes->m_fadeFrames, 0, 0x80);
        mes->m_subState = 0xE;
        break;
    case 14:
        mes->m_fadeTimer++;
        if (mes->m_fadeTimer > mes->m_fadeFrames) {
            ret = 1;
            sceneCloseWindow(&mes->m_system->m_scene, mes->m_winId);
            mes->m_subState = 0;
        }
        break;
    }
    return ret;
}

extern "C" int s2dMesSetOffset(S2dMes *arg0, int arg1, int arg2, int arg3)
{
    MnuRpk *sub;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = s_mesSprMap[arg1];
    sub->m_sprTbl[idx].m_shiftX = arg2;
    sub->m_sprTbl[idx].m_shiftY = arg3;
    return 1;
}

extern "C" int s2dMesSetOffset3(S2dMes *arg0, int arg1, int arg2, int arg3, int arg4)
{
    MnuRpk *sub;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = s_mesSprMap[arg1];
    sub->m_sprTbl[idx].m_shiftX = arg2;
    sub->m_sprTbl[idx].m_shiftY = arg3;
    sub->m_sprTbl[idx].m_shiftZ = arg4;
    return 1;
}

extern "C" int s2dMesSetPos(S2dMes *arg0, int arg1, int arg2, int arg3)
{
    MnuRpk *sub;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = s_mesSprMap[arg1];
    sub->m_sprTbl[idx].m_basePos[0] = arg2;
    sub->m_sprTbl[idx].m_basePos[1] = arg3;
    return 1;
}

extern "C" int s2dMesSetPos3(S2dMes *arg0, int arg1, int arg2, int arg3, int arg4)
{
    MnuRpk *sub;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = s_mesSprMap[arg1];
    sub->m_sprTbl[idx].m_basePos[0] = arg2;
    sub->m_sprTbl[idx].m_basePos[1] = arg3;
    sub->m_sprTbl[idx].m_basePos[2] = arg4;
    return 1;
}

extern "C" int s2dMesSetShown(S2dMes *arg0, int arg1, int arg2)
{
    int flag;

    flag = (int) (arg2 == 1);
    if (arg1 >= 0xE) {
        return 0;
    }
    arg0->m_rpk.m_sprTbl[s_mesSprMap[arg1]].m_vis10 = flag;
    return 1;
}

extern "C" int s2dMesSetAnimated(S2dMes *arg0, int arg1, int arg2)
{
    int flag;

    flag = (int) (arg2 == 1);
    if (arg1 >= 0xE) {
        return 0;
    }
    arg0->m_rpk.m_sprTbl[s_mesSprMap[arg1]].m_vis0C = flag;
    return 1;
}

extern "C" int s2dMesSetTrackNo(S2dMes *arg0, int arg1, int arg2)
{
    if (arg1 >= 0xE) {
        return 0;
    }
    int id = s_mesSprMap[arg1];
    sprSetTrackNo(&arg0->m_rpk, id, arg2);
    return 1;
}

extern "C" int s2dMesFadeIn(S2dMes *arg0, int arg1, int arg2)
{
    int var_v0;

    var_v0 = 0;
    if (arg1 < 0xE) {
        sprSetColorFade(&arg0->m_rpk, s_mesSprMap[arg1], 1, arg2, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
        var_v0 = 1;
    }
    return var_v0;
}

extern "C" int s2dMesFadeOut(S2dMes *arg0, int arg1, int arg2)
{
    MnuRpk *sub;
    int entry;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    entry = s_mesSprMap[arg1];
    idx = entry;
    if (sub->m_sprTbl[idx].m_vis10 != 0) {
        sprFadeOutIfShown(sub, entry, arg2, g_sprClearWhiteRgba, g_sprOpaqueWhiteRgba);
    }
    return 1;
}

extern "C" int s2dMesResetColor(S2dMes *arg0, int arg1)
{
    MnuRpk *sub;
    int idx;

    if (arg1 >= 0xE) {
        return 0;
    }
    sub = &arg0->m_rpk;
    idx = s_mesSprMap[arg1];
    sub->m_sprTbl[idx].m_rgba[0] = 0x80;
    sub->m_sprTbl[idx].m_rgba[1] = 0x80;
    sub->m_sprTbl[idx].m_rgba[2] = 0x80;
    sub->m_sprTbl[idx].m_rgba[3] = 0x80;
    return 1;
}

extern "C" int s2dMesSetFlag2(S2dMes *arg0, int arg1)
{
    MnuSprElem *p;

    if (arg1 >= 0xE) {
        return 0;
    }
    int offset = s_mesSprMap[arg1] * sizeof(MnuSprElem);
    p = reinterpret_cast<MnuSprElem *>(offset + reinterpret_cast<int>(arg0->m_rpk.m_sprTbl));
    p->m_flags |= 2;
    return 1;
}

extern "C" int s2dMesClearFlag2(S2dMes *arg0, int arg1)
{
    MnuSprElem *p;

    if (arg1 >= 0xE) {
        return 0;
    }
    int offset = s_mesSprMap[arg1] * sizeof(MnuSprElem);
    p = reinterpret_cast<MnuSprElem *>(offset + reinterpret_cast<int>(arg0->m_rpk.m_sprTbl));
    p->m_flags &= ~2;
    return 1;
}

extern "C" int s2dMesSaveIcon(S2dMes *arg0, int arg1)
{
    int temp_a0;
    MnuRpk *rpk;

    rpk = &arg0->m_rpk;
    if (arg1 >= 0xE) {
        return 0;
    }
    temp_a0 = s_mesSprMap[arg1];
    g_mesSavedFlipFlags[arg1] = rpk->m_sprTbl[temp_a0].m_flags & 2;
    s_mesIconSavedShiftX[arg1] = rpk->m_sprTbl[temp_a0].m_shiftX;
    s_mesIconSavedShiftXAlt[arg1] = rpk->m_sprTbl[temp_a0].m_shiftX;
    s_mesIconSavedPosX[arg1] = rpk->m_sprTbl[temp_a0].m_basePos[0];
    s_mesIconSavedPosY[arg1] = rpk->m_sprTbl[temp_a0].m_basePos[1];
    g_mesSavedVis[arg1] = rpk->m_sprTbl[temp_a0].m_vis10;
    return 1;
}

extern "C" int s2dMesSetTrackNo(S2dMes *, int, int);
static inline void sprSetFlag(MnuRpk *rpk, int no, int flag) { rpk->m_sprTbl[no].m_flags |= flag; }
static inline void sprClrFlag(MnuRpk *rpk, int no, int flag) { rpk->m_sprTbl[no].m_flags &= ~flag; }
static inline void sprUnk58(MnuRpk *rpk, int no, int v) { rpk->m_sprTbl[no].m_shiftX = v; }
static inline void sprX(MnuRpk *rpk, int no, int v) { rpk->m_sprTbl[no].m_basePos[0] = v; }
static inline void sprY(MnuRpk *rpk, int no, int v) { rpk->m_sprTbl[no].m_basePos[1] = v; }
static inline void sprVis(MnuRpk *rpk, int no, int v) { rpk->m_sprTbl[no].m_vis10 = v; }
extern "C" int s2dMesRestoreIcon(S2dMes *arg0, int arg1)
{
    if (arg1 >= 0xE) {
        return 0;
    }
    int idx = s_mesSprMap[arg1];
    if (g_mesSavedFlipFlags[arg1] == 2) {
        sprSetFlag(&arg0->m_rpk, idx, g_mesSavedFlipFlags[arg1]);
    } else {
        sprClrFlag(&arg0->m_rpk, idx, 2);
    }
    sprUnk58(&arg0->m_rpk, idx, s_mesIconSavedShiftX[arg1]);
    sprUnk58(&arg0->m_rpk, idx, s_mesIconSavedShiftXAlt[arg1]);
    sprX(&arg0->m_rpk, idx, s_mesIconSavedPosX[arg1]);
    sprY(&arg0->m_rpk, idx, s_mesIconSavedPosY[arg1]);
    sprVis(&arg0->m_rpk, idx, g_mesSavedVis[arg1]);
    if (g_mesSavedVis[arg1] == 0) {
        s2dMesSetShown(arg0, arg1, 0);
        s2dMesSetAnimated(arg0, arg1, 0);
        return 1;
    } else {
        s2dMesResetColor(arg0, arg1);
        s2dMesSetShown(arg0, arg1, 1);
        s2dMesSetAnimated(arg0, arg1, 1);
        s2dMesSetTrackNo(arg0, arg1, 0);
        return 1;
    }
}

