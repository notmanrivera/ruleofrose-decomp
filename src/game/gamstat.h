// game/gamstat.h: Game status / collision / sector-query methods of GamMan
// (0x001D5610..0x001D84C7) and GamTrg0 constructor (func_001D84C8).
//
// Evidence:
// - Every function in game/gamstat.cpp except func_001D84C8 operates on
//   GamMan (D_007812C0, game/gamman.h), ACHRstat/ObjStat (game/gamtrg.h),
//   SctMap/SctLayer/SctCell/SctCellPath (unk/WrdSrv.h inside MagScene
//   D_006FBD80), GamTaskMan (D_007A3D80, game/gamsnd.h), and TskAvoidMove
//   (unk/TskMsgMan.h).
// - func_001D84C8 initializes GamTrg0 (game/gamtrg.h) via BedMemory::alloc
//   with source path "game/gamstat.cpp" lines 0x1F and 0x21.
// - RTTI strings D_002FC3D8..D_002FC3F8 name 8ACHRstat, 8FCHRstat, 6GamMan.
#ifndef GAME_GAMSTAT_H
#define GAME_GAMSTAT_H

#include "ror.h"
#include "target.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "bed/bedmemory.h"
#include "game/gamlist.h"
#include "game/gamman.h"
#include "game/gamtrg.h"
#include "game/gamsnd.h"
#include "game/gamdoor.h"
#include "game/gamflags.h"
#include "mag/magsystem.h"
#include "mag/magscene.h"
#include "unk/0020ED9C.h"
#include "unk/WrdSrv.h"
#include "unk/TskMsgMan.h"

// Collision/status hit output (0x20 bytes, 8-byte aligned) written by
// func_001D7C20 callbacks and copied to callers of func_001D5A0C / func_001D56F4.
struct GamStatOut {
    int m_unk00;                    // +0x00
    int m_unk04;                    // +0x04
    int m_unk08;                    // +0x08
    int m_unk0C;                    // +0x0C
    unsigned int m_oid;             // +0x10
    int m_unk14;                    // +0x14
    int m_unk18;                    // +0x18
    int m_unk1C;                    // +0x1C
} ALIGNED(8);

// Save-data record layouts serialized by func_001D6078 and loaded by func_001D68A0.
struct GamSaveHeader {
    char m_magic[8];                // +0x00 ("FEB_SAVE")
    char m_ver[8];                  // +0x08
    int m_chapter;                  // +0x10
    int m_inuMode;                  // +0x14
    int m_unk18;                    // +0x18 (0x2D10)
    int m_unk1C;                    // +0x1C
    int m_pcEquipItem;              // +0x20
    int m_findTargetItem;           // +0x24
    int m_unk28;                    // +0x28 (0x10)
    unsigned char m_pad2C[0x14];    // +0x2C..+0x3F
};

struct GamSaveItem {
    unsigned short m_uid;           // +0x00
    unsigned short m_num;           // +0x02
};

struct GamSaveDoor {
    unsigned short m_unk00;         // +0x00
    unsigned short m_unk02;         // +0x02
    unsigned short m_unk04;         // +0x04
};

struct GamSaveVFchr1 {
    unsigned int m_oid;             // +0x00
    unsigned short m_uid;           // +0x04
    unsigned short m_flg;           // +0x06
    int m_area;                     // +0x08
    int m_unk0C;                    // +0x0C
    float m_pos[4];                 // +0x10
} ALIGNED(8);

struct GamSaveVFchr2 {
    int m_oid;                      // +0x00
    int m_flg;                      // +0x04
} ALIGNED(8);

// Script system work block pointed to by D_007A4440.m_varBufA.
struct GamSysWork {
    unsigned char m_pad00[0x7C];
    int m_unk7C;                    // +0x7C
    unsigned char m_pad80[0x18];
    int m_chapter;                  // +0x98
    unsigned char m_pad9C[0x28];
    int m_unkC4;                    // +0xC4
    int m_unkC8;                    // +0xC8
    unsigned char m_padCC[0x78];
    int m_unk144;                   // +0x144
    int m_unk148;                   // +0x148
    unsigned char m_pad14C[0x500];
    int m_unk64C;                   // +0x64C
    int m_unk650;                   // +0x650
};

// Global objects accessed by game/gamstat.cpp.
extern BedMemory D_006E9800;
extern MagScene D_006FBD80;
extern GamTaskMan D_007A3D80;
extern SctMap D_007811AC;
extern SctLayer D_007811B4[4];
extern int D_002D8F58;
extern const char *D_002D9E18;
extern const GamCb225D0 D_002FC1D8;
extern const GamCb225D0 D_002FC1E0;
extern const int D_002FC1F8[][8];

extern "C" {

// External functions called by game/gamstat.cpp (declared once with real types).
void func_0017C340(SctMap *, float *, SctCell **, int, float, float);
int func_0017D298(SctLayer *, SctPathReq *);
float func_0017DD5C(float, SctLayer *, int, float *);
int func_0017DED0(SctLayer *, int, float *, float);
int func_001C6C98(GamMan *);
void func_001C845C(GamMan *);
void func_001CC044(GamMan *, int, unsigned int, int, unsigned short, void *);
void func_001CEA44(GamMan *, int);
int func_001D046C(GamMan *, unsigned int);
ACHRstat *func_001D2B8C(GamMan *, unsigned int);
ObjStat *func_001D2BA8(GamMan *, unsigned int);
ObjStat *func_001D2D00(GamMan *, unsigned int);
float func_001D4A3C(GamMan *, unsigned int, int);
void func_001D8DC4(ObjStat *);
int func_001D96EC(ObjStat *, void *);
int func_001D9830(ObjStat *, const void *);
void func_001DB520(ObjStat *, int, void *);
GamUnq200 *func_001DBFA0(GamUnqMan *, unsigned short);
int func_001DD00C(GamUnqMan *, int, int);
void func_0020F1A8(ScrMan *);
int func_00214E98(ScrMan *, void *);
int func_002150B0(ScrMan *, void *);
int func_002152B8(ScrMan *, void *);
int func_00215430(ScrMan *, void *);
void func_0021838C(char *, const char *, int);

// Functions defined in game/gamstat.cpp.
int func_001D5610(GamMan *, unsigned int);
int func_001D56F4(GamMan *, const u_long128 *, GamStatOut *);
int func_001D58D8(GamMan *, float *, float);
int func_001D5A0C(GamMan *, const u_long128 *, unsigned int, unsigned int, int, GamStatOut *);
void func_001D5BC8(GamMan *, int, unsigned int);
void func_001D5DA0(GamMan *, unsigned int);
void func_001D5EC4(GamMan *, int);
int func_001D6078(GamMan *, void *);
int func_001D68A0(GamMan *, void *);
void func_001D7B00(void);
int func_001D7B08(GamMan *, unsigned int, int);
int func_001D7C20(GamMan *, void *, unsigned int, GamStatOut *, unsigned int);
float func_001D7DE4(GamMan *, float *);
void func_001D7EB8(GamMan *, int);
SctCell *func_001D7ED4(GamMan *, int, int);
SctCell *func_001D7F48(GamMan *, float *, int);
SctCell *func_001D7FB8(GamMan *, float *, int *, int);
SctCell *func_001D8064(GamMan *, float *, SctCell *, int);
void func_001D8114(void);
SctCell *func_001D811C(GamMan *, int, float *, int);
float func_001D817C(GamMan *, SctCell *, float *, int);
void func_001D81C4(GamMan *, int, int, int, int, int, int);
int func_001D81F0(GamMan *, int, int, int, SctCellPath *);
int func_001D836C(GamMan *, int);
void func_001D83C0(GamMan *, int);
int func_001D83D0(GamMan *, int, int, int);
void func_001D84C8(GamTrg0 *, int, int);

} // extern "C"

#endif // GAME_GAMSTAT_H
