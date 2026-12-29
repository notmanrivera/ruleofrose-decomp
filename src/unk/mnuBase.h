// unk/mnuBase.h: shared base class MnuBase (RTTI "7mnuBase", size 0x110) and
// book/map menu subclasses MnuPBook (0x8BC) and MnuMap (0x8E0).
//
// Evidence:
// - Vtables _vt$7mnuBase (0x002E4640), _vt$6MnuMap (0x002E46A8),
//   _vt$8MnuPBook (0x002E4710), _vt$8MnuDiary (0x002E4778): 11 virtual slots
//   at +0x10C (vfunc01=dtor, vfunc02=init, vfunc03=term, vfunc04=isInit,
//   vfunc05=exec, vfunc06=draw, vfunc07=setupTex, vfunc08=getType,
//   vfunc09=getFlags, vfunc10=openRpk, vfunc11=closeRpk).
// - Layouts recovered from unk/mnuBase.cpp, unk/MnuPBook.cpp, unk/MnuDiary.cpp,
//   and tools/layouts.py.
#ifndef UNK_MNUBASE_H
#define UNK_MNUBASE_H

#include "mnu/mnucommon.h"
#include "utl/filereader.h"
#include "unk/S2dMan.h"

class MagScene;
class DogTexInfo;
class MagSystem;

extern "C" char *mnuHeapAlloc(unsigned int theSize);      // from the menu heap


struct MnuResSlot {
    int m_buf;                // +0x00
    int m_size;                // +0x04
    int m_type;                 // +0x08
    int m_slotIdx;              // +0x0C
    char m_name[0x20];          // +0x10
}; // size 0x30

struct MnuModelSlot {
    char *m_data;               // +0x00
    int m_posture;                // +0x04
    int m_localMat;                // +0x08
    int m_worldMat;                // +0x0C
    int m_nodeTbl;                // +0x10
    int m_size;                 // +0x14: bytes at m_data
    int m_pad18[2];             // +0x18

    // One buffer for a model of n nodes: 0x30 + 0x40 + 0x40 bytes a node, then
    // a list of n + 1 shorts (88 shorts and one more for each node).
    inline void allocBuffers(int n) {
        char *p = (char *)mnuHeapAlloc((n * 88 + n + 1) * 2);
        int size30 = n * 0x30;
        int size40 = n * 0x40;
        char *p1 = p + size30;
        char *p2 = p1 + size40;
        m_posture = (int)p;
        m_localMat = (int)p1;
        m_worldMat = (int)p2;
        m_nodeTbl = (int)(p2 + size40);
    }
}; // size 0x20

struct MnuAnimSlot {
    int m_buf;                // +0x00
    int m_len;                  // +0x04
    int m_unk08;                // +0x08
    int m_unk0C;                // +0x0C
}; // size 0x10

struct MnuTexSlot {
    int m_buf;                // +0x00
    int m_unk04;                // +0x04
    int m_texId;                // +0x08
    int m_texSlot;                // +0x0C
}; // size 0x10

struct MnuBookPage {
    int m_flags;                // +0x00
    int m_leftTex;              // +0x04
    int m_rightTex;             // +0x08
    int m_animIdx;              // +0x0C
    int m_frame;                // +0x10
    int m_page;                 // +0x14
    int m_unk18;                // +0x18
    int m_unk1C;                // +0x1C
}; // size 0x20

struct MnuPBookInfo {
    int m_itemId;                // +0x00
    int m_msgBase;              // +0x04
    int m_pageCount;            // +0x08
    int m_flags0C;              // +0x0C
    char m_prefix[0x20];        // +0x10
}; // size 0x30

struct MnuMapEntry {
    int m_room;                 // +0x00
    int m_floor;                // +0x04
    char m_texPrefix[0x10];     // +0x08
    int m_tileCount;            // +0x18
    int m_nameRow;                // +0x1C
}; // size 0x20

struct MnuQuad {
    float m_x;                  // +0x00
    float m_y;                  // +0x04
    float m_w;                  // +0x08
    float m_h;                  // +0x0C
    float m_uv[4];              // +0x10
    float m_color[4];           // +0x20
    float m_rot;                // +0x30
}; // size 0x34

struct MnuBase {
    int m_type;                         // +0x000
    int m_flags;                        // +0x004
    int m_scene;                        // +0x008
    DogTexInfo *m_texInfo;              // +0x00C: the textures init receives
    int m_drawState;                        // +0x010
    int m_state;                        // +0x014
    MnuResSlot *m_resSlots;             // +0x018
    int m_resNum;                       // +0x01C
    int m_resUsed;                      // +0x020
    char m_rpkPath[0x40];               // +0x024
    void *m_readBuf;                    // +0x064
    FileReader m_fileReader;            // +0x068
    FileReadReq m_fileReq;              // +0x070
    MnuModelSlot *m_models;             // +0x094
    int m_modelNum;                     // +0x098: entries in m_models
    MnuAnimSlot *m_animSlots;           // +0x09C
    int m_animSlotNum;                  // +0x0A0: entries in m_animSlots
    MnuTexSlot *m_texSlots;             // +0x0A4
    int m_texSlotNum;                   // +0x0A8
    I3dRenderNode *m_renderNode;             // +0x0AC: render node from i3dRenderStageReserveRenderNode, cleared with m_pkt
    unsigned long long *m_pkt;          // +0x0B0: draw packet cursor; each draw call takes it and returns the advanced one
    unsigned char m_padB4[0x0C];        // +0x0B4
    float m_camMat[4][4];               // +0x0C0..+0x0FF
    float m_projW;                      // +0x100
    float m_projH;                      // +0x104
    float m_savedFov;                   // +0x108
#ifdef TARGET_PC
    virtual void vfunc00();             // the PC's complete destructor
#endif
    virtual void vfunc01();             // +0x10C vtable (slot 1: dtor)
    virtual void init(DogTexInfo *theTexInfo); // slot 2
    virtual void vfunc03();             // slot 3
    virtual int vfunc04();              // slot 4 (isInit)
    virtual void exec(const BedPad &thePad); // slot 5
    virtual void draw(I3dRenderStage *theStage); // slot 6
    virtual void vfunc07(int);          // slot 7 (setupTex)
    virtual void vfunc08();             // slot 8 (getType)
    virtual void vfunc09();             // slot 9 (getFlags)
    virtual void vfunc10();             // slot 10 (openRpk)
    virtual void vfunc11();             // slot 11 (closeRpk)
    MnuBase() asm("mnuBaseCtor");
    void restoreCamera();               // 0x00192F3C
}; // size 0x110

struct MnuPBook : public MnuBase {
    MnuPBookInfo *m_info;               // +0x110
    int m_itemId;                       // +0x114
    int m_bookId;                       // +0x118
    int m_maxVarPage;                       // +0x11C
    int m_lastPage;                       // +0x120
    int m_turnTimer;                       // +0x124
    int m_curPage;                      // +0x128
    MnuBookPage *m_pages;               // +0x12C
    int m_pageNum;                      // +0x130
    int m_winId;                       // +0x134
    int m_msgId;                        // +0x138
    char *m_textBuf;                    // +0x13C
    unsigned char m_msgWin[2 * 0x3BC];  // +0x140..+0x8B7
    int m_arrowTick;                       // +0x8B8

    void vfunc01();
    void loadEhonTextures();
    MnuPBook();
}; // size 0x8BC

struct MnuMap : public MnuBase {
    MnuMapEntry *m_curEntry;              // +0x110
    int m_mapW;                       // +0x114
    int m_mapH;                       // +0x118
    float m_viewX;                     // +0x11C
    float m_viewY;                     // +0x120
    float m_prevViewX;                     // +0x124
    float m_prevViewY;                     // +0x128
    int m_animFrame;                    // +0x12C: frame counter of the ease 0.5-0.5*cos(pi*frame/len)
    int m_animLen;                      // +0x130: frame count of the same ease
    int m_barFrame;                       // +0x134
    int m_fadeFrame;                       // +0x138
    int m_fadeDir;                       // +0x13C
    int m_unk140;                       // +0x140
    int m_titleWinId;                       // +0x144
    int m_iconWinId;                       // +0x148
    int m_unk14C;                       // +0x14C
    unsigned char m_msgWin[2 * 0x3BC];  // +0x150..+0x8C7
    MnuMapEntry *m_hereEntry;              // +0x8C8
    float m_pcX;                     // +0x8CC
    float m_pcY;                     // +0x8D0
    float m_pcRot;                     // +0x8D4
    float m_dogX;                     // +0x8D8
    float m_dogY;                     // +0x8DC

    void vfunc01();
}; // size 0x8E0

typedef char MnuResSlot_size_check[sizeof(MnuResSlot) == 0x30 ? 1 : -1];
typedef char MnuModelSlot_size_check[sizeof(MnuModelSlot) == 0x20 ? 1 : -1];
typedef char MnuAnimSlot_size_check[sizeof(MnuAnimSlot) == 0x10 ? 1 : -1];
typedef char MnuTexSlot_size_check[sizeof(MnuTexSlot) == 0x10 ? 1 : -1];
typedef char MnuBookPage_size_check[sizeof(MnuBookPage) == 0x20 ? 1 : -1];
typedef char MnuPBookInfo_size_check[sizeof(MnuPBookInfo) == 0x30 ? 1 : -1];
typedef char MnuMapEntry_size_check[sizeof(MnuMapEntry) == 0x20 ? 1 : -1];
typedef char MnuQuad_size_check[sizeof(MnuQuad) == 0x34 ? 1 : -1];
typedef char MnuBase_size_check[sizeof(MnuBase) == 0x110 ? 1 : -1];
typedef char MnuPBook_size_check[sizeof(MnuPBook) == 0x8BC ? 1 : -1];
typedef char MnuMap_size_check[sizeof(MnuMap) == 0x8E0 ? 1 : -1];

extern void *_vt$7mnuBase[];

// mnuBase's own destructor and term (slots 1 and 3; the class is mnuBase in
// the binary, so they cannot be members of MnuBase)
extern "C" void dtor_7mnuBase(MnuBase *, int) asm("_$_7mnuBase");
extern "C" void term__7mnuBase(MnuBase *);

// MnuMap's destructor (slot 1), named through an asm label: GCC 2.96 cannot
// compile a function definition whose identifier is the mangled _$_ name
extern "C" void dtor_6MnuMap(char *, int) asm("_$_6MnuMap");

// MnuPBook's page helpers (unk/MnuDiary.cpp), also called from unk/MnuPBook.cpp.
extern "C" {
int pbookCanTurn(MnuPBook *self, int theForward);
void pbookLoadPaperTex(MnuPBook *self, int thePage, int theA, int theB);
void pbookShowText(MnuPBook *self, int thePage);
}

// MnuBase helpers defined in unk/MnuPBook.cpp.
extern "C" {
void mnuBaseRequestFile(MnuBase *self, char *theName, int theA, int theB);
int mnuBaseCopyModel(MnuBase *self, int theDst, int theSrc); // copies a model slot
int mnuBaseFindFreeTexture(MnuBase *self, int theA, int theB);
void mnuHeapFree(char *thePtr);                // back to the menu heap
}

#endif
