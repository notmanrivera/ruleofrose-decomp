// game/gamstat.h: Game status / collision / sector-query methods of GamMan
// (0x001D5610..0x001D84C7) and GamValueTable constructor (valueTableAlloc).
//
// Evidence:
// - Every function in game/gamstat.cpp except valueTableAlloc operates on
//   GamMan (g_gamMan, game/gamman.h), ACHRstat/ObjStat (game/gamtrg.h),
//   SctMap/SctLayer/SctCell/SctCellPath (unk/WrdSrv.h inside MagScene
//   g_magSystem.m_scene), GamTaskMan (g_gamTaskMan, game/gamsnd.h), and TskAvoidMove
//   (unk/TskMsgMan.h).
// - valueTableAlloc initializes GamValueTable (game/gamtrg.h) via BedMemory::alloc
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

// Save-data record layouts serialized by gamMakeSave and loaded by gamReadSave.
struct GamSaveHeader {
    char m_magic[8];                // +0x00 ("FEB_SAVE")
    char m_ver[8];                  // +0x08
    int m_chapter;                  // +0x10
    int m_inuMode;                  // +0x14
    int m_unk18;                    // +0x18 (0x2D10)
    int m_playTime;                    // +0x1C
    int m_pcEquipItem;              // +0x20
    int m_findTargetItem;           // +0x24
    int m_version;                    // +0x28 (0x10)
    unsigned char m_pad2C[0x14];    // +0x2C..+0x3F
};

struct GamSaveItem {
    unsigned short m_uid;           // +0x00
    unsigned short m_num;           // +0x02
};

struct GamSaveDoor {
    unsigned short m_oid;         // +0x00
    unsigned short m_doorBits;         // +0x02
    unsigned short m_state;         // +0x04
};

struct GamSaveCreatedFchr {
    unsigned int m_oid;             // +0x00
    unsigned short m_uid;           // +0x04
    unsigned short m_flg;           // +0x06
    int m_area;                     // +0x08
    int m_modelNo;                    // +0x0C
    float m_pos[4];                 // +0x10
} ALIGNED(8);

struct GamSaveFieldFchr {
    int m_oid;                      // +0x00
    int m_flg;                      // +0x04
} ALIGNED(8);

// Global objects accessed by game/gamstat.cpp.
extern BedMemory g_bedMemory;
extern MagScene D_006FBD80;
extern GamTaskMan g_gamTaskMan;
extern SctMap g_gamSctMap;
extern int g_gamCheckSolidsCount;
extern const char *g_gameBuildRevStr;
extern const GamStatCallback g_gamStatDefaultCb;
extern const GamStatCallback g_gamHitObjectSideCb;
extern const int g_gamStatLookup[][8];

extern "C" {

// External functions called by game/gamstat.cpp (declared once with real types).
int sctLayerSearchPath(SctLayer *, SctPathReq *);
int sctLayerFindNeighbor(SctLayer *, int, float *, float);
int gamGetPlayTime(GamMan *);
void gamClearItems(GamMan *);
void gamMakePlacedObject(GamMan *, int, unsigned int, int, unsigned short, void *);
void gamDropPlacedObjects(GamMan *, int);
ObjStat *gamGetVFchr(GamMan *, unsigned int);
float gamGetRadius(GamMan *, unsigned int, int);
void objUpdateSector(ObjStat *);
int objSave(ObjStat *, ObjStatSave *);
int objLoad(ObjStat *, const ObjStatSave *);
void fchrSetValue(FCHRstat *, int, void *);
GamUnqItem *unqGetRecord(GamUnqMan *, unsigned short);
int unqCheckFlag(GamUnqMan *, unsigned short, unsigned int);
void scrClearVars(ScrMan *);
int scrSaveVarsA(ScrMan *, void *);
int scrSaveVarsB(ScrMan *, void *);
int scrLoadVarsA(ScrMan *, void *);
int scrLoadVarsB(ScrMan *, void *);
void strCopyMax(char *, const char *, int);

// Functions defined in game/gamstat.cpp.
int gamIsTouching(GamMan *, unsigned int);
int gamFindPcHit(GamMan *, const u_long128 *, GamStatOut *);
int gamSetupDogProbe(GamMan *, float *, float);
int gamFindHit(GamMan *, const u_long128 *, unsigned int, unsigned int, int, GamStatOut *);
void gamAddSolid(GamMan *, int, unsigned int);
void gamRemoveSolid(GamMan *, unsigned int);
void gamClearSolids(GamMan *, int);
int gamMakeSave(GamMan *, void *);
int gamReadSave(GamMan *, void *);
void func_001D7B00(void);
int gamGetSectorIdIn(GamMan *, unsigned int, int);
int gamCheckSolids(GamMan *, void *, unsigned int, GamStatOut *, unsigned int);
float gamGetGroundYAt(GamMan *, float *);
void gamUseSectorLayer(GamMan *, int);
SctCell *gamGetSector(GamMan *, int, int);
SctCell *gamFindSectorAt(GamMan *, float *, int);
SctCell *gamFindNextSector(GamMan *, float *, int *, int);
SctCell *gamFindSector(GamMan *, float *, SctCell *, int);
void func_001D8114(void);
SctCell *gamGetSectorCenter(GamMan *, int, float *, int);
float gamGetGroundY(GamMan *, SctCell *, float *, int);
int gamGetPathLength(GamMan *, int, int, int, int, int, int);
int gamFindPath(GamMan *, int, int, int, SctCellPath *);
int gamGetSectorFlags(GamMan *, int);
void gamSetSectorLayer(GamMan *, int);
int gamLookUpItem(GamMan *, int, int, int);
void valueTableAlloc(GamValueTable *, int, int);

} // extern "C"

#endif // GAME_GAMSTAT_H
