// unk/EffMan.h: EffMan (effect manager, size >= 0x12C8), managing up to 0x110 Eff0
// instances (0x00..0xFF regular, 0x100..0x10F persistent/overflow), z-sort list,
// recycle queue, and 16 loaded effect resource entries ("data/eff/eff.bin").
#ifndef UNK_EFFMAN_H
#define UNK_EFFMAN_H

#include "unk/Eff0.h"
#include "utl/filereader.h"

struct EffManName {
    char m_str[0x20];
};

struct EffManEntry {
    int m_active;                       // +0x00
    union {
        char m_name[0x20];              // +0x04..+0x23
        EffManName m_nameBuf;
    };
    void *m_unk24;                      // +0x24
    void *m_buf;                        // +0x28
    int m_refCount;                     // +0x2C
    void *m_res[8];                     // +0x30..+0x4F
    int m_numBin;                       // +0x50
    int m_numI3m;                       // +0x54
    int m_numTm2;                       // +0x58
    int m_unk5C;                        // +0x5C
}; // size 0x60

struct EffFileReadReq {
    int m_unk00;                        // +0x00
    int m_unk04;                        // +0x04
    int m_unk08;                        // +0x08
    const char *m_name;                 // +0x0C
    int m_offset;                       // +0x10
    int m_unk14;                        // +0x14
    void *m_buf;                        // +0x18 (+0x12BC in EffMan)
    int m_size;                         // +0x1C
    int m_unk20;                        // +0x20 (+0x12C4 in EffMan)
}; // size 0x24

struct EffMan {
    void *m_scene;                      // +0x0000
    Eff0 *m_ptrs[0x110];                // +0x0004..+0x0443
    int m_nextIdx;                      // +0x0444
    int m_activeCount;                  // +0x0448
    int m_sortList[0x110];              // +0x044C..+0x088B
    int m_queue[0x100];                 // +0x088C..+0x0C8B
    int m_queueCount;                   // +0x0C8C
    void *m_effBinBuf;                  // +0x0C90
    EffManEntry m_entries[16];          // +0x0C94..+0x1293
    int m_unk1294;                      // +0x1294
    int m_unk1298;                      // +0x1298
    FileReader m_reader;                // +0x129C..+0x12A3
    EffFileReadReq m_req;               // +0x12A4..+0x12C7

    EffMan();
    ~EffMan();
    void pushQueue(int theIdx);
    void removeQueue(int theIdx);
    int popQueue();
    int findEntryByName(int theUnused, const char *theName);
    int findFreeEntry();
}; // size 0x12C8

typedef char EffManEntry_size_check[sizeof(EffManEntry) == 0x60 ? 1 : -1];
typedef char EffFileReadReq_size_check[sizeof(EffFileReadReq) == 0x24 ? 1 : -1];
typedef char EffMan_size_check[sizeof(EffMan) == 0x12C8 ? 1 : -1];

// EffMan's spawn (still asm): starts the effect theArg describes and returns
// its slot index, which callers keep as the effect's id.
extern "C" int func_00176CC8(EffMan *theMan, Eff0Arg *theArg);

extern "C" void func_0017756C(EffMan *self, int arg1);

extern "C" void func_0017762C(EffMan *self);

extern "C" void func_00176C50(EffMan *self);

struct I3dDraw;
class MagScene;
// EffMan's init: theDraw and theScene become the effects' D_00298E0C and
// D_00298E08.
extern "C" int func_00176AFC(EffMan *self, I3dDraw *theDraw, MagScene *theScene);

struct tag_I3dRenderStage_s;
// A render stage of theDraw at theDepth, with the scene's lights, fog and
// view.
extern "C" tag_I3dRenderStage_s *func_00177D20(EffMan *self, I3dDraw *theDraw, float theDepth);
// EffMan's render: every live effect into two stages of theDraw, at depths
// 850 and 855.
extern "C" void func_00177830(EffMan *self, I3dDraw *theDraw);

// Frees the resources of entry theIdx (unk/EffWater1.cpp); an entry with
// bit 0 of its +0x24 set is kept unless theForce != 0.
extern "C" void func_001787B0(EffMan *self, int theIdx, int theForce);

// func_001787B0 on all 16 entries.
extern "C" void func_00178894(EffMan *self, int theForce);

#endif
