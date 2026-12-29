#include "ror.h"
#include "debug_break.h"
#include "sdk/vu0copy.h"
#include "utl/gamemath.h"
#include "include_asm.h"
#include "game/gamtrg.h"
#include "game/gamman.h"
#include "game/gamflags.h"
#include "game/gamsnd.h"
#include "game/gamscriptblock.h"
#include "game/gamdoor.h"
#include "spr/sprtexture.h"
#include "unk/Eff0.h"
#include "unk/TskMsgMan.h"
#include "unk/0020ED9C.h"
#include "mag/magscene_actor.h"
#include "dog/dogcamera.h"
#include "dog/dogactor.h"
#include "bed/bedmemory.h"
#include "bed/bedpfh.h"
#include "utl/filereader.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "sdk/stddef.h"
#include "sdk/stdio.h"
#include "mag/magsystem.h"
#include "unk/S2dMan.h"
#include "snd/sndman.h"
#include "unk/EffMan.h"
#include "unk/001D1BEC.h"
#include "unk/0018BD94.h"
#include "unk/001BE2CC.h"
#include "mag/magscenewin.h"
#include "unk/WrdSrv.h"
#include "msg/msgman.h"
#include "snd/rxmpeg.h"
#include "unk/MagLifeWindowDebug.h"
#include "unk/001D3B44.h"
#include "unk/DisplayMessage.h"
#include "unk/EventTestTask.h"
#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
struct SndMan;
extern "C" void sceneCloseMenu(MagScene *);
extern "C" void gamSndClear(GamSndMan *);
extern "C" void trgStopAll(GamTrgMan *);
extern "C" void trgDropAll(GamTrgMan *);
extern "C" void gamShowMessageBack(GamMan *, int, int *);
extern "C" void gamControlOn(GamMan *, int) ASM_NOTHROW;
extern "C" int func_001C58B8(GamMan *, int);
extern "C" void gamPlaceDogByPc(GamMan *);
extern "C" void gamStopGlint(GamMan *, int);
extern "C" void gamDropAllObjects(GamMan *);
extern "C" int gamGetObjectEffect(GamMan *, int);
extern "C" void gamSetPc(GamMan *, int);
extern "C" void gamSetDog(GamMan *, int);
extern "C" void objSetRot(ObjStat *, float *);
extern "C" void fchrSetRot(ObjStat *, float *);
extern "C" void objSetHide(ObjStat *, int);
extern "C" int achrIsMotionDone(ACHRstat *);
extern "C" int achrIsTurnDone(ACHRstat *);
extern "C" void objSetSectorNo(ObjStat *, int);
extern "C" void gamSetDogMode(GamMan *, int);
extern "C" int objLoad(ObjStat *, const ObjStatSave *);
extern "C" int gamQueryDoor(GamMan *, int, int, void *, void *);
extern "C" int gamApplySetting(GamMan *, unsigned int, int);
extern "C" void setPlayer__9MagSystemii(void *, int, int);
extern "C" int setBwnActor__9MagSystemii(void *, int, int);
extern "C" int addPrivateColli(MagPrivateColli *, const float *, const float *);
extern "C" void objSetValue(ObjStat *, int, void *);
extern "C" void gamAddSolid(GamMan *, int, unsigned int);
extern "C" void gamLoadMapPack(GamMan *, unsigned short, char *, int);
extern BedMemory g_bedMemory;
extern const char D_002FB3C8[];
extern const char D_002FB418[];
extern const char D_002FB438[];
extern "C" void gamSndOpenBankByName(GamSndMan *, char *, void *, int);
extern "C" void gamFindGunItem(GamMan *, unsigned short, int);
extern "C" void gamClearItems(GamMan *);
extern "C" unsigned int gamMakeByUid(unsigned short, float *, float *);   // unk/DisplayMessage.h
extern "C" int gamGetItemNum(GamMan *, unsigned short);
extern "C" void gamLoadItemSe(GamMan *, unsigned short, int);
struct GamColliQuad {
    float m_pt[4][2];
    float m_y;
    float m_h;
};
extern "C" void gamPlacePlayer(GamMan *);
extern "C" void gamSndSetKept(GamSndMan *, const GamSndBgm *);
extern "C" float gamGetRadius(GamMan *, unsigned int, int *);
inline void *operator new(unsigned int, void *place) throw() { return place; }
extern "C" void fchrSetValue(FCHRstat *, int, void *);
extern "C" int gamLookUpItem(GamMan *, int, int, int);
extern "C" int gamHasFreeSlot(GamMan *);
extern "C" void fchrGetRot(ObjStat *, float *);
extern "C" void objGetValue(ObjStat *, int, void *);
extern "C" int loadModel__9MagSystemii(void *, int, int);
extern "C" void gamShowPlacedObject(GamMan *, unsigned short, unsigned int, int);
struct GamList_C387C {
    struct Node { Node *m_prev; Node *m_next; ObjStat *m_data; };
    struct Chain {
        Node m_head; int m_num;
        void splice(Chain &theOther) {
            if (theOther.m_num != 0) {
                m_head.m_prev->m_next = theOther.m_head.m_next;
                Node *last = m_head.m_prev;
                last->m_next->m_prev = last;
                Node *tail = theOther.m_head.m_prev;
                m_head.m_prev = tail;
                tail->m_next = &m_head;
                m_num += theOther.m_num;
                theOther.m_num = 0;
                theOther.m_head.m_prev = &theOther.m_head;
                theOther.m_head.m_next = &theOther.m_head;
            }
        }
    };
    Chain m_free; Chain m_used; int m_max;
    int size() const { return m_used.m_num; }
    void clear() { m_free.splice(m_used); } };
// DogEntity::m_scale's x, y and z to one value, then mark the matrix stale
// (the inline the model loaders below share).
static inline void setActorScale(DogActor *theActor, float theScale)
{
    theActor->m_scale.m_z = theActor->m_scale.m_y = theActor->m_scale.m_x = theScale;
    theActor->m_dirty = 1;
}
// MagSystem's scene's actor n, through the system's address as a parameter
// (the add is done at run time in the callers).
static inline DogActor *getSystemActor(MagSystem *theSystem, int idx)
{
    return &theSystem->m_scene.m_actor[idx];
}
extern "C" int addCharaByName__8MagSceneP7I3dDrawiiPCc(void *, void *, const char *, int, const char *);
extern "C" void scrUnload(ScrMan *, int);
extern "C" void scrClearWorldVars(ScrMan *);
extern "C" void trgDropRegistered(GamTrgMan *, int);
extern "C" void trgDropActive(GamTrgMan *, int);
extern "C" void gamDropEffects(GamMan *, int);
extern "C" void gamDoJump(GamMan *);
struct Tbl4_C58C0 {
    int a, b, c, d; };
extern const Tbl4_C58C0 s_pauseSceneTaskTypes;
extern int g_emyManagerTaskId;
extern "C" void achrPauseTasks(ACHRstat *, int, int);
extern "C" void taskPauseTypes(GamTaskMan *, int *, int);
extern "C" void taskPause(GamTaskMan *, int, int);
static inline int &flg3F4_C5A5C(ACHRstat *stat) { return stat->m_damageFlg[2]; }
static inline bool chk3F4_C5A5C(ACHRstat *stat, unsigned int flag) { return (flg3F4_C5A5C(stat) & flag) != 0; }
extern char D_002FBB78[];
extern char D_002FBB88[];
extern char D_002FBB98[];
extern "C" int i3rRootGetNodeIndexByName(void *, const char *);
extern "C" int scePrintf(const char *, ...);
extern "C" void attachActor__9MagSystemiii(void *, int, int, int);
// DogModel::getNodeIndexByName (dog/dogmodel.h) as the game inlined it here,
// with this file's copies of its assert strings (D_002FBB78..D_002FBB98).
static inline int getActorNodeIndex(DogActor *theActor, const char *nodeName)
{
    if (!theActor->m_i3r_root) ror_assert((const char *)D_002FBB78, 0x131, (const char *)D_002FBB88);
    if (!nodeName) ror_assert((const char *)D_002FBB78, 0x131, (const char *)D_002FBB98);
    return i3rRootGetNodeIndexByName(theActor->m_i3r_root, nodeName);
}
extern "C" void objClearPushed();
extern "C" void objUpdatePos(ObjStat *, float *);
static inline GamItem *itemAt_8AE8(GamItem *base, int off)
{
    return (GamItem *)((char *)base + off);
}
extern "C" void gamPauseTasks(GamMan *, int) throw();
extern "C" void gamSetCameraMode(GamMan *, unsigned int, unsigned short, int);
extern "C" int gamGetValue(GamMan *, unsigned int, int, void *);
extern "C" void objForgetSector(ObjStat *);
extern "C" void taskPauseAll(GamTaskMan *, int);
extern "C" void taskKillAll(GamTaskMan *);
extern "C" void emyManResetGroups(EmyManager *);
extern "C" void gamSndLeaveMap(GamSndMan *);
extern "C" void gamForgetSectors(GamMan *);
extern "C" int gamIsFading(GamMan *self) throw();
extern "C" int gamFreezeEnemies(GamMan *, int);
extern "C" void gamAfterMenu(GamMan *);
extern "C" int s2dMesFadeIn(S2dMes *, int, int);
extern "C" int s2dMesFadeOut(S2dMes *, int, int);
extern "C" int s2dMesSetOffset3(S2dMes *, int, int, int, int);
extern "C" void gamCloseMessage(GamMan *);
extern "C" void gamDropWorld(GamMan *);
extern "C" void gamResetWorld(GamMan *);
extern "C" void trgInit(GamTrgMan *);
extern "C" void gamSndInit(GamSndMan *);
extern "C" void gamHideAll(GamMan *, int);
extern "C" void taskKillType(GamTaskMan *, int);
struct GamList16 {
    struct Node {
        Node *m_prev;
        Node *m_next;
        int m_data[4];
    };
    struct Chain {
        Node m_head;
        int m_num;
        void splice(Chain &theOther)
        {
            if (theOther.m_num != 0) {
                m_head.m_prev->m_next = theOther.m_head.m_next;
                Node *last = m_head.m_prev;
                last->m_next->m_prev = last;
                Node *tail = theOther.m_head.m_prev;
                m_head.m_prev = tail;
                tail->m_next = &m_head;
                m_num += theOther.m_num;
                theOther.m_num = 0;
                theOther.m_head.m_prev = &theOther.m_head;
                theOther.m_head.m_next = &theOther.m_head;
            }
        }
    };
    Chain m_free;
    Chain m_used;
    int m_max;
    int size() const { return m_used.m_num; }
    void clear() { m_free.splice(m_used); }
};
extern "C" void frameFuncCtor(TskFrameFunc *, int, void *, int);
extern "C" void gamRemoveSolid(GamMan *, unsigned int);
extern "C" void gamSetSysFlg40000(GamMan *);
struct Item1A6C0 {
    int m_unq;
    int m_oid;
    unsigned short m_uid;
    unsigned short m_num;
    int unkC;
    Item1A6C0(void *sub, unsigned short id);
};
extern "C" void gamEquipItem(GamMan *, unsigned short) ASM_NOTHROW;
extern "C" void gamSetFindTarget(GamMan *, unsigned short);
extern "C" GamUnq200 *unqGetRecord(GamUnqMan *, unsigned short);
inline Item1A6C0::Item1A6C0(void *sub, unsigned short id)
{
    m_unq = (int)unqGetRecord((GamUnqMan *)sub, id);
    m_uid = id;
}
extern "C" int s2dMesSetShown(S2dMes *, int, int);
extern "C" int s2dMesSetTrackNo(S2dMes *, int, int);
extern "C" int s2dMesResetColor(S2dMes *, int);
extern "C" int s2dMesClearFlag2(S2dMes *, int);
extern "C" void gamMakeObject(GamMan *, int, int, int, int, int);
extern "C" int mapGetName(GamMapObj *, unsigned int, int);
extern "C" void gamSetMessageRect(GamMan *, const GamMsgRect *);
extern char g_gamMsgFormatBuf[];   // a text buffer: sprintf writes it
struct Entry1F84 {
    int data[12];
};
struct DstEntry1F84 {
    Entry1F84 entry;
    int pad[8];
};
extern "C" int gamHasVFchr(GamMan *, int);
extern "C" void achrStop(ACHRstat *, int);
extern "C" void emyManRemove(EmyManager *, int);
extern "C" int gamGetCameraPathNum(GamMan *);
extern "C" void setCameraMode__9MagSystemiiPi(void *, int, int, int *);
extern "C" void sceneSetCameraPathPos(MagScene *, float);
extern "C" void fchrSetPos(ObjStat *, float *);
extern "C" void sceneChangeMotion(MagScene *, int, int, int, int, int, float);
extern "C" void GamSndMan__vfunc_01(void *, int);
extern "C" void trgManDtor(GamTrgMan *, int);
extern "C" void gamSndLoadBank(GamSndMan *, char *, int);
extern "C" void *bsearch(const void *, const void *, unsigned int, unsigned int, int (*)(const void *, const void *));
int cmpU16(unsigned short *, unsigned short *);   // unk/001BE2CC.cpp
extern "C" ObjStat *gamGetVFchr(GamMan *, unsigned int);

struct PcEffParam {
    int m_kind;
    int m_unk04;
    int m_delay;
    int m_parent;
    EffVec4A8 m_pos;
    float m_rot[3];
    int m_num;
    int m_pad[20];
};
extern "C" void gamAddObjectEffect(GamMan *, void *, int);
extern "C" int s2dMesSetAnimated(S2dMes *, int, int);
extern "C" int isWindowOpen__8MagScenei(void *, int);
extern int g_itemMysteryNamePtr;
extern "C" int s2dMesSetOffset(S2dMes *, int, int, int);
extern "C" int s2dMesSetPos(S2dMes *, int, int, int);
extern "C" void setActorLight__9MagSystemii(void *, int, int);
extern "C" void ror_assert(const char *, int, const char *);
extern "C" void gamDropMap(GamMan *, int);
#ifdef NON_MATCHING
// m2c's field access, for the drafts below only.
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
#endif
extern "C" void FlushCache(int);
// ee-gcc 2.96 ICEs on a plain prototype of __builtin_new in this file, so the
// allocator entry point keeps its asm alias.
extern "C" void objUpdateSector(ObjStat *);
extern "C" void objFindSector(ObjStat *);
extern "C" int achrIsMoveDone(ACHRstat *);
extern "C" float vecToYaw(float, float);
extern const char D_002FB330[];
extern const char D_002FB350[];
extern "C" void gamInit(GamMan *);
extern "C" void gamLoadChapterSe(GamMan *, int, int);
extern "C" int gamIsItemTakeable(GamMan *, unsigned int);
extern "C" void gamDropObjects(GamMan *);
extern "C" void achrSetValue(ACHRstat *, int, void *);
extern int D_002B8F50;
extern GamTaskMan g_gamTaskMan;
// Translated mechanically from m2c drafts: only what matches byte for byte.

static inline void *gamSub22220() { return g_gamMan.getUnqMan(); }

extern "C" void gamDropAndInit(GamMan *self)
{
    gamDropAllObjects(self);
    gamInit(self);
}

extern "C" void gamInit(GamMan *self)
{
    self->m_sysFlg2 = 0x8000;
    self->m_vcount = 0;
    self->m_sysFlg = 0;
    self->m_pcCostume2 = self->m_pcCostume = self->m_murderChrNo = self->m_dogChrNo = self->m_pcChrNo = -1;
    self->m_pcActor = 0;
    self->m_pcLastMot = -1;
    self->m_pcEquipItemChrID = -1;
    self->m_pc = 0;
    self->m_dog = 0;

    typedef GamPool<GamStatElem, 0x100> StatPool;
    StatPool *stats = new StatPool;
    stats->init();
    self->m_statList = stats;
    stats->clearUsed();

    BedMemory *memory = &g_bedMemory;
    const char *file = D_002FB3C8;
    DOOR_OBJ_HEAD *door = static_cast<DOOR_OBJ_HEAD *>(memory->alloc(0x5020, file, 0x156, 0, 1));
    self->m_doorObjHead = door;
    self->m_doorObj = reinterpret_cast<DOOR_OBJ *>(door + 1);
    self->m_savedDoors = static_cast<GamElem18BC0 *>(memory->alloc(0x600, file, 0x159, 0, 1));
    self->m_savedObjs = static_cast<GamPair *>(memory->alloc(0xC00, file, 0x15B, 0, 1));
    self->m_removed = static_cast<int *>(memory->alloc(0x5A4, file, 0x15E, 0, 1));
    self->m_evtPack = reinterpret_cast<int>(memory->alloc(0xA0000, file, 0x15F, 0, 1));
    self->m_entryPoints = reinterpret_cast<int>(memory->alloc(0x4000, file, 0x161, 0, 1));
    self->m_placed = static_cast<FCHRstat *>(memory->alloc(0x42000, file, 0x162, 0, 1));
    memset(self->m_removed, 0, 0x5A4);

    register int eight PS2_REG("$16") = 8;
    register int one PS2_REG("$17") = 1;
    register int four PS2_REG("$19") = 4;
    register int five PS2_REG("$20") = 5;
    register int minusOne PS2_REG("$18") = -1;
    self->m_optSndOutput = 0;
    self->m_optVib = one;
    self->m_unk21F94 = one;
    self->m_optNoise = four;
    self->m_optMasterVol = five;
    self->m_optSeVol = eight;
    self->m_optAdpcmVol = eight;
    self->m_noiseSaved = minusOne;
    self->m_noiseLevel = 0x80;

    gamApplySetting(self, 0, 5);
    gamApplySetting(self, 1, self->m_optNoise);
    gamApplySetting(self, 2, self->m_optAdpcmVol);
    gamApplySetting(self, 3, self->m_optSeVol);
    gamApplySetting(self, 6, self->m_optSndOutput);
    trgInit(reinterpret_cast<GamTrgMan *>(self->m_trg));
    gamSndInit(self->getGamSnd());

    self->m_itemMenuReq = minusOne;
    memset(self->m_emyBlocks, 0, sizeof(self->m_emyBlocks));
    self->m_emyParam = 0;
    DOOR_OBJ_HEAD *doorHead = self->m_doorObjHead;
    int three = 3;
    int seven = 7;
    int two = 2;
    int nine = 9;
    int eleven = 0xB;
    int first = 0x7F;
    int second = 0x6F;
    int third = 0x27F;
    int fourth = 0x2FF;
    int invalidOffset = -0x33333334;
    self->m_nextNo[5] = eight;
    self->m_nextNo[6] = four;
    self->m_nextNo[7] = five;
    self->m_nextNo[8] = seven;
    self->m_nextNo[9] = two;
    self->m_nextNo[10] = nine;
    self->m_nextNo[11] = eleven;
    self->m_nextNo[13] = one;
    self->m_nextNo[4] = three;
    self->m_nextNo[14] = three;
    self->m_nextNo[15] = three;
    self->m_nextNo[16] = three;
    self->m_nextNo[17] = three;
    self->m_nextNo[18] = three;
    self->m_nextNo[19] = three;
    self->m_nextNo[20] = three;
    self->m_nextNo[21] = three;
    self->m_nextNo[22] = three;
    self->m_nextNo[23] = three;
    self->m_nextNo[24] = three;
    self->m_nextNo[25] = three;
    self->m_nextNo[0] = first;
    self->m_nextNo[1] = second;
    self->m_nextNo[2] = third;
    self->m_nextNo[3] = fourth;
    self->m_nextNo[12] = 0;
    doorHead->m_doorCount = 0;
    self->m_placement = invalidOffset;
    gamResetWorld(self);
}

extern "C" void gamResetForContinue(GamMan *self)
{
    struct { char pad0[16]; } stack;
    int dog;
    int pc;

    pc = (int)self->m_pc;
    if (pc != 0) {
        achrGetValue(reinterpret_cast<ACHRstat *>(pc), 0x1C, &stack);
        achrSetValue(self->m_pc, 0x1B, &stack);
    }
    dog = (int)self->m_dog;
    if (dog != 0) {
        achrGetValue(reinterpret_cast<ACHRstat *>(dog), 0x1C, &stack);
        achrSetValue(self->m_dog, 0x1B, &stack);
    }
    func_001D84B0(self);
    self->m_pcType = 0;
    self->m_emyOid1 = 0;
    self->m_emyOid2 = 0;
    (*(int *)&self->m_vcount) = 0;
}

extern "C" void gamResetWorld(GamMan *self)
{
    int noTask = -1;
    unsigned short emptyItem = 0xA00;
    int margin = 10;
    int extent = 0x100;

    self->m_pcEquipItemOID = 0;
    self->m_pcEquipItem = emptyItem;
    self->m_findTargetItem = emptyItem;
    self->m_equipNum = 0;
    self->m_inuTask = noTask;
    self->m_sysMsgHND = noTask;
    self->m_msgTaskID = noTask;
    self->m_selectTaskID = noTask;
    self->m_unk222A8 = noTask;
    self->m_seqEvtTaskID = noTask;
    self->m_movieTaskID = noTask;
    self->m_bgLoadTaskID = noTask;
    self->m_camTaskID = noTask;
    self->m_camPathSet = noTask;
    self->m_itemUseTaskID = noTask;
    self->m_inuMode = 2;
    self->m_callBackMenu[0] = 0;
    self->m_callBackMenu[1] = 0;
    self->m_callBackEhon[0] = 0;
    self->m_callBackEhon[1] = 0;
    self->m_callBackSeqEvt[0] = 0;
    self->m_callBackSeqEvt[1] = 0;
    self->m_jumpAreaAct[0] = 0;
    self->m_jumpAreaAct[1] = 0;
    self->m_msgRect.m_x = margin;
    self->m_msgRect.m_h = extent;
    self->m_msgRect.m_unk18 = 0;
    self->m_msgRect.m_unk14 = 0;
    self->m_msgRect.m_y = margin;
    self->m_msgRect.m_w = 0xFFFF;
    self->m_msgRect.m_texH = extent;

    int i;
    for (i = 0; i < 4; ++i) {
        self->m_camStack[i].m_mode = -1;
    }
    for (i = 0; i < 3; ++i) {
        self->m_savedFog[i].m_color[0] = -1.0f;
    }

    self->m_camDepth = 0;
    self->m_cameraTarget = 0;
    self->m_maps.clearUsed();
    self->m_mapActors.clearUsed();
    self->m_unk202C0.clearUsed();
    self->m_objEffects.clearUsed();

    // Never read (as in the game): the noise level and saved level, as in the
    // constructor.
    struct { int m_level; int m_saved; } noise;
    noise.m_level = 0x80;
    noise.m_saved = -1;
    gamSndClearChannels(self->getGamSnd(), 0);
    self->m_hitRange[0] = 35.0f;
    self->m_hitRange[1] = 40.0f;
    self->m_hitRange[2] = 55.0f;
    self->m_unk2236C[0][0] = 0;
    self->m_unk2236C[1][0] = 0;
    self->m_unk2236C[2][0] = 0;
    self->m_unk2236C[3][0] = 0;
    self->m_msgMode = 0;
    self->m_pcType = 0;
    self->m_emyOid1 = 0;
    self->m_emyOid2 = 0;
    self->m_unk21F54 = 0;
    self->m_removedMax = 0;
    memset(self->m_placedOids, 0, 0x180);

    self->m_unk225E4 = 0;
    self->m_p_keep_buf = 0;
    self->m_unk225F0 = 0;
    gamSetSysFlg40000(self);
    gamClearItems(self);
    self->m_itemStock.clearUsed();
    self->m_sectorLayer = 0;
    func_001D84A8(self);
}

extern "C" void gamRelocatePackedTable(GamMan *self, int *hdr)
{
    int *cur;
    register int *table PS2_REG("$8");
    register int base PS2_REG("$7");
    register int count PS2_REG("$9");
    register int rem PS2_REG("$3");

    cur = hdr + 8;
    base = *cur;
    table = cur;
    self->m_packedTable = table;
    cur = hdr + 9;
    *table = 0;
    count = 0;
    while (*cur != 0) {
        *cur -= base;
        cur++;
        count++;
    }
    if ((int)cur & 0xF) {
        cur = (int *)((ADDRESS_INT)cur / 0x10 * 0x10 + 0x10);
    }
    base = (int)cur;
    cur = table;
    if (count > 0) {
        rem = count;
        do {
            rem--;
            *cur = base + *cur + 0x10;
            cur++;
        } while (rem != 0);
    }
    self->m_unk22204 = (int *)base;
}

extern "C" int gamGetPackedTableEntry(GamMan *self, int theIdx)
{
    int *table = self->m_packedTable;

    return table[theIdx];
}

extern "C" void func_001C1A88(GamMan *) {
}

extern "C" void gamClearFrameBuffer(int arg0, int buf)
{
    sceGsLoadImage image;

    memset((void *)buf, 0, 0x100000);
    sceGsSetDefLoadImage(&image, 0, 8, 0, 0, -4, 0x200, 0xE4);
    FlushCache(0);
    sceGsExecLoadImage(&image, (void *)buf);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(&image, 0, 8, 0, 0, 0xDC, 0x200, 0xE4);
    FlushCache(0);
    sceGsExecLoadImage(&image, (void *)buf);
    sceGsSyncPath(0, 0);
}

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB3C0);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB3C8);

extern "C" void gamSndCommand(GamSndMan *, int, int, int, int, int);
extern "C" char *seqGetGlobalName(char *, int, int);
struct GamTrgUnqHeader;
extern "C" void unqInit(GamUnqMan *, GamTrgUnqHeader *);
extern "C" void gamSndSetSeTable(GamSndMan *, int, const GamSndSETable *);
extern "C" void gamSndSetStreamTable(GamSndMan *, int, const GamSndStreamTable *);
extern "C" void scrLoadGlobal(ScrMan *, void *);
extern "C" void func_001F8FB8();
extern void *heapRealloc(void *, int);

extern "C" void gamLoadCommon(GamMan *self)
{
    GamSndMan *sound = self->getGamSnd();
    gamSndCommand(sound, 0x11, 0, 0, 0, -1);

    {
        FileReader reader;
        self->m_curStat = 0;
        void *buffer = g_bedMemory.alloc(0x101480, D_002FB3C8, 0x346, 0, 1);
        FileReadReq request;
        request.init();
        char path[0x40];
        const char *name = seqGetGlobalName(path, sizeof(path), 1);
        register int readFlag PS2_REG("$7") = 1;
        int readSize = 0x101440;
        request.m_name = name;
        request.m_size = readSize;
        request.m_buf = buffer;
        request.m_unk08 = readFlag;
        request.m_closeOnEnd = readFlag;
        request.m_seekMode = 0;
        request.m_offset = 0;
        reader.beginRead(&request, 0);

        BedPfh pack(request.m_buf);
        BedPfh *view = &pack;
        char *top = (char *)view->m_top;
        char *end = top + view->getSize();
        view->getNumFile();
        heapRealloc(top, end - top);

        unqInit(reinterpret_cast<GamUnqMan *>(self->m_unq),
                      reinterpret_cast<GamTrgUnqHeader *>(pack.getFileTop(0)));
        void *initialBank = pack.getFileTop(1);
        register unsigned int soundOffset PS2_REG("$17") = offsetof(GamMan, m_snd);
        gamSndOpenBankByName(sound, const_cast<char *>("0000.se"), initialBank, 0);

        void *bank = pack.getFileTop(2);
        register GamSndMan *bankSound PS2_REG("$4") = sound;
        gamSndOpenBankByName(bankSound, const_cast<char *>(D_002FB418), bank, 0);

        const GamSndSETable *effects = reinterpret_cast<const GamSndSETable *>(pack.getFileTop(3));
        register GamSndMan *tableSound PS2_REG("$17");
        tableSound = reinterpret_cast<GamSndMan *>(reinterpret_cast<char *>(self) + soundOffset);
        gamSndSetSeTable(tableSound, 0, effects);

        void *script = pack.getFileTop(4);
        scrLoadGlobal(&g_scrMan, script);
        gamSndSetStreamTable(tableSound, 0, reinterpret_cast<const GamSndStreamTable *>(pack.getFileTop(5)));
        heapRealloc(top, 0x60000);
    }

    func_001F8FB8();
}

extern "C" void gamCopyOldDoors(GamMan *, DOOR_OBJ_HEAD *dst_header, const DOOR_OBJ_HEAD *src_header, int count)
{
    *dst_header = *src_header;
    DstEntry1F84 *dst = (DstEntry1F84 *)(dst_header + 1);
    const Entry1F84 *src = (const Entry1F84 *)(src_header + 1);
    if (count > 0) {
        do {
            dst->entry = *src;
            dst++;
            src++;
        } while (--count != 0);
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB418);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FB438);

extern "C" int wrdLoad(WrdSrv *, int);
extern "C" int objSave(ObjStat *, ObjStatSave *);
extern "C" void scrLoadWorld(ScrMan *, ScrBlock18000 *);
extern "C" void func_001C46F4(GamMan *, void *);
extern "C" void gamLoadChapterAudio(GamMan *, int);

extern "C" void gamLoadChapter(GamMan *self, int chapter)
{
    MagSystem *system = reinterpret_cast<MagSystem *>(&g_magSystem);
    system->clearSepia();
    GamSndMan *sound = self->getGamSnd();
    gamSndCloseBank(sound, 0xC);
    gamSndCloseBank(sound, 0x1F);
    wrdLoad(&g_wrdSrv, chapter);
    self->setSysFlg2(0x3800);
    sound->m_mode = 1;
    if (self->m_chapter == 6 && g_magGameBits->chkFlag(15)) {
        self->setSysFlg2(0x20000000);
    }

    if (reinterpret_cast<ScrVarBufB *>(g_scrMan.m_varBufB)->chkFlag(0x4F)) {
        if (self->getPcChrNo() != -1 && self->m_pc) {
            objSave(self->m_pc, reinterpret_cast<ObjStatSave *>(self->m_pcSave));
            gamRemoveObject(self, self->m_pcOid);
            self->m_pcChrNo = -1;
            self->m_pcLastMot = -1;
        }
        if (self->getDogChrNo() != -1 && self->m_dog) {
            objSave(self->m_dog, reinterpret_cast<ObjStatSave *>(self->m_dogSave));
            gamRemoveObject(self, self->m_dogOid);
            self->m_dogChrNo = -1;
        }
    }
    reinterpret_cast<ScrVarBufB *>(g_scrMan.m_varBufB)->clrFlag(0x28);

    {
        FileReader reader;
        self->m_chapter = chapter;
        self->m_curStat = 1;
        FileReadReq request;
        char path[0x40];
        snprintf(path, sizeof(path), "data/SEQ/W%03d/W000.WRD", chapter);
        char storage[0x1840];
        int i = 0x40 - reinterpret_cast<ADDRESS_INT>(storage) % 0x40;
        request.init();
        request.m_name = path;
        request.m_unk08 = 1;
        request.m_seekMode = 0;
        request.m_offset = 0;
        request.m_size = 0x1800;
        request.m_buf = &storage[i];
        request.m_closeOnEnd = 1;
        reader.beginRead(&request, 0);
        BedPfh pfh1(request.m_buf);
        if (pfh1.getFileOffset(0) > 0x1800) {
            ror_assert(D_002FB3C8, 0x489, "pfh1.getFileOffset(0) <= (2048) * 3");
        }
        int readSize = (pfh1.getSize() + 0x7FF) / 0x800 * 0x800;
        void *buffer = g_bedMemory.alloc(readSize, D_002FB3C8, 0x48E, 0, 1);
        func_001C46F4(self, buffer);
        request.init();
        request.m_size = readSize;
        request.m_name = path;
        request.m_unk08 = 1;
        request.m_seekMode = 0;
        request.m_offset = 0;
        request.m_buf = buffer;
        request.m_closeOnEnd = 1;
        reader.beginRead(&request, 0);

        BedPfh pfh2(request.m_buf);
        scrLoadWorld(&g_scrMan, static_cast<ScrBlock18000 *>(pfh2.getFileTop(0)));
        const DOOR_OBJ_HEAD *doors = static_cast<const DOOR_OBJ_HEAD *>(pfh2.getFileTop(1));
        int count = doors->m_doorCount;
        if (doors->m_version == 1) {
            *self->m_doorObjHead = *doors;
            memcpy(self->m_doorObj, doors + 1, count * sizeof(DOOR_OBJ));
        } else {
            gamCopyOldDoors(self, self->m_doorObjHead, doors, count);
        }

        int size = pfh1.getFileOffset(3) - pfh2.getFileOffset(2);
        memcpy(reinterpret_cast<void *>(self->m_entryPoints), pfh2.getFileTop(2), size);
        int size2 = pfh1.getFileOffset(5) - pfh2.getFileOffset(4);
        memcpy(reinterpret_cast<void *>(self->m_evtPack), pfh2.getFileTop(4), size2);
        BedPfh *view = &pfh2;
        if (0) {
            // The loose files of a debug build: only their names are left in the game.
            const char *dir = path;
            snprintf(path, sizeof(path), "data/%s/w%03d/door_obj.bin", dir, chapter);
            snprintf(path, sizeof(path), "data/%s/w%03d/jump_pos_tbl.bin", dir, chapter);
            snprintf(path, sizeof(path), "data/%s/w%03d/w000.seq", dir, chapter);
        }
        char *top = reinterpret_cast<char *>(view->m_top);
        int packSize = view->getSize();
        packSize = view->getNumFile();
        heapRealloc(top, view->getSize());
        heapFree(buffer);
        self->m_chapter = chapter;
    }

    gamLoadChapterAudio(self, self->m_chapter);
    float position[4];
    float rotation[4];
    memset(position, 0, sizeof(position));
    position[1] = 1000.0f;
    memset(rotation, 0, sizeof(rotation));
    rotation[0] = -1.5707963f;
    gamSetCameraMode(self, 1, 0, 0);
    DogCamera *camera = g_magSystem.m_scene.getCamera();
    camera->setPos(position);
    camera->setRot(rotation);
    gamClearObjFlag(self, self->m_pc ? self->m_pc->getOID() : 0, 1);
    gamClearObjFlag(self, self->m_dog ? self->m_dog->getOID() : 0, 1);
}

// Reads one sound bank and hands it to the sound manager. A macro: as an inline
// function its strings and the manager are computed before the request.
#define LOAD_SE_BANK(path, bank) \
    { \
        FileReadReq request; \
        request.init(); \
        request.m_name = path; \
        request.m_unk08 = 1; \
        request.m_seekMode = 0; \
        request.m_offset = 0; \
        request.m_size = 0x80000; \
        request.m_buf = buffer; \
        request.m_closeOnEnd = 1; \
        reader.beginRead(&request, 0); \
        gamSndOpenBankByName(self->getGamSnd(), const_cast<char *>(bank), buffer, 0); \
    }

extern "C" void gamLoadChapterSe(GamMan *self, int chapter, int loadCommon)
{
    void *buffer = g_bedMemory.alloc(0x101480, D_002FB3C8, 0x5E5, 0, 1);
    FileReader reader;
    switch (chapter) {
    case 1:
        LOAD_SE_BANK("data/snd/xv/3200.se", "3200.se");
        break;
    case 2:
        LOAD_SE_BANK("data/snd/xv/3201.se", "3201.se");
        break;
    case 3:
        LOAD_SE_BANK("data/snd/xv/3202.se", "3202.se");
        break;
    case 4:
        LOAD_SE_BANK("data/snd/xv/3203.se", "3203.se");
        break;
    case 5:
    case 13:
        LOAD_SE_BANK("data/snd/xv/3204.se", "3204.se");
        break;
    case 6:
        LOAD_SE_BANK("data/snd/xv/3205.se", "3205.se");
        break;
    case 7:
        LOAD_SE_BANK("data/snd/xv/3206.se", "3206.se");
        break;
    case 8:
        LOAD_SE_BANK("data/snd/xv/3207.se", "3207.se");
        break;
    case 10:
        LOAD_SE_BANK("data/snd/xv/3208.se", "3208.se");
        break;
    case 11:
        LOAD_SE_BANK("data/snd/xv/3209.se", "3209.se");
        break;
    case 12:
        LOAD_SE_BANK("data/snd/xv/3210.se", "3210.se");
        break;
    }
    if (loadCommon != 0) {
        switch (chapter) {
        case 1:
        case 7:
        case 13:
            LOAD_SE_BANK("data/snd/xv/1102.se", "1102.se");
            break;
        case 5:
            LOAD_SE_BANK("data/snd/xv/1101.se", "1101.se");
            break;
        case 6:
            LOAD_SE_BANK("data/snd/xv/1103.se", "1103.se");
            break;
        case 2:
        case 3:
        case 4:
        case 10:
        case 11:
        case 12:
            LOAD_SE_BANK("data/snd/xv/1100.se", "1100.se");
            break;
        case 8:
            LOAD_SE_BANK("data/snd/xv/1104.se", "1104.se");
            break;
        }
    }
    heapFree(buffer);
}

extern "C" void gamLoadChapterAudio(GamMan *self, int chapter)
{
    void *buffer = g_bedMemory.alloc(0x101480, D_002FB3C8, 0x62B, 0, 1);
    FileReader reader;
    GamSndMan *sound = self->getGamSnd();
    gamSndCommand(sound, 0x11, 0, 0, 0, -1);
    gamSndCloseBank(sound, 0xA);
    gamSndCloseBank(sound, 0xB);
    gamSndCloseBank(sound, 0x20);
    gamSndCloseBank(sound, 0x1F);
    gamSndCloseBank(sound, 0xC);

    switch (chapter) {
    case 1:
    case 7:
    case 13:
        LOAD_SE_BANK("data/snd/xv/1001.se", "1001.se");
        LOAD_SE_BANK("data/snd/xv/1102.se", "1102.se");
        break;
    case 5:
        LOAD_SE_BANK("data/snd/xv/1001.se", "1001.se");
        LOAD_SE_BANK("data/snd/xv/1101.se", "1101.se");
        break;
    case 6:
        LOAD_SE_BANK("data/snd/xv/1001.se", "1001.se");
        LOAD_SE_BANK("data/snd/xv/1103.se", "1103.se");
        break;
    case 2:
    case 3:
    case 4:
    case 10:
    case 11:
    case 12:
        LOAD_SE_BANK("data/snd/xv/1000.se", "1000.se");
        LOAD_SE_BANK("data/snd/xv/1100.se", "1100.se");
        break;
    case 8:
        LOAD_SE_BANK("data/snd/xv/1002.se", "1002.se");
        LOAD_SE_BANK("data/snd/xv/1104.se", "1104.se");
        break;
    }
    switch (chapter) {
    case 1:
        LOAD_SE_BANK("data/snd/xv/3200.se", "3200.se");
        break;
    case 2:
        LOAD_SE_BANK("data/snd/xv/3201.se", "3201.se");
        break;
    case 3:
        LOAD_SE_BANK("data/snd/xv/3202.se", "3202.se");
        break;
    case 4:
        LOAD_SE_BANK("data/snd/xv/3203.se", "3203.se");
        break;
    case 5:
    case 13:
        LOAD_SE_BANK("data/snd/xv/3204.se", "3204.se");
        break;
    case 6:
        LOAD_SE_BANK("data/snd/xv/3205.se", "3205.se");
        break;
    case 7:
        LOAD_SE_BANK("data/snd/xv/3206.se", "3206.se");
        break;
    case 8:
        LOAD_SE_BANK("data/snd/xv/3207.se", "3207.se");
        break;
    case 10:
        LOAD_SE_BANK("data/snd/xv/3208.se", "3208.se");
        break;
    case 11:
        LOAD_SE_BANK("data/snd/xv/3209.se", "3209.se");
        break;
    case 12:
        LOAD_SE_BANK("data/snd/xv/3210.se", "3210.se");
        break;
    }
    heapFree(buffer);
}

extern "C" void gamShowMapObjects(GamMan *self)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    int area;
    int chrNo;
    int model;
    float pos[4];

    if (self->m_avfchrList.size() != 0) {
        ((GamList_C387C *)&self->m_avfchrList)->clear();
    }

    it = self->m_vfchrList.begin();
    last = self->m_vfchrList.end();
    while (it != last) {
        int oid = (*it)->getOID();
        fchrGetValue(*it, 8, &area);
        if (area == self->m_mapNo) {
            fchrGetValue(*it, 0x1000, &model);
            fchrGetPos(*it, pos);
            if (model != 0xFFFF && model != 0) {
                gamShowPlacedObject(self, model, oid, (int)pos);
                fchrGetValue(*it, 3, &chrNo);
                if ((*it)->checkFlg(1) || (*it)->checkFlg(0x200000)) {
                    objSetHide((ObjStat *)(*it), 1);
                }
            }
        }
        ++it;
    }
}

extern "C" void gamLoadAreaFromPack(GamMan *self, void *pack)
{
    int cnt = 0;
    gamShowMapObjects(self);
    func_001C1A88(self);
    BedPfh pfh(pack);
    int num = pfh.getSize();
    num = pfh.getNumFile();
    unsigned short *tbl = (unsigned short *)pfh.getFileTop(0);
    unsigned short idx = 0;
    for (cnt = 0; tbl[idx] != 0xFFFF && cnt < num; cnt++) {
        idx++;
    }
    cnt = 1;
    pfh.getFileTop(cnt);
    cnt = (unsigned short)(num - idx - 6) + idx + 2;
    scrLoadArea(&g_scrMan, 2, (ScrBlock30000 *)(pfh.getFileTop(cnt)));
    pfh.getFileTop(cnt + 1);
    mapReadInfo((GamMapObj *)self->m_mapObj, pfh.getFileTop(cnt + 2));
}

extern "C" void gamSetPcPos(GamMan *, float *);
extern "C" void gamSetPcRot(GamMan *, float *);

// Map entry positions. An area of -1 ends the table.
struct GamMapEntryPoint {
    int m_area;
    int m_unk04[3];
    float m_position[3];
    float m_yaw;
};

extern "C" void gamPlacePlayer(GamMan *self)
{
    float position[4];
    float rotation[4];
    memset(position, 0, sizeof(position));
    register float *angles PS2_REG("$19") = rotation;
    memset(angles, 0, sizeof(rotation));

    register unsigned int flags PS2_REG("$2") = self->m_sysFlg2;
    register unsigned int keepFlags PS2_REG("$3") = 0x7FFFFFFFU;
    register int noPlacement PS2_REG("$4") = -0x33333334;
    int selection = self->m_placement;
    self->m_sysFlg2 = flags & keepFlags;
    if (selection == noPlacement) {
        return;
    }
    self->m_sysFlg |= 0x4000;

    register float *placePosition PS2_REG("$5");
    register GamMan *placeSubject PS2_REG("$4");
    if (selection < 0 && selection != -0x33333335) {
        register const GamMapEntryPoint *entry PS2_REG("$6") =
            reinterpret_cast<const GamMapEntryPoint *>(self->m_entryPoints);
        if (entry->m_area == -1) {
            return;
        }
        int found = 0;
        register int count PS2_REG("$4") = 1;
        do {
            if (entry->m_area == self->m_mapNo) {
                ++found;
                if (-selection == found) {
                    placePosition = position;
                    placeSubject = self;
                    position[0] = entry->m_position[0];
                    position[1] = entry->m_position[1];
                    float z = entry->m_position[2];
                    rotation[0] = 0.0f;
                    position[2] = z;
                    float yaw = entry->m_yaw;
                    rotation[2] = 0.0f;
                    rotation[1] = yaw;
                    goto place_player;
                }
            }
            ++entry;
            if (entry->m_area == -1) {
                return;
            }
        } while (count++ < 0x200);
        return;
    } else if (self->m_placement == -0x33333335) {
        rotation[0] = 0.0f;
        rotation[1] = self->m_pcPosSave[3];
        rotation[2] = 0.0f;
        rotation[3] = 0.0f;
        gamSetPcPos(self, self->m_pcPosSave);
        gamSetPcRot(self, angles);

        rotation[1] = self->m_dogPosSave[3];
        rotation[0] = 0.0f;
        rotation[2] = 0.0f;
        rotation[3] = 0.0f;
        gamSetPos(self, self->m_dogOid, self->m_dogPosSave);
        gamSetRot(self, self->m_dogOid, angles);
        goto placed;
    } else {
        register ObjStat *object PS2_REG("$16") = gamFindDoor(self, selection);
        if (object == 0) {
            return;
        }
        fchrGetPos(object, position);
        const double pi = 3.1415926535897932384626433832795;
        const double fullTurn = 6.283185307179586476925286766559;
        register double lower PS2_REG("$20") = -pi;
        fchrGetRot(object, angles);

        float yaw = rotation[1];
        if (yaw < lower) {
            yaw += fullTurn;
        }
        register double upper PS2_REG("$18") = pi;
        if (yaw > upper) {
            yaw -= fullTurn;
        }

        int doorAreas[2];
        float facing = yaw;
        gamQueryDoor(self, self->m_placement, 0xC, doorAreas, 0);
        if (doorAreas[1] == self->m_mapNo) {
            float oppositeYaw = facing + upper;
            if (oppositeYaw < lower) {
                oppositeYaw += fullTurn;
            }
            if (oppositeYaw > upper) {
                oppositeYaw -= fullTurn;
            }
            facing = oppositeYaw;
        }

        rotation[1] = facing;
        register float distance PS2_REG("$f20") = 50.0f;
        position[0] += sinf(facing) * distance;
        float zOffset = cosf(rotation[1]) * distance;
        float z = position[2];
        placePosition = position;
        placeSubject = self;
        position[2] = z + zOffset;
    }

place_player:
    gamSetPcPos(placeSubject, placePosition);
    gamSetPcRot(self, angles);
    gamPlaceDogByPc(self);

placed:
    self->m_sysFlg |= 0x20;
}

extern "C" void gamRestoreChars(GamMan *self)
{
    if (self->chkSysFlg2(0x40)) {
        gamSetDogMode(self, self->m_inuMode);
        objLoad(self->m_pc, (const ObjStatSave *)self->m_pcSave);
        if (self->m_dog != 0) {
            objLoad(self->m_dog, (const ObjStatSave *)self->m_dogSave);
        }
        GamElem18BC0 *p = self->m_savedDoors;
        while (p->m_oid != 0) {
            unsigned int doorVal = p->m_doorBits;
            gamQueryDoor(self, p->m_oid, 0x11, &doorVal, 0);
            doorVal = p->m_state;
            gamQueryDoor(self, p->m_oid, 4, &doorVal, 0);
            p++;
        }
        if (!self->chkSysFlg2(0x400)) {
            gamApplySetting(self, 0, self->m_optMasterVol);
            gamApplySetting(self, 1, self->m_optNoise);
            gamApplySetting(self, 2, self->m_optAdpcmVol);
            gamApplySetting(self, 3, self->m_optSeVol);
            gamApplySetting(self, 6, self->m_optSndOutput);
            gamApplySetting(self, 7, self->m_optVib);
            self->m_sysFlg2 &= ~0x400;
        }
        if (self->m_findTargetItem != 0xA00) {
            gamSetFindTarget(self, self->m_findTargetItem);
        }
    }
    if (reinterpret_cast<unsigned int *>(g_scrMan.m_varBufB)[2] & 0x8000) {
        if (self->m_pc != 0) {
            objLoad(self->m_pc, (const ObjStatSave *)self->m_pcSave);
            objLoad(self->m_dog, (const ObjStatSave *)self->m_dogSave);
            unsigned int *p = &reinterpret_cast<unsigned int *>(g_scrMan.m_varBufB)[2];
            *p &= ~0x8000;
        }
    }
    self->unsetSysFlg2(0x2000);
}

extern "C" void gamRestoreObjects(GamMan *self)
{
    if (self->m_pcEquipItem != 0xA00) {
        gamEquipItem(self, self->m_pcEquipItem);
    }
    if (self->chkSysFlg2(0x40)) {
        self->unsetSysFlg2(0x40);
        self->m_placement = -0x33333335;
        int i = 0;
        gamPlacePlayer(self);
        gamSndSetKept(self->getGamSnd(), self->getBgm());
        gamSndPlayKept(self->getGamSnd(), 1, 0, 0);
        GamPair *entry = self->m_savedObjs;
        unsigned int key = entry->m_key;
        while (key != 0 && i < 0x180) {
            if (entry->m_val & 4) {
                gamSetObjFlag((GamMan *)self, key, 4);
            } else {
                gamClearObjFlag((GamMan *)self, key, 4);
            }
            if (entry->m_val & 1) {
                gamSetObjFlag((GamMan *)self, key, 1);
            } else {
                gamClearObjFlag((GamMan *)self, key, 1);
            }
            if (entry->m_val & 0x40) {
                gamSetObjFlag((GamMan *)self, key, 0x40);
            } else {
                gamClearObjFlag((GamMan *)self, key, 0x40);
            }
            if (entry->m_val & 0x80) {
                gamSetObjFlag((GamMan *)self, key, 0x80);
            } else {
                gamClearObjFlag((GamMan *)self, key, 0x80);
            }
            if (entry->m_val & 0x10) {
                gamSetObjFlag((GamMan *)self, key, 0x10);
            } else {
                gamClearObjFlag((GamMan *)self, key, 0x10);
            }
            entry++;
            key = entry->m_key;
            i++;
        }
    }
    self->unsetSysFlg2(0x1000);
    self->unsetSysFlg2(0x800);
}

extern "C" void gamResetObjectMotions(GamMan *self)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    GamList<ObjStat *> *list = self->getAVFchrListPtr();

    it = list->begin();
    last = list->end();

    while (it != last) {
        ObjStat *actor = *it;
        MagScene *scene = g_magSystem.getScene();
        int chrId = actor->getChrID();
        sceneChangeMotion(scene, chrId, 1, 0, 0, 0, 0.016666694f);
        ++it;
    }
}

extern "C" void gamHoldPcMotion(GamMan *self)
{
    DogActor *actor = self->m_pcActor;
    if (actor != 0) {
        actor->m_motion_now.m_main.m_speed = 9.999999583953922e-08f;
    }
}

extern "C" void func_001C46F4(GamMan *, void *) {
}

extern "C" void gamShowMapName(GamMan *self)
{
    if (wrdGetRoom(&g_wrdSrv, self->m_mapNo) != 0) {
        sprintf(g_gamMsgFormatBuf, "%s #f060 \n", mapGetName(static_cast<GamMapObj *>(self->getMapObjPtr()), 2, -1));
        GamMsgRect param;
        param.m_x = 0x30;
        param.m_y = 0xE0;
        param.m_w = 0xFFFF;
        param.m_h = 0x100;
        param.m_texH = 0x20;
        param.m_unk14 = 0;
        param.m_unk18 = 0;
        gamSetMessageRect(self, &param);
        gamShowMessage(self, g_gamMsgFormatBuf, 0, 0xB4);
    }
}

extern "C" void effStartFog3();
extern "C" int seqGetDir();
extern "C" int sceneBindActor(MagScene *self, I3dDraw *theDraw, int theID, void *thePtr, int theA);
extern "C" void gamDressPlayers(GamMan *self);
extern "C" void gamReloadSeAll(GamMan *self);
extern "C" void gamReloadSe(GamMan *self);
void printFreeMem();                    // unk/TskCamera.cpp
// Builds the area self->m_mapNo: reads its pack (data/<lang>/Wnnn/Annn/
// Annn.ARA; its first sectors, then all of it), hands the script to ScrMan and
// makes a hidden actor of every model in it, listed in m_mapActors.
extern "C" void gamLoadArea(GamMan *self)
{
    self->m_realMemSize = 0;
    self->setSysFlg2(0x8001800);
    self->m_pcPos[0] = -100000.0f;
    self->m_pcPos[1] = -100000.0f;
    self->m_pcPos[2] = -100000.0f;
    self->m_pcPos[3] = 0.0f;
    self->m_dogPos[0] = -100000.0f;
    self->m_dogPos[1] = -100000.0f;
    self->m_dogPos[2] = -100000.0f;
    self->m_dogPos[3] = 0.0f;
#ifdef ROR_ENHANCE
    ror_enhance_hide();
    ror_enhance_dress(self);
#endif
    if (self->chkSysFlg2(0x10000000)) {
        gamDressPlayers(self);
    }
    effStartFog3();
    gamShowMapObjects(self);
    if (self->m_sysFlg2 & 0x1000000) {
        gamReloadSeAll(self);
        self->m_sysFlg2 &= ~0x1000000;
    } else if (self->m_sysFlg2 & 0x2000000) {
        gamReloadSe(self);
        self->m_sysFlg2 &= ~0x2000000;
    }
    FileReader reader;
    func_001C1A88(self);
    FileReadReq request;
    char path[0x40];
    GamElem1F880 elem;
    snprintf(path, sizeof(path), "data/%s/W%03d/A%03d/A%03d.ARA", (const char *)seqGetDir(), self->m_chapter, self->m_mapNo, self->m_mapNo);
    char storage[0x1840];
    int cnt = 0x40 - reinterpret_cast<ADDRESS_INT>(storage) % 0x40;
    request.init();
    request.m_name = path;
    request.m_unk08 = 1;
    request.m_seekMode = 0;
    request.m_offset = 0;
    request.m_size = 0x1800;
    request.m_buf = &storage[cnt];
    request.m_closeOnEnd = 1;
    reader.beginRead(&request, 0);
    BedPfh pfh1(request.m_buf);
    int readSize = (pfh1.getSize() + 0x7FF) / 0x800 * 0x800;
    void *buffer = g_bedMemory.alloc(readSize, D_002FB3C8, 0xA0C, 0, 0x101);
    func_001C46F4(self, buffer);
    request.init();
    request.m_name = path;
    request.m_unk08 = 1;
    request.m_seekMode = 0;
    request.m_offset = 0;
    request.m_size = readSize;
    request.m_buf = buffer;
    request.m_closeOnEnd = 1;
    reader.beginRead(&request, 0);
    BedPfh pfh(request.m_buf);
    if (0) {
        // The loose files of a debug build: only their names are left in the game.
        const char *dir = path;
        snprintf(path, sizeof(path), "data/%s/w%03d/a%03d/a%03d", dir, 0, 0, 0);
        snprintf(path, sizeof(path), "%s.seq", dir);
    }
    BedPfh *view = &pfh;
    void *top = view->m_top;
    int num = view->getSize();
    num = view->getNumFile();
    unsigned short *tbl = (unsigned short *)pfh.getFileTop(0);
    cnt = 0;
    unsigned short idx = 0;
    for (; tbl[idx] != 0xFFFF && cnt < num; cnt++) {
        idx++;
    }
    cnt = 1;
    pfh.getFileTop(cnt);
    cnt = (unsigned short)(num - idx - 6) + idx + 2;
    scrLoadArea(&g_scrMan, 2, (ScrBlock30000 *)(pfh.getFileTop(cnt)));
    pfh.getFileTop(cnt + 1);
    mapReadInfo((GamMapObj *)self->m_mapObj, pfh.getFileTop(cnt + 2));
    cnt--;
    while (idx != 0) {
        void *actorData = pfh.getFileTop(cnt);
        MagSystem *system = &g_magSystem;
        int actor = sceneBindActor(system->getScene(), &system->m_draw, tbl[idx - 1], actorData, 1);
        elem.m_kind = 1;
        elem.m_id = tbl[idx - 1];
        elem.m_actor = actor;
        cnt--;
        setMagSceneActorHide(g_magSystem.m_scene, actor, true);
        idx--;
        self->m_mapActors.push_back(elem);
    }
    heapFree(top);
    printFreeMem();
}

extern "C" void func_001C4F30(void) {
}

extern "C" void gamLoadPcMotion(GamMan *self, int motionIdx)
{
    reinterpret_cast<MagSystem *>(&g_magSystem)->loadPcMotion(self->m_pcChrNo, motionIdx, 1);
}

extern "C" void gamUnloadPcMotion(GamMan *self, int motionIdx)
{
    reinterpret_cast<MagSystem *>(&g_magSystem)->unloadActorMotion(self->m_pcChrNo, motionIdx);
}

extern "C" void gamDropAllObjects(GamMan *self)
{
    gamDropObjects(self);
}

// Through a parameter the address of D_007812C0 is not folded into the member's.
static inline GamMan *gamMan(GamMan *self) { return self; }
extern "C" void func_001C4FC0()
{
    GamList<FCHRstat *>::iterator last = gamMan(&g_gamMan)->m_fchrList.end();
    int unused[2];   // the game's frame has a hole here
    GamList<FCHRstat *>::iterator it = gamMan(&g_gamMan)->m_fchrList.begin();
    while (it != last) {
        FCHRstat *obj = *it;
        if (((unsigned int)obj->m_oid >> 23 & 0x1F) == 9) {
            int id;
            int areas[2];
            fchrGetValue(obj, 0x41, &id);
            gamQueryDoor(&g_gamMan, id, 12, areas, 0);
        }
        it++;
    }
}

extern "C" void gamShowIcon(GamMan *self, int iconId, int show, int trackNo)
{
    if (show != 0) {
        S2dMes *s2dMes = g_magSystem.m_scene.getS2dMes();
        s2dMesClearFlag2(s2dMes, iconId);
        s2dMesResetColor(s2dMes, iconId);
        s2dMesSetShown(s2dMes, iconId, 1);
        s2dMesSetAnimated(s2dMes, iconId, 1);
        s2dMesSetTrackNo(s2dMes, iconId, (trackNo <= 0) ? 0 : (trackNo - 1));
        return;
    }

    S2dMes *s2dMes = g_magSystem.m_scene.getS2dMes();
    s2dMesSetShown(s2dMes, iconId, show);
    s2dMesSetAnimated(s2dMes, iconId, 0);
}

extern "C" void gamSetIconPos(GamMan *unused, int iconId, int posX, int posY)
{
    S2dMes *s2dMes = g_magSystem.m_scene.getS2dMes();
    s2dMesSetOffset(s2dMes, iconId, 0, 0);
    s2dMesSetPos(s2dMes, iconId, posX << 4, posY << 4);
}

extern "C" void gamFadeInIcon(GamMan *self, int iconId, int frames)
{
    S2dMes *s2dMes = g_magSystem.m_scene.getS2dMes();

    s2dMesClearFlag2(s2dMes, iconId);
    s2dMesFadeIn(s2dMes, iconId, frames);
}

extern "C" void gamFadeOutIcon(GamMan *, int theFirst, int theSecond)
{
    MagScene *scene = &g_magSystem.m_scene;
    s2dMesFadeOut(&scene->m_s2dMes, theFirst, theSecond);
}

extern "C" void gamManUpdate(GamMan *self)
{
    objClearPushed();
    self->m_vcount++;
    self->m_sysFlg &= ~0x40001;
    if ((self->m_vcount % 25) == 0) {
        self->m_sysFlg |= 1;
    }
    if (!self->chkSysFlg2(0x8000000)) {
        if (self->m_pc != 0) {
            objUpdatePos(self->m_pc, self->m_pcPos);
            objGetRot((ObjStat *)self->m_pc, (float *)self->m_pcRot);
        }
        if (self->m_dog != 0) {
            objUpdatePos(self->m_dog, self->m_dogPos);
        }
    }
    gamSndStep3D((GamSndMan *)self->m_snd, (EffVec3 *)self->m_pcPos);
    if (self->chkSysFlg(2)) {
        trgStep(self->getTrgMan(), self->m_pcPos, self->m_pcRot);
    }
}

extern "C" void func_001C53D8(GamMan *) {
}

extern "C" void gamSetPcType(GamMan *self, int pcType)
{
    self->m_pcType = pcType;
    setPlayer__9MagSystemii(&g_magSystem, self->m_pcChrNo, pcType);
}

extern "C" void gamSetDogMode(GamMan *self, int mode)
{
    self->m_inuMode = mode;
    switch (mode) {
    case 1: {
        gamControlOff(self, 0x200000);
        if (self->m_dog != 0) {
            objSetHide(self->m_dog, 0);
            self->m_dog->unsetFlg(0x10000000);
        }
        register ScrMan *script PS2_REG("$6") = &g_scrMan;
        register unsigned int wordOffset PS2_REG("$7") = sizeof(unsigned int);
        register unsigned int secondFlag PS2_REG("$7") = 4;
        register unsigned int *word PS2_REG("$3") =
            reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word |= 2;
        word = reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word |= secondFlag;
        gamControlOn(self, 0x100);
        bwnSetAuto(1);
        return;
    }
    case 2: {
        gamControlOn(self, 0x200000);
        gamControlOff(self, 0x100);
        if (self->m_dog != 0) {
            objSetHide(self->m_dog, 1);
            self->m_dog->setFlg(0x10000000);
        }
        register ScrMan *script PS2_REG("$5") = &g_scrMan;
        register unsigned int wordOffset PS2_REG("$7") = sizeof(unsigned int);
        register unsigned int *word PS2_REG("$3") =
            reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word &= ~2;
        word = reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word &= ~4;
        self->m_findTargetItem = 0xA00;
        bwnSetAuto(0);
        return;
    }
    case 3: {
        gamControlOff(self, 0x200000);
        gamControlOff(self, 0x100);
        if (self->m_dog != 0) {
            objSetHide(self->m_dog, 1);
            self->m_dog->setFlg(0x10000000);
        }
        register ScrMan *script PS2_REG("$5") = &g_scrMan;
        register unsigned int wordOffset PS2_REG("$6") = sizeof(unsigned int);
        register unsigned int secondFlag PS2_REG("$6") = 4;
        register unsigned int *word PS2_REG("$3") =
            reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word |= 2;
        word = reinterpret_cast<unsigned int *>(script->m_varBufB + wordOffset);
        *word |= secondFlag;
        bwnSetAuto(0);
        return;
    }
    case 4: {
        gamControlOff(self, 0x200000);
        gamControlOff(self, 0x100);
        if (self->m_dog != 0) {
            objSetHide(self->m_dog, 0);
            self->m_dog->unsetFlg(0x10000000);
        }
        register ScrMan *script PS2_REG("$5") = &g_scrMan;
        register unsigned int *word PS2_REG("$3") =
            reinterpret_cast<unsigned int *>(script->m_varBufB + mode);
        *word |= 2;
        word = reinterpret_cast<unsigned int *>(script->m_varBufB + mode);
        *word |= mode;
        bwnSetAuto(0);
        return;
    }
    default:
        return;
    }
}

extern "C" int gamIsFading(GamMan *self) throw()
{
    MagSystem *system = reinterpret_cast<MagSystem *>(&g_magSystem);
    int mode = getFadeState(&system->m_scene);
    if (mode != 0 && mode != 5) {
        if (mode != 2 && mode != 5) {
            return 1;
        }
    }
    return 0;
}

extern "C" void gamStepPause(GamMan *self)
{
    if (self->chkSysFlg2(0xC)) {
        if (self->chkSysFlg2(4)) {
            taskPauseAll(&g_gamTaskMan, 1);
            func_001C58B8((GamMan *)self, 1);
            gamFreezeEnemies(self, 1);
            bwnSetAuto(0);
            self->m_sysFlg2 &= ~4;
        } else {
            if (gamIsFading(self) == 0 || self->chkSysFlg2(0x10)) {
                self->m_sysFlg2 &= ~0x10;
                taskPauseAll(&g_gamTaskMan, 0);
                gamFreezeEnemies(self, 0);
                func_001C58B8((GamMan *)self, 0);
                gamAfterMenu(self);
                self->m_sysFlg2 &= ~8;
            }
        }
    }
}

extern "C" int func_001C58B8(GamMan *, int)
{
    return 0;
}

extern "C" int gamFreezeEnemies(GamMan *self, int pause)
{
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;

    if (self->chkSysFlg2(0x10000) ? (pause == 1) : (pause == 0)) {
        return 0;
    }

    it = self->m_achrList.begin();
    last = self->m_achrList.end();
    while (it != last) {
        if ((((unsigned int)(*it)->getOID() >> 23) & 0x1F) == 2) {
            gamGetActor(self, (*it)->getOID());
            achrPauseTasks(*it, pause, 1);
        }
        ++it;
    }

    Tbl4_C58C0 tbl = s_pauseSceneTaskTypes;
    taskPauseTypes(&g_gamTaskMan, (int *)&tbl, pause);
    taskPause(&g_gamTaskMan, g_emyManagerTaskId, pause);
    if (pause == 1) {
        self->setSysFlg2(0x10000);
    } else {
        self->unsetSysFlg2(0x30000);
    }
    return 1;
}

extern "C" void gamHideEnemies(GamMan *self, int hide)
{
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;
    unsigned int weaponOid;

    it = self->m_achrList.begin();
    last = self->m_achrList.end();
    while (it != last) {
        if ((((unsigned int)(*it)->getOID() >> 23) & 0x1F) == 2) {
            int chrID = (*it)->getChrID();
            if (hide == 0) {
                if (chk3F4_C5A5C(*it, 1)) {
                    achrGetValue(*it, 0x67, &weaponOid);
                    if (weaponOid != 0) {
                        gamClearObjFlag((GamMan *)self, weaponOid, 1);
                    }
                    setMagSceneActorHide(g_magSystem.m_scene, chrID, false);
                    flg3F4_C5A5C(*it) &= ~1;
                }
            } else {
                setMagSceneActorHide(g_magSystem.m_scene, chrID, true);
                flg3F4_C5A5C(*it) |= 1;
            }
        }
        ++it;
    }
}

extern "C" void gamSndFadeOutKept(GamSndMan *, int);
struct GamPausedTaskTypes {
    int m_types[2];
};
extern const GamPausedTaskTypes s_pauseAllTaskTypes;

extern "C" void gamPauseTasks(GamMan *self, int mode) throw()
{
    gamSndFadeOutKept(self->getGamSnd(), 0);
    self->m_sysFlg2 &= ~(8);
    GamPausedTaskTypes types = s_pauseAllTaskTypes;
    taskPauseTypes(&g_gamTaskMan, types.m_types, 1);
    self->setSysFlg2(0x100000);
    switch (mode) {
    case 1:
        g_scrMan.m_flags |= mode;
        break;
    case 2:
        g_scrMan.m_flags |= 1;
        break;
    }
}

extern "C" void gamEndItemUse(GamMan *self, int resetEvt)
{
    if (resetEvt != 0) {
        g_gamSysWork->m_menuEvt = 0;
    }
    g_gamSysWork->m_evtKind = -1;
    gamControlOff((GamMan *)&g_gamMan, 0x2000);
    g_gamMan.unsetSysFlg2(0x80);
    if ((self->chkSysFlg2(0x80000)) && (taskIsAlive((GamTaskMan *)&g_gamTaskMan, self->m_itemUseTaskID) == 0)) {
        int task = (int)__builtin_new(0x80);
        frameFuncCtor(reinterpret_cast<TskFrameFunc *>(task), 0x15, 0, 0);
        taskAdd((GamTaskMan *)&g_gamTaskMan, 1, -1, 1, 0, (CmnITask *)task, 0, (int *)&self->m_itemUseTaskID, 0x11);
    }
}

extern "C" void gamPause(GamMan *self, int reason)
{
    self->setSysFlg2(4);
    gamControlOff((GamMan *)self, 2);
    do {
        switch (reason) {
        case -2:
        case -1:
        case 0:
        case 0x10005:
        case 0x10006:
        case 0x10007:
            break;
        case 0x10000:
        case 0x10002:
        case 0x10003:
        case 0x10004:
            gamPauseTasks(self, 1);
            break;
        case 0x10001:
            gamPauseTasks(self, 2);
            break;
        case 0x1000A:
            self->setSysFlg2(0x20);
            gamPauseTasks(self, 1);
            break;
        case 0x10008:
        case 0x10009:
        default:
            if (reason < 0x20000 || reason >= 0x400000) {
                gamPauseTasks(self, 1);
            }
            break;
        }
    } while (0);
}

extern "C" void gamResume(GamMan *self, int)
{
    if ((int)self->m_sysFlg2 & 0x20) {
        S2dMes *s2dMes = g_magSystem.m_scene.getS2dMes();
        s2dMesSetShown(s2dMes, 2, 0);
        s2dMesSetAnimated(s2dMes, 2, 0);
    }
    (*(int *)&self->m_sysFlg2) |= 8;
}

extern "C" float sceneGetCameraPathPos(MagScene *);
// The inline getter makes the game compute the destination before the call.
static inline float camFov(MagScene &scene) { float fov = sceneGetCameraPathPos(&scene); return fov; }
extern "C" void gamPushCamera(GamMan *self)
{
    if (self->m_camDepth >= 3) {
        return;
    }
    int args[2];
    g_magSystem.getCameraMode(args);
    args[0] &= 0xF;
    if ((unsigned int)args[0] >= 6) {
        return;
    }
    self->m_camStack[self->m_camDepth].m_mode = args[0];
    self->m_camStack[self->m_camDepth].m_arg = args[1];
    self->m_camStack[self->m_camDepth].m_path = self->m_camPath;
    if (args[0] == 3 || args[0] == 4 || args[0] == 5) {
        self->m_camStack[self->m_camDepth].m_pathPos = camFov(g_magSystem.m_scene);
    }
    DogCamera *cam = g_magSystem.m_scene.getCamera();
    float *pos = self->m_camStack[self->m_camDepth].m_pos;
    pos[0] = cam->m_pos.m_x;
    pos[1] = cam->m_pos.m_y;
    pos[2] = cam->m_pos.m_z;
    float *rot = self->m_camStack[self->m_camDepth].m_rot;
    rot[0] = cam->m_rot.m_x;
    rot[1] = cam->m_rot.m_y;
    rot[2] = cam->m_rot.m_z;
    self->m_camStack[self->m_camDepth].m_fov = cam->m_fov;
    self->m_camDepth++;
}

extern "C" void gamPopCamera(GamMan *self)
{
    if (self->m_camDepth == 0) {
        return;
    }
    int kind = self->m_camStack[--self->m_camDepth].m_mode;
    switch (kind) {
    case 3:
    case 4:
    case 5: {
        gamGetCameraPathNum(&g_gamMan);
        int args[3];
        args[0] = -1;
        args[1] = -1;
        args[2] = self->m_camStack[self->m_camDepth].m_arg;
        setCameraMode__9MagSystemiiPi(&g_magSystem, self->m_camStack[self->m_camDepth].m_mode, self->m_camStack[self->m_camDepth].m_path, args);
        sceneSetCameraPathPos(g_magSystem.getScene(), self->m_camStack[self->m_camDepth].m_pathPos);
        break;
    }
    case 0:
    case 1:
    case 2:
        setCameraMode__9MagSystemiiPi(&g_magSystem, kind, self->m_camStack[self->m_camDepth].m_arg, 0);
        break;
    default:
        setCameraMode__9MagSystemiiPi(&g_magSystem, 1, 0, 0);
        break;
    }

    DogCamera *cam = g_magSystem.m_scene.getCamera();
    float *pos = self->m_camStack[self->m_camDepth].m_pos;
    cam->m_pos.m_x = pos[0];
    cam->m_pos.m_y = pos[1];
    cam->m_pos.m_z = pos[2];
    cam->m_dirty = 1;
    float *rot = self->m_camStack[self->m_camDepth].m_rot;
    cam->m_rot.m_x = rot[0];
    cam->m_rot.m_y = rot[1];
    cam->m_rot.m_z = rot[2];
    cam->normalizeRot();
    cam->m_dirty = 1;
    cam->m_fov = self->m_camStack[self->m_camDepth].m_fov;
}

extern "C" void gamPushFog(GamMan *self)
{
    register int i PS2_REG("$5") = 0;

    if (self->m_savedFog[0].m_color[0] != -1.0f) {
        do {
            i++;
            if (i >= 3) {
                return;
            }
            register int fogPtr PS2_REG("$2") = i << 5;
            fogPtr += (int)self;
            if (reinterpret_cast<GamMan *>(fogPtr)->m_savedFog[0].m_color[0] == -1.0f) {
                break;
            }
        } while (1);
    }

    if (i < 3) {
        register char *dest PS2_REG("$3") = (char *)((i << 5) + (int)self);     // &arg0->m_savedFog[i]
        char *fogPtr = (char *)&g_magSystem.m_scene;
        unsigned int off = offsetof(MagScene, m_fogBlock.m_cur);
        fogPtr += off;
        unsigned int dest_off = offsetof(GamMan, m_savedFog);
        dest += dest_off;
        *(MagFogParam *)dest = *(MagFogParam *)fogPtr;
    }
}

extern "C" void gamPopFog(GamMan *self)
{
    register char *base PS2_REG("$18") = reinterpret_cast<char *>(self);
    register int i PS2_REG("$17") = 2;

    if (reinterpret_cast<GamMan *>(base)->m_savedFog[2].m_color[0] == -1.0f) {
        do {
            i--;
            if (i < 0) {
                return;
            }
            if (reinterpret_cast<GamMan *>(base)->m_savedFog[i].m_color[0] != -1.0f) {
                break;
            }
        } while (1);
    }

    if (i >= 0) {
        register unsigned int off PS2_REG("$16") = offsetof(GamMan, m_savedFog);
        char *magSys = (char *)&g_magSystem;
        char *target = base + i * (int)sizeof(MagFogParam);
        i = i * (int)sizeof(MagFogParam) + off;
        target += off;
        sceneFadeFog((MagScene *)(magSys + (int)offsetof(MagSystem, m_scene)), (MagFogParam *)target, 0);
        reinterpret_cast<MagFogParam *>(base + i)->m_color[0] = -1.0f;
    }
}

extern "C" void gamControlOn(GamMan *self, int flags)
{
    if (flags & 0x100000) {
        gamResume(self, 0);
    }
    if (flags & 0x100004) {
        gamFreezeEnemies(self, 0);
        func_001C58B8((GamMan *)self, 0);
        self->m_sysFlg &= ~0x10000;
        self->m_sysFlg2 &= ~0x08000000;
        if (!self->chkSysFlg2(0x1000)) {
            self->unsetSysFlg2(0x800);
        }
        if (self->m_pc != 0) {
            setPlayer__9MagSystemii(&g_magSystem, self->m_pcChrNo, self->m_pcType);
            achrStop((ACHRstat *)self->m_pc, 1);
            if (!self->chkSysFlg2(0x1000)) {
                GamStatOut hitOut;
                gamCheckHitAt((GamMan *)self, self->m_pcOid, &hitOut, 1);
            }
        }
        if (self->m_pcEquipItemChrID != -1) {
            setMagSceneActorHide(g_magSystem.m_scene, self->m_pcEquipItemChrID, false);
        }
        gamFindGrabbers(self);
        gamShowHeld(self, self->m_pcOid);
        gamSndPlayKept(self->getGamSnd(), 0, 0, 1);
    }
    if (flags & 0x100104) {
        if (self->m_inuMode == 1 && !self->chkSysFlg2(0x2000)) {
            bwnSetAuto(1);
            if (self->m_dog != 0 && self->m_dogChrNo != -1) {
                setBwnActor__9MagSystemii(&g_magSystem, self->m_dogChrNo, 0);
                achrStop((ACHRstat *)self->m_dog, 1);
            }
        } else {
            flags &= ~0x100;
        }
    }
    if (flags & 0x80000) {
        bwnSetScripted(1);
    }
    self->m_sysFlg |= flags;
}

extern "C" void gamShowHeld(GamMan *self, unsigned int theOID)
{
    if (gamExists(self, theOID) != 0 && ((theOID >> 28) & 3) == 1) {
        int attach = ((ObjStat *)self->getACHRstat(theOID))->get_attach_id();
        if (attach != -1) {
            setMagSceneActorHide(g_magSystem.m_scene, gamGetChrID(self, attach), 0);
        }
        if (((theOID >> 23) & 0x1F) == 0) {
            if (self->m_emyOid1 != 0 && gamExists(self, self->m_emyOid1) != 0) {
                setMagSceneActorHide(g_magSystem.m_scene, gamGetChrID(self, self->m_emyOid1), 0);
            }
            if (self->m_emyOid2 != 0 && gamExists(self, self->m_emyOid2) != 0) {
                setMagSceneActorHide(g_magSystem.m_scene, gamGetChrID(self, self->m_emyOid2), 0);
            }
        }
    }
}

extern "C" void gamFindGrabbers(GamMan *self)
{
    emyManGetGrabbers(&g_emyManager, &self->m_emyOid1, &self->m_emyOid2);
}

extern "C" void gamControlOff(GamMan *self, unsigned int flags)
{
    if (flags & 0x100000) {
        gamPause(self, -1);
    }
    if (flags & 0x100004) {
        self->m_sysFlg |= 0x10000;
        self->m_sysFlg2 = (self->m_sysFlg2 | 0x800) & 0xFFF7FFFF;
        gamFreezeEnemies(self, 1);
        func_001C58B8((GamMan *)self, 1);
        if (self->m_pc != 0) {
            gamSetPc((GamMan *)self, -1);
        }
    }
    if (flags & 0x100104) {
        bwnSetAuto(0);
        if (self->m_dog != 0) {
            if (g_magSystem.m_scene.m_actor[self->m_dogChrNo].isMotionRunning() == 0) {
                objPlayMotionMove(self->m_dogOid, 1, -1, 0x100, 0.016666666f, 32769.0f);
            }
            gamSetDog((GamMan *)self, -1);
        }
    }
    if (flags & 0x80000) {
        bwnSetScripted(0);
    }
    if (flags & 0x200000) {
        ObjStat *dog = self->m_dog;
        if (dog != 0) {
            objSetHide((ObjStat *)dog, 0);
            self->m_dog->m_flg &= 0xEFFFFFFF;
        }
    }
    self->m_sysFlg &= ~flags;
}

extern "C" int gamGetMapNo(GamMan *self)
{
    return self->m_mapNo;
}

extern "C" int gamGetPlaceNo(GamMan *self)
{
    if (self->m_mapNo == -1 || (self->m_sysFlg2 & 0x2000)) {
        return -1;
    }
    WrdRoom *info = wrdGetRoom(&g_wrdSrv, self->m_mapNo);
    if (info == 0) {
        return -1;
    }
    return info->m_floorPlace[1];
}

extern "C" int gamGetPlayTime(GamMan *self)
{
    return self->m_playTime + ((unsigned int) (int)self->m_vcount / 1800U);
}

INCLUDE_RODATA("asm/nonmatchings/game/gamman", s_pauseSceneTaskTypes);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", s_pauseAllTaskTypes);

extern "C" void gamQuery(GamMan *self, int kind, void *out)
{
    switch (kind) {
    case 1:
        *(unsigned int *)out = self->m_sysFlg;
        break;
    case 2:
        *(unsigned int *)out = self->m_vcount;
        break;
    case 4:
        *(unsigned short *)out = self->m_chapter;
        break;
    case 3:
        *(int *)out = gamGetPlayTime(self);
        break;
    case 5:
        *(int *)out = self->m_mapNo;
        break;
    case 6:
        *(int *)out = self->m_stageNo;
        break;
    case 7:
        *(int *)out = self->m_unk21F68;
        break;
    case 8:
        *(int *)out = self->m_cameraMode;
        break;
    case 9:
        *(int *)out = self->m_pcChrNo;
        break;
    case 10:
        *(int *)out = self->m_dogChrNo;
        break;
    case 11:
        *(int *)out = self->m_murderChrNo;
        break;
    case 12:
        *(ACHRstat **)out = self->m_pc;
        break;
    case 13:
        *(ACHRstat **)out = self->m_dog;
        break;
    case 14:
        *(ACHRstat **)out = self->m_murder;
        break;
    case 15:
        *(unsigned short *)out = self->m_noiseLevel;
        break;
    case 16:
        *(int *)out = self->m_optMasterVol;
        break;
    case 17:
        *(int *)out = self->m_optSndOutput;
        break;
    case 18:
        *(int *)out = self->m_optVib;
        break;
    case 19:
        *(int *)out = self->m_unk21F94;
        break;
    case 20:
        *(int *)out = self->m_optNoise;
        break;
    case 21:
        *(int **)out = &self->m_optSndOutput;
        break;
    case 22:
        *(float *)out = self->m_hitRange[0];
        break;
    case 23:
        *(float *)out = self->m_hitRange[1];
        break;
    case 25:
        *(int *)out = self->m_findTargetItem;
        break;
    case 26:
        *(int *)out = self->m_pcEquipItem;
        break;
    case 28:
        *(int *)out = self->m_startMode;
        break;
    }
}

extern "C" void gamSet(GamMan *self, int kind, void *src)
{
    switch (kind) {
    case 17:
        self->m_optSndOutput = *(int *)src;
        break;
    case 18:
        self->m_optVib = *(int *)src;
        break;
    case 19:
        self->m_unk21F94 = *(int *)src;
        break;
    case 20:
        self->m_optNoise = *(int *)src;
        break;
    case 22:
        self->m_hitRange[0] = *(float *)src;
        break;
    case 23:
        self->m_hitRange[1] = *(float *)src;
        break;
    case 24:
        self->m_hitRange[2] = *(float *)src;
        break;
    case 27:
        self->m_unk21F54 = *(int *)src;
        break;
    case 28:
        self->m_startMode = *(int *)src;
        break;
    }
}

extern "C" int gamMakeOid(GamMan *self, int subKind, int kind, int reqStat)
{
    unsigned int ret = 0;
    int stat = (reqStat != -1) ? reqStat : self->getCurStat();
    if ((unsigned int)kind < 0x10U) {
        switch (kind) {
        case 0:
        case 1:
        case 3:
            {
                unsigned int oidBase = ((stat & 3) << 30) | ((self->m_mapNo & 0x7F) << 16);
                oidBase |= ((kind & 0x1F) << 23);
                oidBase |= 0x10000000;
                ret = oidBase | self->m_nextNo[1];
                while (gamExists(self, ret) != 0) {
                    ret--;
                }
                self->m_nextNo[1] = (ret & 0x2FF) - 1;
            }
            break;
        case 2:
            {
                unsigned int oidBase = ((stat & 3) << 30) | ((self->m_mapNo & 0x7F) << 16);
                oidBase |= ((kind & 0x1F) << 23);
                oidBase |= 0x10000000;
                ret = oidBase | self->m_nextNo[0];
                while (gamExists(self, ret) != 0) {
                    ret--;
                }
                self->m_nextNo[0] = (ret & 0x2FF) - 1;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            {
                unsigned int baseBits = ((stat & 3) << 30) | ((self->m_mapNo & 0x7F) << 16);
                unsigned int typeBits = ((kind & 0x1F) << 23) | ((subKind & 3) << 28);
                baseBits |= typeBits;
                ret = baseBits | self->m_nextNo[2];
                while (gamExists(self, ret) != 0) {
                    ret--;
                }
                self->m_nextNo[2] = (ret & 0x2FF) - 1;
            }
            break;
        case 13:
            {
                unsigned int oidBase = ((stat & 3) << 30) | ((kind & 0x1F) << 23);
                oidBase |= ((self->m_mapNo & 0x7F) << 16);
                ret = oidBase | self->m_nextNo[3];
                while (trgListHas((GamList<GamTrgElem>  *)self->m_trg, ret) != 0) {
                    ret--;
                }
                self->m_nextNo[3] = (ret & 0x2FF) - 1;
            }
            break;
        case 10:
        case 11:
        case 12:
        case 14:
        case 15:
            {
                int nextId = self->m_nextNo[3];
                unsigned int oidBase = ((stat & 3) << 30) | ((kind & 0x1F) << 23);
                self->m_nextNo[3] = nextId - 1;
                oidBase |= ((self->m_mapNo & 0x7F) << 16);
                ret = oidBase | nextId;
            }
            break;
        }
    }
    return ret;
}

extern "C" void gamSetCameraMode(GamMan *self, unsigned int mode, unsigned short pathNo, int arg3)
{
    switch (mode) {
    case 0:
        break;
    case 1:
        setCameraMode__9MagSystemiiPi(&g_magSystem, 0, 0, 0);
        break;
    case 2:
        if (self->m_pcChrNo == -1) {
            setCameraMode__9MagSystemiiPi(&g_magSystem, 2, 0, 0);
        } else {
            setCameraMode__9MagSystemiiPi(&g_magSystem, 2, self->m_cameraTarget, 0);
        }
        self->m_camPathSet = -1;
        self->m_sysFlg &= ~0x20000;
        break;
    case 3:
        setCameraMode__9MagSystemiiPi(&g_magSystem, 3, 0, 0);
        break;
    case 4:
        if (pathNo >= gamGetCameraPathNum((GamMan *)&g_gamMan)) {
            return;
        }
        {
            int camPath = (self->m_mapModelNo << 8) | pathNo;
            self->m_camPath = camPath;
            int camArgs[3];
            camArgs[0] = -1;
            camArgs[1] = -1;
            camArgs[2] = self->m_cameraTarget;
            if (self->m_camPathSet != camPath) {
                setCameraMode__9MagSystemiiPi(&g_magSystem, 4, camPath, camArgs);
                self->m_camPathSet = self->m_camPath;
                self->m_sysFlg &= ~0x20000;
            } else {
                self->m_sysFlg |= 0x20000;
            }
        }
        break;
    case 5:
        if (pathNo >= gamGetCameraPathNum((GamMan *)&g_gamMan)) {
            return;
        }
        {
            int camPath = (self->m_mapModelNo << 8) | pathNo;
            self->m_camPath = camPath;
            int camArgs[3];
            camArgs[2] = self->m_cameraTarget;
            camArgs[0] = -1;
            camArgs[1] = -1;
            setCameraMode__9MagSystemiiPi(&g_magSystem, 5, camPath, camArgs);
            self->m_camPathSet = -1;
            self->m_sysFlg &= ~0x20000;
        }
        break;
    case 6:
        break;
    }
    self->m_cameraMode = mode;
}

extern "C" int gamGetCameraPathNum(GamMan *self)
{
    unsigned int no = self->m_mapModelNo;
    if (no >= 4) {
        ror_assert((const char *)("mag/magscene.h"), 0x330, (const char *)("no >= 0 && no < MAX_MAP_MODEL"));
    }
    return g_magSystem.m_scene.m_map[no].m_path_num;
}

extern "C" void gamLoadEventSeAll(GamMan *self, int bankName)
{
    char *snd = (char *)&g_sndMan;
    sndStopKinds((SndMan *)snd, 8);
    sndCloseBank(reinterpret_cast<SndMan *>(snd), 0xB);
    sndCloseBank(reinterpret_cast<SndMan *>(snd), 0x20);
    sndCloseBank(reinterpret_cast<SndMan *>(snd), 0x40);

    char *base = (char *)&g_gamMan;
    int off = 0x18E00;
    gamSndLoadBank(reinterpret_cast<GamSndMan *>(base + off), reinterpret_cast<char *>(bankName), 0);
    gamLoadItemSe((GamMan *)base, 0xA00, 1);
    (*(int *)&self->m_sysFlg2) |= 0x1000000;
}

extern "C" void gamLoadEventSe(GamMan *self, int bankName)
{
    char *snd = (char *)&g_sndMan;
    sndStopKinds((SndMan *)snd, 8);
    sndCloseBank(reinterpret_cast<SndMan *>(snd), 0x20);
    sndCloseBank(reinterpret_cast<SndMan *>(snd), 0x40);

    char *base = (char *)&g_gamMan;
    int off = 0x18E00;
    gamSndLoadBank(reinterpret_cast<GamSndMan *>(base + off), reinterpret_cast<char *>(bankName), 0);
    gamLoadItemSe((GamMan *)base, 0xA00, 1);
    (*(int *)&self->m_sysFlg2) |= 0x2000000;
}

extern "C" void gamReloadSeAll(GamMan *self)
{
    sndStopKinds((SndMan *)&g_sndMan, 8);
    sndCloseBank(reinterpret_cast<SndMan *>(&g_sndMan), 0x1F);
    gamLoadChapterSe(self, self->m_chapter, 1);
}

extern "C" void gamReloadSe(GamMan *self)
{
    sndStopKinds((SndMan *)&g_sndMan, 8);
    sndCloseBank(reinterpret_cast<SndMan *>(&g_sndMan), 0xC);
    gamLoadChapterSe(self, self->m_chapter, 0);
}

extern "C" void gamLoadItemSe(GamMan *self, unsigned short item, int useEquipped)
{
    static const char path6401[] = "data/snd/xv/6401.se";
    static const char bank6401[] = "6401.se";
    static const char path6402[] = "data/snd/xv/6402.se";
    static const char bank6402[] = "6402.se";
    static const char path6405[] = "data/snd/xv/6405.se";
    static const char bank6405[] = "6405.se";
    static const char path6406[] = "data/snd/xv/6406.se";
    static const char bank6406[] = "6406.se";
    static const char path6403[] = "data/snd/xv/6403.se";
    static const char bank6403[] = "6403.se";
    static const char path6404[] = "data/snd/xv/6404.se";
    static const char bank6404[] = "6404.se";
    static const char path6408[] = "data/snd/xv/6408.se";
    static const char bank6408[] = "6408.se";
    static const char path6407[] = "data/snd/xv/6407.se";
    static const char bank6407[] = "6407.se";

    int itemID = item;
    void *buffer = g_bedMemory.alloc(0x18040, D_002FB3C8, 0x11DD, 0, 1);
    if (useEquipped != 0) {
        itemID = self->m_pcEquipItem;
    }

    const char *path;
    const char *bank;
    switch (itemID) {
    case 0xA36:
    case 0xA37:
    case 0xA40:
    case 0xA41:
    case 0xAFD:
    case 0xAFE:
    case 0xAFF:
    case 0xB00:
    case 0xB01:
        path = path6401;
        bank = bank6401;
        break;
    case 0xB33:
        path = path6401;
        bank = bank6401;
        break;
    case 0xA38:
        path = path6402;
        bank = bank6402;
        break;
    case 0xB35:
        path = path6402;
        bank = bank6402;
        break;
    case 0xA39:
    case 0xA44:
        path = path6405;
        bank = bank6405;
        break;
    case 0xB32:
        path = path6405;
        bank = bank6405;
        break;
    case 0xA3A:
        path = path6406;
        bank = bank6406;
        break;
    case 0xA3C:
        path = path6404;
        bank = bank6404;
        break;
    case 0xA3D:
    case 0xB25:
        path = path6408;
        bank = bank6408;
        break;
    case 0xB36:
        path = path6408;
        bank = bank6408;
        break;
    case 0xA3E:
    case 0xA43:
        path = path6407;
        bank = bank6407;
        break;
    case 0xA3B:
    case 0xB27:
    case 0xB31:
    case 0xB34:
        path = path6403;
        bank = bank6403;
        break;
    default:
        path = D_002FB438;
        bank = D_002FB418;
        break;
    }

    FileReader reader;
    FileReadReq req;
    req.init();
    int readFlag = 1;
    req.m_name = path;
    req.m_buf = buffer;
    req.m_size = 0x18000;
    req.m_unk08 = readFlag;
    req.m_closeOnEnd = readFlag;
    req.m_seekMode = 0;
    req.m_offset = 0;
    reader.beginRead(&req, 0);
    gamSndOpenBankByName(self->getGamSnd(), const_cast<char *>(bank), buffer, 0);
    heapFree(buffer);
}

extern "C" void gamEquipItem(GamMan *self, unsigned short uid)
{
    if (uid == 0xA3E || uid == 0xA43) {
        gamFindGunItem(self, uid, self->m_equipNum);
    }
    if (self->m_pcEquipItem != uid) {
        self->m_sysFlg2 |= 0x200000;
    }
    self->m_pcEquipItem = uid;
    gamSetPcStat(self, 0x32, &uid);
    float pos[4];
    memset((void *)pos, 0, sizeof(pos));
    register int neg1 PS2_REG("$17") = -1;
    if (self->m_pcEquipItemChrID != neg1) {
        gamRemoveObject(self, self->m_pcEquipItemOID);
    }
    if (uid == 0xA00) {
        if (self->m_pcEquipItemOID != 0) {
            gamRemoveObject(self, self->m_pcEquipItemOID);
            self->m_pcEquipItemOID = 0;
            self->m_pcEquipItemChrID = neg1;
        }
    } else {
        self->m_pcEquipItemOID = gamMakeByUid(uid, pos, pos);
        int chrID = gamGetChrID(&g_gamMan, self->m_pcEquipItemOID);
        int pcChrNo = self->m_pcChrNo;
        MagScene *scene = &g_magSystem.m_scene;
        DogActor *actor = &scene->m_actor[pcChrNo];
        self->m_pcEquipItemChrID = chrID;
        const char *nodeName = "p_hn_r";
        if (!actor->m_i3r_root) ror_assert(D_002FBB78, 0x131, D_002FBB88);
        if (!nodeName) ror_assert(D_002FBB78, 0x131, D_002FBB98);
        tag_I3rRoot_s *root = actor->m_i3r_root;
        MagSystem *sys = &g_magSystem;
        int node = i3rRootGetNodeIndexByName(root, nodeName);
        register int equipNo PS2_REG("$5") = self->m_pcEquipItemChrID;
        register float duration PS2_REG("$f12") = 0.016666694f;
        sceneChangeMotion(scene, equipNo, 2, 0, 0, 0, duration);
        sys->attachActor(self->m_pcEquipItemChrID, self->m_pcChrNo, node);
        if (self->m_pcEquipItem == 0xA3E || self->m_pcEquipItem == 0xA43) {
            self->m_equipNum = gamGetItemNum(self, self->m_pcEquipItem);
        }
    }
    if (*(unsigned long long *)&self->m_sysFlg & (0x8001ULL << 38)) {
        gamLoadItemSe((GamMan *)self, uid, 0);
    }
}

extern "C" void gamRemoveForGood(GamMan *self, int oid)
{
    int found = 0;
    int i = 0;
    int *entry = self->m_removed;
    int *start = entry;

    while (1) {
        int curOid = *entry++;
        if (curOid != 0) {
            if (curOid == oid) {
                found = 1;
            }
        }
        i++;
        if (i >= 0x169 || found != 0) {
            break;
        }
    }

    if (found == 0) {
        entry = start;
        i = 0;
        if (*entry != 0) {
            do {
                entry++;
                i++;
                if (*entry == 0) {
                    break;
                }
            } while (i < 0x169);
        }
        *entry = oid;
    }

    gamRemoveObject(self, oid);
}

extern "C" int gamIsRemovedForGood(GamMan *self, int theValue)
{
    int *entry = self->m_removed;

    for (int i = 0; i < 0x169; i++) {
        if (*entry == theValue) {
            return 1;
        }
        entry++;
    }
    return 0;
}

extern "C" void gamForgetRemovedOfArea(GamMan *self)
{
    int rem;
    int entryAddr;

    entryAddr = (int)self->m_removed;
    rem = 0x168;
    do {
        if (((unsigned int) (*(unsigned int *)(entryAddr)) >> 0x1E) != 0) {
            (*(unsigned int *)(entryAddr)) = 0;
        }
        rem -= 1;
        entryAddr += 4;
    } while (rem >= 0);
}

extern "C" int func_001C7E28(int arg0, int idx)
{
    return (int)&D_002B8F50 + ((idx & 0xFFFF) << 9);
}

#ifdef ROR_ENHANCE
#include "enhance.h"
#endif
extern "C" int gamAddItem(register GamMan *self, int uid, int quantity)
{
    unsigned short itemId = uid;
#ifdef ROR_ENHANCE
    ror_feat(ROR_FEAT_THING, itemId);
#endif
    register int present = -1;
    register int flag PS2_REG("$3") = gamLookUpItem(self, 2, itemId, 3);
    if (flag != present) {
        register unsigned int index PS2_REG("$4") = (unsigned int)flag >> 5;
        register unsigned int *words PS2_REG("$5") = g_magGameBits->m_words;
        register int bit PS2_REG("$2") = flag & 31;
        words[index] |= 1U << bit;
    }

    int slot = 0;
    unqSetFlag(self->getUnqMan(), itemId, 4);
    register unsigned short firstId PS2_REG("$2") = self->m_itemHave.m_begin->m_uid;
    if (firstId == itemId) {
        present = 0;
    } else {
        do {
            register GamItem *items PS2_REG("$4") = self->m_itemHave.m_begin;
            if (itemAt_8AE8(items, slot * sizeof(GamItem))->m_uid == 0xA00) {
                break;
            }
            if (++slot >= 12) {
                break;
            }
            if (itemAt_8AE8(self->m_itemHave.m_begin, slot * sizeof(GamItem))->m_uid == itemId) {
                present = slot;
                break;
            }
        } while (true);
    }
    if (slot == 12) {
        if (!gamHasFreeSlot(self)) {
#ifdef ROR_ENHANCE
            slot = ror_enhance_room(itemId, quantity);
            if (slot < 0)
#endif
            return 1;
        }
    }

    GamItem item;
    GamUnqMan *unq = self->getUnqMan();
    item.m_unq = (int)unqGetRecord(unq, itemId);
    item.m_uid = itemId;
    if (unqCheckFlag(unq, itemId, 0x20000)) {
        if (quantity == 0) {
            if (present == -1) {
                for (int i = slot; i < 12; ++i) {
                    register GamItem *base PS2_REG("$2") = self->m_itemHave.m_begin;
                    register int stride PS2_REG("$3") = i * sizeof(GamItem);
                    if (itemAt_8AE8(base, stride)->m_uid == itemId) {
                        present = i;
                        break;
                    }
                }
                if (present == -1) {
                    goto addItem;
                }
            }
            GamItemHave *have = self->getItemHavePtr();
            int offset = present * sizeof(GamItem);
            itemAt_8AE8(have->m_begin, offset)->m_num++;
            GamItem *existing = itemAt_8AE8(have->m_begin, offset);
            if (existing->m_num >= 100) {
                existing->m_num = 99;
            }
            return 0;
        } else {
            item.m_oid = gamMakeOid(self, 2, 5, -1);
            quantity = quantity >= 100 ? 99 : quantity;
            item.m_num = quantity;
            GamItem *dest = itemAt_8AE8(self->m_itemHave.m_begin, slot * sizeof(GamItem));
            *dest = item;
            return 0;
        }
    }
addItem:
    item.m_num = 1;
    item.m_oid = gamMakeOid(self, 2, 5, -1);
    GamItem *dest = itemAt_8AE8(self->getItemHavePtr()->m_begin, slot * sizeof(GamItem));
    *dest = item;
    return 0;
}

extern "C" void gamSetItemAt(GamMan *self, int index, GamItemStock item)
{
    int i = 0;
    if (((const GamUnq200 *)item.m_item.m_unq)->m_flg & 0x20000) {
        GamItemHave *have = &self->m_itemHave;
        GamItem *cur = have->m_begin;
        GamItem *end = have->m_end;
        for (; cur != end; ++cur, ++i) {
            if (cur->m_uid == item.m_item.m_uid) {
                cur->m_num += item.m_item.m_num;
                if (cur->m_num >= 100) {
                    cur->m_num = 99;
                }
                if (index == i) {
                    return;
                }
                item.m_item.m_uid = 0xA00;
                self->m_itemHave[index] = item.m_item;
                return;
            }
            
        }
    }
    self->m_itemHave[index] = item.m_item;
}

extern "C" void gamClearItemAt(GamMan *self, int slot)
{
    // m_itemHave.m_begin[arg1], kept as a byte offset: indexing the GamItem
    // array reloads m_begin in another register order.
    char **vec = (char **)((char *)&self->m_itemHave.m_begin);
    int off = slot * 0x10;
    if (((Item1A6C0 *)(*vec + off))->m_uid == self->m_pcEquipItem) {
        gamEquipItem(self, 0xA00);
    }
    if (((Item1A6C0 *)(*vec + off))->m_uid == self->m_findTargetItem) {
        gamSetFindTarget(self, 0xA00);
    }
    Item1A6C0 emptyItem(gamSub22220(), 0xA00);
    *(Item1A6C0 *)(*vec + off) = emptyItem;
}

extern "C" void gamTakeItem(GamMan *self, unsigned short theUID, int theOne)
{
    if (theUID == self->getPcEquipItem()) {
        gamEquipItem(self, 0xA00);
    }
    if (theUID == self->getFindTargetItem()) {
        gamSetFindTarget(self, 0xA00);
    }
    for (int i = 0; i < 12; i++) {
        int off = i * 0x10;
        if (((GamItem *)((char *)self->getItemHavePtr()->m_begin + off))->m_uid == theUID) {
            if (unqCheckFlag(self->getUnqMan(), theUID, 0x20000) != 0) {
                if (((GamItem *)((char *)self->getItemHavePtr()->m_begin + off))->m_num >= 2) {
                    ((GamItem *)((char *)self->getItemHavePtr()->m_begin + off))->m_num--;
                    return;
                }
            }
            ((GamItem *)((char *)self->m_itemHave.m_begin + off))->m_uid = 0xA00;
            if (theOne != 0) {
                return;
            }
        }
    }
}

extern "C" void gamTakeItemEverywhere(GamMan *self, int uid)
{
    int itemId;

    itemId = uid & 0xFFFF;
    gamTakeItem(self, itemId, 0);
    gamTakeFromStore(self, itemId, 0);
}

extern "C" void gamClearItems(GamMan *self)
{
    GamItemHave *have = &self->m_itemHave;
    GamItem item;
    GamItem *end = have->m_end;
    GamItem *buf = have->m_buf;
    for (GamItem *slot = have->m_begin; slot != end; ++slot) slot->~GamItem();
    have->m_begin = buf;
    have->m_end = buf;
    item.m_uid = 0xA00;
    have->m_max = 12;
    for (int i = 0; i < 12; i++) {
        *self->m_itemHave.m_end++ = item;
    }
}

extern "C" int gamGetItemNum(GamMan *self, unsigned short uid)
{
    int offset;
    int slot;
    GamItem *item;

    slot = 0;
loop_1:
    offset = slot * sizeof(GamItem);
    slot += 1;
    item = (GamItem *)((char *)self->m_itemHave.m_begin + offset);
    if (item->m_uid == (uid & 0xFFFF)) {
        return (int) item->m_num;
    }
    if (slot >= 0xC) {
        return 0;
    }
    goto loop_1;
}

extern "C" int gamFindEquippedSlot(GamMan *self, unsigned short)
{
    for (int i = 0; i < 0xC; i++) {
        register GamItem *base PS2_REG("$3") = self->m_itemHave.m_begin;
        register int stride PS2_REG("$4") = i * sizeof(GamItem);
        GamItem *item = reinterpret_cast<GamItem *>(reinterpret_cast<char *>(base) + stride);
        if (item->m_uid == self->m_pcEquipItem) {
            return i;
        }
    }
    return -1;
}

extern "C" void gamFindGunItem(GamMan *self, unsigned short uid, int)
{
    self->m_equipItemP = 0;
    for (int i = 0; i < 12; i++) {
        if (itemAt_8AE8(self->getItemHavePtr()->m_begin, i * sizeof(GamItem))->m_uid == uid) {
            self->m_equipItemP = itemAt_8AE8(self->getItemHavePtr()->m_begin, i * sizeof(GamItem));
            self->m_equipNum = itemAt_8AE8(self->getItemHavePtr()->m_begin, i * sizeof(GamItem))->m_num;
        }
    }
}

extern "C" int gamFindBullets(GamMan *self, int *count)
{
    int matches = 0;
    int minimum = 1000;
    int best = 0;
    if (self->m_equipNum == 6) {
        return 0;
    }
    unsigned int equipped = self->m_pcEquipItem;
    if ((unsigned short)equipped != 0xA3E && (unsigned short)equipped != 0xA43) {
        return 0;
    }
    bool secondKind = equipped != 0xA3E;
    for (int i = 0; i < 12; ++i) {
        if ((secondKind == 0 && self->m_itemHave[i].m_uid == 0xA42) || (secondKind == 1 && self->m_itemHave[i].m_uid == 0xA3F)) {
            int quantity = self->m_itemHave[i].m_num;
            ++matches;
            if (quantity < minimum) {
                minimum = quantity;
                best = i;
            }
        }
    }
    if (matches == 0) {
        return 0;
    }
    if (count != 0) {
        *count = matches;
    }
    return best + 1;
}

extern "C" int gamReload(GamMan *self, int reqSlot)
{
    int i = 0;
    int matchCount = 0;
    int idx = gamFindBullets(self, &matchCount);

    if (idx == 0) {
        return 0;
    }

    int isPistol = (self->m_pcEquipItem != 0xA3E);
    if (reqSlot != -1) {
        GamItemHave *have = self->getItemHavePtr();
        GamItem *item = have->m_begin + reqSlot;
        if (item->m_uid != 0xA3F) {
            return 0;
        }
        int sum = self->m_equipNum + item->m_num;
        if (sum >= 7) {
            register int rem PS2_REG("$4") = sum - 6;
            self->m_equipNum = 6;
            GamItem *dest = have->m_begin + reqSlot;
            dest->m_num = rem;
        } else {
            self->m_equipNum = sum;
            gamClearItemAt(self, reqSlot);
        }
        if (self->m_equipItemP != 0) {
            self->m_equipItemP->m_num = self->m_equipNum;
        }
        return 1;
    }
    {
        GamItemHave *have = self->getItemHavePtr();
        int slot = idx - 1;
        GamItem *item = have->m_begin + slot;
        int sum = self->m_equipNum + item->m_num;
        if (sum >= 7) {
            register int rem PS2_REG("$4") = sum - 6;
            self->m_equipNum = 6;
            GamItem *dest = have->m_begin + slot;
            dest->m_num = rem;
        } else {
            self->m_equipNum = sum;
            gamClearItemAt(self, slot);
            if (self->m_equipNum < 6) {
                do {
                    if (!isPistol) {
                        GamItem *item = self->m_itemHave.m_begin + i;
                        if (item->m_uid == 0xA42) {
                            goto found;
                        }
                    }
                    if (isPistol != 1) {
                        goto next;
                    }
                    {
                        GamItem *item = self->m_itemHave.m_begin + i;
                        if (item->m_uid != 0xA3F) {
                            goto next;
                        }
                    }
                found:
                    {
                        GamItemHave *have2 = self->getItemHavePtr();
                        GamItem *item2 = have2->m_begin + i;
                        int sum2 = self->m_equipNum + item2->m_num;
                        if (sum2 >= 7) {
                            register int rem2 PS2_REG("$4") = sum2 - 6;
                            self->m_equipNum = 6;
                            GamItem *dest = have2->m_begin + i;
                            dest->m_num = rem2;
                        } else {
                            self->m_equipNum = sum2;
                            gamClearItemAt(self, i);
                            break;
                        }
                    }
                next:
                    i++;
                } while (i < 0xC);
            }
        }
    }

    if (self->m_equipItemP != 0) {
        self->m_equipItemP->m_num = self->m_equipNum;
    }
    return 1;
}

extern "C" int gamGetBullets(GamMan *self)
{
    return self->m_equipNum;
}

extern "C" void gamUseBullet(GamMan *self)
{
    int count;
    GamItem *item;

    count = self->m_equipNum;
    if (count > 0) {
        item = self->m_equipItemP;
        self->m_equipNum = (int) (count - 1);
        if (item != 0) {
            item->m_num = item->m_num - 1;
        }
    }
}

extern "C" int gamCountItems(GamMan *self)
{
    int count = 0;
    int slot = 0;

loop_1:
    GamItem *begin = self->m_itemHave.m_begin;
    int offset = slot * sizeof(GamItem);
    slot += 1;
    GamItem *item = (GamItem *)((char *)begin + offset);
    unsigned short uid = item->m_uid;
    int diff = uid ^ 0xA00;
    if (diff != 0) {
        count++;
    }
    if (slot < 0xC) {
        goto loop_1;
    }
    return count;
}

extern "C" int gamHasItem(GamMan *self, int uid, int includeStock)
{
    unsigned short target = uid;
    for (int i = 0; i < 12; ++i) {
        if (self->m_itemHave[i].m_uid == target) {
            return 1;
        }
    }
    if (includeStock != 0) {
        GamList<GamItemStock>::iterator it;
        GamList<GamItemStock>::iterator end;
        it = self->m_itemStock.begin();
        end = self->m_itemStock.end();
        while (it != end) {
            if ((*it).m_item.m_uid == target) {
                return 1;
            }
            ++it;
        }
    }
    return 0;
}

extern "C" int gamCountItem(GamMan *self, unsigned short theUID, int theStock)
{
    int count = 0;

    for (int i = 0; i < 12; i++) {
        if (itemAt_8AE8(self->getItemHavePtr()->m_begin, i * 0x10)->m_uid == theUID) {
            if (unqCheckFlag(self->getUnqMan(), itemAt_8AE8(self->getItemHavePtr()->m_begin, i * 0x10)->m_uid, 0x20000) != 0) {
                count += itemAt_8AE8(self->getItemHavePtr()->m_begin, i * 0x10)->m_num;
            } else {
                count++;
            }
        }
    }

    if (theStock != 0) {
        GamList<GamItemStock>::iterator it;
        GamList<GamItemStock>::iterator last;
        GamPool<GamItemStock, 0x14E> *list = self->getItemStockPtr();
        it = list->begin();
        last = list->end();
        while (it != last) {
            if ((*it).m_item.m_uid == theUID) {
                if (unqCheckFlag(self->getUnqMan(), (*it).m_item.m_uid, 0x20000) != 0) {
                    count += (*it).m_item.m_num;
                } else {
                    count++;
                }
            }
            ++it;
        }
    }

    return count;
}

extern "C" int gamHasFreeSlot(GamMan *self)
{
    register int slot PS2_REG("$5") = 0;
    register GamItem *items PS2_REG("$2") = self->m_itemHave.m_begin;
    if (items->m_uid != 0xA00) {
        do {
            if (++slot >= 12) {
                break;
            }
            register int stride PS2_REG("$6") = slot * sizeof(GamItem);
            items = self->m_itemHave.m_begin;
            GamItem *item = reinterpret_cast<GamItem *>(reinterpret_cast<char *>(items) + stride);
            if (item->m_uid == 0xA00) {
                break;
            }
        } while (true);
    }
    return slot < 12;
}

static inline GamItem *itemAt(GamItem *base, int off)
{
    return (GamItem *)((char *)base + off);
}

extern "C" int gamCanTakeItem(GamMan *self, unsigned int theOID, unsigned short theUID)
{
    unsigned short uid = 0;

    if (theUID != 0) {
        uid = theUID;
    } else if (gamExists(self, theOID) != 0) {
        gamGetValue(self, theOID, 2, &uid);
    }

    int i;
    for (i = 0; i < 12; i++) {
        if (itemAt(self->m_itemHave.m_begin, i * 0x10)->m_uid == 0xA00) {
            break;
        }
        if (itemAt(self->getItemHavePtr()->m_begin, i * 0x10)->m_uid == uid && itemAt(self->getItemHavePtr()->m_begin, i * 0x10)->m_uid != 0) {
            if (unqCheckFlag(self->getUnqMan(), uid, 0x20000) != 0) {
                if (itemAt(self->getItemHavePtr()->m_begin, i * 0x10)->m_num < 99) {
                    return 1;
                }
            }
        }
    }
#ifdef ROR_ENHANCE
    if (g_enhance.space != 0.0f) return 1;
#endif
    return i < 12;
}

extern "C" int gamIsItemFlag100000(GamMan *self, unsigned int oid)
{
    ObjStat *object = self->getObjStat(oid);
    unsigned int kind = (oid >> 23) & 0x1F;
    if (kind != 5) {
        return 0;
    }
    if ((object->m_flg & 0x100000) != 0) return 1;
    return 0;
}
#line 3182

extern "C" int func_001C8E14()
{
    return 0;
}

extern "C" void gamShowItemObject(GamMan *self, int oid)
{
    unqSetFlag((GamUnqMan *)self->m_unq, gamGetUid(self, oid), 4);
    gamSetObjFlag(self, oid, 2);
    gamClearObjFlag(self, oid, 1);
    if (gamIsItemTakeable(self, oid) != 0) {
        gamStartGlint(self, oid, 0x32, 0);
    }
}

extern "C" void func_001C8EAC(void) {
}

extern "C" void gamDropItemObject(GamMan *self, int uid, int pos)
{
    int modelId;
    unsigned short itemUid = uid & 0xFFFF;
    unqGetValue((GamUnqMan *)self->m_unq, itemUid, 0xF, &modelId);
    int chrId = loadModel__9MagSystemii(&g_magSystem, (unsigned short)modelId, -1);
    int oid = gamMakeOid(self, 2, 5, -1);
    gamMakeObject(&g_gamMan, chrId, oid, itemUid, 0, 0);
    gamSetPos(&g_gamMan, oid, (float *)pos);
}

// Puts theNum (or one) of an item in the stock: on its pile when its record
// allows piling, else as a new entry. 1 when the stock or the pile is full.
extern "C" int gamStoreItem(GamMan *self, unsigned short theUID, int theNum)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator last;
    GamItemStock item;
    GamPool<GamItemStock, 0x14E> *list = self->getItemStockPtr();

    if ((unsigned int)list->size() < 0x14E) {
        if (unqCheckFlag(self->getUnqMan(), theUID, 0x20000) != 0) {
            it = list->begin();
            last = list->end();
            while (it != last) {
                if ((*it).m_item.m_uid == theUID) {
                    if (theNum != 0) {
                        (*it).m_item.m_num += theNum;
                    } else {
                        (*it).m_item.m_num++;
                    }
                    if ((*it).m_item.m_num >= 100) {
                        (*it).m_item.m_num = 99;
                        return 1;
                    }
                    return 0;
                }
                ++it;
            }
        }
        if (theNum != 0) {
            item.m_item.m_num = theNum;
        } else {
            item.m_item.m_num = 1;
        }
        if (item.m_item.m_num >= 100) {
            item.m_item.m_num = 99;
        }
        item.m_item.m_uid = theUID;
        item.m_item.m_unq = (int)unqGetRecord(self->getUnqMan(), theUID);
        item.m_item.m_oid = gamMakeOid(self, 2, 5, -1);
        self->m_itemStock.push_back(item);
    } else {
        return 1;
    }
    return 0;
}

// Adds an item to the stock: on top of one with the same uid when the item's
// record allows piling (at most 99), else as a new entry. 1 when it is full.
extern "C" int gamStoreEntry(GamMan *self, GamItemStock theItem)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator last;
    GamPool<GamItemStock, 0x14E> *list = self->getItemStockPtr();

    if ((unsigned int)list->size() < 0x14E) {
        const GamUnq200 *record = reinterpret_cast<const GamUnq200 *>(theItem.m_item.m_unq);
        if (record->m_flg & 0x20000) {
            it = list->begin();
            last = list->end();
            while (it != last) {
                if ((*it).m_item.m_uid == theItem.m_item.m_uid) {
                    (*it).m_item.m_num += theItem.m_item.m_num;
                    if ((*it).m_item.m_num >= 100) {
                        (*it).m_item.m_num = 99;
                    }
                    return 0;
                }
                ++it;
            }
        }
        if ((unsigned int)self->getItemStockPtr()->size() >= 0x14E) {
            return 0;
        }
        self->getItemStockPtr()->push_back(theItem);
    } else {
        return 1;
    }
    return 0;
}

// NON_MATCHING: 28/105 differ, 28 edits
// Removes the stock entry of an item by its object id. 1 when it was there.
extern "C" int gamTakeStoreEntry(GamMan *self, int theOID)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator last;
    GamPool<GamItemStock, 0x14E> *list = self->getItemStockPtr();

    if (list->size() != 0) {
        it = list->begin();
        last = list->end();
        while (it != last) {
            if ((*it).m_item.m_oid == theOID) {
                if (self->m_itemStock.size() == 1) {
                    self->m_itemStock.clear();
                    return 1;
                }
                it = self->m_itemStock.erase(it);
                return 1;
            }
            ++it;
        }
    }
    return 0;
}

// Takes an item out of the stock by uid: one unit of a pile when theOne is
// set and its record allows piling, else the whole entry (every entry with
// that uid when theOne is 0). 1 when an entry was removed.
extern "C" int gamTakeFromStore(GamMan *self, unsigned short theUID, int theOne)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator last;
    GamPool<GamItemStock, 0x14E> *list = self->getItemStockPtr();

    if (list->size() != 0) {
        it = list->begin();
        last = list->end();
        while (it != last) {
            if ((*it).m_item.m_uid == theUID) {
                if (unqCheckFlag(self->getUnqMan(), theUID, 0x20000) != 0 && theOne != 0) {
                    if ((*it).m_item.m_num >= 2) {
                        (*it).m_item.m_num--;
                        return 0;
                    }
                }
                it = self->m_itemStock.erase(it);
                if (theOne != 0 || self->m_itemStock.size() == 0) {
                    return 1;
                }
            } else {
                ++it;
            }
        }
    }
    return 0;
}

extern "C" int gamIsItemTakeable(GamMan *self, unsigned int oid)
{
    unsigned int kind = (oid >> 23) & 0x1F;
    if (kind == 4 || kind == 5) {
        ObjStat *object = self->getObjStat(oid);
        if (object->m_chrID == -1) {
            return 0;
        }
        if (kind == 4 && !object->checkFlg(1)) {
            return 1;
        }
        if (!object->checkFlg(0x200000) && !object->checkFlg(1) && (object->checkFlg(0x10) || (object->checkFlg(8) && object->checkFlg(2)))) {
            return 1;
        }
    }
    return 0;
}

extern "C" void gamSetFindTarget(GamMan *self, unsigned short theA)
{
    self->m_findTargetItem = theA;
    if (theA == 0xA00) {
        return bwnSetFind(0);
    }
    bwnSetFind(theA);
}

extern "C" int gamIsMenuAllowed(GamMan *self)
{
    return ((*(long64 *)&self->m_sysFlg) & (((long64) 0x800 << 0x20) | 4)) == 4;
}

extern "C" int gamCanOpenMap(GamMan *self)
{
    if ((gamHasItem(self, 0xAD0, 1) && gamGetPlaceNo(self) == 0) ||
        (gamHasItem(self, 0xAD1, 1) && gamGetPlaceNo(self) == 2) ||
        (gamHasItem(self, 0xAD2, 1) && gamGetPlaceNo(self) == 1)) {
        if ((*reinterpret_cast<unsigned long long *>(&self->m_sysFlg) & 0x80000000004ULL) == 4) {
            return 1;
        }
    }
#ifdef ROR_ENHANCE
    if (g_enhance.map != 0.0f) {
        return (*reinterpret_cast<unsigned long long *>(&self->m_sysFlg) & 0x80000000004ULL) == 4;
    }
#endif
    return 0;
}

extern "C" void func_001C98B8(GamMan *) {
}

extern "C" int gamHasDoorTo(GamMan *self, int area)
{
    register DOOR_OBJ_HEAD *header PS2_REG("$7") = self->m_doorObjHead;
    DOOR_OBJ *door = self->m_doorObj;
    int i = 0;
    if (header->m_doorCount != 0) {
        do {
            if (door->m_frontMap == area || door->m_backMap == area) {
                return 1;
            }
            ++door;
        } while (++i < header->m_doorCount);
    }
    return 0;
}

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBB78);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBB88);

INCLUDE_RODATA("asm/nonmatchings/game/gamman", D_002FBB98);

// The maps at both sides of a door (gamQueryDoor, 12).
struct DoorMaps {
    int m_front;
    int m_back;
};
struct DoorInfo16 {
    int m_oid;
    float m_rotY;
    float m_pos[3];
    int m_side;
    int m_flg;
    int m_unk1C;
};
extern "C" int gamQueryDoor(GamMan *self, int oid, int query, void *argPtr, void *sideFlag)
{
    int ret = -1;
    DOOR_OBJ *door = self->m_doorObj;
    if (oid == -1) {
        return 0;
    }
    for (int i = 0; i < self->m_doorObjHead->m_doorCount; i++, door++) {
            if (door->m_oid == oid) {
                switch (query) {
                case 0:
                    ret = 0;
                    door->m_flg |= *(int *)argPtr;
                    break;
                case 17:
                    ret = 0;
                    door->m_flg = *(int *)argPtr;
                    break;
                case 1:
                    ret = 0;
                    door->m_flg &= ~*(int *)argPtr;
                    break;
                case 2:
                    ret = (door->m_flg & *(int *)argPtr) != 0;
                    break;
                case 4:
                    ret = 0;
                    door->m_state = *(int *)argPtr;
                    break;
                case 5:
                    *(int *)argPtr = door->m_state;
                    ret = 0;
                    break;
                case 6:
                    *(int *)argPtr = door->m_frontMap;
                    ret = 0;
                    break;
                case 7:
                    *(int *)argPtr = door->m_backMap;
                    ret = 0;
                    break;
                case 8:
                    *(DoorVec4 *)argPtr = door->m_linkPos;
                    ret = 0;
                    break;
                case 9:
                    ret = 0;
                    door->m_linkKind = *(int *)argPtr;
                    break;
                case 10:
                    *(int *)argPtr = door->m_linkKind;
                    ret = 0;
                    break;
                case 11:
                    if (sideFlag == 0) {
                        *(DoorVec4 *)argPtr = door->m_sidePos[0];
                    } else {
                        *(DoorVec4 *)argPtr = door->m_sidePos[1];
                    }
                    break;
                case 12:
                    ((DoorMaps *)argPtr)->m_front = door->m_frontMap;
                    ((DoorMaps *)argPtr)->m_back = door->m_backMap;
                    break;
                case 13:
                    *(float *)argPtr = door->m_rotY;
                    break;
                case 14:
                    *(DoorVec4 *)argPtr = door->m_linkPos;
                    break;
                case 15:
                    *(int *)argPtr = door->m_linkKind;
                    break;
                case 16: {
                    ObjStat *obj = gamFindDoor(self, oid);
                    if (obj == 0) {
                        break;
                    }
                    DoorInfo16 info;
                    float rot[4];
                    fchrGetRot((ObjStat *)obj, (float *)rot);
                    int side = (door->m_frontMap != self->m_mapNo);
                    info.m_side = side;
                    info.m_oid = obj->m_oid;
                    info.m_rotY = rot[1];
                    info.m_pos[0] = door->m_sidePos[side].x;
                    info.m_pos[1] = door->m_sidePos[side].y;
                    info.m_pos[2] = door->m_sidePos[side].z;
                    info.m_flg = door->m_flg & 0xF8;
                    *(DoorInfo16 *)argPtr = info;
                    break;
                }
                case 3:
                case 18:
                case 19:
                    break;
                }
                return ret;
            }
        }
    return -1;
}

extern "C" void rxSndSetOutputMode(int);
extern "C" void gamSetNoise(GamMan *, int);
static inline int clampLevel(int level)
{
    level = level < 0 ? 0 : level;
    level = level < 9 ? level : 8;
    return level;
}

extern "C" int gamApplySetting(GamMan *self, unsigned int mode, int value)
{
    int pair[2];
    switch (mode) {
    case 0: {
        int level = value < 0 ? 0 : value;
        level = level < 9 ? level : 8;
        level = (int)((float)level * 0.125f * 192.0f) + 32;
        g_magSystem.m_scene.getS2dMan()->m_rpk.m_fadeLuma = level;
        break;
    }
    case 1: {
        int level = clampLevel(value);
        self->m_noiseScale = (int)((float)level * 0.125f * 192.0f + 32.0f);
        gamSetNoise(self, self->m_noiseLevel);
        break;
    }
    case 2: {
        value = value < 0 ? 0 : value;
        value = value < 9 ? value : 8;
        self->m_optAdpcmVol = value;
        GamSndMan *snd = self->getGamSnd();
        pair[0] = snd->m_adpcmLeft;
        pair[1] = snd->m_adpcmRight;
        gamSndCommand(snd, 15, pair[0], pair[1], 0, -1);
        break;
    }
    case 3: {
        value = value < 0 ? 0 : value;
        value = value < 9 ? value : 8;
        self->m_optSeVol = value;
        GamSndMan *snd = self->getGamSnd();
        pair[0] = snd->m_seLeft;
        pair[1] = snd->m_seRight;
        gamSndCommand(snd, 14, pair[0], pair[1], 0, -1);
        break;
    }
    case 4:
        *(int *)value = self->m_optAdpcmVol;
        break;
    case 5:
        *(int *)value = self->m_optSeVol;
        break;
    case 6:
        self->m_optSndOutput = value;
        rxSndSetOutputMode(value != 1);
        break;
    case 7:
        int enabled = value != 0;
        self->m_optVib = enabled;
        g_magSystem.m_vibrate = enabled;
        break;
    }
    return -1;
}

extern "C" void gamShowMapOf(GamMan *self, int theStat)
{
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    GamList<GamElem1D240> *list = &self->m_maps;

    it = list->begin();
    last = list->end();
    while (it != last) {
        switch (theStat) {
        case 1:
            g_magSystem.m_scene.m_map[(*it).m_unk04[1]].m_model0.m_hide = 0;
            break;
        case 3:
            if (((unsigned int)(*it).m_flg >> 30) == 2) {
                g_magSystem.m_scene.m_map[(*it).m_unk04[1]].m_model0.m_hide = 1;
            } else if (((unsigned int)(*it).m_flg >> 30) == 3) {
                g_magSystem.m_scene.m_map[(*it).m_unk04[1]].m_model0.m_hide = 0;
                self->m_mapModelNo = (*it).m_unk04[1];
            }
            break;
        case 2:
            if (((unsigned int)(*it).m_flg >> 30) == 2) {
                g_magSystem.m_scene.m_map[(*it).m_unk04[1]].m_model0.m_hide = 0;
                self->m_mapModelNo = (*it).m_unk04[1];
            } else if (((unsigned int)(*it).m_flg >> 30) == 3) {
                g_magSystem.m_scene.m_map[(*it).m_unk04[1]].m_model0.m_hide = 1;
            }
            break;
        }
        ++it;
    }
}

extern "C" void gamShowCurMap(GamMan *self)
{
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    GamList<GamElem1D240> *list = &self->m_maps;

    it = list->begin();
    last = list->end();
    while (it != last) {
        if (self->m_curStat != 2) {
            if (self->m_curStat == 3) {
                if (((unsigned int)(*it).m_flg >> 30) == 2) {
                    g_magSystem.m_scene.m_map[(*it).m_unk04[1]].m_model0.m_hide = 1;
                } else if (((unsigned int)(*it).m_flg >> 30) == 3) {
                    g_magSystem.m_scene.m_map[(*it).m_unk04[1]].m_model0.m_hide = 0;
                    self->m_mapModelNo = (*it).m_unk04[1];
                }
            }
        } else {
            if (((unsigned int)(*it).m_flg >> 30) == 2) {
                g_magSystem.m_scene.m_map[(*it).m_unk04[1]].m_model0.m_hide = 0;
                self->m_mapModelNo = (*it).m_unk04[1];
            } else if (((unsigned int)(*it).m_flg >> 30) == 3) {
                g_magSystem.m_scene.m_map[(*it).m_unk04[1]].m_model0.m_hide = 1;
            }
        }
        ++it;
    }
}

extern "C" void func_001CA0CC(void) {
}

extern "C" void func_001CA0D4(GamMan *, int, int) {
}

extern "C" void gamLoadMap(GamMan *self, const char *mapName, int mapId, int stat)
{
    GamElem1D240 elem;
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    DBG_PRINTF("loadMap name in. %d \n", mapId);
    it = self->m_maps.begin();
    last = self->m_maps.end();
    while (it != last) {
        if ((*it).m_unk04[0] == mapId) {
            gamShowMapOf(self, stat);
            return;
        }
        ++it;
    }

    gamDropMap(self, 2);

    char name[0x40];
    char work[0x1840];
    void *packBuf;
    {
        FileReader reader;
        FileReadReq req;
        req.init();
        req.m_unk08 = 1;
        req.m_name = "data/bg/mapunit.bin";
        req.m_buf = (void *)(((ADDRESS_INT)work / 64 + 1) * 64);
        req.m_size = 0x1800;
        reader.beginRead(&req, 0);
        BedPfh pfh(req.m_buf);
        strncpy(name, mapName, 0x40);
        *strstr(name, ".") = 0;
        mapId = pfh.getIndex(name);
        int size = pfh.getFileSize(mapId);
        if (size <= 0) {
            return;
        }
        int bytes = (size + 2047) / 2048 * 2048;
        packBuf = g_bedMemory.alloc(bytes, D_002FB3C8, 0x19CB, 0, 0x102);
        req.m_offset = pfh.getFileOffset(mapId);
        req.m_seekMode = 0;
        req.m_buf = packBuf;
        req.m_size = bytes;
        req.m_closeOnEnd = 1;
        reader.beginRead(&req, 0);
    }
    gamLoadMapPack(self, (unsigned short)mapId, (char *)packBuf, stat);
    self->m_p_keep_buf = (int)packBuf;
    self->m_mapModelNo = elem.m_unk04[1];
    gamShowMapOf(self, stat);
}

extern "C" void gamLoadMapPack(GamMan *self, unsigned short id, char *data, int status)
{
    GamElem1D240 elem;
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    DBG_PRINTF("loadMapPack(%d,%x,%d) \n", id, data, status);

    it = self->m_maps.begin();
    last = self->m_maps.end();
    char unused[0x30];   // the game's frame has room for one more object
    while (it != last) {
        if ((*it).m_unk04[0] == id) {
            gamShowMapOf(self, status);
            DBG_PRINTF("loadMapPack no load exit. \n");
            return;
        }
        ++it;
    }

    if (data[0] != 'R' || data[1] != 'T' || data[2] != 'P' || data[3] != 'K') {
        scePrintf("map binary magic error.\n");
        debugBreak();
    }

    elem.m_unk04[0] = id;
    elem.m_unk04[1] = g_magSystem.addMap(id, (int)data, 0);
    gamResetObjectMotions(self);
    elem.m_flg = status << 30;
    self->m_maps.push_back(elem);
    self->m_mapModelNo = elem.m_unk04[1];
    gamShowMapOf(self, status);
}

extern "C" void gamSetClassLight(GamMan *unused, int chrId, unsigned int oid)
{
    switch ((oid >> 23) & 0x1F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
        setActorLight__9MagSystemii(&g_magSystem, chrId, 1);
        break;
    case 4:
    case 9:
        setActorLight__9MagSystemii(&g_magSystem, chrId, 0);
        break;
    default:
        break;
    }
}

extern "C" const char *gamGetCharaPackName(GamMan *self, int packIdx)
{
    switch (packIdx) {
    case 0:
        return "data/ch/action/ACTION.RPK";
    case 1:
        return "data/ch/target/TRG.RPK";
    case 2:
        return "data/ch/fix/FIX.RPK";
    case 3:
        return "data/ch/item/ITEM.RPK";
    case 4:
        return "data/ch/inst/INST.RPK";
    case 5:
        return "data/ch/enemy/ENEMY.RPK";
    case 6:
        return "data/ch/door/DOOR.RPK";
    case 10:
        return "data/ch/01/CHAP01.RPK";
    case 11:
        return "data/ch/02/CHAP02.RPK";
    case 12:
        return "data/ch/03/CHAP03.RPK";
    case 13:
        return "data/ch/04/CHAP04.RPK";
    case 14:
        return "data/ch/05/CHAP05.RPK";
    case 15:
        return "data/ch/06/CHAP06.RPK";
    case 16:
        return "data/ch/07/CHAP07.RPK";
    case 17:
        return "data/ch/08/CHAP08.RPK";
    case 18:
        return "data/ch/09/CHAP09.RPK";
    case 19:
        return "data/ch/10/CHAP10.RPK";
    case 20:
        return "data/ch/11/CHAP11.RPK";
    case 21:
        return "data/ch/12/CHAP12.RPK";
    case 8:
        return "data/ch/pc/PC.RPK";
    case 9:
        return "data/ch/bwn/BWN.RPK";
    default:
        return 0;
    }
}

extern "C" unsigned int gamLoadCharaByName(GamMan *self, unsigned short modelNo, const char *charaName, int unused, unsigned int reqOid, unsigned short uid, int posPtr, int blockIdx)
{
    unsigned int oid = reqOid;
    if (oid == 0) {
        unsigned int idx = modelNo >> 10;
        unsigned short type = idx;
        int kind;
        if (type != 0) {
            kind = (type >= 8U) ? 1 : 2;
        } else {
            kind = 1;
        }
        oid = gamMakeOid(self, kind, self->m_nextNo[4 + idx], -1);
    } else if (gamExists(self, oid) != 0) {
        return 0;
    }
    const char *pack = gamGetCharaPackName(self, modelNo >> 10);
    MagSystem *sys = &g_magSystem;
    MagScene *scene = sys->getScene();
    int chrId = addCharaByName__8MagSceneP7I3dDrawiiPCc(scene, &sys->m_draw, (const char *)charaName, -1, pack);
    gamSetClassLight(self, chrId, oid);
    gamMakeObject(&g_gamMan, chrId, oid, uid, posPtr, blockIdx);
    unsigned int modelId = modelNo;
    gamSetValue(self, oid, 0x1004, (void *)charaName);
    gamSetValue(self, oid, 0x1000, &modelId);
    if (strcmp((const char *)charaName, (const char *)("target")) == 0) {
        setActorScale(scene->getActor(chrId), 9.999999583953922e-08f);
    }
    return oid;
}

extern "C" int gamLoadChara(GamMan *self, unsigned short modelNo, unsigned int oid, unsigned short uid, int posPtr, int blockIdx, int makeObj)
{
    if (oid != 0 && gamExists(self, oid) != 0) {
        return -1;
    }
    int chrId = loadModel__9MagSystemii(&g_magSystem, modelNo, -1);
    gamSetClassLight(self, chrId, oid);
    if (makeObj != 0) {
        gamMakeObject(&g_gamMan, chrId, oid, uid, posPtr, blockIdx);
    }
    if (modelNo == 0x800) {
        setActorScale(getSystemActor(&g_magSystem, chrId), 9.999999583953922e-08f);
    }
    return chrId;
}

extern "C" void gamShowPlacedObject(GamMan *self, unsigned short modelNo, unsigned int oid, int posPtr)
{
    int chrId;
    unsigned int modelId;
    MagSystem *sys = &g_magSystem;
    ObjStat *stat = gamGetVFchr(self, oid);
    MagScene *scene = sys->getScene();
    chrId = sys->loadModel(modelNo, -1);
    gamSetClassLight(self, chrId, oid);
    modelId = modelNo;
    fchrSetValue((FCHRstat *)stat, 3, (void *)&chrId);
    fchrSetValue((FCHRstat *)stat, 0x1000, (void *)&modelId);
    fchrSetPos(stat, (float *)posPtr);
    sceneChangeMotion(scene, chrId, 1, 0, 0, 0, 0.016666694f);
    if (gamIsItemTakeable(self, oid) != 0) {
        gamStartGlint(self, oid, 0x32, 0);
    }
    if (modelNo == 0x800) {
        register int changed PS2_REG("$3") = sizeof(DogActor);
        register int offset PS2_REG("$4") = chrId * changed;
        DogActor *actor = (DogActor *)((char *)scene->m_actor + offset);
        actor->m_scale.m_z = actor->m_scale.m_y = actor->m_scale.m_x = 9.999999583953922e-08f;
        changed = 1;
        actor->m_dirty = changed;
    }
    self->m_avfchrList.push_back(stat);
}

extern "C" void gamShowPlacedByName(GamMan *self, unsigned short modelNo, void *charaName, unsigned int oid, int posPtr)
{
    int chrId;
    ObjStat *stat = gamGetVFchr(self, oid);
    const char *pack = gamGetCharaPackName(self, modelNo >> 10);
    MagSystem *sys = &g_magSystem;
    MagScene *scene = sys->getScene();
    chrId = addCharaByName__8MagSceneP7I3dDrawiiPCc(scene, &sys->m_draw, (const char *)charaName, -1, pack);
    gamSetClassLight(self, chrId, oid);
    unsigned int modelId = modelNo;
    fchrSetValue((FCHRstat *)stat, 0x1000, (void *)&modelId);
    fchrSetValue((FCHRstat *)stat, 0x1004, (void *)charaName);
    fchrSetValue((FCHRstat *)stat, 3, (void *)&chrId);
    fchrSetPos(stat, (float *)posPtr);
    sceneChangeMotion(scene, chrId, 1, 0, 0, 0, 0.016666694f);
    if (gamIsItemTakeable(self, oid) != 0) {
        gamStartGlint(self, oid, 0x32, 0);
    }
    self->m_avfchrList.push_back(stat);
}

extern "C" int gamChangeModel(GamMan *self, int modelNo, int charaName, int oid, int keepPos)
{
    struct { int sp0; unsigned int sp4; char pad8[8]; char sp10[16]; int sp20; char pad24[12]; char sp30[16]; } stack;
    int objStat;
    int var_v0_2;
    register int res PS2_REG("$2");
    unsigned int oidKind;
    unsigned int newModel;

    newModel = modelNo & 0xFFFF;
    objStat = 0;
    stack.sp4 = newModel;
    res = gamExists(self, (unsigned int) oid);
    if (res != 0) {
        if (keepPos != 0) {
            gamGetPos(self, (unsigned int) oid, (float *)&stack.sp30);
        }
        oidKind = ((unsigned int) oid >> 0x1C) & 3;
        switch (oidKind) {
        case 0:
            objStat = reinterpret_cast<int>(gamGetVFchr(self, oid));
            break;
        case 2:
            objStat = reinterpret_cast<int>(self->getObjStat((unsigned int)oid));
            break;
        case 1:
            objStat = reinterpret_cast<int>(self->getACHRstat((unsigned int)oid));
            break;
        default:
            break;
        }
        if (charaName != 0) {
            objGetValue((ObjStat *)objStat, 0x1004, &stack.sp10);
            res = strcmp((const char *)charaName, (const char *)&stack.sp10);
            if (res != 0) {
                objRemoveActor((ObjStat *)objStat);
                const char *pack = gamGetCharaPackName(self, newModel >> 10);
                MagSystem *sys = &g_magSystem;
                MagScene *scene = sys->getScene();
                stack.sp0 = addCharaByName__8MagSceneP7I3dDrawiiPCc(scene, &sys->m_draw, (const char *)charaName, -1, pack);
                objSetValue((ObjStat *)objStat, 0x1004, (void *)charaName);
                goto block_20;
            }
        } else {
            objGetValue((ObjStat *)objStat, 0x1000, &stack.sp20);
            res = 0;
            if (newModel != ((int) (stack.sp20))) {
                objRemoveActor((ObjStat *)objStat);
                stack.sp0 = loadModel__9MagSystemii(&g_magSystem, newModel, -1);
block_20:
                gamSetClassLight(self, stack.sp0, (unsigned int) oid);
                objSetValue((ObjStat *)objStat, 3, (void *)&stack);
                objSetValue((ObjStat *)objStat, 0x1000, (void *)((int) (int)&stack.sp4));
                if (keepPos != 0) {
                    gamSetPos(self, (unsigned int) oid, (float *)&stack.sp30);
                }
                res = oid;
            }
        }
    }
    return res;
}

extern "C" int gamReplaceModel(GamMan *self, unsigned short modelNo, int oid)
{
    int modelId = modelNo;
    int chrStat = reinterpret_cast<int>(self->getACHRstat(oid));
    objRemoveActor((ObjStat *)chrStat);
    int chrId = loadModel__9MagSystemii(&g_magSystem, modelNo, -1);
    gamSetClassLight(self, chrId, oid);
    achrSetValue(reinterpret_cast<ACHRstat *>(chrStat), 3, &chrId);
    achrSetValue(reinterpret_cast<ACHRstat *>(chrStat), 0x1000, &modelId);
    return chrId;
}

extern "C" void sceneRemoveMap(MagScene *, int);
// dropMap: frees every loaded map pack, then the buffer they were kept in.
extern "C" void gamDropMap(GamMan *self, int unused)
{
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    GamList<GamElem1D240> *list = &self->m_maps;
    int dropped = 0;

    it = list->begin();
    last = list->end();
    while (it != last) {
        MagSystem *system = reinterpret_cast<MagSystem *>(&g_magSystem);
        sceneRemoveMap(&system->m_scene, (*it).m_unk04[1]);
        it = self->m_maps.erase(it);
        dropped = 1;
    }
    if (dropped) {
        dbgPrintf("dropMap : m_p_keep_buf %x \n", self->m_p_keep_buf);
        heapFree((void *)self->m_p_keep_buf);
        self->m_p_keep_buf = 0;
    }
}

extern "C" int gamClearMapFlags(GamMan *self)
{
    GamList<GamElem1D240>::iterator it;
    GamList<GamElem1D240>::iterator last;
    GamList<GamElem1D240> *list = &self->m_maps;
    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_flg & 1) {
            (*it).m_flg &= ~1;
        }
        ++it;
    }
    return 0;
}

extern "C" void gamSetPc(GamMan *self, int oid)
{
    int chrId;
    ACHRstat *pc;
    int chrStat;

    if (oid == -1) {
        return setPlayer__9MagSystemii(&g_magSystem, oid, 0);
    }
    self->m_pcOid = oid;
    chrStat = reinterpret_cast<int>(self->getACHRstat((unsigned int)oid));
    self->m_pc = reinterpret_cast<ACHRstat *>(chrStat);
    if (chrStat != 0) {
        achrStop((ACHRstat *)chrStat, 1);
        pc = self->m_pc;
        pc->m_flg |= 0x10000;
        chrId = self->m_pc->m_chrID;
        self->m_pcChrNo = chrId;
        self->m_pcActor = &g_magSystem.m_scene.m_actor[chrId];
        setPlayer__9MagSystemii(&g_magSystem, -1, 0);
        self->m_cameraTarget = self->m_pcChrNo;
        self->m_camPathSet = -1;
        gamSetCameraMode(self, (unsigned int)self->m_cameraMode, (unsigned char)self->m_camPath, 0);
    }
}

extern "C" void gamSetDog(GamMan *self, int oid)
{
    int chrId;
    int chrStat;

    if (oid == -1) {
        bwnSetAuto(0);
        return;
    }
    self->m_dogOid = oid;
    chrStat = reinterpret_cast<int>(self->getACHRstat((unsigned int) oid));
    self->m_dog = reinterpret_cast<ACHRstat *>(chrStat);
    if (chrStat != 0) {
        reinterpret_cast<ACHRstat *>(chrStat)->m_flg |= 0x10000;
        chrId = self->m_dog->m_chrID;
        self->m_dogChrNo = chrId;
        setBwnActor__9MagSystemii(&g_magSystem, chrId, 0);
    }
}

extern "C" void gamSetMurder(GamMan *self, int oid)
{
    self->m_unk21FD8 = oid;
    self->m_murder = self->getACHRstat(oid);
}

extern "C" void gamGetPcStat(GamMan *self, int kind, void *data)
{
    int stat;

    stat = (int)self->m_pc;
    if (stat != 0) {
        achrGetValue(reinterpret_cast<ACHRstat *>(stat), kind, data);
    }
}

extern "C" void gamGetDogStat(GamMan *self, int kind, void *data)
{
    int stat;

    stat = (int)self->m_dog;
    if (stat != 0) {
        achrGetValue(reinterpret_cast<ACHRstat *>(stat), kind, data);
    }
}

extern "C" void gamGetMurderStat(GamMan *self, int kind, void *data)
{
    int stat;

    stat = (int)self->m_murder;
    if (stat != 0) {
        achrGetValue(reinterpret_cast<ACHRstat *>(stat), kind, data);
    }
}

extern "C" void gamSetPcStat(GamMan *self, int kind, void *data)
{
    int stat;

    stat = (int)self->m_pc;
    if (stat != 0) {
        achrSetValue(reinterpret_cast<ACHRstat *>(stat), kind, data);
    }
}

extern "C" void gamSetPcPos(GamMan *self, float *position)
{
    ACHRstat *actor = self->m_pc;
    if (actor != 0) {
        objSetPos(actor, position);
        register u_long128 *dst PS2_REG("$2") = (u_long128 *)self->m_pcPos;
        do {
            register u_long128 qvec PS2_REG("$6") = *(u_long128 *)position;
            *dst = qvec;
        } while (0);
    }
}

extern "C" void gamSetPcRot(GamMan *self, float *rotation)
{
    ACHRstat *actor = self->m_pc;
    if (actor != 0) {
        objSetRot(actor, rotation);
        register u_long128 *dst PS2_REG("$2") = (u_long128 *)self->m_pcRot;
        do {
            register u_long128 qvec PS2_REG("$6") = *(u_long128 *)rotation;
            *dst = qvec;
        } while (0);
    }
}

extern "C" void gamSetDogStat(GamMan *self, int kind, void *data)
{
    int stat;

    stat = (int)self->m_dog;
    if (stat != 0) {
        achrSetValue(reinterpret_cast<ACHRstat *>(stat), kind, data);
    }
}

extern "C" void gamSetMurderStat(GamMan *self, int kind, void *data)
{
    int stat;

    stat = (int)self->m_murder;
    if (stat != 0) {
        achrSetValue(reinterpret_cast<ACHRstat *>(stat), kind, data);
    }
}

extern "C" void gamEndWorld(GamMan *self)
{
    gamControlOff((GamMan *)self, 0x100000);
    gamCloseMessage(self);
    gamDropMap(self, 2);
    gamDropWorld(self);
    gamResetWorld(self);
    gamHideAll(self, 1);
    gamDropObjects(self);
    taskKillType(&g_gamTaskMan, 0x13);
    taskKillType(&g_gamTaskMan, 0x14);
    taskKillType(&g_gamTaskMan, 5);
    GamList16 *list = (GamList16 *)self->m_statList;
    if (list->size() != 0) {
        list->clear();
    }
    self->m_pcType = 0;
    self->m_inuMode = 2;
}

extern "C" void gamSetGlint(GamMan *self, int theKey, int theOn)
{
    GamPair pair;
    GamList<GamPair>::iterator it;
    GamList<GamPair>::iterator last;

    it = self->m_objEffects.begin();
    last = self->m_objEffects.end();
    if (theOn != 0) {
        while (it != last) {
            if ((*it).m_key == theKey) {
                return;
            }
            ++it;
        }
        pair.m_key = theKey;
        pair.m_val = -1;
        self->m_objEffects.push_back(pair);
        if (theKey == (int)0x85FFFE01) {
            scenePcMessage(g_magSystem.getScene(), 14, 0);
        }
    } else {
        while (it != last) {
            if ((*it).m_key == theKey) {
                gamStopGlint((GamMan *)self, theKey);
                if (theKey == (int)0x85FFFE01) {
                    scenePcMessage(g_magSystem.getScene(), 15, 0);
                }
                return;
            }
            ++it;
        }
    }
}

extern "C" void gamStartGlint(GamMan *self, int oid, int kind, int arg3)
{
    struct { char pad0[16]; } stack;
    if (gamGetObjectEffect(self, (int) oid) == -1) {
        gamGetPos(&g_gamMan, (unsigned int) oid, (float *)&stack);
        if (kind == 0x32) {
            gamStartGlintAt(self, (void *)oid, 0x32, (float *)&stack);
            return;
        }
        gamStartGlintAt(self, (void *)oid, kind, (float *)&stack);
    }
}

extern "C" void gamStartGlintAt(GamMan *self, void *key, int kind, float *posPtr)
{
    if (kind == 0x32) {
        EffVec4A8 pos;
        pos.x = posPtr[0];
        pos.y = posPtr[1];
        pos.z = posPtr[2];
        pos.w = 50.0f;
        PcEffParam param;
        param.m_kind = kind;
        param.m_pos = pos;
        param.m_delay = 0;
        gamAddObjectEffect(self, key, effSpawn(g_magSystem.m_scene.getEffMan(), (Eff0Arg *)&param));
    }
}

extern "C" void gamAddObjectEffect(GamMan *self, void *key, int value)
{
    GamPair pair;
    GamList<GamPair>::iterator it;
    GamList<GamPair>::iterator last;
    it = self->m_objEffects.begin();
    last = self->m_objEffects.end();
    while (it != last) {
        ++it;
    }
    pair.m_key = reinterpret_cast<int>(key);
    pair.m_val = value;
    self->m_objEffects.push_back(pair);
}

extern "C" int gamGetObjectEffect(GamMan *self, int key)
{
    GamList<GamPair>::iterator it;
    GamList<GamPair>::iterator last;
    GamList<GamPair> *list = &self->m_objEffects;
    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_key == key) {
            return (*it).m_val;
        }
        ++it;
    }
    return -1;
}

extern "C" void gamStopGlint(GamMan *self, int theKey)
{
    GamList<GamPair>::iterator it;
    GamList<GamPair>::iterator last;
    GamList<GamPair> *list = &self->m_objEffects;

    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_key == theKey) {
            if ((*it).m_val != -1) {
                char *effMan = (char *)&g_magSystem.m_scene;
                unsigned int off = 0x837E0;
                effMan += off;
                effManRemove((EffMan *)effMan, (*it).m_val);
            }
            it = self->m_objEffects.erase(it);
        } else {
            ++it;
        }
    }
}

extern "C" void gamDropEffects(GamMan *self, int mode)
{
    char *effMan = (char *)&g_magSystem.m_scene;
    unsigned int off = 0x837E0;
    effMan += off;
    effManRemoveAll((EffMan *)effMan);

    typedef GamList<GamPair> List;
    List::Chain *used = &self->m_objEffects.m_used;
    List::Chain *free = &self->m_objEffects.m_free;
    List::Node *head1 = &used->m_head;
    List::Node *head2 = &free->m_head;

    // The free sentinel is the first member of the list.
    if (reinterpret_cast<List *>(head2)->m_used.m_num != 0 && used->m_num != 0) {
        head2->m_prev->m_next = head1->m_next;
        head2->m_prev->m_next->m_prev = head2->m_prev;
        head2->m_prev = head1->m_prev;
        head2->m_prev->m_next = head2;
        free->m_num += used->m_num;
        head1->m_next = head1;
        used->m_num = 0;
        asm("":::"memory");
        head1->m_prev = head1;
    }
}

extern "C" int gamGetActor(GamMan *theA, int theB)
{
    int chrId = gamGetChrID(&g_gamMan, theB);

    if (chrId == -1) {
        return 0;
    }
    return (int)&g_magSystem.m_scene.m_actor[chrId];
}

extern "C" void gamSetScriptBlock(GamMan *gamman, int slot, GamScriptBlock *block)
{
    int tableSize;

    tableSize = block->m_rows * block->m_cols;
    if (tableSize & 0xF) {
        tableSize = (tableSize & 0xFFF0) + 0x10;
    }
    block->m_table = reinterpret_cast<unsigned char *>(block) - tableSize;
    gamman->m_emyBlocks[slot] = reinterpret_cast<int>(block);
}

extern "C" int gamGetChrID(GamMan *self, unsigned int oid)
{
    void *stat;

    if (gamExists(self, oid) != 0) {
        switch ((oid >> 28) & 3) {
        case 1:
            stat = (void *)self->getACHRstat(oid);
            break;
        case 2:
            stat = (void *)self->getObjStat(oid);
            break;
        case 0:
            stat = gamGetVFchr(self, oid);
            break;
        default:
            return -1;
        }
        if (stat != 0) {
            return static_cast<ObjStat *>(stat)->m_chrID;
        }
    }
    return -1;
}

extern "C" unsigned short gamGetUid(GamMan *self, unsigned int oid)
{
    register ObjStat *object PS2_REG("$2");
    switch ((oid >> 28) & 3) {
    case 1:
        object = self->getACHRstat(oid);
        goto found;
    case 2:
        object = self->getObjStat(oid);
        goto found;
    case 0:
        object = gamGetVFchr(self, oid);
        goto found;
    default:
        return 0xFFFF;
    }

found:
    if (object != 0) {
        return object->m_uid;
    }
    return 0xFFFF;
}

extern "C" int gamGetSectorId(GamMan *self, unsigned int oid)
{
    SctCell *sector;
    int kind;
    int sectorId;
    int stat;

    kind = (oid >> 0x1C) & 3;
    switch (kind) {
    case 1:
        stat = reinterpret_cast<int>(self->getACHRstat(oid));
        sectorId = -1;
        break;
    case 2:
        stat = reinterpret_cast<int>(self->getObjStat(oid));
        sectorId = -1;
        break;
    default:
        return -1;
    }
    sector = reinterpret_cast<ObjStat *>(stat)->m_secta;
    if (sector != 0) {
        sectorId = sector->m_id;
    }
    return sectorId;
}

extern "C" void *gamAllocPlaced(GamMan *self, unsigned int oid)
{
    int slot = 0;
    int byteOff = 0;
loop_1:
    unsigned int index = slot * sizeof(self->m_placedOids[0]);
    slot += 1;
    unsigned int entry = index + reinterpret_cast<unsigned int>(self);
    int *oidPtr = reinterpret_cast<int *>(entry + offsetof(GamMan, m_placedOids));
    if (*oidPtr == 0) {
        *oidPtr = oid;
        return reinterpret_cast<char *>(self->m_placed) + byteOff;
    }
    byteOff += sizeof(FCHRstat);
    if (slot < 0x180) {
        goto loop_1;
    }
    return 0;
}

extern "C" void gamFreePlaced(GamMan *self, int oid)
{
    for (int i = 0; i < 0x180; i++) {
        if (self->m_placedOids[i] == oid) {
            self->m_placedOids[i] = 0;
            return;
        }
    }
}

extern "C" void gamMakePlacedObject(GamMan *self, int chrId, unsigned int oid, int area, unsigned short uid, void *placedPos)
{
    if (gamHasVFchr(self, oid) != 0) {
        return;
    }
    gamSetSysFlg40000(self);
    ObjStat *obj = new (gamAllocPlaced(self, oid)) FCHRstat(0, oid, chrId, uid);
    if (placedPos != 0) {
        fchrSetPos(obj, (float *)placedPos);
    }
    fchrSetValue((FCHRstat *)obj, 8, (void *)&area);
    fchrSetValue((FCHRstat *)obj, 0x43, (void *)placedPos);
    obj->set_flg_v(1);
#ifdef ROR_ENHANCE
    ror_enhance_placed(oid, uid, area, (const float *)placedPos);
#endif
    self->m_vfchrList.push_back(obj);
    if (self->m_mapNo == area) {
        self->m_avfchrList.push_back(obj);
    }
}

extern "C" void gamMakeObject(GamMan *self, int chrId, int oid, int rawUid, int posPtr, int blockIdx)
{
    ACHRstat *chr;
    FCHRstat *obj;
    int emyType;
    unsigned short uid = rawUid & 0xFFFF;
    if (chrId == 0xFFFF) {
        chrId = -1;
    }
    switch (((unsigned int)oid >> 28) & 3) {
    case 1:
        chr = new ACHRstat(0, oid, chrId, uid);
        self->m_achrTbl[oid & 0x1FF] = chr;
        if (posPtr != 0) {
            objSetPos(chr, (float *)posPtr);
        }
        self->m_achrList.push_back(chr);
        if ((((unsigned int)oid >> 23) & 0x1F) == 2) {
            unqGetValue((GamUnqMan *)self->m_unq, uid, 0x72, &emyType);
            emyManAddNew(&g_emyManager, (unsigned short)emyType, uid, chr, self->m_emyParam, self->m_emyBlocks[blockIdx], (const float *)posPtr, oid, 0);
            if (posPtr != 0) {
                gamSetPos(self, oid, (float *)posPtr);
            }
        }
        break;
    case 2:
        gamSetSysFlg40000(self);
        obj = new FCHRstat(0, oid, chrId, uid);
        self->m_fchrTbl[oid & 0x1FF] = obj;
        if (posPtr != 0) {
            fchrSetPos(obj, (float *)posPtr);
        }
        self->m_fchrList.push_back(obj);
        break;
    }
}

extern "C" void gamMakeEnemyGroup(GamMan *self, unsigned short modelNo, int arg2, int groupIdx, int arg4, int arg5, int count, int arg7, float fparg0, int arg9, int rawUid, const float *pos, int blockIdx)
{
    unsigned short modelId = modelNo;
    ACHRstat *chr;
    int emyType;
    unsigned short uid = rawUid & 0xFFFF;

    unqGetValue((GamUnqMan *)self->m_unq, uid, 0x72, &emyType);
    emyManSetGroup(&g_emyManager, groupIdx, arg4, arg5, count, arg7, pos, fparg0);
    if (count > 0) {
        int i = count;
        do {
            unqGetValue((GamUnqMan *)(gamSub22220()), uid, 0xF, (int *)&modelId);
            int chrID = gamLoadChara(self, modelId, 0U, uid, (int)pos, blockIdx, 0);
            chr = new ACHRstat(0, 0, chrID, uid);
            unsigned int oid = emyManAddNew(&g_emyManager, (unsigned short)emyType, uid, chr, self->m_emyParam, self->m_emyBlocks[blockIdx], pos, 0U, groupIdx);
            if (pos != 0) {
                gamSetPos(self, oid, (float *)pos);
            }
            self->m_achrList.push_back(chr);
            i--;
        } while (i != 0);
    }
}

// Deletes the FCHRstat with this object id, if there is one.
extern "C" void gamDeleteFchr(GamMan *self, int theOID)
{
    GamList<FCHRstat *>::iterator it;
    GamList<FCHRstat *>::iterator last;
    GamList<FCHRstat *> *list = self->getFchrListPtr();

    it = list->begin();
    last = list->end();
    while (it != last) {
        FCHRstat *stat = *it;
        if (stat->getOID() == theOID) {
            self->delete_fchr_core(stat);
            delete *it;
            self->m_fchrList.erase(it);
            return;
        }
        ++it;
    }
}

// Removes the object with this id from the AVFchr and VFchr lists, freeing
// its model.
extern "C" void gamDeletePlaced(GamMan *self, int theOID)
{
    if (self->m_vfchrList.size() != 0) {
        gamRemoveSolid(self, theOID);

        GamList<ObjStat *>::iterator it;
        GamList<ObjStat *>::iterator last;
        GamList<ObjStat *> *list = self->getAVFchrListPtr();
        it = list->begin();
        last = list->end();
        while (it != last) {
            if ((*it)->getOID() == theOID) {
                it = self->m_avfchrList.erase(it);
            } else {
                ++it;
            }
        }

        list = self->getVFchrListPtr();
        it = list->begin();
        last = list->end();
        while (it != last) {
            ObjStat *obj = *it;
            if (obj->getOID() == theOID) {
                if (obj->getChrID() != -1) {
                    gamSetSysFlg40000(self);
                    objRemoveActor(*it);
                }
                gamFreePlaced(self, theOID);
                self->m_vfchrList.erase(it);
                return;
            }
            ++it;
        }
    }
}

extern "C" void removePrivateColli(MagPrivateColli *, int);
extern "C" void gamSndRemoveSeOn(GamSndMan *, int);
extern "C" void gamSndRemoveStreamOn(GamSndMan *, int);

static inline int pcOid(GamMan *self) { return self->m_pc != 0 ? self->m_pc->getOID() : 0; }
static inline int dogOid(GamMan *self) { return self->m_dog != 0 ? self->m_dog->getOID() : 0; }
extern "C" void gamRemoveObject(GamMan *self, int theOID)
{
    if (gamExists(self, theOID) == 0) {
        return;
    }

    tagColParam::Quad col;
    col.m_type = -1;
    gamGetValue(self, theOID, 0x18, &col);
    if (col.m_type == 5) {
        removePrivateColli(g_magSystem.getScene()->m_private_colli, col.m_edge[0]);
    } else if (col.m_type == 6) {
        MagPrivateColli *colli = g_magSystem.getScene()->m_private_colli;
        removePrivateColli(colli, col.m_edge[0]);
        removePrivateColli(colli, col.m_edge[1]);
        removePrivateColli(colli, col.m_edge[2]);
        removePrivateColli(colli, col.m_edge[3]);
    }

    switch (((unsigned int)theOID >> 28) & 3) {
    case 1: {
        if (self->m_achrList.empty() || self->hasACHR(theOID) == 0) {
            return;
        }
        if (theOID == dogOid(self)) {
            return;
        }
        if (theOID == pcOid(self)) {
            self->m_pc = 0;
            self->m_pcActor = 0;
            self->m_pcChrNo = -1;
            self->m_pcLastMot = -1;
        }

        gamRemoveSolid(self, theOID);
        GamList<ACHRstat *>::iterator it;
        GamList<ACHRstat *>::iterator last;
        it = self->m_achrList.begin();
        last = self->m_achrList.end();
        while (it != last) {
            if ((*it)->getOID() == theOID) {
                if (theOID == pcOid(self)) {
                    self->m_pc = 0;
                }
                achrStop(*it, 1);
                ACHRstat *chr = *it;
                unsigned int oid = chr->getOID();
                if (((oid >> 23) & 0x1F) == 2) {
                    emyManRemove(&g_emyManager, oid);
                }
                objRemoveActor(chr);
                self->m_achrTbl[oid & 0x1FF] = 0;
                delete *it;
                self->m_achrList.erase(it);
                return;
            }
            ++it;
        }
        break;
    }
    case 0:
    case 2:
        if (self->m_fchrList.size() != 0 && self->hasFCHR(theOID) != 0) {
            gamSetSysFlg40000(self);
            gamRemoveSolid(self, theOID);
            gamDeleteFchr(self, theOID);
        }
        gamDeletePlaced(self, theOID);
        break;
    }

    GamSndMan *sound = self->getGamSnd();
    gamSndRemoveSeOn(sound, theOID);
    gamSndRemoveStreamOn(sound, theOID);
}

static inline GamSysWork *sysWork() { return reinterpret_cast<GamSysWork *>(g_scrMan.m_varBufA); }
extern "C" void gamRequestJump(GamMan *self, int stat, int mapNo, int stageNo, int chapter, int placement) {
    self->m_placement = placement;
    self->setSysFlg2(0x80000000);
    if (stat == 1) {
        if (chapter != self->m_chapter) {
            sysWork()->m_newChapter = chapter;
            sysWork()->m_oldChapter = self->m_chapter;
            self->m_jumpKind = 5;
            self->m_chapter = chapter;
            goto block_9;
        }
    } else {
        if (stat == self->m_curStat && stat == 2 && self->m_mapNo == mapNo) {
            gamControlOn(self, 0x100000);
        } else {
            self->m_jumpKind = 3;
        block_9:
            self->m_prevStat = self->m_curStat;
            (*(int *)&self->m_sysFlg2) |= 2;
            self->m_prevMapNo = self->m_mapNo;
            self->m_prevStageNo = self->m_stageNo;
            self->m_curStat = stat;
            switch (stat) {
            case 2:
                self->m_mapNo = mapNo;
                break;
            case 3:
                self->m_stageNo = stageNo;
                break;
            default:
                self->m_mapNo = -1;
                self->m_stageNo = -1;
                break;
            }
            taskPauseAll(&g_gamTaskMan, 1);
#ifdef ROR_ENHANCE
            ror_enhance_jump();
#endif
        }
    }
}

extern "C" void gamPrepareArea(GamMan *self)
{
    gamDropMap(self, 2);
    gamDropArea(self, 2, 0);
}

extern "C" void gamStepJump(GamMan *self)
{
    if (self->chkSysFlg(0x8000)) {
        return;
    }
    unsigned int flg = self->m_sysFlg2;
    if ((flg & 3) != 0) {
        if (flg & 2) {
            if (self->m_pc != 0) {
                achrStop((ACHRstat *)self->m_pc, 1);
            }
            if (self->m_dog != 0) {
                achrStop((ACHRstat *)self->m_dog, 1);
            }
            self->m_camPathSet = -1;
            gamSetCameraMode(self, 1, 0, 0);
            gamControlOff((GamMan *)self, 0x100000);
            if (self->m_jumpKind != 3) {
                if (self->m_jumpKind == 5) {
                    gamDropWorld(self);
                    gamDropMap(self, 0);
                    scrClearWorldVars(&g_scrMan);
                }
            } else {
                scrUnload(&g_scrMan, 2);
                trgDropRegistered(self->getTrgMan(), 2);
                trgDropActive(self->getTrgMan(), 2);
                gamDropEffects(self, 2);
            }
            gamDoJump(self);
            self->unsetSysFlg2(2);
        } else if (flg & 1) {
            if (taskIsAlive((GamTaskMan *)&g_gamTaskMan, self->m_bgLoadTaskID) != 0) {
                self->unsetSysFlg2(1);
            }
        }
    }
}

extern "C" void bwnSetPos(float *);
extern "C" void bwnSetRot(float *);
extern "C" void gamPlaceDogByPc(GamMan *self)
{
    float offset[4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float vec[4] __attribute__((aligned(16)));
    float *pcPos = self->m_pcPos;
    float *pcRot = self->m_pcRot;
    objGetPos((ObjStat *)self->m_pc, pcPos);
    objGetRot((ObjStat *)self->m_pc, pcRot);
    vu0CopyVector(rot, pcRot);
    float angle = rot[1] - 1.5707963267948966;
    angle = wrapPi(angle);
    offset[0] = sinf(angle) * 35.0f;
    offset[2] = cosf(angle) * 35.0f;
    offset[1] = 0.0f;
    offset[3] = 0.0f;
    sceVu0AddVector(self->m_dogPos, pcPos, offset);
    objSetPos(self->m_dog, self->m_dogPos);
    objSetRot((ObjStat *)self->m_dog, rot);
    copyVec4(vec, self->m_dogPos);
    bwnSetPos(vec);
    copyVec4(vec, rot);
    bwnSetRot(vec);
}

extern "C" float mapGetOriginX(GamMapObj *);
extern "C" float mapGetOriginZ(GamMapObj *);
extern "C" void gamPlacePcFromLastMap(GamMan *self)
{
    if (self->chkSysFlg(0x20)) {
        self->m_sysFlg |= 0x4000;
        float pos[4] __attribute__((aligned(16)));
        float ofs[4] __attribute__((aligned(16)));
        GamSysWork *work = g_gamSysWork;
        union { int i[2]; float f[2]; } bits;
        pos[0] = (float)work->m_mapX;
        pos[2] = (float)work->m_mapZ;
        pos[1] = 0.0f;
        pos[3] = 0.0f;
        bits.i[0] = work->m_mapYaw;
        bits.i[1] = work->m_unk24;
        float ang = bits.f[0];
        ofs[0] = sinf(ang) * 50.0f;
        ofs[1] = 0.0f;
        ofs[2] = cosf(ang) * 50.0f;
        ofs[3] = 0.0f;
        ofs[0] += mapGetOriginX(static_cast<GamMapObj *>(self->getMapObjPtr())) - pos[0];
        ofs[2] += mapGetOriginZ(static_cast<GamMapObj *>(self->getMapObjPtr())) - pos[2];
        vu0CopyVector(self->m_pcPos, self->m_pcPosAMJ);
        sceVu0AddVector(pos, self->m_pcPos, ofs);
        objSetPos(self->m_pc, pos);
        if (self->m_dog != 0) gamPlaceDogByPc(self);
    }
    sysWork()->m_mapX = (int)mapGetOriginX(static_cast<GamMapObj *>(self->getMapObjPtr()));
    sysWork()->m_mapZ = (int)mapGetOriginZ(static_cast<GamMapObj *>(self->getMapObjPtr()));
}

extern "C" void func_001CD7C0(GamMan *, int) {
}

extern "C" void gamLoadArea(GamMan *);
extern "C" void gamPlacePcFromLastMap(GamMan *);
void printFreeMem();                    // unk/TskCamera.cpp
extern "C" void gamLoadChapter(GamMan *, int);
extern "C" void gamDoJump(GamMan *self)
{
    if (self->m_curStat == 2) {
        gamPrepareArea(self);
        gamLoadArea(self);
        self->m_unk225E4 = 0;
        gamPlacePcFromLastMap(self);
        printFreeMem();
    } else if (self->m_curStat == 3) {
        func_001C4F30();
    } else if (self->m_curStat == 1) {
#ifdef ROR_ENHANCE
        ror_enhance_forget();
#endif
        self->m_sysFlg &= ~0x20;
        sysWork()->m_mapX = 0;
        sysWork()->m_mapZ = 0;
        gamLoadChapter(self, self->m_chapter);
    }
    sysWork()->m_prevMapNo = self->m_prevMapNo;
    int unk10 = self->m_prevStageNo;
    sysWork()->m_unk10 = unk10;
    int mapNo = self->m_mapNo;
    sysWork()->m_mapNo = mapNo;
    if (self->m_jumpKind == 2) {
        sysWork()->m_unk08 = -1;
    } else {
        sysWork()->m_unk08 = self->m_stageNo;
    }
    gamControlOn(self, 2);
    taskPauseAll(&g_gamTaskMan, 0);
#ifdef ROR_ENHANCE
    ror_enhance_arrive();
#endif
}






extern "C" void gamDressPlayers(GamMan *self)
{
    self->m_sysFlg2 = (self->m_sysFlg2 & ~0x10000000) | 0x20000000;
    if ((unsigned int)(self->m_pcCostume - 0x2005) >= 5U) {
        self->m_pcCostume = 0x2000;
    }
    gamReplaceModel(self, (unsigned short)self->m_pcCostume, 0x50000001);
    if ((unsigned int)(self->m_pcCostume2 - 0x2401) >= 4U) {
        self->m_pcCostume2 = 0x2400;
    }
    gamReplaceModel(self, (unsigned short)self->m_pcCostume2, 0x50800002);
    gamSetPc((GamMan *)self, 0x50000001);
    gamSetDog((GamMan *)self, 0x50800002);
    gamClearObjFlag((GamMan *)self, 0x50000001U, 1);
    if (reinterpret_cast<int *>(g_scrMan.m_varBufB)[1] & 4) {
        gamClearObjFlag((GamMan *)self, 0x50800002U, 1);
    } else {
        gamSetObjFlag((GamMan *)self, 0x50800002U, 1);
    }
    switch (self->m_chapter) {
    case 1:
        gamLoadPcMotion(self, 4);
        break;
    case 2:
        gamLoadPcMotion(self, 5);
        break;
    case 3:
        gamLoadPcMotion(self, 6);
        break;
    case 4:
        gamLoadPcMotion(self, 7);
        break;
    case 5:
        gamLoadPcMotion(self, 8);
        break;
    case 6:
        gamLoadPcMotion(self, 9);
        break;
    case 8:
        gamLoadPcMotion(self, 10);
        break;
    case 10:
        gamLoadPcMotion(self, 11);
        break;
    case 11:
        gamLoadPcMotion(self, 12);
        break;
    case 12:
        gamLoadPcMotion(self, 13);
        break;
    case 7:
        gamLoadPcMotion(self, 6);
        break;
    default:
        break;
    }
    sysWork()->m_pcCostume = self->m_pcCostume;
    register int costume2 PS2_REG("$3") = self->m_pcCostume2;
    sysWork()->m_pcCostume2 = costume2;
}

extern "C" void gamDropWorld(GamMan *self)
{
    self->m_mapNo = -1;
    MagSystem *system = reinterpret_cast<MagSystem *>(&g_magSystem);
    MagScene *scene = &system->m_scene;
    sceneCloseMenu(scene);

    GamList<GamStatElem> *stats = self->m_statList;
    if (stats->size() != 0) {
        stats->clear();
    }
    gamSetCameraMode(&g_gamMan, 1, 0, 0);
    self->m_camDepth = 0;
    reinterpret_cast<MagSystem *>(&g_magSystem)->termWorld();
    gamSetPc(self, -1);
    gamSetDog(self, -1);

    DOOR_OBJ *door = self->m_doorObj;
    for (int i = 0; i < self->m_doorObjHead->m_doorCount; ++i, ++door) {
        door->m_flg &= ~0x8000;
    }

    ScrVarBufB *vars = reinterpret_cast<ScrVarBufB *>(g_scrMan.m_varBufB);
    if (static_cast<int>(vars->m_words[7]) >= 0) {
        if ((vars->m_words[2] & 0x8000) == 0) {
            gamEquipItem(self, 0xA00);
            self->m_findTargetItem = 0xA00;
        } else {
            self->m_pcEquipItemChrID = -1;
        }
        gamForgetRemovedOfArea(self);
        register ScrMan *script PS2_REG("$5") = &g_scrMan;
        register unsigned int byteOffset PS2_REG("$4") = 6 * sizeof(unsigned int);
        register unsigned int *flags PS2_REG("$3") =
            reinterpret_cast<unsigned int *>(&script->m_varBufB[byteOffset]);
        register unsigned int keepFirst PS2_REG("$6") = ~1U;
        register unsigned int keepSecond PS2_REG("$7") = ~2U;
        *flags &= keepFirst;
        register unsigned int keepThird PS2_REG("$8") = ~4U;
        flags = reinterpret_cast<unsigned int *>(&script->m_varBufB[byteOffset]);
        *flags &= keepSecond;
        register unsigned int keepFourth PS2_REG("$9") = ~8U;
        flags = reinterpret_cast<unsigned int *>(&script->m_varBufB[byteOffset]);
        *flags &= keepThird;
        flags = reinterpret_cast<unsigned int *>(&script->m_varBufB[byteOffset]);
        *flags &= keepFourth;
    }

    DBG_PRINTF("drop_stat() : m_p_keep_buf %x \n", self->m_p_keep_buf);
    sndStopKinds(&g_sndMan, 1);
    sndStopKinds(&g_sndMan, 8);
    GamTrgMan *triggers = self->getTrgMan();
    gamSndClear(self->getGamSnd());

    self->m_callBackMenu[0] = 0;
    self->m_callBackMenu[1] = 0;
    self->m_callBackEhon[0] = 0;
    self->m_callBackEhon[1] = 0;
    self->m_callBackSeqEvt[0] = 0;
    self->m_callBackSeqEvt[1] = 0;
    int fade[7];
    fade[4] = 0;
    gamCloseMessage(self);
    gamShowMessageBack(self, 0, fade);
    gamDropEffects(self, 0);
    scrUnload(&g_scrMan, 1);
    gamDropObjects(self);
    trgStopAll(triggers);
    trgDropAll(triggers);

    register int first PS2_REG("$3") = 0x7F;
    register int second PS2_REG("$4") = 0x6F;
    register int third PS2_REG("$5") = 0x27F;
    register int fourth PS2_REG("$2") = 0x2FF;
    self->m_nextNo[3] = fourth;
    self->m_nextNo[1] = second;
    self->m_nextNo[2] = third;
    self->m_nextNo[0] = first;
}

// Drops what a map leaves behind. mode 0 and 1: everything; 2: all but the
// objects of kind 1; 3: only the objects of kind 3 (the kind is oid >> 30).
// The do-while loops keep the case after them out of the path the compiler
// follows, so it reads the iterator again there, as the original does.
extern "C" void gamDropArea(GamMan *self, int mode, int keepObjects)
{
    typedef GamList<ObjStat *> ObjectList;
    GamList<ACHRstat *>::iterator actor;
    GamList<ACHRstat *>::iterator actorEnd;
    ObjectList::iterator object;
    ObjectList::iterator objectEnd;
    unsigned int oid;

    switch (mode) {
    case 2:
        taskKillAll(&g_gamTaskMan);
        if (self->m_sysFlg2 & 0x10000000) {
            gamSetPc(self, 0x50000001);
            gamSetDog(self, 0x50800002);
        }
        if ((self->m_sysFlg2 & 0x200000) && self->m_pcChrNo != -1) {
            MagSystem *system = reinterpret_cast<MagSystem *>(&g_magSystem);
            setPlayer__9MagSystemii(system, self->m_pcChrNo, self->m_pcType);
            system->m_scene.getActor(self->m_pcChrNo)->unloadMotions(3);
            setPlayer__9MagSystemii(system, self->m_pcChrNo, self->m_pcType);
            setPlayer__9MagSystemii(system, -1, 0);
            self->m_sysFlg2 &= ~0x200000;
        }
        emyManResetGroups(&g_emyManager);
        if ((int)(self->m_callBackEhon[0] >> 30) >= 2) {
            self->m_callBackEhon[1] = 0;
            self->m_callBackEhon[0] = 0;
        }
        if ((int)(self->m_callBackMenu[0] >> 30) >= 2) {
            self->m_callBackMenu[1] = 0;
            self->m_callBackMenu[0] = 0;
        }
        if ((int)(self->m_callBackSeqEvt[0] >> 30) >= 2) {
            self->m_callBackSeqEvt[1] = 0;
            self->m_callBackSeqEvt[0] = 0;
        }
        break;
    case 0:
    case 1:
        taskKillAll(&g_gamTaskMan);
        emyManResetGroups(&g_emyManager);
        self->m_callBackMenu[1] = 0;
        self->m_callBackMenu[0] = 0;
        self->m_callBackSeqEvt[1] = 0;
        self->m_callBackSeqEvt[0] = 0;
        break;
    }

    gamForgetSectors(self);
    if (!self->m_statList->empty()) {
        self->m_statList->clear();
    }
    scrUnload(&g_scrMan, mode);
    GamTrgMan *triggers = self->getTrgMan();
    trgStopAll(triggers);
    trgDropAll(triggers);
    gamDropEffects(self, mode);
    gamSndLeaveMap(self->getGamSnd());
    self->m_camDepth = 0;
    self->m_nextNo[0] = 0x7F;
    self->m_nextNo[1] = 0x6F;
    self->m_nextNo[2] = 0x27F;
    self->m_nextNo[3] = 0x2FF;

    actor = self->m_achrList.begin();
    actorEnd = self->m_achrList.end();
    while (actor != actorEnd) {
        oid = (*actor)->getOID();
        switch (mode) {
        case 0:
        case 1:
            break;
        case 2:
            if ((oid >> 30) == 1) {
                do {
                    ++actor;
                } while (0);
                continue;
            }
            break;
        case 3:
            if ((oid >> 30) != mode) {
                ++actor;
                continue;
            }
            break;
        }
        achrStop(*actor, 1);
        ++actor;
    }

    actor = self->m_achrList.begin();
    actorEnd = self->m_achrList.end();
    while (actor != actorEnd) {
        oid = (*actor)->getOID();
        switch (mode) {
        case 0:
        case 1:
            break;
        case 2:
            if ((oid >> 30) == 1) {
                do {
                    ++actor;
                } while (0);
                continue;
            }
            break;
        case 3:
            if ((oid >> 30) != mode) {
                ++actor;
                continue;
            }
            break;
        }
        ACHRstat *stat = *actor;
        unsigned int statOid = stat->getOID();
        if (((statOid >> 23) & 0x1F) == 2) {
            emyManRemove(&g_emyManager, statOid);
        }
        objRemoveActor(stat);
        self->m_achrTbl[statOid & 0x1FF] = 0;
        delete *actor;
        actor = self->m_achrList.erase(actor);
    }

    if (keepObjects) {
        return;
    }

    object = reinterpret_cast<ObjectList &>(self->m_fchrList).begin();
    objectEnd = reinterpret_cast<ObjectList &>(self->m_fchrList).end();
    while (object != objectEnd) {
        oid = (*object)->getOID();
        switch (mode) {
        case 0:
        case 1:
            break;
        case 2:
            if ((oid >> 30) == 1) {
                ++object;
                continue;
            }
            break;
        case 3:
            if ((oid >> 30) != 3) {
                ++object;
                continue;
            }
            break;
        }
        if (oid == self->m_pcEquipItemOID) {
            attachActor__9MagSystemiii(&g_magSystem, self->m_pcEquipItemChrID, -1, 0);
            self->m_pcEquipItemOID = 0;
            self->m_pcEquipItemChrID = -1;
        }
        self->delete_fchr_core(static_cast<FCHRstat *>(*object));
        delete *object;
        object = reinterpret_cast<ObjectList &>(self->m_fchrList).erase(object);
    }

    object = self->m_avfchrList.begin();
    objectEnd = self->m_avfchrList.end();
    while (object != objectEnd) {
        ObjStat *obj = *object;
        switch (mode) {
        case 0:
        case 1:
            objRemoveActor(obj);
            break;
        case 2:
            objRemoveActor(obj);
            break;
        case 3:
            break;
        }
        ++object;
    }
    self->m_avfchrList.clearUsed();

    object = self->m_vfchrList.begin();
    objectEnd = self->m_vfchrList.end();
    while (object != objectEnd) {
        int area;
        fchrGetValue(*object, 8, &area);
        switch (mode) {
        case 0:
        case 1:
            objRemoveActor(*object);
            delete *object;
            // Sic: the node goes back to the free chain of m_fchrList.
            object = reinterpret_cast<ObjectList &>(self->m_fchrList).erase(object);
            continue;
        case 2:
            if (area == self->m_prevMapNo) {
                objRemoveActor(*object);
            }
            break;
        case 3:
            break;
        }
        ++object;
    }
}

// Frees the model of every object of the VFchr list; with theKeep 0 the list
// is emptied too.
extern "C" void gamDropPlacedObjects(GamMan *self, int theKeep)
{
    GamList<ObjStat *>::iterator it;
    GamList<ObjStat *>::iterator last;
    int area;
    GamList<ObjStat *> *list = self->getVFchrListPtr();

    it = list->begin();
    last = list->end();
    while (it != last) {
        int chr = (*it)->getChrID();
        int oid = (*it)->getOID();
        fchrGetValue(*it, 8, &area);
        if (chr != -1) {
            objRemoveActor(*it);
        }
        if (theKeep == 0) {
            gamFreePlaced(self, oid);
            it = self->m_vfchrList.erase(it);
        } else {
            ++it;
        }
    }
}

extern "C" void gamForgetSectors(GamMan *self)
{
    GamList<ACHRstat *>::iterator it1;
    GamList<ACHRstat *>::iterator last1;
    GamList<FCHRstat *>::iterator it2;
    GamList<FCHRstat *>::iterator last2;

    it1 = self->m_achrList.begin();
    last1 = self->m_achrList.end();
    while (it1 != last1) {
        objForgetSector(*it1);
        ++it1;
    }

    it2 = self->m_fchrList.begin();
    last2 = self->m_fchrList.end();
    while (it2 != last2) {
        objForgetSector(*it2);
        ++it2;
    }
}

extern "C" void gamDropObjects(GamMan *self)
{
    GamList<ACHRstat *>::iterator actor;
    GamList<ACHRstat *>::iterator actorEnd;
    GamList<ObjStat *>::iterator object;
    GamList<ObjStat *>::iterator objectEnd;

    gamSetSysFlg40000(self);
    actor = self->m_achrList.begin();
    actorEnd = self->m_achrList.end();
    while (actor != actorEnd) {
        int oid = (*actor)->getOID();
        ACHRstat *player = self->m_pc;
        if (g_magGameBits->m_words[2] & 0x8000) {
            int playerOid = player ? player->getOID() : 0;
            if (oid == playerOid) {
                ++actor;
                continue;
            }
            ACHRstat *dog = self->m_dog;
            int dogOid = dog ? dog->getOID() : 0;
            if (oid == dogOid) {
                ++actor;
                continue;
            }
        } else {
            int playerOid = player ? player->getOID() : 0;
            if (oid == playerOid) {
                MagSystem *system = reinterpret_cast<MagSystem *>(&g_magSystem);
                setPlayer__9MagSystemii(system, self->m_pcChrNo, self->m_pcType);
                MagScene *scene = &system->m_scene;
                scene->getActor(self->m_pcChrNo)->unloadMotions(1);
                scene->getActor(self->m_pcChrNo)->unloadMotions(3);
                setPlayer__9MagSystemii(system, -1, 0);
                self->m_pc = 0;
                self->m_pcActor = 0;
                self->m_pcChrNo = -1;
                self->m_pcLastMot = -1;
            }
            ACHRstat *dog = self->m_dog;
            int dogOid = dog ? dog->getOID() : 0;
            if (oid == dogOid) {
                self->m_dog = 0;
                self->m_dogChrNo = -1;
            }
        }
        achrStop(*actor, 1);
        ACHRstat *stat = *actor;
        unsigned int statOid = stat->getOID();
        if (((statOid >> 23) & 0x1F) == 2) {
            emyManRemove(&g_emyManager, statOid);
        }
        objRemoveActor(stat);
        self->m_achrTbl[statOid & 0x1FF] = 0;
        delete *actor;
        actor = self->m_achrList.erase(actor);
    }

    typedef GamList<ObjStat *> ObjectList;
    object = reinterpret_cast<ObjectList &>(self->m_fchrList).begin();
    objectEnd = reinterpret_cast<ObjectList &>(self->m_fchrList).end();
    while (object != objectEnd) {
        self->delete_fchr_core(static_cast<FCHRstat *>(*object));
        delete *object;
        object = reinterpret_cast<ObjectList &>(self->m_fchrList).erase(object);
    }

    object = self->m_avfchrList.begin();
    objectEnd = self->m_avfchrList.end();
    while (object != objectEnd) {
        objRemoveActor(*object);
        ++object;
    }
    self->m_avfchrList.clearUsed();
    if (!(g_magGameBits->m_words[7] & 0x80000000)) {
        gamDropPlacedObjects(self, 0);
    }
}

extern "C" void gamDropEnemies(GamMan *self)
{
    GamList<ACHRstat *>::iterator it;
    GamList<ACHRstat *>::iterator last;
    struct Tbl3 { int a, b, c; };
    extern const int s_dropEnemyTaskTypes[];
    Tbl3 tbl = *(const Tbl3 *)s_dropEnemyTaskTypes;

    taskKillTypes(&g_gamTaskMan, (int  *)&tbl, 2);

    it = self->m_achrList.begin();
    last = self->m_achrList.end();
    while (it != last) {
        int kind = ((unsigned int)(*it)->getOID() >> 23) & 0x1F;
        if (kind != 2) {
            ++it;
        } else {
            achrStop((ACHRstat *)(*it), 1);
            ACHRstat *chr = *it;
            int oid = chr->getOID();
            if ((((unsigned int)oid >> 23) & 0x1F) == kind) {
                emyManRemove(&g_emyManager, oid);
            }
            objRemoveActor(chr);
            self->m_achrTbl[oid & 0x1FF] = 0;
            delete *it;
            it = self->m_achrList.erase(it);
        }
    }
}

extern "C" void gamHideAll(GamMan *self, int hide)
{
    GamList<ACHRstat *>::iterator it1;
    GamList<ACHRstat *>::iterator last1;
    GamList<ObjStat *>::iterator it2;
    GamList<ObjStat *>::iterator last2;

    gamSetSysFlg40000(self);

    for (it1 = self->m_achrList.begin(), last1 = self->m_achrList.end(); it1 != last1; ++it1) {
        objSetHide((ObjStat *)(*it1), hide);
    }

    for (it2 = ((GamList<ObjStat *> *)&self->m_fchrList)->begin(), last2 = ((GamList<ObjStat *> *)&self->m_fchrList)->end(); it2 != last2; ++it2) {
        objSetHide((ObjStat *)(*it2), hide);
    }

    for (it2 = self->m_avfchrList.begin(), last2 = self->m_avfchrList.end(); it2 != last2; ++it2) {
        objSetHide((ObjStat *)(*it2), hide);
    }
}


inline void S2dMes::setMessageSpriteDispOn_(int sprNo, int trackNo, bool setTrack)
    {
        s2dMesClearFlag2(this, sprNo);
        s2dMesResetColor(this, sprNo);
        s2dMesSetShown(this, sprNo, 1);
        s2dMesSetAnimated(this, sprNo, 1);
        if (setTrack) {
            s2dMesSetTrackNo(this, sprNo, trackNo);
        }
    }
inline void S2dMes::setMessageSpriteStdPoint(int sprNo, int x, int y, int z)
    {
        s2dMesSetOffset3(this, sprNo, x, y, z);
    }
inline void S2dMes::setMessageSpriteOffPoint(int sprNo, int x, int y)
    {
        s2dMesSetPos(this, sprNo, x, y);
    }
inline void S2dMes::setMessageSpriteFadeIn_(int sprNo, int frames)
    {
        s2dMesClearFlag2(this, sprNo);
        s2dMesFadeIn(this, sprNo, frames);
    }
inline void S2dMes::setMessageSpriteFadeOut(int sprNo, int frames)
    {
        s2dMesFadeOut(this, sprNo, frames);
    }

static inline S2dMes *getS2dMes()
{
    return g_magSystem.m_scene.getS2dMes();
}

extern "C" void gamShowMessageBack(GamMan *self, int show, int *params)
{
    if (show != 0) {
        getS2dMes()->setMessageSpriteDispOn_(3, params[0], true);
        getS2dMes()->setMessageSpriteStdPoint(3, params[1] << 4, params[2] << 4, 0x80010);
        getS2dMes()->setMessageSpriteOffPoint(3, params[5] << 4, params[6] << 4);
        return getS2dMes()->setMessageSpriteFadeIn_(3, params[3]);
    } else {
        getS2dMes()->setMessageSpriteFadeOut(3, params[4]);
    }
}

extern "C" void gamSetMessageRect(GamMan *self, const GamMsgRect *rect)
{
    self->m_msgRect = *rect;
}

extern "C" void gamShowMessage(GamMan *self, const char *text, int mode, int time)
{
    TskMsgMan *task;

    if (taskIsAlive((GamTaskMan *)&g_gamTaskMan, self->m_msgTaskID) != 0) {
        taskKill((GamTaskMan *)&g_gamTaskMan, self->m_msgTaskID);
        self->m_msgTaskID = -1;
    }
    task = (TskMsgMan *)__builtin_new(sizeof(TskMsgMan));
    taskMsgCtor(task, text, mode, &self->m_msgRect, 1, self->m_msgMode, time);
    taskAdd((GamTaskMan *)&g_gamTaskMan, 1, -1, 1, 0, task, 0, (int *)&self->m_msgTaskID, 0x11);
}

extern "C" void gamCloseMessage(GamMan *self)
{
    if (taskIsAlive((GamTaskMan *)&g_gamTaskMan, self->m_msgTaskID) != 0) {
        taskKill((GamTaskMan *)&g_gamTaskMan, self->m_msgTaskID);
        self->m_msgTaskID = -1;
    }
    self->m_msgMode = 0;
}

extern "C" int gamIsMessageOpen(GamMan *self)
{
    register GamMan *self_reg PS2_REG("$16") = self;
    register int isOpen PS2_REG("$17") = 0;
    int winHnd;

    if (taskIsAlive(&g_gamTaskMan, self_reg->m_msgTaskID) == 0) {
        winHnd = self_reg->m_sysMsgHND;
        if (winHnd != -1) {
            if (g_magSystem.getScene()->isWindowOpen(winHnd) != 0) {
                goto block_3;
            }
        }
    } else {
block_3:
        isOpen = 1;
    }
    return isOpen;
}

extern "C" void gamOpenSystemMessage(GamMan *self, int theA, int theB, int theC, int theD, int theE)
{
    MagSystem *system = reinterpret_cast<MagSystem *>(&g_magSystem);
    self->m_sysMsgHND = system->m_scene.openSystemMessage(theA, 0, 0);
}

extern "C" void gamCloseSystemMessage(GamMan *self)
{
    int winHnd = self->m_sysMsgHND;
    if (winHnd != -1) {
        MagScene *scene = g_magSystem.getScene();
        sceneClearPage(scene, winHnd);
        sceneCloseWindow(scene, self->m_sysMsgHND);
        self->m_sysMsgHND = -1;
    }
    self->m_msgMode = 0;
}

extern "C" void gamSetSystemMessage(GamMan *self, int winHnd)
{
    self->m_sysMsgHND = winHnd;
}

extern "C" float gamGetDistanceXZ(GamMan *self, unsigned int oidA, unsigned int oidB)
{
    EffVec4A8 posA;
    EffVec4A8 posB;

    if (gamExists(self, oidA) == 0 || gamExists(self, oidB) == 0) {
        return 0.0f;
    }
    gamGetPos(self, oidA, (float *)&posA);
    gamGetPos(self, oidB, (float *)&posB);
    return vecToYaw(posB.x - posA.x, posB.z - posA.z);
}

extern "C" int gamSetPos(GamMan *self, unsigned int oid, float *pos)
{
    if (gamExists(self, oid) == 0) {
        return 0;
    }

    switch ((oid >> 28) & 3) {
    case 0:
        fchrSetPos(gamGetVFchr(self, oid), pos);
        break;
    case 1:
        objSetPos(self->getACHRstat(oid), pos);
        break;
    case 2:
        fchrSetPos(self->getObjStat(oid), pos);
        break;
    }

    return 1;
}

#ifdef TARGET_PS2
INCLUDE_ASM("asm/nonmatchings/game/gamman", gamSetActorWorldPos);
#else
// Convert the position to room coordinates before applying the optional delta.
// The original updates all four lanes even if the ID has no setter.
extern "C" void gamSetActorWorldPos(GamMan *self, unsigned int id, float *pos, float *delta)
{
    GamMapObj *map = static_cast<GamMapObj *>(self->getMapObjPtr());
    float origin[4] __attribute__((aligned(16)));
    origin[0] = mapGetOriginX(map);
    origin[1] = 0.0f;
    origin[2] = mapGetOriginZ(map);
    origin[3] = 0.0f;
    sceVu0SubVector(pos, pos, origin);
    if (delta) {
        sceVu0AddVector(pos, pos, delta);
    }
    switch ((id >> 28) & 3) {
    case 1:
        objSetPos(self->getACHRstat(id), pos);
        break;
    case 2:
        fchrSetPos(self->getObjStat(id), pos);
        break;
    }
}
#endif

extern "C" void gamSetSector(GamMan *self, unsigned int oid, int sectorNo)
{
    register unsigned int rawKind PS2_REG("$2") = oid >> 28;
    register unsigned int oidKind PS2_REG("$7") = rawKind & 3;
    switch (oidKind) {
    case 1:
        objSetSectorNo((ObjStat *)(self->getACHRstat(oid)), sectorNo);
        break;
    case 2:
        objSetSectorNo((ObjStat *)(self->getObjStat(oid)), sectorNo);
        break;
    }
}

extern "C" void gamUpdateSector(GamMan *self, unsigned int oid)
{
    int oidKind;

    oidKind = (oid >> 0x1C) & 3;
    switch (oidKind) {                              
    case 1:
        return objUpdateSector(self->getACHRstat(oid));
    case 2:
        return objUpdateSector(self->getObjStat(oid));
    }
}

INCLUDE_RODATA("asm/nonmatchings/game/gamman", s_dropEnemyTaskTypes);

extern "C" void gamSetRot(GamMan *self, unsigned int oid, float *rotation)
{
    const double pi = 3.1415926535897932384626433832795;
    const double fullTurn = 6.283185307179586476925286766559;
    register double lowerX PS2_REG("$18") = -pi;
    if (rotation[0] < lowerX || rotation[0] > pi) {
        float x = rotation[0];
        if (x < lowerX) {
            x += fullTurn;
        }
        register double upper PS2_REG("$19") = pi;
        if (x > upper) {
            x -= fullTurn;
        }
        rotation[0] = x;
        if (x < lowerX || x > upper) {
            return;
        }
    }

    register double lowerY PS2_REG("$18") = -pi;
    if (rotation[1] < lowerY || rotation[1] > pi) {
        float y = rotation[1];
        if (y < lowerY) {
            y += fullTurn;
        }
        register double upper PS2_REG("$19") = pi;
        if (y > upper) {
            y -= fullTurn;
        }
        rotation[1] = y;
        if (y < lowerY || y > upper) {
            return;
        }
    }

    register double lowerZ PS2_REG("$18") = -pi;
    if (rotation[2] < lowerZ || rotation[2] > pi) {
        float z = rotation[2];
        if (z < lowerZ) {
            z += fullTurn;
        }
        register double upper PS2_REG("$19") = pi;
        if (z > upper) {
            z -= fullTurn;
        }
        rotation[2] = z;
        if (z < lowerZ || z > upper) {
            return;
        }
    }

    switch ((oid >> 28) & 3) {
    case 1:
        objSetRot(reinterpret_cast<ObjStat *>(self->getACHRstat(oid)), rotation);
        break;
    case 0: {
        ObjStat *object = gamGetVFchr(self, oid);
        if (object != 0) {
            fchrSetRot(object, rotation);
        }
        break;
    }
    case 2: {
        ObjStat *object = reinterpret_cast<ObjStat *>(self->getObjStat(oid));
        if (object != 0) {
            fchrSetRot(object, rotation);
        }
        break;
    }
    }
}

extern "C" void gamSetRotY(GamMan *self, unsigned int oid, float angle)
{
    float rotation[4];
    register double lower PS2_REG("$19") = (-3.1415926535897932384626433832795);
    if (angle < lower || angle > 3.1415926535897932384626433832795) {
        if (angle < lower) angle += 6.283185307179586476925286766559;
        register double upper PS2_REG("$20") = 3.1415926535897932384626433832795;
        if (angle > upper) angle -= 6.283185307179586476925286766559;
        if (angle < lower || angle > upper) return;
    }
    switch ((oid >> 28) & 3) {
    case 0: {
        void *object = gamGetVFchr(self, oid);
        fchrGetRot((ObjStat *)object, (float *)rotation);
        rotation[1] = angle;
        fchrSetRot((ObjStat *)object, (float *)rotation);
        break;
    }
    case 1: {
        void *object = self->getACHRstat(oid);
        objGetRot((ObjStat *)object, (float *)rotation);
        rotation[1] = angle;
        objSetRot((ObjStat *)object, (float *)rotation);
        break;
    }
    case 2: {
        void *object = self->getObjStat(oid);
        fchrGetRot((ObjStat *)object, (float *)rotation);
        rotation[1] = angle;
        fchrSetRot((ObjStat *)object, (float *)rotation);
        break;
    }
    default:
        break;
    }
}

extern "C" int gamCountAchr(GamMan *self)
{
    return self->m_achrList.m_used.m_num;
}

extern "C" int gamCountFchr(GamMan *self)
{
    return self->m_fchrList.m_used.m_num;
}

extern "C" int gamExists(GamMan *self, unsigned int oid)
{
    switch ((oid >> 28) & 3) {
    case 0:
        return gamHasVFchr(self, oid);
    case 1:
        return (self)->hasACHR(oid);
    case 2:
        if (((oid >> 23) & 0x1F) == 5) {
            if (gamHasVFchr(self, oid) != 0) {
                return 1;
            }
            return (self)->hasFCHR(oid) != 0;
        }
        return (self)->hasFCHR(oid);
    default:
        return 0;
    }
}

extern "C" int gamHasItemOid(GamMan *self, int oid)
{
    GamList<GamItemStock>::iterator it;
    GamList<GamItemStock>::iterator last;
    GamList<GamItemStock> *list = self->getItemStockPtr();
    it = list->begin();
    last = list->end();
    while (it != last) {
        if ((*it).m_item.m_oid == oid) {
            return 1;
        }
        ++it;
    }

    GamItemHave *vec = self->getItemHavePtr();
    GamItem *start = vec->m_begin;
    GamItem *finish = vec->m_end;
    for (; start != finish; start++) {
        if (start->m_oid == oid) {
            return 1;
        }
    }
    return 0;
}

extern "C" int gamGetPos(GamMan *self, unsigned int oid, float *outPos)
{
    if (gamExists(self, oid) == 0) {
        return 0;
    }

    switch ((oid >> 28) & 3) {
    case 0:
        fchrGetPos(gamGetVFchr(self, oid), outPos);
        break;
    case 1:
        objGetPos((ObjStat *)self->getACHRstat(oid), outPos);
        break;
    case 2:
        fchrGetPos((ObjStat *)self->getObjStat(oid), outPos);
        break;
    }

    return 1;
}

extern "C" int gamGetRot(GamMan *self, unsigned int oid, float *outRot)
{
    int exists;
    int oidKind;

    exists = gamExists(self, oid);
    oidKind = (oid >> 0x1C) & 3;
    if (exists != 0) {
        switch (oidKind) {                          
        case 1:
            objGetRot((ObjStat *)(self->getACHRstat(oid)), outRot);
block_6:
            exists = (int) 1;
            
            return exists;
        case 2:
            fchrGetRot((ObjStat *)(self->getObjStat(oid)), outRot);
            goto block_6;
        default:
            return (int) 1;
        }
    } else {
        return exists;
    }
}

extern "C" int gamGetCurRotY(GamMan *self, unsigned int oid, float *outRotY)
{
    void *actor = 0;
    if (gamExists(self, oid) != 0) {
        switch ((oid >> 28) & 3) {
        case 1:
            actor = (void *)self->getACHRstat(oid);
            break;
        case 2:
            actor = (void *)self->getObjStat(oid);
            break;
        }
        *outRotY = g_magSystem.m_scene.m_actor[static_cast<ObjStat *>(actor)->m_chrID].getCurRotY();
        return 1;
    }
    return 0;
}

extern "C" void gamSetEdgeCollision(GamMan *self, unsigned int oid, int edgePos)
{
    void *actor = 0;
    int pos2 = edgePos + 0x10;

    if (gamExists(self, oid) != 0) {
        switch ((oid >> 28) & 3) {
        case 1:
            actor = (void *)self->getACHRstat(oid);
            break;
        case 2:
            actor = (void *)self->getObjStat(oid);
            break;
        }
        register void *target PS2_REG("$4");
        do { target = actor; } while (0);
        objSetValue((ObjStat *)target, 5, (void *)edgePos);
        objSetValue((ObjStat *)actor, 6, (void *)pos2);
        gamAddSolid(self, 0, oid);

        int stack[12];
        stack[0] = 5;
        stack[1] = 0;
        MagScene *scene = g_magSystem.getScene();
        stack[6] = addPrivateColli(scene->m_private_colli, (const float *)edgePos, (const float *)pos2);
        objSetValue((ObjStat *)actor, 0x18, (void *)stack);
    }
}

extern "C" void gamSetBoxCollision(GamMan *self, unsigned int oid, float *box)
{
    ObjStat *object = 0;
    if (gamExists(self, oid) != 0) {
        switch ((oid >> 28) & 3) {
        case 1:
            object = (ObjStat *)self->getACHRstat(oid);
            break;
        case 2:
            object = (ObjStat *)self->getObjStat(oid);
            break;
        }

        float pt1[4];
        MagPrivateColli *colli = g_magSystem.getScene()->m_private_colli;
        float pt2[4];
        float corners[4][2];
        tagColParam::Quad col;

        col.m_type = 6;
        col.m_count = 4;
        col.m_top = box[1];
        col.m_bottom = -box[4];
        col.m_size = (box[3] - box[4] + box[5]) / 3.0f;

        float cosVal = cosf(box[6]);
        float halfW = box[3] / 2;
        float sinVal = sinf(box[6]);
        float halfD = box[5] / 2;
        float x = box[0];
        register float y PS2_REG("$f8") = box[1];
        float z = box[2];
        corners[0][0] = cosVal * -halfW + sinVal * -halfD + x;
        corners[0][1] = -sinVal * -halfW + cosVal * -halfD + z;
        corners[1][0] = cosVal * halfW + sinVal * -halfD + x;
        corners[1][1] = -sinVal * halfW + cosVal * -halfD + z;
        corners[3][0] = cosVal * -halfW + sinVal * halfD + x;
        corners[2][0] = cosVal * halfW + sinVal * halfD + x;
        corners[3][1] = -sinVal * -halfW + cosVal * halfD + z;
        corners[2][1] = -sinVal * halfW + cosVal * halfD + z;
        float bottom = y - box[4];
        pt1[0] = corners[0][0];
        pt1[1] = y;
        pt1[2] = corners[0][1];
        pt2[0] = corners[1][0];
        pt2[1] = bottom - 1.0f;
        pt2[2] = corners[1][1];
        col.m_edge[0] = addPrivateColli(colli, pt1, pt2);

        pt1[0] = corners[1][0];
        pt1[2] = corners[1][1];
        pt2[0] = corners[2][0];
        pt2[1] = box[1] - box[4] - 1.0f;
        pt2[2] = corners[2][1];
        pt1[1] = box[1];
        col.m_edge[1] = addPrivateColli(colli, pt1, pt2);

        pt1[0] = corners[2][0];
        pt1[1] = box[1];
        pt1[2] = corners[2][1];
        pt2[0] = corners[3][0];
        pt2[1] = box[1] - box[4] - 1.0f;
        pt2[2] = corners[3][1];
        col.m_edge[2] = addPrivateColli(colli, pt1, pt2);

        pt1[0] = corners[3][0];
        pt1[1] = box[1];
        pt2[1] = box[1] - box[4] - 1.0f;
        pt1[2] = corners[3][1];
        pt2[0] = corners[0][0];
        pt2[2] = corners[0][1];
        col.m_edge[3] = addPrivateColli(colli, pt1, pt2);

        objSetValue(object, 0x1003, corners);
        objSetPos(object, box);
        objSetValue(object, 0x18, &col);
        gamAddSolid(self, 0, oid);
    }
}

extern "C" void gamSetQuadCollision(GamMan *self, unsigned int oid, GamColliQuad *quad)
{
    void *actor = 0;
    if (gamExists(self, oid) != 0) {
        switch ((oid >> 28) & 3) {
        case 1:
            actor = (void *)self->getACHRstat(oid);
            break;
        case 2:
            actor = (void *)self->getObjStat(oid);
            break;
        }
        float pt1[4];
        float pt2[4];
        float pts[4][2];
        struct {
            int m_type;
            int m_num;
            float m_unk08;
            float m_unk0C;
            float m_unk10;
            int m_pad14;
            int m_id[4];
        } col;

        MagPrivateColli *colli = g_magSystem.getScene()->m_private_colli;

        register float x2 PS2_REG("$f10") = quad->m_pt[2][0];
        register float z1 PS2_REG("$f3") = quad->m_pt[1][1];
        register float z2 PS2_REG("$f8") = quad->m_pt[2][1];
        register float three PS2_REG("$f6") = 3.0f;
        col.m_unk10 = ((z1 - x2) + z2) / three;
        col.m_type = 6;
        col.m_num = 4;
        col.m_unk08 = -quad->m_h;
        col.m_unk0C = quad->m_y;

        register float x0 PS2_REG("$f11") = quad->m_pt[0][0];
        register float z0 PS2_REG("$f9") = quad->m_pt[0][1];
        pts[0][0] = x0;
        pts[0][1] = z0;
        register float x1 PS2_REG("$f7") = quad->m_pt[1][0];
        pts[1][0] = x1;
        pts[1][1] = z1;
        register float x3 PS2_REG("$f4") = quad->m_pt[3][0];
        register float z3 PS2_REG("$f5") = quad->m_pt[3][1];
        pts[2][0] = x3;
        pts[2][1] = z3;
        pts[3][0] = x2;
        pts[3][1] = z2;

        pt1[0] = x0;
        pt1[1] = quad->m_y;
        pt1[2] = z0;
        pt2[0] = x1;
        pt2[1] = quad->m_y - quad->m_h;
        pt2[2] = z1;
        col.m_id[0] = addPrivateColli(colli, (const float *)pt1, (const float *)pt2);

        pt1[0] = pts[1][0];
        pt1[1] = quad->m_y;
        pt1[2] = pts[1][1];
        pt2[0] = pts[2][0];
        pt2[1] = quad->m_y - quad->m_h;
        pt2[2] = pts[2][1];
        col.m_id[1] = addPrivateColli(colli, (const float *)pt1, (const float *)pt2);

        pt1[0] = pts[2][0];
        pt1[1] = quad->m_y;
        pt1[2] = pts[2][1];
        pt2[0] = pts[3][0];
        pt2[1] = quad->m_y - quad->m_h;
        pt2[2] = pts[3][1];
        col.m_id[2] = addPrivateColli(colli, (const float *)pt1, (const float *)pt2);

        pt1[0] = pts[3][0];
        pt1[1] = quad->m_y;
        pt1[2] = pts[3][1];
        pt2[0] = pts[0][0];
        pt2[1] = quad->m_y - quad->m_h;
        pt2[2] = pts[0][1];
        col.m_id[3] = addPrivateColli(colli, (const float *)pt1, (const float *)pt2);

        objSetValue((ObjStat *)actor, 0x1003, (void *)pts);
        pt1[0] = pts[0][0];
        pt1[1] = quad->m_y;
        pt1[2] = pts[0][1];
        objSetPos((ObjStat *)actor, pt1);
        objSetValue((ObjStat *)actor, 0x18, (void *)&col);
        gamAddSolid((GamMan *)self, 0, oid);
    }
}

// NON_MATCHING: 7/117 differ, 3 edits: the store of m_colScaleDist comes last,
// as if its value did not die there in ours.
static inline void getColPrm_D0EFC(ObjStat *obj, void *theOut) { *(tagColParam *)theOut = obj->m_colPrm; }
extern "C" void seqEventCtor(TskSeqEvent *, int, int, const TskSeqEvent::Params *);
extern "C" void gamStartCollisionGrow(GamMan *self, ACHRstat *chr, float fparg0, int noResize) {
    GamStatOut hitOut;
    int *taskIdPtr = &chr->m_colGrowTaskID;
    gamCheckHitAt(self, chr->m_oid, &hitOut, 1);
    if (!chr->checkFlg(0x08000000)) {
        tagColParam::Quad col;
        getColPrm_D0EFC(chr, &col);
        tagColParam::Quad *colPtr = &col;
        int flag = 0;
        bool other = colPtr->m_type != 2;
        if (other || taskIsAlive((GamTaskMan *)&g_gamTaskMan, *taskIdPtr) != 0) {
            flag = 1;
        }
        if (flag == 0) {
            col.m_size = 0.0f;
            col.m_count = 4;
            TskSeqEvent::Params params;
            params.m_frameMax = 0x3C;
            params.m_colScaleDist = fparg0;
            params.m_col = *(tagColParam *)&col;
            chr->m_colPrm = *(tagColParam *)&col;
            if (taskIsAlive((GamTaskMan *)&g_gamTaskMan, *taskIdPtr) != 0) {
                if (noResize == 0) {
                    static_cast<TskSeqEvent *>(taskFind(&g_gamTaskMan, *taskIdPtr))->set_col_scale_dist(fparg0);
                }
            } else if (taskIsAlive((GamTaskMan *)&g_gamTaskMan, *taskIdPtr) == 0) {
                TskSeqEvent *obj = static_cast<TskSeqEvent *>(operator new(sizeof(TskSeqEvent)));
                seqEventCtor(obj, chr->m_oid, 0, &params);
                taskAdd(&g_gamTaskMan, 1, -1, 1, 0, obj, 0, taskIdPtr, 0x11);
            }
        }
    }
}

extern "C" int gamSetObjFlag(GamMan *self, unsigned int oid, int flags)
{
    int found = gamExists(self, oid);
    if (found == 0) {
        return found;
    }

    switch ((oid >> 28) & 3) {
    case 1: {
        ACHRstat *actor = self->getACHRstat(oid);
        if (flags & 0x40) {
            actor->unsetFlg(0x10000080);
            objFindSector(actor);
            gamAddSolid(self, 0, oid);
            if (((oid >> 23) & 0x1F) == 2) {
                float height = gamGetRadius(self, oid, 0);
                register GamMan *manager PS2_REG("$4") = self;
                register ACHRstat *target PS2_REG("$5") = actor;
                register float distance PS2_REG("$f12") = height;
                gamStartCollisionGrow(manager, target, distance, 1);
            }
        }
        if (flags & 0x10000000) {
            gamRemoveSolid(self, oid);
        }
        if (flags & 1) {
            if (oid == (unsigned int)self->m_pcOid) {
                int equipChrID = self->m_pcEquipItemChrID;
                if (equipChrID != -1) {
                    setMagSceneActorHide(g_magSystem.m_scene, equipChrID, true);
                }
            }
            int attachID = actor->get_attach_id();
            if (attachID != -1 && gamExists(self, attachID) != 0) {
                setMagSceneActorHide(g_magSystem.m_scene, gamGetChrID(self, attachID), true);
            }
            objSetHide(actor, 1);
            if (((oid >> 23) & 0x1F) == 2) {
                flg3F4_C5A5C(actor) &= ~1;
            }
        }
        if (flags & 0x10) {
            gamStartGlint(self, oid, 0x32, 0);
        }
        actor->setFlg(flags);
        return 1;
    }
    case 0:
    case 2: {
        ObjStat *obj = gamGetVFchr(self, oid);
        if (obj != 0) {
            obj->setFlg(flags);
            if (flags & 1) {
                gamStopGlint(self, oid);
                objSetHide(obj, 1);
            }
        }
        obj = self->getObjStat(oid);
        if (obj != 0) {
            unsigned int objFlags = obj->getFlg() | flags;
            obj->updateFlg(objFlags);
            if (flags & 0x40) {
                obj->updateFlg(objFlags & ~0x10000080);
                objFindSector(obj);
                gamAddSolid(self, 0, oid);
                objFindSector(obj);
            }
            if (flags & 0x10000000) {
                gamRemoveSolid(self, oid);
            }
            if (flags & 1) {
                gamStopGlint(self, oid);
                objSetHide(obj, 1);
            }
            if ((flags & 0x10) && gamIsItemTakeable(self, oid) != 0) {
                gamStartGlint(self, oid, 0x32, 0);
            }
        }
        return 1;
    }
    default:
        return 0;
    }
}

extern "C" int gamClearObjFlag(GamMan *self, unsigned int oid, int flags)
{
    int found = gamExists(self, oid);
    if (found == 0) {
        return found;
    }

    switch ((oid >> 28) & 3) {
    case 1: {
        ACHRstat *actor = (ACHRstat *)self->getACHRstat(oid);
        if (flags & 0x40) {
            gamRemoveSolid(self, oid);
            actor->setFlg(0x10000080);
            taskKill(&g_gamTaskMan, actor->m_avoidTaskID);
        }
        if (flags & 0x10000000) {
            objUpdateSector((ObjStat *)actor);
        }
        if (flags & 1) {
            objSetHide(actor, 0);
            if (oid == (unsigned int)self->m_pcOid) {
                int equipChrID = self->m_pcEquipItemChrID;
                if (equipChrID != -1 && !self->chkSysFlg2(0x04000000)) {
                    setMagSceneActorHide(g_magSystem.m_scene, equipChrID, false);
                }
            }
            int attachID = actor->get_attach_id();
            if (attachID != -1 && gamExists(self, attachID) != 0) {
                setMagSceneActorHide(g_magSystem.m_scene, gamGetChrID(self, attachID), false);
            }
        }
        if (flags & 0x10) {
            gamStopGlint(self, oid);
        }
        actor->unsetFlg(flags);
        return 1;
    }
    case 0:
    case 2: {
        ObjStat *obj = gamGetVFchr(self, oid);
        if (obj != 0) {
            obj->unsetFlg(flags);
        }
        obj = (ObjStat *)self->getObjStat(oid);
        if (obj != 0) {
            obj->unsetFlg(flags);
            if (flags & 0x40) {
                objFindSector(obj);
                obj->setFlg(0x10000080);
                gamRemoveSolid(self, oid);
                gamRemoveSolid(self, oid);
            }
            if (flags & 0x10000000) {
                objUpdateSector((ObjStat *)obj);
            }
            if (flags & 1) {
                unsigned int objFlags = obj->getFlg();
                if (!(objFlags & 0x200000)) {
                    objSetHide(obj, 0);
                    if (gamIsItemTakeable(self, oid) != 0 && ((oid >> 23) & 0x1F) == 5) {
                        gamStartGlint(self, oid, 0x32, 0);
                    }
                } else {
                    obj->updateFlg(objFlags | 1);
                }
            }
            if (flags & 0x10) {
                gamStopGlint(self, oid);
            }
        }
        return 1;
    }
    default:
        return 0;
    }
}

extern "C" int gamCheckObjFlag(GamMan *self, unsigned int oid, int flag)
{
    void *stat;

    if (gamExists(self, oid) != 0) {
        switch ((oid >> 28) & 3) {
        case 0:
            stat = gamGetVFchr(reinterpret_cast<GamMan *>(self), oid);
            break;
        case 1:
            stat = (void *)self->getACHRstat(oid);
            break;
        case 2:
            stat = (void *)self->getObjStat(oid);
            break;
        default:
            return 0;
        }
        return (static_cast<ObjStat *>(stat)->m_flg & flag) != 0;
    }
    return 0;
}

extern "C" int gamCheckDamageFlag(GamMan *self, unsigned int oid, unsigned int flag)
{
    switch ((oid >> 0x1C) & 3) {
    case 1:
        return (reinterpret_cast<ACHRstat *>(self->getACHRstat(oid))->m_damageFlg[flag >> 24] & flag & 0xFFFFFF) != 0;
    case 2:
        return 0;
    default:
        return 0;
    }
}

extern "C" void gamSetDamageFlag(GamMan *self, unsigned int oid, unsigned int flag)
{
    register unsigned int rawKind PS2_REG("$2") = oid >> 28;
    register unsigned int oidKind PS2_REG("$7") = rawKind & 3;
    switch (oidKind) {
    case 1: {
        register char *chrBase PS2_REG("$2") = (char *)self->getACHRstat(oid);
        int mask = flag & 0x00FFFFFF;
        register int idx PS2_REG("$3") = (flag >> 24) << 2;
        idx += (int)chrBase;
        idx += offsetof(ACHRstat, m_damageFlg);
        *(int *)idx |= mask;
        break;
    }
    case 2:
        self->getObjStat(oid)->m_flg |= flag;
        break;
    default:
        break;
    }
}

extern "C" void gamClearDamageFlag(GamMan *self, unsigned int oid, unsigned int flag)
{
    register unsigned int rawKind PS2_REG("$2") = oid >> 28;
    register unsigned int oidKind PS2_REG("$7") = rawKind & 3;
    switch (oidKind) {
    case 1: {
        register char *chrBase PS2_REG("$2") = (char *)self->getACHRstat(oid);
        int mask = flag & 0x00FFFFFF;
        register int idx PS2_REG("$3") = (flag >> 24) << 2;
        idx += (int)chrBase;
        idx += offsetof(ACHRstat, m_damageFlg);
        *(int *)idx &= ~mask;
        break;
    }
    case 2:
        self->getObjStat(oid)->m_flg &= ~flag;
        break;
    default:
        break;
    }
}

extern "C" int gamIsMoveDone(GamMan *self, unsigned int oid)
{
    int oidKind;

    oidKind = (oid >> 0x1C) & 3;
    switch (oidKind) {                              
    case 1:
        return achrIsMoveDone(self->getACHRstat(oid));
    case 2:
        return 0;
    default:
        return 0;
    }
}

extern "C" int gamIsMotionDone(GamMan *self, unsigned int oid)
{
    int oidKind;

    oidKind = (oid >> 0x1C) & 3;
    switch (oidKind) {                              
    case 1:
        return achrIsMotionDone((ACHRstat *)(self->getACHRstat(oid)));
    case 2:
        return 0;
    default:
        return 0;
    }
}

extern "C" int gamIsTurnDone(GamMan *self, unsigned int oid)
{
    int oidKind;

    oidKind = (oid >> 0x1C) & 3;
    switch (oidKind) {                              
    case 1:
        return achrIsTurnDone((ACHRstat *)(self->getACHRstat(oid)));
    case 2:
        return 0;
    default:
        return 0;
    }
}

int GamMan::gamIsMenuOpen()
{
    return ~g_magSystem.m_scene.m_menu_no != 0;
}



























extern "C" void gamAttach(GamMan *self, unsigned int oid1, unsigned int oid2, const char *nodeName)
{
    if (gamExists(self, oid1) != 0 && gamExists(self, oid2) != 0) {
        int buf[4];
        memset((void *)buf, 0, 0x10);
        int chr1 = gamGetChrID(&g_gamMan, oid1);
        int chr2 = gamGetChrID(&g_gamMan, oid2);
        gamSetPos(self, oid1, (float *)buf);
        int node = getActorNodeIndex(&g_magSystem.m_scene.m_actor[chr2], nodeName);
        if (chr1 == -1 || chr2 == -1 || node == -1) {
            scePrintf("chr_id : %d , %d node %s invalid attach param. \n", chr1, chr2, nodeName);
        } else {
            attachActor__9MagSystemiii(&g_magSystem, chr1, chr2, node);
            if (((oid2 >> 28) & 3) == 1) {
                self->getACHRstat(oid2)->m_attachID = oid1;
            }
        }
    }
}
