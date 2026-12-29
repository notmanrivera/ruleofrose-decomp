// game/gamman.h: GamMan, the game manager (one object, g_gamMan, built by
// the main file's static initialiser), and the containers it is made of.
//
// Evidence. GamMan, ACHRstat, FCHRstat, ObjStat, DOOR_OBJ_HEAD, DOOR_OBJ and
// every method declared inline here are original names: the game keeps
// linkonce copies of GamMan's 180 inline methods (0x0028E254-0x0028F834,
// symbols/symbol_addrs.txt), and each copy shows the offset its member has.
// Members named m_<word> take that method's name (getChapter -> m_chapter):
// the offset and width are certain, the spelling is ours. m_unkXXXXX are
// offsets game/gamman.cpp or another file reads or writes with nothing to
// name them; m_padXXXXX is everything nobody has been seen touching.
// The containers (GamList, GamPool, GamItemHave) and their element types are
// our names: their layout comes from GamMan's constructor (__6GamMan),
// which builds each one in line.
#ifndef GAME_GAMMAN_H
#define GAME_GAMMAN_H

#include "target.h"   // ROR_VPTR_PAD
#include "game/gamlist.h"
#include "mag/magfog.h"

class ObjStat;
class ACHRstat;
class FCHRstat;
class DogActor;
class GamSndMan;
struct GamUnqMan;
struct GamTrgMan;
struct GamSndBgm;
struct DOOR_OBJ_HEAD;
struct DOOR_OBJ;
struct EmyManager;

// An item the player carries. 16 bytes, copied with ldl/ldr (aligned to 4).
struct GamItem {
    int m_unq;                  // +0x00: getUnqPtr(m_uid)'s record (flags at +0xB0 of it)
    int m_oid;                  // +0x04: gamHasItemOid looks an item up by it; the name is a guess
    unsigned short m_uid;       // +0x08: compared with getPcEquipItem() and getFindTargetItem()
    unsigned short m_num;       // +0x0A: how many, kept under 100 (gamStoreEntry)
    int m_unk0C;                // +0x0C
};

// getItemHavePtr: up to 12 items in an array inside the object, with
// begin/end pointers like a vector (constructor: both = m_buf, m_max = 12;
// the destructor walks them 16 bytes at a time).
struct GamItemHave {
    GamItem *m_begin;           // +0x00
    GamItem *m_end;             // +0x04
    int m_max;                  // +0x08
    GamItem m_buf[12] __attribute__((aligned(64)));     // +0x40

    // Inlined everywhere: an element's address comes out as base + index*16
    // only through it.
    GamItem &operator[](int n) { return m_begin[n]; }
};

// getItemStockPtr's element: the item sits at +0x10 of a 0x20-byte node, so
// it is aligned to 16 there but not in GamItemHave. The wrapper is ours.
struct GamItemStock {
    GamItem m_item;

    // Storing one in a node copies the item unaligned (ldl/ldr) although
    // both sides are aligned: an assignment of the inner struct.
    GamItemStock &operator=(const GamItemStock &theOther)
    {
        m_item = theOther.m_item;
        return *this;
    }
} __attribute__((aligned(16)));

// m_savedDoors's element, 6 bytes (gamRestoreChars).
struct GamElem18BC0 {
    short m_oid;
    unsigned short m_doorBits;
    unsigned short m_state;
};

// m_maps's element, 16 bytes; gamClearMapFlags clears bit 0 of the first word.
struct GamElem1D240 {
    int m_flg;                  // +0x00
    int m_unk04[3];
};

// m_mapActors's element, 12 bytes.
struct GamElem1F880 {
    short m_kind;               // +0x00: 1
    unsigned short m_id;        // +0x02: the model's number in the area's pack
    int m_actor;                // +0x04: its MagScene actor
    int m_unk08;                // +0x08
};

// m_objEffects's element (gamGetObjectEffect returns m_val of the one with m_key).
struct GamPair {
    int m_key;
    int m_val;
};

// 0x20 bytes copied whole into GamMan by gamSetMessageRect; gamShowMapName fills
// the first 0x1C on its stack. Field names are guesses.
struct GamMsgRect {
    int m_x;
    int m_y;
    int m_w;
    int m_h;
    int m_texH;
    int m_unk14;
    int m_unk18;
    int m_unk1C;
};

// m_camStack's element, 0x30 bytes (gamPushCamera, gamPopCamera).
struct GamElem22470 {
    int m_mode;                // +0x00
    int m_arg;                // +0x04
    int m_path;                // +0x08
    float m_pos[3];           // +0x0C
    float m_rot[3];           // +0x18
    float m_fov;              // +0x24
    float m_pathPos;              // +0x28
    int m_unk2C;                // +0x2C
};


// m_statList's element, 16 bytes (game/gamstat.cpp: gamAddSolid, gamRemoveSolid,
// gamClearSolids, gamCheckSolids).
struct GamStatElem {
    unsigned int m_oid;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
};

// Collision/status hit output (0x20 bytes, 8-byte aligned) written by
// gamCheckSolids callbacks and copied to callers of gamFindHit / gamFindPcHit;
// gamCheckHitAt (unk/001D3B44.cpp) fills one too, and its callers print m_oid.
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

// m_statCbRaw: the 8-byte pointer to member m_statCb that gamCheckSolids calls,
// copied as two words (ldl/ldr aligned to 4).
struct GamCb225D0 {
    int m_w0;
    int m_w1;
};

// Takes the object's ObjStat (game/gamtrg.cpp).
extern "C" void objRemoveActor(ObjStat *theStat);

// Aligned to 64: arrays at an offset that is no multiple of 64 are addressed
// as (this + remainder) + (multiple + index) (gamPushCamera, gamPopCamera).
// sizeof 0x22AC0: the next object in .bss, g_gamTaskMan, starts there.
// Vtable pointer at +0x22AB4, after the last member (constructor), as g++ 2.96
// places it for a class with no base; two slots, the destructor only
// (notes/class_hierarchy.txt). The destructor is _$_6GamMan in
// unk/001BE2CC.cpp, still written as a plain function (dtor_6GamMan).
class GamMan {
public:
    int m_rate;                                     // +0x00000: getRate; the constructor sets 1
    int m_startMode;                                    // +0x00004
    unsigned char m_pad00008[ROR_VPTR_PAD(0x38)];    // never used; the PC vptr is in it (target.h)
    unsigned char m_trg[0x18B80];                   // +0x00040: trigger manager (game/gamtrg.cpp: ctor trgManInit, dtor trgManDtor; create_trg..regist_ftb pass this+0x40); real size unknown (game/gamtrg.cpp reads this+0x18B40..0x18B5C)
    GamElem18BC0 *m_savedDoors;                       // +0x18BC0
    GamPair *m_savedObjs;                            // +0x18BC4
    unsigned char m_pad18BC8[0x4];
    DOOR_OBJ_HEAD *m_doorObjHead;                   // +0x18BCC: getDoorObj
    DOOR_OBJ *m_doorObj;                            // +0x18BD0: getDoorObj
    unsigned char m_pad18BD4[0x2C];
    unsigned char m_mapObj[0x200];                  // +0x18C00: getMapObjPtr (getMapName, cnvPosW2L: mapGetName, mapConvertPos); the ctor clears +0x1C4 and +0x1C8
    unsigned char m_snd[0x1880];                    // +0x18E00: GamSndMan (game/gamsnd.cpp: ctor __9GamSndMan). +0x0 setSnd3DCnt, +0x1500 getSndFileName, +0x1540 getSndParam, +0x1588 getMstVol, +0x1598 getMstVolStr; real size unknown
    int m_entryPoints;                              // +0x1A680
    int m_placement;                                // +0x1A684
    unsigned char m_pad1A688[0x38];
    GamItemHave m_itemHave;                         // +0x1A6C0: getItemHavePtr
    GamPool<GamItemStock, 0x14E> m_itemStock;       // +0x1A7C0: getItemStockPtr
    int m_equipNum;                                 // +0x1D200: m_num of the item m_equipItemP points to (gamFindGunItem)
    GamItem *m_equipItemP;                          // +0x1D204: an item of m_itemHave picked by uid (gamFindGunItem), or 0
    unsigned char m_pad1D208[0x38];
    GamPool<GamElem1D240, 4> m_maps;            // +0x1D240: ctor; gamLoadMapPack, gamDropMap, gamClearMapFlags
    unsigned int m_mapModelNo;                      // +0x1D300: index into D_007257B8 (MagScene map models), asserted < MAX_MAP_MODEL
    unsigned char m_pad1D304[0x3C];
    GamPool<ACHRstat *, 0x80> m_achrList;           // +0x1D340: getAchrListPtr
    GamPool<FCHRstat *, 0x40> m_fchrList;           // +0x1D980: getFchrListPtr
    GamPool<ObjStat *, 0x180> m_vfchrList;          // +0x1DCC0: getVFchrListPtr
    GamPool<ObjStat *, 0x40> m_avfchrList;          // +0x1EF00: getAVFchrListPtr
    int *m_removed;                                // +0x1F240: 0x169 ints: gamRemoveForGood, gamIsRemovedForGood, gamForgetRemovedOfArea
    int m_removedMax;                                 // +0x1F244
    FCHRstat *m_placed;                           // +0x1F248: backing storage for m_placedOids's slots
    int m_placedOids[0x180];                          // +0x1F24C: gamFreePlaced fills it with one value
    unsigned char m_pad1F84C[0x34];
    GamPool<GamElem1F880, 0x80> m_mapActors;         // +0x1F880: ctor; gamLoadArea
    GamPool<GamPair, 0x80> m_unk202C0;              // +0x202C0: ctor; gamResetWorld (8-byte elements, layout unknown)
    GamPool<GamPair, 0x80> m_objEffects;              // +0x20B00: key/value pairs: gamGetObjectEffect, gamStopGlint, gamDropEffects
    ACHRstat *m_achrTbl[0x80];                      // +0x21340: set_achr: [oid & 0x1FF]
    FCHRstat *m_fchrTbl[0x200];                     // +0x21540: delete_fchr_core: [oid & 0x1FF]; the size is a guess (0x40 + 0x180 + 0x40 list nodes)
    unsigned char m_pad21D40[0x200];
    int m_curStat;                                  // +0x21F40: getCurStat
    int m_prevStat;                                 // +0x21F44: m_curStat before the last change (gamRequestJump)
    unsigned int m_sysFlg;                          // +0x21F48: getSysFlg, chkSysFlg, isOneSec (bit 0), setExistMenu (0x400)
    unsigned int m_sysFlg2;                         // +0x21F4C: chkSysFlg2, setSysFlg2, unsetSysFlg2
    int m_chapter;                                  // +0x21F50: getChapter
    int m_unk21F54;                                 // +0x21F54
    int m_diffPlace;                                // +0x21F58: getDiffPlace
    unsigned char m_pad21F5C[0x4];
    unsigned int m_vcount;                          // +0x21F60: getVCount, getSysTime
    int m_playTime;                                 // +0x21F64: getPlayTime
    int m_unk21F68;                                 // +0x21F68
    int m_cameraMode;                               // +0x21F6C: getCameraMode
    int m_cameraTarget;                             // +0x21F70: setCameraTarget
    int m_camPathSet;                               // +0x21F74
    int m_camPath;                                  // +0x21F78
    int m_mapNo;                                    // +0x21F7C: getMapName passes it to mapGetName: the map (area) number
    int m_stageNo;                                 // +0x21F80
    int m_prevMapNo;                                // +0x21F84
    int m_prevStageNo;                                 // +0x21F88
    int m_optSndOutput;                             // +0x21F8C
    int m_optVib;                                 // +0x21F90
    int m_unk21F94;                                 // +0x21F94
    int m_optNoise;                                 // +0x21F98
    int m_optMasterVol;                             // +0x21F9C
    int m_noiseScale;                               // +0x21FA0: 32 + m_optNoise * 24; gamSetNoise scales the noise by it
    int m_optSeVol;                                 // +0x21FA4: SE volume option 0..8 (option 3, channel 14)
    int m_optAdpcmVol;                              // +0x21FA8: ADPCM volume option 0..8 (option 2, channel 15)
    unsigned char m_pad21FAC[0x10];
    float m_hitRange[3];                            // +0x21FBC
    unsigned char m_pad21FC8[0x4];
    int m_pcOid;                                    // +0x21FCC
    int m_dogOid;                                   // +0x21FD0
    int m_inuMode;                                  // +0x21FD4: getInuMode
    int m_unk21FD8;                                 // +0x21FD8
    int m_pcChrNo;                                  // +0x21FDC: getPcChrNo
    DogActor *m_pcActor;                            // +0x21FE0: actor selected in gamSetPc
    int m_pcLastMot;                                // +0x21FE4: get_pc_last_mot, set_pc_last_mot
    int m_dogChrNo;                                 // +0x21FE8: getDogChrNo
    int m_murderChrNo;                              // +0x21FEC: getMurderChrNo
    int m_pcType;                                   // +0x21FF0: is_pc_jnfc: == 2
    int m_pcCostume;                                // +0x21FF4: setPcCostume, first argument
    int m_pcCostume2;                               // +0x21FF8: setPcCostume, second argument
    float m_pcMotionSpeed;                          // +0x21FFC: put back as the PC's main motion speed by gamResumeAfterMenu (m_sysFlg2 0x40000000)
    float m_dogMotionSpeed;                         // +0x22000: the same for the dog (m_dogChrNo)
    int m_emyOid1;                                  // +0x22004: two object ids gamFindGrabbers copies from the enemy manager
    int m_emyOid2;                                  // +0x22008: (EmyManager +0x138/+0x13C); gamShowHeld shows their actors
    int m_pcEquipItemChrID;                         // +0x2200C: getPcEquipItemChrID
    int m_inuTask;                                  // +0x22010: get_inu_task, set_inu_task
    unsigned char m_pad22014[0xC];
    float m_pcPos[4] __attribute__((aligned(16)));  // +0x22020: getPcPos (lq/sq)
    float m_pcRot[4] __attribute__((aligned(16)));  // +0x22030: getPcRot
    float m_dogPos[4] __attribute__((aligned(16))); // +0x22040: getDogPos
    float m_pcPosAMJ[4] __attribute__((aligned(16)));// +0x22050: setPCPosAMJ
    float m_pcPosSave[4];                           // +0x22060
    float m_dogPosSave[4];                          // +0x22070
    unsigned char m_pad22080[0x10];
    ACHRstat *m_pc;                                 // +0x22090: getPCPtr
    ACHRstat *m_dog;                                // +0x22094: getDogPtr
    ACHRstat *m_murder;                             // +0x22098: getMurderPtr
    unsigned char m_pad2209C[4];
    int m_pcSave[0xB0 / 4];                         // +0x220A0: ObjStatSave for m_pc
    int m_dogSave[0xB0 / 4];                        // +0x22150: ObjStatSave for m_dog
    int *m_unk22200;                                // +0x22200: an array: gamGetPackedTableEntry reads [theIdx]
    int *m_unk22204;                                // +0x22204: relocated data in gamRelocatePackedTable
    int m_pcEquipItemOID;                           // +0x22208: getPcEquipItemOID
    unsigned short m_pcEquipItem;                   // +0x2220C: getPcEquipItem
    unsigned short m_findTargetItem;                // +0x2220E: getFindTargetItem
    unsigned short m_findTargetItemCandidate;       // +0x22210: getFindTargetItemCandidate
    unsigned char m_pad22212[0x2];
    int m_noiseSaved;                               // +0x22214: chkNoise: != -1
    int m_noiseLevel;                               // +0x22218
    int m_jumpKind;                                 // +0x2221C
    unsigned char m_unq[0x5C];                      // +0x22220: unique-object table (game/gamtrg.cpp: getUnqParam, getUnqPtr, setUnqFlg... pass this+0x22220); real size unknown
    int m_sysMsgHND;                                // +0x2227C: getSysMsgHND
    GamMsgRect m_msgRect;                           // +0x22280: the message window (gamShowMessage); copied whole by gamSetMessageRect (ldl/ldr: aligned to 4)
    int m_msgTaskID;                                // +0x222A0: getMsgTaskID
    int m_selectTaskID;                             // +0x222A4: getSelectTaskID
    int m_unk222A8;                                 // +0x222A8
    int m_seqEvtTaskID;                             // +0x222AC: getSeqEvtTaskID
    int m_sysTaskID;                                // +0x222B0: getSysTaskID
    int m_movieTaskID;                              // +0x222B4: getMovieTaskID
    int m_camTaskID;                                // +0x222B8: getCamTaskID
    int m_bgLoadTaskID;                             // +0x222BC: getBGLoadTaskID
    int m_itemUseTaskID;                            // +0x222C0: getItemUseTaskID
    unsigned int m_callBackEhon[2];                 // +0x222C4: regist_call_back_ehon(a, b): [0] = b, [1] = a
    unsigned int m_callBackMenu[2];                 // +0x222CC: regist_call_back_menu
    unsigned int m_callBackSeqEvt[2];               // +0x222D4: regist_call_back_seq_evt
    unsigned int m_jumpAreaAct[2];                  // +0x222DC: regist_jump_area_act, get_jump_area_act
    int m_emyBlocks[0x20];                           // +0x222E4
    unsigned int m_emyParam;                        // +0x22364: setEmyParam
    unsigned int m_sysTime;                         // +0x22368
    char m_unk2236C[4][0x40];                       // +0x2236C: four strings: gamResetWorld clears the first byte of each
    GamList<GamStatElem> *m_statList;               // +0x2246C
    GamElem22470 m_camStack[3];                     // +0x22470..+0x224FF
    unsigned char m_pad22500[0x30];
    int m_camDepth;                                 // +0x22530
    unsigned char m_pad22534[0xC];
    MagFogParam m_savedFog[3];                      // +0x22540: gamPushFog saves the scene's fog (m_fogBlock.m_cur) here, sceneFadeFog puts it back; m_color[0] -1.0f means unused
    float m_statRadius;                             // +0x225A0: the queried object's radius (gamGetRadius), set before gamCheckSolids
    float m_probeRadius;                               // +0x225A4
    unsigned char m_pad225A8[0x8];
    float m_probePos[4];                            // +0x225B0
    float m_probePosAlt[4];                            // +0x225C0
    union {
        GamCb225D0 m_statCbRaw;                     // +0x225D0
        int (GamMan::*m_statCb)(unsigned int, void *);
    };
    int m_msgMode;                                  // +0x225D8: chgMsgMode (MSG_MODE)
    unsigned int m_realMemSize;                     // +0x225DC: get_real_mem_size, reveal_mem_size
    unsigned char m_pad225E0[0x4];
    int m_unk225E4;                                 // +0x225E4
    int m_p_keep_buf;                               // +0x225E8: original name (dropMap, drop_stat debug strings); heapFree'd by dropMap
    unsigned char m_pad225EC[0x4];
    int m_unk225F0;                                 // +0x225F0
    int m_nextNo[26];                             // +0x225F4: gamInit sets them one by one
    unsigned char m_pad2265C[0x400];
    unsigned char m_savedBgm[0x24];                 // +0x22A5C
    int m_evtPack;                                  // +0x22A80: getEvtPack (a pointer)
    int m_itemMenuReq;                                 // +0x22A84
    int m_cursolInitFlgItem;                        // +0x22A88: getCursolInitFlg_Item
    int m_cursolInitFlgStock;                       // +0x22A8C: getCursolInitFlg_Stock
    unsigned char m_pad22A90[0x10];
    int m_playTimeHH;                               // +0x22AA0: getPlayTime_HH
    int m_playTimeMM;                               // +0x22AA4: getPlayTime_MM
    unsigned char m_pad22AA8[0x8];
    int m_sectorLayer;                                 // +0x22AB0

    GamMan();                                           // unk/001BE2CC.cpp
    virtual ~GamMan();                                  // vtable pointer: +0x22AB4

    // Names: Duet 2026-12 (unk/001D1BEC.cpp). detachActor (0x001D1BEC)
    // stays extern "C" there: as a fifth member here it changed matched code (63c098ca).
    int hasACHR(unsigned int);
    int hasFCHR(unsigned int);
    ACHRstat *getACHRstat(unsigned int);
    ObjStat *getObjStat(unsigned int);
    int gamIsMenuOpen() asm("gamIsMenuOpen");

    // Original inline methods (bodies written from their linkonce copies;
    // only those decompiled code needs so far).
    int getRate() { return m_rate; }
    int getCurStat() const { return m_curStat; }
    unsigned int getSysFlg() const { return m_sysFlg; }
    bool chkSysFlg(unsigned int theFlg) const { return (m_sysFlg & theFlg) != 0; }
    bool chkSysFlg2(unsigned int theFlg) const { return (m_sysFlg2 & theFlg) != 0; }
    void setSysFlg2(unsigned int theFlg) { m_sysFlg2 |= theFlg; }
    void unsetSysFlg2(unsigned int theFlg) { m_sysFlg2 &= ~theFlg; }
    int getChapter() const { return m_chapter; }
    unsigned int getVCount() const { return m_vcount; }
    unsigned int getSysTime()
    {
        m_sysTime = (unsigned int)((float)(m_vcount * 1000) / 25.0f);
        return m_sysTime;
    }
    int getPcChrNo() const { return m_pcChrNo; }
    int getDogChrNo() const { return m_dogChrNo; }
    ACHRstat *getPCPtr() const { return m_pc; }
    ACHRstat *getDogPtr() const { return m_dog; }
    ACHRstat *getMurderPtr() const { return m_murder; }
    unsigned short getPcEquipItem() const { return m_pcEquipItem; }
    unsigned short getFindTargetItem() const { return m_findTargetItem; }
    GamItemHave *getItemHavePtr() { return &m_itemHave; }
    GamPool<GamItemStock, 0x14E> *getItemStockPtr() { return &m_itemStock; }
    GamSndMan *getGamSnd() { return reinterpret_cast<GamSndMan *>(m_snd); }
    // The unique-object table (game/gamtrg.h), still raw bytes here. Ours.
    GamUnqMan *getUnqMan() { return reinterpret_cast<GamUnqMan *>(m_unq); }
    // The trigger manager (game/gamtrg.h) and the BGM request
    // (game/gamsnd.h), raw bytes here. Ours.
    GamTrgMan *getTrgMan() { return reinterpret_cast<GamTrgMan *>(m_trg); }
    const GamSndBgm *getBgm() { return reinterpret_cast<const GamSndBgm *>(m_savedBgm); }
    void *getMapObjPtr() { return m_mapObj; }
    GamList<ACHRstat *> *getAchrListPtr() { return &m_achrList; }
    GamList<FCHRstat *> *getFchrListPtr() { return &m_fchrList; }
    GamList<ObjStat *> *getVFchrListPtr() { return &m_vfchrList; }
    GamList<ObjStat *> *getAVFchrListPtr() { return &m_avfchrList; }

    // delete_fchr_core (linkonce copy at 0x0028F794). It needs FCHRstat:
    // only for files that include game/gamtrg.h first (some older files
    // declare their own ObjStat instead).
#ifdef GAME_GAMTRG_H
    void delete_fchr_core(FCHRstat *theStat)
    {
        objRemoveActor(theStat);
        m_fchrTbl[theStat->getOID() & 0x1FF] = 0;
    }
#endif

    // Not original: older decompiled files call the object at +0x22094 "the
    // player". It is the dog (getDogPtr); the player is m_pc (getPCPtr).
    ObjStat *getPlayer() { return (ObjStat *)m_dog; }
} ALIGNED(64);
STATIC_ASSERT(sizeof(GamMan) == 0x22AC0, GamMan_size);

// The game manager, constructed by the main file's static initialiser.
extern GamMan g_gamMan;
// The enemy manager task (emy/emy.h); GamMan creates and removes enemies
// through it.
extern EmyManager g_emyManager;

// Still asm (game/gamman.cpp).
extern "C" int gamGetPlaceNo(GamMan *theGamMan);    // 0-2 or -1: which sound-id column is in use

// game/gamman.cpp: the state bits (ObjStat m_flg) of the object with id
// `oid`. gamSetObjFlag and gamClearObjFlag change them (callers use the two as
// a pair on the same bits) and return the lookup's result, 0 when no object
// has that id; gamCheckObjFlag returns whether any of `flags` is set.
extern "C" int gamSetObjFlag(GamMan *self, unsigned int oid, int flags);
extern "C" int gamClearObjFlag(GamMan *self, unsigned int oid, int flags);
extern "C" int gamCheckObjFlag(GamMan *self, unsigned int oid, int flags);
extern "C" void gamShowHeld(GamMan *self, unsigned int theOID);  // shows an object's actors
extern "C" void gamFindGrabbers(GamMan *self);
extern "C" void gamDropArea(GamMan *self, int, int);
extern "C" void gamRemoveObject(GamMan *self, int oid);

// gamman.cpp functions that take the GamMan as their first argument. Many of
// them were written with an int for it; callers outside gamman.cpp use these
// declarations instead of their own.
extern "C" void gamShowIcon(GamMan *self, int, int, int);
extern "C" void gamSetIconPos(GamMan *self, int, int, int);
extern "C" void gamFadeInIcon(GamMan *self, int, int);
extern "C" void gamTakeItemEverywhere(GamMan *self, int);
extern "C" int gamHasItem(GamMan *self, int, int);
extern "C" void gamShowItemObject(GamMan *self, int);
extern "C" void gamDropItemObject(GamMan *self, int, int);
extern "C" void gamSetClassLight(GamMan *self, int, unsigned int);
extern "C" const char *gamGetCharaPackName(GamMan *self, int);
extern "C" int gamLoadChara(GamMan *self, unsigned short, unsigned int, unsigned short, int, int, int);
extern "C" int gamChangeModel(GamMan *self, int, int, int, int);
extern "C" int gamReplaceModel(GamMan *self, unsigned short, int);
extern "C" void gamStartGlint(GamMan *self, int, int, int);
extern "C" void gamStartGlintAt(GamMan *self, void *, int, float *);
extern "C" int gamGetActor(GamMan *self, int);
extern "C" int gamGetChrID(GamMan *self, unsigned int oid);
extern "C" int gamGetSectorId(GamMan *self, unsigned int oid);
extern "C" void gamPrepareArea(GamMan *self);
extern "C" float gamGetDistanceXZ(GamMan *self, unsigned int oid, unsigned int other);
extern "C" int gamSetPos(GamMan *self, unsigned int oid, float *pos);
extern "C" void gamSetRot(GamMan *self, unsigned int oid, float *rotation);
extern "C" void gamSetSector(GamMan *self, unsigned int oid, int);
extern "C" void gamUpdateSector(GamMan *self, unsigned int oid);
extern "C" void gamSetRotY(GamMan *self, unsigned int oid, float angle);
extern "C" int gamExists(GamMan *self, unsigned int oid);
extern "C" int gamGetPos(GamMan *self, unsigned int oid, float *out);
extern "C" int gamGetRot(GamMan *self, unsigned int oid, float *out);
extern "C" int gamGetCurRotY(GamMan *self, unsigned int oid, float *);
extern "C" void gamSetEdgeCollision(GamMan *self, unsigned int oid, int);
extern "C" int gamCheckDamageFlag(GamMan *self, unsigned int oid, unsigned int);
extern "C" int gamIsMoveDone(GamMan *self, unsigned int oid);
extern "C" int gamIsMotionDone(GamMan *self, unsigned int oid);
extern "C" int gamIsTurnDone(GamMan *self, unsigned int oid);

// gamman.cpp functions that already took a GamMan *, declared once here for
// the files that had their own declarations.
extern "C" int gamMakeOid(GamMan *self, int, int, int);
// Makes an object of kind theCode >> 10 unless theOid names one already,
// loads the model theName into the scene for it and returns its object id.
extern "C" unsigned int gamLoadCharaByName(GamMan *self, unsigned short theCode, const char *theName, int theUnused, unsigned int theOid, unsigned short theUid, int theA, int theB);
extern "C" void gamLoadPcMotion(GamMan *self, int);
extern "C" void func_001CA0D4(GamMan *self, int, int);     // empty in the game
extern "C" void gamLoadMap(GamMan *self, const char *theName, int, int);
extern "C" void gamMakeEnemyGroup(GamMan *self, unsigned short, int, int, int, int, int, int, float, int, int, const float *, int);
extern "C" void func_001CD7C0(GamMan *self, int);          // empty in the game
extern "C" void gamSetPcStat(GamMan *self, int kind, void *data);
extern "C" void gamGetPcStat(GamMan *self, int kind, void *data);
extern "C" int gamCountItems(GamMan *self);
extern "C" int gamCanTakeItem(GamMan *self, unsigned int theOID, unsigned short theUID);
extern "C" void gamQuery(GamMan *self, int, void *);
extern "C" void gamResume(GamMan *self, int);
extern "C" int gamIsMenuAllowed(GamMan *self);
extern "C" int gamCanOpenMap(GamMan *self);
extern "C" unsigned short gamGetUid(GamMan *self, unsigned int oid);
extern "C" void gamManUpdate(GamMan *self);
extern "C" void gamControlOff(GamMan *self, unsigned int flags);
// Sets m_sysFlg2 bit 4, calls gamControlOff(2), then by theEvent calls
// gamPauseTasks with 1 or 2 (nothing for -2..0 and 0x10005..0x10007).
extern "C" void gamPause(GamMan *self, int theEvent);
// Opens system message theA (m_sysMsgHND); every caller also passes four
// -1s, which it does not read.
extern "C" void gamOpenSystemMessage(GamMan *self, int theA, int theB, int theC, int theD, int theE);
extern "C" void gamGetDogStat(GamMan *self, int kind, void *data);
// Puts *item in slot index of the items in hand.
extern "C" void gamSetItemAt(GamMan *self, int index, GamItemStock item);
extern "C" void gamClearItemAt(GamMan *self, int);
// Adds theItem to the stock (piled on one with the same uid when its record
// allows, up to 99); 1 when the stock is full.
extern "C" int gamStoreEntry(GamMan *self, GamItemStock theItem);
extern "C" int gamTakeFromStore(GamMan *self, unsigned short theUID, int theOne);
extern "C" void gamSetDogStat(GamMan *self, int kind, void *data);

// 1 when the picture-book (ehon) callback is registered, GamSysWork's
// m_ehonItem and m_ehonPage agree and m_sysFlg's 0x8000 is clear (unk/001D3B44.cpp).
extern "C" int gamHasEhonCallback(GamMan *self);

// Called with an item uid and 0 (unk/EventTestTask.cpp, utl/utlgame.cpp).
extern "C" int gamAddItem(GamMan *self, int theItemUid, int theFlag);

// 1 + the slot of the held ammo item with the fewest left for the equipped weapon
// (0xA3E or 0xA43), or 0; *theCount, when given, gets how many slots match.
extern "C" int gamFindBullets(GamMan *self, int *theCount);

extern "C" void gamStartCollisionGrow(GamMan *self, ACHRstat *theActor, float theDist, int theMode);

// func_001D84A8 / func_001D84B0 (game/gamstat.cpp) return 1 / 0 and ignore the GamMan they are given
extern "C" int func_001D84A8(GamMan *self);

extern "C" int func_001D84B0(GamMan *self);

// Per map model, 0x520 bytes apart: hide is set from the map script's
// show/hide flags (game/gamman.cpp) and by the loading screen
// (system/sysnowloading.cpp, model 0). D_00725410 is D_006FBD80 (MagScene)
// + 0x29690, so hide is +0x150 in the scene's 0x520-byte per-map entries
// that start at +0x29540 (as mag/magscene2.cpp indexes them).
struct MapModelHide {
    int hide;
    unsigned char m_pad04[0x51C];   // +0x04..+0x51F
};
extern MapModelHide D_00725410[];

// Shows theText in a TskMsgMan task (replacing the one in m_msgTaskID) in
// the window m_msgRect for theTime frames (most callers pass 0xB4).
extern "C" void gamShowMessage(GamMan *self, const char *theText, int theArg, int theTime);

// EmyManager's calls that GamMan makes (emy/emy_main.cpp): spawn an enemy
// (emyManAddNew returns its object id), set up spawn group theIdx, and read
// the two object ids it keeps at +0x138 / +0x13C (m_emyOid1 / m_emyOid2).
extern "C" unsigned int emyManAddNew(EmyManager *self, int theType, unsigned short theUid, ACHRstat *theChr, unsigned int theParam, int theA, const float *thePos, unsigned int theB, int theC);
extern "C" void emyManSetGroup(EmyManager *self, int theIdx, int theA, int theB, int theC, int theD, const float *thePos, float theE);
extern "C" void emyManGetGrabbers(EmyManager *self, int *theOid1, int *theOid2);

// Does nothing; the main loop (unk/002043DC.cpp) calls it on g_gamMan.
extern "C" void func_001C53D8(GamMan *self);

#endif
