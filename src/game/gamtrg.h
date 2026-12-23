// game/gamtrg.h: ObjStat, ACHRstat, FCHRstat, and the trigger/map/unique
// managers defined in game/gamtrg.cpp.
//
// Evidence:
// - ObjStat, ACHRstat, FCHRstat, tagColParam and every inline method here are
//   original names from the linkonce copies (0x0028F874-0x0028FDB0 and
//   _$_7ObjStat / ___8ACHRstat / ___8FCHRstat, symbols/symbol_addrs.txt).
// - Exact object sizes come from __builtin_new in game/gamman.s:
//   ObjStat 0x280, FCHRstat 0x2C0, ACHRstat 0x480 (64-byte aligned because
//   ObjStat embeds GamPool<int, 8> at +0x40, whose m_nodes[8] is 64-aligned).
// - GamTrg0, GamMapObj, GamUnqMan, GamTrgElem, GamTrgFtb, GamTrgMan are our
//   names for the structs whose methods live in game/gamtrg.cpp and sit inside
//   GamMan (+0x00040 m_trg, +0x18C00 m_mapObj, +0x22220 m_unq).
#ifndef GAME_GAMTRG_H
#define GAME_GAMTRG_H

#include "target.h"
#include "game/gamlist.h"
#include "unk/WrdSrv.h"

// setColPrm takes one by value and copies it as six doublewords: 0x30 bytes
// aligned to 8. func_001D9908 and func_001DB1F0 write 2 to +0x00 and +0x04.
struct tagColParam {
    struct Quad {
        int m_type;
        int m_count;
        float m_bottom;
        float m_top;
        float m_size;
        float m_unk14;
        int m_edge[4];
        int m_unk28[2];
    } __attribute__((aligned(8)));

    int m_unk00;
    int m_unk04;
    long64 m_unk08[5];
};
STATIC_ASSERT(sizeof(tagColParam) == 0x30, tagColParam_size);

// Common 0x80-byte header of every GamUnqMan entry (ACHRstat::m_unqInfo at
// +0x400, FCHRstat::m_unq at +0x280). Offsets from ACHRstat's linkonce inline
// methods (get_o_name_jpn..get_o_node_name) and func_001D9908/func_001DB1F0.
struct GamUnqCommon {
    char m_nameJpn[0x20];           // +0x00: get_o_name_jpn
    char m_nameEng[0x20];           // +0x20: get_o_name_eng
    unsigned short m_unk40;         // +0x40
    unsigned short m_iconNo;        // +0x42: get_o_icon_no
    unsigned short m_chrIdHigh;     // +0x44: get_o_chr_id_high
    unsigned short m_chrIdLow;      // +0x46: get_o_chr_id_low
    unsigned short m_smellUid1;     // +0x48: get_o_smell_uid_1
    unsigned short m_smellUid2;     // +0x4A: get_o_smell_uid_2
    unsigned short m_smellUid3;     // +0x4C: get_o_smell_uid_3
    unsigned short m_unk4E;         // +0x4E
    float m_menuOffsetPos[4];       // +0x50: get_o_menu_offset_pos (lq/sq)
    float m_menuOffsetRot[4];       // +0x60: get_o_menu_offset_rot (lq/sq)
    float m_smellRange;             // +0x70: copied to ObjStat::m_smellRange
    char m_nodeName[0x0C];          // +0x74: get_o_node_name
};

// Actor stats block at +0x80 of GamUnqMan types 0..3 (ACHRstat::m_unqStat at
// +0x404). Offsets from ACHRstat's linkonce get_a_max_lp..get_a_neck_rot_range.
struct ACHRUnqStat {
    unsigned short m_maxLp;         // +0x00: get_a_max_lp
    unsigned short m_st;            // +0x02: get_a_st
    unsigned short m_def;           // +0x04: get_a_def
    unsigned short m_avoid;         // +0x06: get_a_avoid
    unsigned short m_agi;           // +0x08: get_a_agi
    unsigned short m_neckRotRange;  // +0x0A: get_a_neck_rot_range
    unsigned char m_unk0C[0x4];     // +0x0C
};

// Five GamUnqMan record layouts (strides 0xA0, 0xC0, 0xE0, 0xC0, 0x200).
// Types 0..3 keep flags at +0x90; types 4..9 keep flags at +0xB0.
struct GamUnqA0 {
    GamUnqCommon m_common;          // +0x00
    ACHRUnqStat m_stat;             // +0x80
    unsigned int m_flg;             // +0x90
    unsigned char m_unk94[0x0C];
};

struct GamUnqC0_90 {
    GamUnqCommon m_common;          // +0x00
    ACHRUnqStat m_stat;             // +0x80
    unsigned int m_flg;             // +0x90
    unsigned int m_flg94;           // +0x94: func_001DD118/154/194
    unsigned short m_unk98[0x14];
};

struct GamUnqE0 {
    GamUnqCommon m_common;          // +0x00
    ACHRUnqStat m_stat;             // +0x80
    unsigned int m_flg;             // +0x90
    char m_unk94[0x20];             // +0x94
    char m_unkB4[0x20];             // +0xB4
    unsigned short m_unkD4[6];      // +0xD4
};

struct GamUnqC0_B0 {
    GamUnqCommon m_common;          // +0x00
    unsigned short m_sub80[0x18];   // +0x80
    unsigned int m_flg;             // +0xB0
    unsigned short m_unkB4[0x06];
};

struct GamUnq200 {
    GamUnqCommon m_common;          // +0x00
    unsigned short m_sub80[0x18];   // +0x80: FCHRstat::m_unk284 points here
    unsigned int m_flg;             // +0xB0
    unsigned short m_unkB4[3];
    char m_text[0x100];             // +0xBA: func_0019B020 writes the item's text here
    unsigned short m_unk1BA;        // +0x1BA
    unsigned short m_unk1BC;        // +0x1BC
    unsigned short m_unk1BE;        // +0x1BE
    unsigned short m_unk1C0;        // +0x1C0
    unsigned short m_unk1C2;        // +0x1C2
    int m_unk1C4;                   // +0x1C4
    float m_unk1C8;                 // +0x1C8
    unsigned short m_unk1CC;        // +0x1CC
    unsigned short m_unk1CE;        // +0x1CE
    unsigned short m_unk1D0;        // +0x1D0
    float m_unk1D4;                 // +0x1D4
    unsigned short m_unk1D8[0x12];  // +0x1D8
    int m_unk1FC;
};

// Small lookup table helper (ctor func_001D84C8 in game/gamstat.cpp; methods
// func_001D859C-0x001D8778 in game/gamtrg.cpp; 0x20 bytes in emy/emy_main.cpp).
struct GamTrg0 {
    unsigned int m_count;           // +0x00
    unsigned short *m_keys;         // +0x04
    unsigned short *m_vals;         // +0x08
    int m_defaultVal;               // +0x0C
    int m_unk10;                    // +0x10
    int m_unk14;                    // +0x14
    unsigned char m_pad18[0x8];     // +0x18..+0x1F
};

// 0xB0-byte snapshot of ObjStat +0x100..+0x1AF (func_001D96EC / func_001D9830).
struct ObjStatSave {
    int m_data[0xB0 / 4];
};

// sizeof 0x280 (64-byte aligned via m_pool). Vtable pointer at +0x258.
class ObjStat {
public:
    unsigned char m_unk000[ROR_VPTR_PAD(0x40)];  // never used; the PC vptr is in it (target.h)
    GamPool<int, 8> m_pool;         // +0x040..+0x0FF (m_nodes[8] at +0x80)
    int m_oid;                      // +0x100: getOID, get_o_oid
    int m_curStat;                  // +0x104: getCurStat, setCurStat, get_o_stat
    int m_chrID;                    // +0x108: getChrID, setChrID, get_o_chr_id
    SctCell *m_sectaKeep;           // +0x10C: getSectaKeepPtr
    SctCell *m_unk110;              // +0x110
    SctCell *m_secta;               // +0x114: getSectaPtr; the cell the object stands on
    float m_smellRange;             // +0x118: get_o_smell_range
    float m_scale;                  // +0x11C: get_o_scale
    unsigned int m_flg;             // +0x120: getFlg, setFlg, unsetFlg, checkFlg, updateFlg
    unsigned short m_unk124;        // +0x124
    unsigned short m_lp;            // +0x126: ACHRstat::get_a_lp
    unsigned short m_uid;           // +0x128: getUID, get_o_uid
    unsigned short m_smellUid[3];   // +0x12A..+0x12E: copied from GamUnqCommon::m_smellUid1..3
    int m_areaNo;                   // +0x130: get_o_area_no
    int m_unk134;                   // +0x134
    int m_inuFunc;                  // +0x138: get_o_inu_func
    int m_unk13C;                   // +0x13C
    unsigned int m_flgV;            // +0x140: get_flg_v, set_flg_v
    float m_tmp;                    // +0x144: getTmp, setTmp
    int m_unk148;                   // +0x148
    int m_unk14C;                   // +0x14C
    tagColParam m_colPrm;           // +0x150: getColPrm, setColPrmImdy, restoreColPrm
    unsigned char m_unk180[0x10];
    float m_posParam[4];            // +0x190: getPosParam
    float m_rotParam[4];            // +0x1A0: getRotParam
    int m_unk1B0[0x10];             // +0x1B0..+0x1EF: func_001DB17C/18C/19C
    float m_keepPos[4];             // +0x1F0: getKeepPosPtr, setKeepPos; func_001D8D28 copies 4 floats
    unsigned char m_unk200[0x10];
    char m_unk210[0x10];            // +0x210: a 16-character name (parameter 0x1004)
    tagColParam m_colPrmKeep;       // +0x220: getColPrmKeep, setColPrm (which also sets m_colPrm)
    float m_tmp2;                   // +0x250: getTmp2, setTmp2
    int m_attachID;                 // +0x254: get_attach_id, set_attach_id
    ROR_PC_TAIL(m_pcTail, 0x28)     // PC: ACHRstat/FCHRstat start at +0x280 (target.h)

    // Vtable pointer at +0x258: GamMan's func_001CC7C8 deletes one through
    // it (slot 1, the destructor at 0x001D88C8). Two slots. Tail-padded to 0x280.
    // The vtable pointer as g++ 2.96 lays it out, after the last member
    // (+0x258). Only for the constructor and destructor that game/gamtrg.cpp
    // writes as functions (PS2 layout; on a PC the vptr is at +0x00).
    void setPS2Vtbl(void *theVtbl) { *(void **)(&m_attachID + 1) = theVtbl; }
    ObjStat() {}
    ObjStat(int theStat, int theOID, int theChrID, unsigned short theUID, int thePoolMax) asm("func_001D87F4");
    virtual ~ObjStat();

    int getOID() const { return m_oid; }
    unsigned short getUID() const { return m_uid; }
    int getCurStat() const { return m_curStat; }
    void setCurStat(int theStat) { m_curStat = theStat; }
    int getChrID() const { return m_chrID; }
    void setChrID(int theID) { m_chrID = theID; }
    SctCell *getSectaPtr() const { return m_secta; }
    SctCell *getSectaKeepPtr() const { return m_sectaKeep; }
    int getSectaID() const { return m_secta ? m_secta->m_id : -1; }
    bool checkFlg(unsigned int theFlg) const { return (m_flg & theFlg) != 0; }
    void setFlg(unsigned int theFlg) { m_flg |= theFlg; }
    void unsetFlg(unsigned int theFlg) { m_flg &= ~theFlg; }
    unsigned int getFlg() { return m_flg; }
    void updateFlg(unsigned int theFlg) { m_flg = theFlg; }
    void set_flg_v(unsigned int theFlg) { m_flgV = theFlg; }
    unsigned int get_flg_v() { return m_flgV; }
    float getTmp() const { return m_tmp; }
    void setTmp(float theTmp) { m_tmp = theTmp; }
    float getTmp2() const { return m_tmp2; }
    void setTmp2(float theTmp) { m_tmp2 = theTmp; }
    float *getKeepPosPtr() { return m_keepPos; }
    void setKeepPos(float x, float y, float z) { m_keepPos[0] = x; m_keepPos[1] = y; m_keepPos[2] = z; }
    void getPosParam(float *theOut)
    {
        theOut[0] = m_posParam[0];
        theOut[1] = m_posParam[1];
        theOut[2] = m_posParam[2];
        theOut[3] = m_posParam[3];
    }
    void getRotParam(float *theOut)
    {
        theOut[0] = m_rotParam[0];
        theOut[1] = m_rotParam[1];
        theOut[2] = m_rotParam[2];
        theOut[3] = m_rotParam[3];
    }
    void getColPrm(void *theOut) { *(tagColParam *)theOut = m_colPrm; }
    void getColPrmKeep(void *theOut) { *(tagColParam *)theOut = m_colPrmKeep; }
    void setColPrm(tagColParam thePrm)
    {
        m_colPrm = thePrm;
        m_colPrmKeep = thePrm;
    }
    void setColPrmImdy(tagColParam thePrm) { m_colPrm = thePrm; }
    void restoreColPrm() { m_colPrm = m_colPrmKeep; }
    int get_attach_id() { return m_attachID; }
    void set_attach_id(int theID) { m_attachID = theID; }
    void get_o_oid(void *theOut) { *(int *)theOut = m_oid; }
    void get_o_uid(void *theOut) { *(unsigned short *)theOut = m_uid; }
    void get_o_chr_id(void *theOut) { *(int *)theOut = m_chrID; }
    void get_o_stat(void *theOut) { *(int *)theOut = m_curStat; }
    void get_o_area_no(void *theOut) { *(int *)theOut = m_areaNo; }
    void get_o_secta_id(void *theOut) { *(int *)theOut = m_secta ? m_secta->m_id : -1; }
    void get_o_inu_func(void *theOut) { *(int *)theOut = m_inuFunc; }
    void get_o_scale(void *theOut) { *(float *)theOut = m_scale; }
    void get_o_smell_range(void *theOut) { *(float *)theOut = m_smellRange; }
};
STATIC_ASSERT(sizeof(ObjStat) == 0x280, ObjStat_size);

// A character that acts (the player, the dog, enemies...). sizeof 0x480
// (from __builtin_new in game/gamman.s).
class ACHRstat : public ObjStat {
public:
    struct GetterSlot {
        int m_w[2];
    };

    union {
        struct {
            unsigned char m_unk280[0x08];       // +0x280 (func_001D9B2C memsets +0x280, 0x109)
            GetterSlot m_getters[33];           // +0x288..+0x38F: PTMF table populated by func_001D9B2C
        };
        void (ACHRstat::*m_getterFns[34])(void *);
    };
    int m_unk390[16];                   // +0x390..+0x3CF
    int m_unk3D0;                       // +0x3D0
    int m_moveTaskID;                   // +0x3D4: get_a_move_type; task ID cleared in func_001DA07C
    int m_rotTaskID;                    // +0x3D8: task ID checked in func_001DA05C / cleared in 1DA07C
    int m_mtnTaskID;                    // +0x3DC: task ID checked in func_001D9F40 / cleared in 1DA07C
    int m_actionTaskID;                 // +0x3E0: task ID of TskAttack, TskDamage or TskMoveSecta; cleared in func_001DA07C / 1DA1B4
    int m_unk3E4;                       // +0x3E4: task ID cleared in func_001D9E9C
    int m_unk3E8;                       // +0x3E8: task ID cleared in func_001D9E9C
    int m_damageFlg[4];                 // +0x3EC..+0x3FB: flag words; a flag is word (f >> 24), bits (f & 0xFFFFFF): hasDamageFlag, func_001D1838 sets them, TskDamage too
    float m_offsetRot;                  // +0x3FC: get_a_offset_rot
    GamUnqCommon *m_unqInfo;            // +0x400: get_o_name_jpn..get_o_node_name
    ACHRUnqStat *m_unqStat;             // +0x404: get_a_max_lp..get_a_neck_rot_range
    float m_unk408;                     // +0x408
    int m_walkMtn;                      // +0x40C: property 0x1100, the walk motion move tasks start (2 at first)
    int m_turnMtnPos;                   // +0x410: property 0x1101, the turn motion for a turn of 0 or more (-1 at first)
    int m_turnMtnNeg;                   // +0x414: property 0x1102, the turn motion for a negative turn (-1 at first)
    float m_walkMtnSpeed;               // +0x418: property 0x1103, the motion's frame step (func_001DB1B8 sets it and the scene's)
    float m_rotSpeed;                   // +0x41C: property 0x1104, turn rate
    float m_unk420;                     // +0x420: property 0x1105 (pi at first)
    GamUnqCommon *m_unk424;             // +0x424: GamUnqMan entry pointer
    unsigned short m_unk428;            // +0x428
    unsigned short m_unk42A;            // +0x42A
    unsigned short m_unk42C;            // +0x42C
    unsigned short m_unk42E;            // +0x42E
    unsigned short m_unk430;            // +0x430
    unsigned short m_unk432;            // +0x432
    unsigned short m_unk434;            // +0x434
    unsigned char m_unk436[0x06];
    int m_unk43C;                       // +0x43C
    unsigned short m_unk440;            // +0x440
    unsigned short m_unk442;            // +0x442
    float m_unk444;                     // +0x444
    float m_unk448;                     // +0x448
    unsigned short m_unk44C;            // +0x44C
    unsigned short m_unk44E;            // +0x44E
    float m_unk450;                     // +0x450
    unsigned short m_unk454;            // +0x454
    unsigned short m_unk456;            // +0x456
    unsigned short m_unk458;            // +0x458
    unsigned short m_unk45A;            // +0x45A
    int m_unk45C;                       // +0x45C
    float m_unk460;                     // +0x460
    unsigned short m_unk464;            // +0x464
    unsigned short m_unk466;            // +0x466
    unsigned short m_unk468;            // +0x468
    unsigned short m_unk46A;            // +0x46A
    unsigned short m_unk46C;            // +0x46C
    unsigned short m_unk46E;            // +0x46E
    unsigned short m_unk470;            // +0x470
    unsigned short m_unk472;            // +0x472
    unsigned short m_unk474;            // +0x474
    unsigned char m_pad476[0x0A];       // -> 0x480

    void get_a_lp(void *theOut) { *(unsigned short *)theOut = m_lp; }
    void get_a_move_type(void *theOut) { *(int *)theOut = m_moveTaskID; }
    void get_a_offset_rot(void *theOut) { *(float *)theOut = m_offsetRot; }
    void get_o_name_jpn(void *theOut) { if (m_unqInfo) *(const char **)theOut = m_unqInfo->m_nameJpn; }
    void get_o_name_eng(void *theOut) { if (m_unqInfo) *(const char **)theOut = m_unqInfo->m_nameEng; }
    void get_o_icon_no(void *theOut) { if (m_unqInfo) *(unsigned short *)theOut = m_unqInfo->m_iconNo; }
    void get_o_chr_id_high(void *theOut) { if (m_unqInfo) *(unsigned short *)theOut = m_unqInfo->m_chrIdHigh; }
    void get_o_chr_id_low(void *theOut) { if (m_unqInfo) *(unsigned short *)theOut = m_unqInfo->m_chrIdLow; }
    void get_o_smell_uid_1(void *theOut) { if (m_unqInfo) *(unsigned short *)theOut = m_unqInfo->m_smellUid1; }
    void get_o_smell_uid_2(void *theOut) { if (m_unqInfo) *(unsigned short *)theOut = m_unqInfo->m_smellUid2; }
    void get_o_smell_uid_3(void *theOut) { if (m_unqInfo) *(unsigned short *)theOut = m_unqInfo->m_smellUid3; }
    void get_o_menu_offset_pos(void *theOut)
    {
        if (m_unqInfo) {
            *(u_long128 *)theOut = *(const u_long128 *)m_unqInfo->m_menuOffsetPos;
        }
    }
    void get_o_menu_offset_rot(void *theOut)
    {
        if (m_unqInfo) {
            *(u_long128 *)theOut = *(const u_long128 *)m_unqInfo->m_menuOffsetRot;
        }
    }
    void get_a_max_lp(void *theOut) { if (m_unqStat) *(unsigned short *)theOut = m_unqStat->m_maxLp; }
    void get_a_st(void *theOut) { if (m_unqStat) *(unsigned short *)theOut = m_unqStat->m_st; }
    void get_a_def(void *theOut) { if (m_unqStat) *(unsigned short *)theOut = m_unqStat->m_def; }
    void get_a_avoid(void *theOut) { if (m_unqStat) *(unsigned short *)theOut = m_unqStat->m_avoid; }
    void get_a_agi(void *theOut) { if (m_unqStat) *(unsigned short *)theOut = m_unqStat->m_agi; }
    void get_a_neck_rot_range(void *theOut) { if (m_unqStat) *(unsigned short *)theOut = m_unqStat->m_neckRotRange; }

    bool hasDamageFlag(unsigned int flag) const
    {
        return (m_damageFlg[flag >> 24] & (flag & 0xFFFFFF)) != 0;
    }

    inline ACHRstat(int theStat, int theOID, int theChrID, unsigned short theUID);
    virtual ~ACHRstat();
};

// GamMan::m_pc and GamMan::m_dog (D_007812C0 + 0x22090 and + 0x22094),
// which decompiled code reaches by their own addresses. Declared here, not
// in game/gamman.h: two more names there change ee-gcc 2.96's code for
// mnu/mnuSelectLanguage func_001BDDBC, which uses neither.
extern ACHRstat *D_007A3350;
extern ACHRstat *D_007A3354;
STATIC_ASSERT(sizeof(ACHRstat) == 0x480, ACHRstat_size);

extern "C" void func_001D9908(ACHRstat *, int);
extern "C" void func_001D9B2C(ACHRstat *);
// Empty: TskDamage::term calls it with its actor.
extern "C" void func_001DA074(ACHRstat *theStat);
// Ends the actor's motion, move, action and rotation tasks.
extern "C" void func_001DA07C(ACHRstat *theStat);
// Reads property theId (a getter slot below 0x22, else a fixed field such as
// 0x1100..0x1103) into *theOut.
extern "C" void func_001DA228(ACHRstat *theStat, int theId, void *theOut);
// Moves theStat to thePos when a sector cell holds it (the height comes from
// the object); returns 1, or 0 when no cell does.
extern "C" int func_001D8ADC(ObjStat *theStat, float *thePos);

inline ACHRstat::ACHRstat(int theStat, int theOID, int theChrID, unsigned short theUID)
    : ObjStat(theStat, theOID, theChrID, theUID, 0x40)
{
    m_moveTaskID = -1;
    m_rotTaskID = -1;
    m_mtnTaskID = -1;
    m_actionTaskID = -1;
    m_unk3E4 = -1;
    m_unk3E8 = -1;
    func_001D9908(this, theUID);
    func_001D9B2C(this);
}

// A field object / item / prop. sizeof 0x2C0 (from __builtin_new in game/gamman.s).
// 16 bytes that FCHRstat's parameter 0x43 copies with ldl/ldr (aligned to 1).
struct FCHRstatParam16 {
    long64 m_data[2];
} __attribute__((packed));

class FCHRstat : public ObjStat {
public:
    GamUnq200 *m_unq;                   // +0x280: GamUnqMan entry pointer
    void *m_unk284;                     // +0x284: points to m_unq->m_sub80
    GamUnq200 *m_unk288;                // +0x288
    // +0x28C..+0x2A3: values func_001DB408 reads and func_001DB520 writes
    // by parameter number, each in its own type.
    union {
        int m_unk28C;                   // +0x28C: params 0x20, 0x36, 0x41
        unsigned short m_unk28C_u16;    // +0x28C: param 0x32
    };
    union {
        struct {
            short m_unk290;             // +0x290: param 0x21
            short m_unk292;             // +0x292
        };
        float m_unk290_f;               // +0x290: param 0x33
        int m_unk290_i;                 // +0x290: params 0x37, 0x3C
    };
    union {
        struct {
            int m_unk294;               // +0x294: params 0x34, 0x38, 0x3F
            int m_unk298;               // +0x298: params 0x35, 0x3A
        };
        FCHRstatParam16 m_unk294_16;    // +0x294: param 0x43 (16 bytes)
    };
    unsigned char m_pad2A4[0x1C];       // -> 0x2C0

    inline FCHRstat(int theStat, int theOID, int theChrID, unsigned short theUID);
    virtual ~FCHRstat();
};
STATIC_ASSERT(sizeof(FCHRstat) == 0x2C0, FCHRstat_size);

extern "C" void func_001DB1F0(FCHRstat *, int);

inline FCHRstat::FCHRstat(int theStat, int theOID, int theChrID, unsigned short theUID)
    : ObjStat(theStat, theOID, theChrID, theUID, 8)
{
    func_001DB1F0(this, theUID);
}

// Map object sub-struct at GamMan + 0x18C00 (size 0x200).
// Methods: func_001DB8E8..func_001DBDF0.
struct GamMapObj {
    unsigned char m_unk000[0x1C0];
    int m_unk1C0;                       // +0x1C0: func_001DBCF0, func_001DBD54
    unsigned char m_unk1C4[0x0C];
    int m_unk1D0;                       // +0x1D0: func_001DBCF0
    unsigned char m_unk1D4[0x2C];       // -> 0x200
};

// The world-to-map scales: rows of MAPSCALE_NUM floats, one per map, read by
// func_001DBB74 and func_001DBC5C:
// map x = MAP_W * -x / WORLD_W + MAP_X, map y = MAP_H * z / WORLD_D + MAP_Y.
// A flat array: only "[map * 6 + n]" indexes give the game's code.
enum {
    MAPSCALE_WORLD_W,
    MAPSCALE_WORLD_D,
    MAPSCALE_MAP_W,
    MAPSCALE_MAP_H,
    MAPSCALE_MAP_X,
    MAPSCALE_MAP_Y,
    MAPSCALE_NUM
};
extern const float D_002FC748[26];

// A marker on the map menu's map: func_001DBDF0 fills two, kind 1 from the
// player's position and yaw, kind 2 from func_00144418 / func_0014448C;
// MnuMap reads them (unk/MnuPBook.cpp).
struct GamMapMarker {
    int m_unk00;                        // +0x00
    int m_kind;                         // +0x04
    int m_unk08;                        // +0x08
    float m_yaw;                        // +0x0C
    float m_pos[4] __attribute__((aligned(16))); // +0x10: map coordinates (func_001DBB74)
};
STATIC_ASSERT(sizeof(GamMapMarker) == 0x20, GamMapMarker_size);

// The unique-object data's header (the pack file func_001DBEF8 is given).
struct GamTrgUnqHeader {
    unsigned int m_unk00[4];            // +0x00
    int m_off[10];                      // +0x10..+0x37: each table's start
    unsigned int m_unk38[2];            // +0x38
    char m_tables[4];                   // +0x40: the tables, m_off[0] first
};

// Unique-object table manager at GamMan + 0x22220 (size 0x5C).
// Methods: func_001DBEF8..func_001DD1E0.
struct GamUnqMan {
    GamUnqA0 *m_a0;                     // +0x00: stride 0xA0, flg +0x90
    GamUnqA0 *m_a1;                     // +0x04: stride 0xA0, flg +0x90
    GamUnqC0_90 *m_a2;                  // +0x08: stride 0xC0, flg +0x90, flg94 +0x94
    GamUnqE0 *m_a3;                     // +0x0C: stride 0xE0, flg +0x90
    GamUnqC0_B0 *m_a4;                  // +0x10: stride 0xC0, flg +0xB0
    GamUnq200 *m_a5;                    // +0x14: stride 0x200, flg +0xB0
    GamUnqC0_B0 *m_a6;                  // +0x18: stride 0xC0, flg +0xB0
    GamUnqC0_B0 *m_a7;                  // +0x1C: stride 0xC0, flg +0xB0
    GamUnqC0_B0 *m_a8;                  // +0x20: stride 0xC0, flg +0xB0
    GamUnqC0_B0 *m_a9;                  // +0x24: stride 0xC0, flg +0xB0
    unsigned char m_unk28[0x30];
    GamTrgUnqHeader *m_raw;             // +0x58: the raw unq data (func_001DBEF8)
};

// The unique-object table's property accessors (game/gamtrg.cpp). theUid's
// top bits pick the record list (m_a0..m_a9), its low 9 bits the record;
// theKind picks the field. func_001DC070 writes the field from *theValue,
// func_001DC48C reads it into *theValue: its callers all pass
// (table, uid, kind, pointer) and none uses a result. Its uid is declared
// int: callers hand it values that are not zero-extended yet, and an
// unsigned short parameter adds an andi to matched callers (utlgame).
extern "C" void func_001DC070(GamUnqMan *theMan, unsigned short theUid, int theKind, void *theValue);
extern "C" void func_001DC48C(GamUnqMan *theMan, int theUid, int theKind, void *theValue);

struct GamTrgFtb;

// Trigger entry (0xB0 bytes, aligned 16 -> GamList::Node is 0xC0 bytes).
struct GamTrgElem {
    float m_minX;                       // +0x00
    float m_minZ;                       // +0x04
    float m_maxX;                       // +0x08
    float m_maxZ;                       // +0x0C
    unsigned int m_unk10;               // +0x10
    float m_y;                          // +0x14: the height, within 200 of it (flags 0x100, m_flg70 4)
    float m_rot;                        // +0x18: the direction to face (flag 8)
    float m_rotRange;                   // +0x1C: and how far off it the player may be (8, 0x2000, 0x4000)
    unsigned int m_flg;                 // +0x20
    int m_ftbKey;                       // +0x24: the GamTrgFtb entry m_ftb is found by (flag 0x20)
    unsigned int m_interval;            // +0x28: frames between two firings (flag 4)
    int m_id;                           // +0x2C (also top 2 bits checked in func_001DDDBC)
    int m_unk30;                        // +0x30
    int m_unk34;                        // +0x34
    unsigned int m_prio;                // +0x38: the active list is sorted by its low half
    float m_range;                      // +0x3C: distance to the actor (flags 0x400, 0x1000, 0x80800)
    unsigned int m_nextTime;            // +0x40: the next firing's time (flag 4)
    int m_unk44;                        // +0x44: an actor's object id
    int m_oid2;                         // +0x48: the other actor's
    int m_chr1;                         // +0x4C: their actor numbers, -1 until found
    int m_chr2;                         // +0x50
    union {
        GamTrgFtb *m_ftb;               // +0x54: the script flags to test (flag 0x20)
        int m_scrFlag;                  // +0x54: one script flag (flag 0x10000)
    };
    union {
        unsigned int m_scrVal;          // +0x58: what the script variable is compared with (flag 0x8000)
        short m_scrRange[2];            // +0x58: or its lowest and highest value
    };
    int m_scrVar;                       // +0x5C: the script variable's number
    unsigned int m_scrOp;               // +0x60: how to compare: 0..5 ==, !=, >, <, >=, <=; 6 inside, 7 outside
    unsigned short m_uid;               // +0x64: an item's or object's id (flags 0x40, 0x80, 0x200), 0xFFFF any
    unsigned short m_unk66;             // +0x66
    int m_room;                         // +0x68: func_001445C8's / func_00144A40's value (m_flg70)
    int m_unk6C;                        // +0x6C: func_001445D0's value (m_flg70 0x200000)
    unsigned int m_flg70;               // +0x70
    unsigned int m_unk74[3];            // +0x74
    float m_corner2[2];                 // +0x80: the quad's third and fourth corner (x, z; flag 0x40000)
    float m_corner3[2];                 // +0x88
    unsigned int m_unk90[8];            // -> 0xB0
} __attribute__((aligned(16)));
STATIC_ASSERT(sizeof(GamTrgElem) == 0xB0, GamTrgElem_size);

// Ftb entry stored in GamTrgMan::m_ftbPool (0x24 bytes data, aligned 16 in
// GamList::Node so sizeof(Node) == 0x40; operator= copies the 0x24-byte inner
// struct, matching GamItemStock in game/gamman.h).
// Up to eight script flags, by number; a negative number asks for the flag
// to be off. 0 ends the list.
struct GamTrgFlagList {
    int m_vals[8];
};

struct GamTrgFtbData {
    int m_key;                          // +0x00
    GamTrgFlagList m_flags;             // +0x04..+0x23
};

struct GamTrgFtb {
    GamTrgFtbData m_data;

    GamTrgFtb &operator=(const GamTrgFtb &theOther)
    {
        m_data = theOther.m_data;
        return *this;
    }
} __attribute__((aligned(16)));

// Trigger manager at GamMan + 0x00040 (size 0x18B80).
// Methods: func_001DD1E8..func_001DEE78.
class GamTrgMan {
public:
    GamPool<GamTrgElem, 0x100> m_list0; // +0x00000..+0x0C1BF (nodes at +0x001C0)
    GamPool<GamTrgElem, 0x100> m_list1; // +0x0C1C0..+0x1837F (nodes at +0x0C380)
    GamPool<GamTrgElem, 0x8> m_list2;   // +0x18380..+0x18B3F (nodes at +0x18540)
    GamDynPool<GamTrgFtb> *m_ftbPool;   // +0x18B40: allocated in func_001DD414
    unsigned char m_unk18B44[0x14];
    int m_unk18B58;                     // +0x18B58: zeroed in func_001DD1E8
    int m_unk18B5C;                     // +0x18B5C: zeroed in func_001DDDAC
    unsigned char m_unk18B60[0x20];     // -> 0x18B80
};

// game/gamsnd.cpp: on the trigger theId (0: every trigger) of the first
// list, theOp 1 sets the flags to theFlags, 2 adds them, 3 clears them,
// 4 tests them, 5 takes flag 0x20000000 back (and tells GamMan 0x8000).
extern "C" int func_001E0C2C(GamTrgMan *self, int theOp, int theId, unsigned int theFlags);
// game/gamtrg.cpp: adds trigger theElem to the active list unless its id is
// there already; with theNewId it first gets a new object id of stat
// theStat (-1: the current one; func_001C6FE0).
extern "C" void func_001DD5E8(GamTrgMan *self, GamTrgElem *theElem, int theNewId, int theStat);
// Whether the player presses the action button beside trigger theTrg: then
// it adds 0x10 to *theResult.
extern "C" int func_001DED70(GamTrgMan *self, GamList<GamTrgElem>::iterator theTrg, unsigned int *theResult);

// Checks every active trigger against the player (at thePos, turned to theRot)
// and starts the scripts of those that fire; GamMan's frame calls it.
extern "C" void func_001DEE78(GamTrgMan *self, float *thePos, float *theRot);

// Still asm (game/gamtrg.cpp).
extern "C" {
void func_001DB31C(ObjStat *obj, int kind, void *value);   // one value by kind (8: the area)
void func_001DB71C(ObjStat *obj, float *pos);              // position
}

// game/gamtrg.cpp: the position and the rotation of an object, from its
// actor when it has one (m_chrID != -1), else from m_posParam / m_rotParam.
extern "C" void func_001D890C(ObjStat *obj, float *pos);
extern "C" void func_001D8964(ObjStat *obj, float *rot);

extern "C" void func_001D89C4(ObjStat *self, float *thePos);

// GamTrg0's add (game/gamtrg.cpp): theKey and theVal into the first free slot.
extern "C" void func_001D85F8(GamTrg0 *self, unsigned short theKey, unsigned short theVal);

// Whether the unique object theUid has any of theFlags set (game/gamtrg.cpp).
// game/gamstat.h declares it too, for gamstat.cpp.
extern "C" int func_001DD00C(GamUnqMan *self, unsigned short theUid, unsigned int theFlags);

// Sets theFlags on the unique object theUid (game/gamtrg.cpp).
extern "C" void func_001DCD38(GamUnqMan *self, unsigned short theUid, unsigned int theFlags);

// Sets theMapObj's m_unk1D0 / m_unk1C0 from the current room's WrdRoom
// (0 when there is none). The map loader (game/gamman.cpp) also passes the
// map pack's next file, which it does not read.
extern "C" void func_001DBCF0(GamMapObj *theMapObj, void *theUnused);

#endif
